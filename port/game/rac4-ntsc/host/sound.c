/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native boundary for Deadlocked's 989snd command submission.
 * The IOP is not present in the native port, so commands supported by the
 * native sound engine run synchronously and unsupported ones fail promptly.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "openrac/guest.h"
#include "openrac/game_lib.h"
#include "openrac/sound_engine.h"

#define RAC4_SND_UNLOAD_BANK 0x6u      /* snd_UnloadBank(handle) */
#define RAC4_SND_RESOLVE_BANKS 0x8u    /* no payload, after a bank change */
#define RAC4_SND_SET_PLAYBACK_MODE 0xBu
#define RAC4_SND_STOP_SOUND 0x15u      /* snd_StopSound(handle) */
#define RAC4_SND_STILL_PLAYING 0x19u   /* snd_SoundIsStillPlaying_CB(handle) */
#define RAC4_SND_STREAM_START 0x2Cu    /* snd_PlayVAGStreamByLoc, 8 words */
#define RAC4_SND_STREAM_PAUSE 0x2Du    /* snd_PauseSound(handle) */
#define RAC4_SND_STREAM_CONTINUE 0x2Eu /* snd_ContinueSound(handle) */
#define RAC4_SND_STREAM_BUFFERED 0x4Fu /* snd_IsVAGStreamBuffered_CB(handle) */
#define RAC4_SND_CUSTOM_USER_CMD 0x4Cu
#define RAC4_SND_SET_GROUP_VOICE_RANGE 0x4Eu
#define RAC4_SND_EFFECT_SETTINGS 0x60u
#define RAC4_SND_VOICE_MODE 0x64u

#define RAC4_ASTRM_HANDLER_ID 0xBFE87362u
#define RAC4_CALLBACK_CAPACITY 256u

/* The weapons' bank: Astrm's stream archive (the sector the game hands the init, func_00439810) is the
 * bank the retail IOP streams into slot 0 of the bank-slot table 0x001D2290 (func_004396F0 writes its
 * handle there). The port loads it from the disc at the init and puts the handle in slot 0 whenever
 * the level change has emptied it. */
#define RAC4_BANK_SLOTS 0x001D2290u
/* The archive starts with {u32 first bank offset, u32 0, {u16.. tag, u32 offset, u32 size}[...]}: one bank per
 * weapon, keyed by the weapon's moby class (0x1094 = 4244 is the Dual Vipers, bank at 0x248, 0x3610 bytes). The
 * game's request for a weapon's bank (Astrm subcommand 0xC) is not reached in the port yet, so the starting
 * weapon's bank is the one put in slot 0. */
#define RAC4_DUAL_VIPERS_BANK 0x248u
static uint32_t rac4_astrm_sector;
static uint32_t rac4_astrm_bank;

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
        case 8u:   /* sync-waited transfer (func_004F2530): must answer callback to avoid *result == -1 hang */
        case 0xCu: /* streamed bank slot request (func_00439B28): 0 resets slot state cleanly at flush */
            rac4_warn_once_key(0x4C10000u | (subcmd & 0xFFFFu),
                               "[warning] RAC4 Astrm subcommand %#x is stubbed without IOP; answering 0\n",
                               subcmd);
            *reply_out = 0;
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

static int rac4_dispatch_command(unsigned int command, int bytes, gaddr data, int is_sync, uint32_t *reply_out) {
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
                if (rac4_astrm_sector != 0 && rac4_astrm_bank == 0) {
                    rac4_astrm_bank = openrac_sound_load_bank_from_disc(rac4_astrm_sector, RAC4_DUAL_VIPERS_BANK);
                }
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

/* What the stream bank's arrival does for its weapon (the levels' func_L00_0059A4F0, retail run once the IOP has
 * streamed the bank in): every sound of the weapon's moby class plays from the stream slot (def+28 = 0) as the
 * bank's own sound i (def+26 = i). The level load (func_L00_005D5CE0) first points every class's sounds at the
 * level's effects bank (slot 3), so without this the Dual Vipers played the level bank's sound 3. The class is
 * looked up as the game does: its id indexes a byte map (level data 0x00249350) into the class table (0x00248800). */
#define RAC4_CLASS_MAP 0x00249350u
#define RAC4_CLASS_TABLE 0x00248800u
#define RAC4_DUAL_VIPERS_CLASS 0x1094u
#define RAC4_DUAL_VIPERS_SOUNDS 6u

static void rac4_point_weapon_sounds_at_slot0(void) {
    const uint8_t index = *(const uint8_t *)G(openrac_relocate_level_data(0, RAC4_CLASS_MAP) + RAC4_DUAL_VIPERS_CLASS);
    if (index == 0xFFu) {
        return;
    }
    const gaddr pclass = rac4_word(G(openrac_relocate_level_data(0, RAC4_CLASS_TABLE)), index);
    if (pclass == 0 || pclass >= 0x02000000u || *(const uint8_t *)G(pclass + 13u) != RAC4_DUAL_VIPERS_SOUNDS) {
        return;
    }
    const gaddr table = rac4_word(G(pclass), 10); /* +0x28 */
    if (table == 0 || table >= 0x02000000u || rac4_word(G(table), 7) == 0) { /* +28: already the stream slot */
        return;
    }
    for (uint32_t i = 0; i < RAC4_DUAL_VIPERS_SOUNDS; i++) {
        const uint32_t slot = 0;
        const uint16_t sound = (uint16_t)i;
        memcpy(G(table + i * 32u + 28u), &slot, sizeof slot);
        memcpy(G(table + i * 32u + 26u), &sound, sizeof sound);
    }
}

int func_00157F98(void) {
    rac4_drain_callbacks();
    if (rac4_astrm_bank != 0) {
        uint32_t *slot0 = (uint32_t *)G(RAC4_BANK_SLOTS);
        if (*slot0 == 0) {
            *slot0 = rac4_astrm_bank;
        }
        if (*slot0 == rac4_astrm_bank) {
            rac4_point_weapon_sounds_at_slot0();
        }
    }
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
