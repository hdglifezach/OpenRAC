/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native counterpart to the retail ELF startup at 0x001574E8.
 *
 * The port owns the EE thread and memory, so the retail kernel syscalls and
 * thread hand-off are not run. Keep the user-mode initialization that precedes
 * the retail main loop, then pass it the same argc/argv block as the ELF.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "openrac/guest.h"

int func_0012D690(void);
void func_00126E20(int cache);
int func_0011EAD0(int callback);
int func_00157C58(int count, int entries);
void rac4_install_front_end(void);

static void trace_boot(const char *step) {
    fprintf(stderr, "BOOT: %s\n", step);
    fflush(stderr);
}

/* func_0012D690 is part of the retail entry path. These two steps inspect
 * or program PS2-only kernel state; the port supplies its system calls and
 * drives timing from the host frame loop instead. Preserve the other work
 * in the initializer. */
int func_0012D580(void) {
    trace_boot("skip retail kernel syscall-table patch");
    return 0;
}

int func_0012DD90(void) {
    trace_boot("skip retail EE interrupt-controller setup");
    return 0;
}

int func_0012DC30(int which) {
    (void)which;
    trace_boot("skip retail EE interrupt-controller setup");
    return 0;
}

int func_001275F0(void) {
    /* The retail helper returns whether EE interrupts are disabled (CP0
     * Status bit 0). The host frame loop has no EE interrupt mask. */
    return 0;
}

/* A message handler's vtable (0x003AFFA4 in level 1) names func_0050E440's
 * level copies, 8 bytes into the catalogue's func_0050E438 copies (one swc1
 * falling through into it). The levels' catalogue starts no function there,
 * so the gameplay camera's message went unanswered (up = -nan at tick 2650).
 * The copies use no level data: each is the executable's function. */
int func_0050E440(int a0, int a1);

static const struct {
    int overlay;
    gaddr address;
} k_0050E440_copies[] = {
    {1, 0x00663098u},  {2, 0x00613088u},  {4, 0x00612F18u},  {5, 0x00639658u},
    {6, 0x0060B688u},  {7, 0x005FE7A0u},  {8, 0x00615FF0u},  {10, 0x00620928u},
    {11, 0x0060D9D0u}, {13, 0x00626F18u}, {14, 0x00620BE8u}, {15, 0x006311E8u},
    {41, 0x005CABA8u},
};

static void register_level_entries(void) {
    for (size_t i = 0; i < sizeof k_0050E440_copies / sizeof k_0050E440_copies[0]; i++) {
        const openrac_fn_entry entry = {k_0050E440_copies[i].address,
                                        (openrac_host_fn)func_0050E440, "func_0050E440"};
        openrac_guest_register(k_0050E440_copies[i].overlay, &entry, 1);
    }
}

int func_001574E8(void) {
    uint32_t argc;

    register_level_entries();
    rac4_install_front_end();
    trace_boot("func_0012D690");
    func_0012D690();
    trace_boot("func_00126E20");
    func_00126E20(0);
    trace_boot("func_0011EAD0");
    func_0011EAD0(0x00131960);

    memcpy(&argc, G(0x001CD300u), sizeof argc);
    return func_00157C58((int)argc, 0x001CD304);
}
