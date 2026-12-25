/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void func_L00_0071BAF8(u8 *);
extern void func_L00_0071BB90(u8 *, s32, u32);
extern void func_L00_0069BED8(s32, f32, f32);
extern void func_L00_0071B3C8(u8 *);
extern s32 text_get(s32);
extern void libc_sprintf(char *, s32, s32);

#define VT(o, off) (*(u8 **)((o) + 0x58) + (off))
#define SHOW(off, n) (*(s32 (**)(u8 *, s32, s32))VT(*(u8 **)(arg0 + (off)), 0x20))(*(u8 **)(arg0 + (off)), n, 0)
#define SETSTR(off, s) (*(s32 (**)(u8 *, s32))VT(*(u8 **)(arg0 + (off)), 0xE8))(*(u8 **)(arg0 + (off)), s)
#define PLAIN(off, id) vt = *(u8 **)(*(u8 **)(arg0 + (off)) + 0x58); v = func_0045E038(id); (*(s32 (**)(u8 *, s32))(vt + 0xE8))(*(u8 **)(arg0 + (off)), v)
#define FMT(off, id, fld) v = func_0045E038(id); func_0011D920(buf, v, *(s32 *)(arg0 + (fld))); SETSTR(off, (s32)buf)

/* Enters the six-button screen: opens its frame and sets four labels from two counts (0 has its
   own string) and two flags, showing widgets at +0xC0 and +0xC4. */
void func_L00_0071C498(u8 *arg0) {
    char buf[0x40];
    u8 *vt;
    s32 v;

    func_L00_0071BAF8(arg0);
    func_L00_0071BB90(arg0, 0x1A, 0xFFFFFFFF);
    func_L00_0069BED8(*(s32 *)(arg0 + 0x240), 0.0f, 0.0f);
    func_L00_0071B3C8(arg0);
    SHOW(0xC0, 1);
    SHOW(0xC4, 1);
    if (*(s32 *)(arg0 + 0x264) == 0) {
        PLAIN(0xB0, 0x1672);
    } else {
        FMT(0xB0, 0x1671, 0x264);
    }
    if (*(s32 *)(arg0 + 0x26C) == 0) {
        PLAIN(0xB4, 0x168C);
    } else {
        FMT(0xB4, 0x168D, 0x26C);
    }
    if (arg0[0x268] != 0) {
        PLAIN(0xB8, 0x1673);
    } else {
        PLAIN(0xB8, 0x1674);
    }
    if (*(s32 *)(arg0 + 0x270) != 0) {
        PLAIN(0xBC, 0x192E);
    } else {
        PLAIN(0xBC, 0x192D);
    }
}
