/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_01EED528(s32 arg0);
extern void assert_fail(const char *, s32);
extern s32 D_0019E7A8;
extern s32 D_0019E7B8;
extern s32 D_0019E7F0;

/* Runs the buffer-filling step on arg0 with the two checks, then returns the shared record at D_0019E7F0. */
void *func_01F0BFDC(s32 arg0) {
    s8 buf[0xC0];
    u8 *rec;

    if (arg0 == 0) {
        func_01EED528(0x23);
        assert_fail((const char *)&D_0019E7A8, 0x69);
    }
    rec = (u8 *)&D_0019E7F0;
    if (libc_sprintf(buf, (s8 *)&D_0019E7B8, (s8 *)rec, arg0) >= 0xB1) {
        assert_fail((const char *)&D_0019E7A8, 0x73);
    }
    if (libc_strcmp((void *)arg0, rec) != 0) {
        func_01EED528(0x23);
        assert_fail((const char *)&D_0019E7A8, 0x78);
    }
    return rec;
}
