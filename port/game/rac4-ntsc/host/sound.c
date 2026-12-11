/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native boundary for Deadlocked's 989snd command submission.
 * The IOP is not present in the native port, so commands supported by the
 * native sound engine run synchronously and unsupported ones fail promptly.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "openrac/guest.h"
#include "openrac/host_env.h"
#include "openrac/game_host.h"
#include "openrac/game_lib.h"
#include "openrac/sound_engine.h"

#define RAC4_SND_UNLOAD_BANK 0x6u      /* snd_UnloadBank(handle) */
#define RAC4_SND_RESOLVE_BANKS 0x8u    /* no payload, after a bank change */
#define RAC4_SND_SET_PLAYBACK_MODE 0xBu
#define RAC4_SND_AUTO_REVERB 0x10u     /* snd_AutoReverb(core, depth, delta, channels) (func_00159670) */
#define RAC4_SND_STOP_SOUND 0x15u      /* snd_StopSound(handle) */
#define RAC4_SND_PAUSE_GROUPS 0x16u    /* snd_PauseAllSoundsInGroup(mask) (func_00158868) */
#define RAC4_SND_CONTINUE_GROUPS 0x17u /* snd_ContinueAllSoundsInGroup(mask) (func_00158898) */
#define RAC4_SND_STILL_PLAYING 0x19u   /* snd_SoundIsStillPlaying_CB(handle) */
#define RAC4_SND_STREAM_START 0x2Cu    /* snd_PlayVAGStreamByLoc, 8 words */
#define RAC4_SND_STREAM_PAUSE 0x2Du    /* snd_PauseSound(handle) */
#define RAC4_SND_STREAM_CONTINUE 0x2Eu /* snd_ContinueSound(handle) */
#define RAC4_SND_STREAM_IN_USE 0x30u   /* stream active/queued query (func_00159338, 989snd 0x11c30) */
#define RAC4_SND_STREAM_REMAINING 0x32u /* snd_GetVAGStreamTimeRemaining_CB(handle) (func_00159368) */
#define RAC4_SND_FREE_SPU_MEM 0x4Au    /* total free SPU2 SRAM bytes query (func_001596D8, 989snd 0x103cc) */
#define RAC4_SND_STREAM_BUFFERED 0x4Fu /* snd_IsVAGStreamBuffered_CB(handle) */
#define RAC4_SND_PREALLOC_REVERB 0x51u /* snd_PreAllocReverbWorkArea (func_00159638) */
#define RAC4_SND_CUSTOM_USER_CMD 0x4Cu
#define RAC4_SND_SET_GROUP_VOICE_RANGE 0x4Eu
#define RAC4_SND_EFFECT_SETTINGS 0x60u
#define RAC4_SND_STOP_GROUPS 0x61u     /* snd_StopAllSoundsInGroup(mask) (func_001588C8) */
#define RAC4_SND_VOICE_MODE 0x64u

#define RAC4_ASTRM_HANDLER_ID 0xBFE87362u
#define RAC4_CALLBACK_CAPACITY 256u

/* The weapons' banks: Astrm's stream archive (its sector handed to the init, func_00439810) holds one
 * bank per weapon. It starts with its directory, 0x248 bytes: {u32 first bank offset, u32 0} and 48
 * entries {u32 tag, u32 offset, u32 size}, the tag a weapon's moby class (0x1094 the Dual Vipers, bank at
 * 0x248, 0x3610 bytes), -1 past the last. The retail IOP returns that directory into the EE at 0x0020BA10,
 * where func_00439D28 looks a weapon up: a class missing from it needs no bank, so with it empty the
 * player's weapon code (func_L00_006B9DC8) never asks for one. The ask (func_00439B00) has the stream
 * manager (func_00439B28) send subcommand 0xC; the bank's handle answers it, and the callback
 * (func_004396F0) points the weapon's sounds at its stream slot and the handle into 0x001D2290. */
static uint32_t rac4_word(const void *data, int i);
int func_00158400(int bank_arg);

#define RAC4_ASTRM_DIRECTORY 0x0020BA10u
#define RAC4_ASTRM_DIRECTORY_BYTES 0x248u
#define RAC4_ASTRM_DIRECTORY_ENTRIES 48u
static uint32_t rac4_astrm_sector;
static struct {
    uint32_t tag;
    uint32_t handle;
} rac4_weapon_banks[RAC4_ASTRM_DIRECTORY_ENTRIES];

static void rac4_astrm_read_directory(void) {
    uint8_t directory[RAC4_ASTRM_DIRECTORY_BYTES];
    if (rac4_astrm_sector == 0 ||
        !openrac_disc_read((uint64_t)rac4_astrm_sector * 2048u, directory, sizeof directory)) {
        return;
    }
    memcpy(G(RAC4_ASTRM_DIRECTORY), directory, sizeof directory);
}

/* Subcommand 0xC's bank: the directory's entry for the weapon class, loaded once and kept (the retail
 * IOP streams it again into whichever of its three slots is free). 0 when the class has none. */
static uint32_t rac4_astrm_weapon_bank(uint32_t tag) {
    for (uint32_t i = 0; i < RAC4_ASTRM_DIRECTORY_ENTRIES; i++) {
        if (rac4_weapon_banks[i].tag == tag && rac4_weapon_banks[i].handle != 0) {
            return rac4_weapon_banks[i].handle;
        }
    }
    for (uint32_t i = 0; i < RAC4_ASTRM_DIRECTORY_ENTRIES; i++) {
        const gaddr entry = RAC4_ASTRM_DIRECTORY + 8u + i * 12u;
        const uint32_t entry_tag = rac4_word(G(entry), 0);
        if (entry_tag == 0xFFFFFFFFu) {
            break;
        }
        if (entry_tag != tag) {
            continue;
        }
        const uint32_t handle = openrac_sound_load_bank_from_disc(rac4_astrm_sector, rac4_word(G(entry), 1));
        for (uint32_t j = 0; j < RAC4_ASTRM_DIRECTORY_ENTRIES; j++) {
            if (rac4_weapon_banks[j].handle == 0) {
                rac4_weapon_banks[j].tag = tag;
                rac4_weapon_banks[j].handle = handle;
                break;
            }
        }
        return handle;
    }
    return 0;
}

typedef struct Rac4PendingCallback {
    gaddr callback;
    int reply;
    long long userdata;
} Rac4PendingCallback;

static Rac4PendingCallback rac4_callbacks[RAC4_CALLBACK_CAPACITY];
static unsigned int rac4_callback_count;

static void rac4_warn_once_key(uint32_t key, const char *fmt, unsigned int val) {
    static uint32_t warned[64];
    static unsigned int warned_count;
    for (unsigned int i = 0; i < warned_count; ++i) {
        if (warned[i] == key) {
            return;
        }
    }
    if (warned_count < (sizeof warned / sizeof warned[0])) {
        warned[warned_count++] = key;
    }
    fprintf(stderr, fmt, val);
}

static void rac4_drain_callbacks(void) {
    while (rac4_callback_count != 0) {
        Rac4PendingCallback batch[RAC4_CALLBACK_CAPACITY];
        const unsigned int count = rac4_callback_count;
        memcpy(batch, rac4_callbacks, count * sizeof batch[0]);
        rac4_callback_count = 0;
        for (unsigned int i = 0; i < count; ++i) {
            if (batch[i].callback != 0) {
                GFN(void (*)(int, long long), batch[i].callback)(batch[i].reply, batch[i].userdata);
            }
        }
    }
}

static void rac4_queue_callback(gaddr callback, int reply, long long userdata) {
    if (callback == 0) {
        return;
    }
    if (rac4_callback_count >= RAC4_CALLBACK_CAPACITY) {
        rac4_drain_callbacks();
    }
    rac4_callbacks[rac4_callback_count++] = (Rac4PendingCallback){
        .callback = callback,
        .reply = reply,
        .userdata = userdata,
    };
}

/* Handles Insomniac's Astrm custom IOP plugin (handler ID 0xBFE87362) via 989snd cmd 0x4c. */
static int rac4_handle_astrm(int bytes, const void *host_data, int is_sync, uint32_t *reply_out) {
    uint32_t words[7];
    if (bytes < (int)(sizeof words) || host_data == NULL) {
        return 0;
    }
    memcpy(words, host_data, sizeof words);
    if (words[0] != RAC4_ASTRM_HANDLER_ID) {
        return 0;
    }
    const unsigned int subcmd = (unsigned int)words[1];
    if (is_sync) {
        if (subcmd == 0xAu) { /* stream system init (func_00439810): 1 enables the stream manager (0x20B9C0 bit 0) */
            *reply_out = 1;
            return 1;
        }
        if (subcmd == 5u || subcmd == 0xBu) { /* poll idle (0) or teardown */
            *reply_out = 0;
            return 1;
        }
        rac4_warn_once_key(0x4C0000u | (subcmd & 0xFFFFu),
                           "[warning] RAC4 synchronous Astrm subcommand %#x is unsupported; rejected without IOP\n",
                           subcmd);
        return 0;
    }
    switch (subcmd) {
        case 7u: /* stop/reset streams */
        case 9u: /* per-frame dual-channel poll -> 0 (idle) */
            *reply_out = 0;
            return 1;
        case 0xCu: /* a weapon's bank into a stream slot (func_00439B28): class, slot; the handle answers */
            *reply_out = rac4_astrm_weapon_bank(words[2] & 0xFFFFu);
            return 1;
        case 8u:   /* sync-waited EE bank load at fixed SPU address (func_004F2530 -> astrm 0x40 -> 989snd 0x96b4) */
            *reply_out = (uint32_t)func_00158400((int)words[2]);
            return 1;
        default:
            rac4_warn_once_key(0x4C20000u | (subcmd & 0xFFFFu),
                               "[warning] RAC4 Astrm subcommand %#x is unsupported; rejected without IOP\n",
                               subcmd);
            return 0;
    }
}

/* The command's `i`th word. */
static uint32_t rac4_word(const void *data, int i) {
    uint32_t w;
    memcpy(&w, (const char *)data + 4 * i, sizeof w);
    return w;
}

static int rac4_dispatch_command_inner(unsigned int command, int bytes, gaddr data, int is_sync, uint32_t *reply_out);

/* OPENRAC_SOUND_LOG (as lib/snd.c): every command the game sends, its first words and the answer, on stderr. */
static int rac4_sound_log(void) {
    static int on = -1;
    if (on < 0) {
        on = openrac_env_string("OPENRAC_SOUND_LOG") != NULL;
    }
    return on;
}

#ifdef _WIN32
/* OPENRAC_SOUND_LOG=stack=0xd6,0x12f: besides the log, the native call chain (offsets from the exe's base, look
 * them up in the pdb: lldb `image lookup -a <base+off>`) of the first requests for those sounds and then every
 * 500th, to find which game code asks for a sound. */
__declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long, unsigned long, void **, unsigned long *);
__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *);

static void rac4_sound_stack(uint32_t sound) {
    static uint32_t wanted[8];
    static unsigned counts[8];
    static int nwanted = -1;
    if (nwanted < 0) {
        nwanted = 0;
        const char *s = openrac_env_string("OPENRAC_SOUND_LOG");
        s = (s != NULL && strncmp(s, "stack=", 6) == 0) ? s + 6 : NULL;
        while (s != NULL && *s != '\0' && nwanted < 8) {
            char *end = NULL;
            wanted[nwanted++] = (uint32_t)strtoul(s, &end, 0);
            s = (end != NULL && *end == ',') ? end + 1 : NULL;
        }
    }
    for (int i = 0; i < nwanted; i++) {
        if (wanted[i] != sound) {
            continue;
        }
        const unsigned n = ++counts[i];
        if (n <= 3 || n % 500 == 0) {
            void *frames[16];
            const unsigned short got = RtlCaptureStackBackTrace(2, 16, frames, NULL);
            const char *base = (const char *)GetModuleHandleA(NULL);
            fprintf(stderr, "[debug] rac4 snd stack sound %#x #%u:", sound, n);
            for (unsigned short k = 0; k < got; k++) {
                fprintf(stderr, " +%#llx", (unsigned long long)((const char *)frames[k] - base));
            }
            fprintf(stderr, "\n");
        }
    }
}
#else
static void rac4_sound_stack(uint32_t sound) {
    (void)sound;
}
#endif

static int rac4_dispatch_command(unsigned int command, int bytes, gaddr data, int is_sync, uint32_t *reply_out) {
    const int handled = rac4_dispatch_command_inner(command, bytes, data, is_sync, reply_out);
    if (rac4_sound_log()) {
        uint32_t w[4] = {0, 0, 0, 0};
        if (data != 0 && bytes > 0) {
            memcpy(w, G(data), bytes < (int)sizeof w ? (size_t)bytes : sizeof w);
        }
        if (command == 0x11u) {
            rac4_sound_stack(w[1]);
        }
        fprintf(stderr, "[debug] rac4 snd %#x%s bytes %d words %#x %#x %#x %#x -> %s %#x\n", command, is_sync ? " sync" : "", bytes,
                w[0], w[1], w[2], w[3], handled ? "reply" : "REJECTED", handled ? *reply_out : 0u);
    }
    return handled;
}

static int rac4_dispatch_command_inner(unsigned int command, int bytes, gaddr data, int is_sync, uint32_t *reply_out) {
    if (bytes < 0 || bytes > 0xFFC || (bytes != 0 && data == 0)) {
        return 0;
    }
    const void *host_data = data != 0 ? G(data) : NULL;
    if (is_sync && command == 0u) { /* sound-system startup; host audio owns the device */
        *reply_out = (uint32_t)openrac_lib_snd_StartSoundSystem();
        return 1;
    }
    switch (command) {
        case OPENRAC_SND_SET_MASTER_VOLUME:
        case OPENRAC_SND_PLAY_VOL_PAN_PMPB:
        case OPENRAC_SND_STOP_ALL_SOUNDS:
        case OPENRAC_SND_SET_SOUND_PARAMS:
        case OPENRAC_SND_SET_REVERB_EX:
            *reply_out = openrac_sound_command(command, host_data, (uint32_t)bytes);
            return 1;
        case RAC4_SND_SET_PLAYBACK_MODE:
        case RAC4_SND_EFFECT_SETTINGS:
        case RAC4_SND_VOICE_MODE:
            if (bytes < 4) {
                return 0;
            }
            *reply_out = 0;
            return 1;
        case RAC4_SND_SET_GROUP_VOICE_RANGE:
            if (bytes < 12) {
                return 0;
            }
            *reply_out = 0;
            return 1;
        case RAC4_SND_STREAM_START: {
            /* A voice line (func_005B77C0 -> 00158C60(0x2C), callback func_005B7C48): 989snd's
             * snd_PlayVAGStreamByLoc(loc1, loc2, vol<<16 | off1, pan<<16 | off2, group, queue_on,
             * sub_group, flags), the locations a mono VAG file's disc sectors (loc2 0 for dialogue).
             * The callback takes the reply as the stream's handle; 0 is its "could not start" path,
             * which frees the dialogue slot. The dialogue then polls 0x4F (buffered) and 0x19 (still
             * playing) and holds the tutorial until 0x19 answers 0: the line's real length. */
            if (is_sync || bytes < 0x20) {
                return 0;
            }
            const uint32_t loc1 = rac4_word(host_data, 0);
            const uint32_t loc2 = rac4_word(host_data, 1);
            const int32_t volume = (int32_t)(rac4_word(host_data, 2) >> 16);
            const int32_t group = (int32_t)rac4_word(host_data, 4);
            const uint32_t queue_on = rac4_word(host_data, 5);
            const uint32_t flags = rac4_word(host_data, 7);
            *reply_out = loc1 != 0 ? openrac_stream_play_stereo(loc1, loc2, volume, group, queue_on, flags) : 0;
            return 1;
        }
        case RAC4_SND_STREAM_BUFFERED:
            if (bytes < 4) {
                return 0;
            }
            *reply_out = (uint32_t)openrac_stream_buffered(rac4_word(host_data, 0));
            return 1;
        case RAC4_SND_STREAM_IN_USE:
            /* Active/queued state of stream handle (func_00159338 -> callback func_00489E68). */
            if (bytes < 4) {
                return 0;
            }
            *reply_out = (uint32_t)openrac_stream_live(rac4_word(host_data, 0));
            return 1;
        case RAC4_SND_STREAM_REMAINING:
            /* The milliseconds left in a stream (func_004894D8): its callback func_00489E80 stores them and,
             * for a flagged line, moves the state at 0x00206948 from 1 to 2 with that time. */
            if (bytes < 4) {
                return 0;
            }
            *reply_out = (uint32_t)openrac_stream_remaining_ms(rac4_word(host_data, 0));
            return 1;
        case RAC4_SND_FREE_SPU_MEM:    /* func_001596D8 (void): retail sums free SPU2 SRAM blocks; host RAM needs no limit */
        case RAC4_SND_PREALLOC_REVERB: /* two words, at a level's sound setup: the host reverb needs no IOP memory */
            *reply_out = 0;
            return 1;
        case RAC4_SND_STREAM_CONTINUE:
        case RAC4_SND_STREAM_PAUSE:
            if (bytes < 4) {
                return 0;
            }
            openrac_stream_pause(rac4_word(host_data, 0), command == RAC4_SND_STREAM_PAUSE);
            *reply_out = 0;
            return 1;
        case RAC4_SND_STILL_PLAYING: {
            /* The handle while it plays, 0 once it ended (the dialogue frees its slot on 0). */
            if (bytes < 4) {
                return 0;
            }
            const uint32_t handle = rac4_word(host_data, 0);
            const int live = handle & OPENRAC_STREAM_TAG ? openrac_stream_live(handle) : openrac_sound_playing(handle);
            *reply_out = handle != 0 && live ? handle : 0;
            return 1;
        }
        case RAC4_SND_STOP_SOUND: {
            if (bytes < 4) {
                return 0;
            }
            const uint32_t handle = rac4_word(host_data, 0);
            if (handle & OPENRAC_STREAM_TAG) {
                openrac_stream_stop(handle);
            } else if (handle != 0) {
                openrac_sound_stop(handle);
            }
            *reply_out = 0;
            return 1;
        }
        case RAC4_SND_PAUSE_GROUPS:
        case RAC4_SND_CONTINUE_GROUPS:
            /* A mask of volume groups: the game pauses the music (1) and continues the effects (0xCD) or
             * the music around its menus; rejected, nothing was ever paused. */
            if (bytes < 4) {
                return 0;
            }
            if (command == RAC4_SND_PAUSE_GROUPS) {
                openrac_lib_snd_PauseAllSoundsInGroup((int)rac4_word(host_data, 0));
            } else {
                openrac_lib_snd_ContinueAllSoundsInGroup((int)rac4_word(host_data, 0));
            }
            *reply_out = 0;
            return 1;
        case RAC4_SND_AUTO_REVERB:
            /* Core, depth, delta, channels: glides reverb depth over delta ticks. */
            if (bytes < 16) {
                return 0;
            }
            openrac_lib_snd_AutoReverb((int)rac4_word(host_data, 0), (int)rac4_word(host_data, 1),
                                       (int)rac4_word(host_data, 2), (int)rac4_word(host_data, 3));
            *reply_out = 0;
            return 1;
        case RAC4_SND_STOP_GROUPS:
            if (bytes < 4) {
                return 0;
            }
            openrac_lib_snd_StopAllSoundsInGroup((int)rac4_word(host_data, 0));
            *reply_out = 0;
            return 1;
        case RAC4_SND_UNLOAD_BANK:
            /* snd_UnloadBank(handle) (func_001585C8, with a callback): a level change unloads the
             * front end's common bank (handle 1, the weapons' sounds) and loads it again into slot 0
             * of 0x001D2290 once the unload has answered. Rejected, its callback never ran, the bank
             * was never loaded again and the weapons fired without a sound. */
            if (bytes < 4) {
                return 0;
            }
            if (rac4_word(host_data, 0) != 0) {
                openrac_sound_unload_bank(rac4_word(host_data, 0));
            }
            *reply_out = 0;
            return 1;
        case RAC4_SND_RESOLVE_BANKS: /* no payload (func_00158568), after a bank change */
            *reply_out = 0;
            return 1;
        case 0x68u: { /* Astrm's synchronous command with a data block (func_00159948): handler, subcommand, size, data */
            uint32_t head[3];
            if (!is_sync || bytes < (int)sizeof head) {
                return 0;
            }
            memcpy(head, host_data, sizeof head);
            if (head[0] != RAC4_ASTRM_HANDLER_ID) {
                return 0;
            }
            if (head[1] == 0xAu) { /* stream system init (func_00439810): 1 lets it enable the slot manager (0x20B9C0 bit 0) */
                rac4_astrm_sector = rac4_word(host_data, 8);
                rac4_astrm_read_directory();
                *reply_out = 1;
                return 1;
            }
            return 0;
        }
        case RAC4_SND_CUSTOM_USER_CMD:
            return rac4_handle_astrm(bytes, host_data, is_sync, reply_out);
        default:
            return 0;
    }
}

/* The retail snd_BankLoadFromEE copies the bank through an IOP RPC (function
 * 0x57) and waits for the IOP to return a handle. There is no IOP in the native
 * port, so load the same EE bank through OpenRAC's sound engine. The bank's
 * own header determines its size, as in the shared BankLoadFromEE_CB path. */
int func_00158400(int bank_arg) {
    const gaddr bank = (gaddr)bank_arg;
    if (bank == 0) {
        return 0;
    }
    return (int)openrac_sound_load_bank(
        G(bank), 0x02000000u - (bank & 0x01FFFFFFu)
    );
}

/* The synchronous command returns the reply's value (receive buffer +4).
 * Its retail implementation waits for the IOP even after a failed request.
 * Keep the caller's EE-side initialization and answer at the native API. */
int func_00158A30(int command_arg, int bytes, int data_arg) {
    const unsigned int command = (unsigned int)command_arg;
    const gaddr data = (gaddr)data_arg;
    uint32_t reply = 0;
    if (rac4_dispatch_command(command, bytes, data, 1, &reply)) {
        return (int)reply;
    }
    rac4_warn_once_key(0x10000000u | (command & 0xFFFFu),
                       "[warning] RAC4 synchronous sound command %#x is unsupported; rejected without IOP\n",
                       command);
    return 0;
}

int func_00158C60(int command_arg, int bytes, int data_arg, int callback_arg, long long callback_userdata) {
    const unsigned int command = (unsigned int)command_arg;
    const gaddr data = (gaddr)data_arg;
    const gaddr callback = (gaddr)callback_arg;
    uint32_t reply = 0;
    if (rac4_dispatch_command(command, bytes, data, 0, &reply)) {
        rac4_queue_callback(callback, (int)reply, callback_userdata);
        return 1;
    }
    rac4_warn_once_key(0x20000000u | (command & 0xFFFFu),
                       "[warning] RAC4 sound command %#x is unsupported; rejected without IOP\n",
                       command);
    return 0;
}

int func_00157F98(void) {
    rac4_drain_callbacks();
    return openrac_lib_snd_FlushSoundCommands();
}

/* The retail asynchronous bank load: 989snd's snd_BankLoadByLoc_CB(sector, offset, callback, userdata),
 * the bank read from the disc at that sector (func_00488E18 adds two TOC words: sector 0x12D847 for
 * Dreadzone Station's effects) by IOP RPC function 3 with no wait; the RPC's end hands the bank's
 * handle to the callback. A level's load (func_004636C8 state 8, request type 1 at 0x00163A28) waits
 * for that callback (0x00163960) to write the handle over -1 at 0x001D229C, and the loading screen
 * stays up until it does. Read as an EE address, the sector found no bank ("a bad header") and the
 * levels had music and voices but no sound effects. Load it from the disc, and give the callback its
 * handle at the next command flush. */
int func_001582A8(int sector, int offset, int callback_arg, long long userdata) {
    const uint32_t handle = openrac_sound_load_bank_from_disc((uint32_t)sector, (uint32_t)offset);
    rac4_queue_callback((gaddr)callback_arg, (int)handle, userdata);
    return 1;
}
