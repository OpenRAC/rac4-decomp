/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern void func_01EF382C(void *);
extern void func_01F0BBF8(u8 *p);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF3164(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF31D0(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF328C(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01F0BEE0(u8 *, s32, u8 *);
extern s32 func_01EE3960(void *arg0);
extern s32 func_01EE3AAC(void *arg0);
extern s32 func_01EE3AC0(void *arg0);
extern void func_01F06988(void *);
extern u8 D_00171088[];
extern u8 D_0019E730[];
extern u8 D_0019E740[];
extern u8 D_0019E750[];
extern u8 D_0019E758[];
extern u8 D_0019E768[];
extern u8 D_0019E778[];

/* Initializes a record: reads its tables and settings, then the optional name entry. */
void func_01F0BCC8(u8 *arg0) {
    s32 v;

    func_01EF382C(arg0);
    *(u32 *)(arg0 + 0xB0) = (u32)D_00171088;
    func_01F0BBF8(arg0);
    func_01EF308C(*(s32 *)arg0, (s32)D_0019E730, (s32 *)(arg0 + 0xB4));
    func_01EF3164(*(s32 *)arg0, D_0019E740, arg0 + 0xBC);
    func_01EF31D0(*(s32 *)arg0, D_0019E750, arg0 + 0xB8);
    *(s32 *)(arg0 + 0x30) = -0x100;
    *(s32 *)(arg0 + 0x2C) = -1;
    func_01EF328C(*(s32 *)arg0, D_0019E758, arg0 + 0x30);
    func_01EF328C(*(s32 *)arg0, D_0019E768, arg0 + 0x2C);
    func_01EF339C(*(s32 *)arg0, D_0019E778, arg0 + 0xA0);
    func_01F0BEE0(arg0, *(s32 *)arg0, arg0 + 0xC4);
    if (func_01EE3AC0((void *)*(s32 *)arg0) != 0) {
        v = func_01EE3AAC((void *)func_01EE3960((void *)*(s32 *)arg0));
        *(s32 *)(arg0 + 0xC0) = v;
        if (v != 0) {
            func_01F06988((void *)v);
        }
    }
}
