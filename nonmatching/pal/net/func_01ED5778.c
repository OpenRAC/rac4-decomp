/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 38/232 (18 words differ).
 *
 * The result and selected request buffer exchange saved registers.
 * One branch uses a different likely form and final dispatcher argument setup is scheduled differently.
 * For the stable type values 0x12 and 0x2D, 01ED5720 copies the entire matching buffer. 01ED5638 copies the final 0x30 bytes within the same buffer.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ED5778__pal nonmatching/pal/net/func_01ED5778.c --diff
 */
#include "common.h"

extern void func_01ED5590(s32);
extern s32 func_01ED55A0(void);
extern void *func_01ED5638(void *);
extern void func_01ED5710(s32 *);
extern void func_01ED5720(u8 *);
extern s32 func_01ED5DD0(s32, s32, s32, s32);

s32 func_01ED5778__pal(void)
{
    u8 shortRequest[0xC4];
    u8 longRequest[0xEC];
    s32 type;
    s32 status = 0;
    s32 command;
    s32 size;
    u8 *request;

    if (func_01ED55A0() == 2) {
        func_01ED5590(0);
        return -10;
    }
    if (func_01ED55A0() != 1)
        goto done;
    func_01ED5590(0);
    func_01ED5710(&type);
    if (type != 0x12) {
        if (type != 0x2D)
            goto done;
        func_01ED5720(shortRequest);
        func_01ED5638(shortRequest + 0x94);
        command = 0xF3;
        size = sizeof(shortRequest);
        request = shortRequest;
    } else {
        func_01ED5720(longRequest);
        func_01ED5638(longRequest + 0xBC);
        command = 0x1F;
        size = sizeof(longRequest);
        request = longRequest;
    }
    status = func_01ED5DD0(1, command, size, (s32)request);
done:
    return status == 0 ? 0 : -10;
}
