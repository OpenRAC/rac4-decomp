/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 38/232 (18 words differ).
 *
 * The result and selected request buffer exchange saved registers.
 * One branch uses a different likely form and final dispatcher argument setup is scheduled differently.
 * For the stable type values 0x12 and 0x2D, 01ED5720 copies the entire matching buffer. 01ED5638 copies the final 0x30 bytes within the same buffer.
 *
 * The request types name both complete buffers and the final 0x30-byte writes.
 * See func_01ED5778.md for the placement, lifetime, and caller proof.
 *
 * Reproduce from the clone root:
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
    struct {
        u8 payload[0x94];
        u8 tail[0x30];
    } shortRequest;
    struct {
        u8 payload[0xBC];
        u8 tail[0x30];
    } longRequest;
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
        func_01ED5720((u8 *)&shortRequest);
        func_01ED5638(shortRequest.tail);
        command = 0xF3;
        size = sizeof(shortRequest);
        request = (u8 *)&shortRequest;
    } else {
        func_01ED5720((u8 *)&longRequest);
        func_01ED5638(longRequest.tail);
        command = 0x1F;
        size = sizeof(longRequest);
        request = (u8 *)&longRequest;
    }
    status = func_01ED5DD0(1, command, size, (s32)request);
done:
    return status == 0 ? 0 : -10;
}
