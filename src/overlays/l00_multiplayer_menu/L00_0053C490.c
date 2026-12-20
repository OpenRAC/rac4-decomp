/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_00500680 (src/levels/39_multiplayer_menu/L39_005004F8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

typedef struct S_00500510 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 pad18;
    s32 f1C;
} S_00500510;

typedef struct S_00500680 {
    char *name;
    char *desc;
    s32 flags;
} S_00500680;

s32 func_0012B740(s32, s32, s32);
s32 func_0012B338(char *, s32);
void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern char D_004B0140[] __attribute__((aligned(8)));
extern char func_004B0158[] __attribute__((aligned(8)));
extern char D_004B0170[] __attribute__((aligned(8)));
extern char D_004B0180[] __attribute__((aligned(8)));
extern char D_004B0190[] __attribute__((aligned(8)));
extern char D_004B01B8[] __attribute__((aligned(8)));

s32 func_L00_0053C490(void *arg0, s32 cmd, s64 arg, s32 *arg3) {
    s32 *p = arg0;
    s32 r = 1;
    s32 fd;
    s32 flags;
    char buf[64] __attribute__((aligned(8)));
    S_00500680 open;

    switch (cmd) {
    case 1:
        arg = 0;
    case 128:
        if (func_0012B740(p[7], arg, 0) != arg) {
            r = -1;
        }
        break;
    case 3:
    case 133:
        r = func_0012B740(p[7], 0, 1);
        break;
    case 108:
        if (arg & 8) {
            if (arg & 2) {
                flags = 0x203;
                __builtin_memcpy(buf, D_004B0140, 21);
            } else {
                flags = 0x202;
                __builtin_memcpy(buf, func_004B0158, 23);
            }
        } else if ((arg & 6) == 6) {
            flags = 3;
            __builtin_memcpy(buf, D_004B0170, 9);
        } else if (arg & 4) {
            __builtin_memcpy(buf, D_004B0180, 11);
            flags = 0x602;
            __builtin_memcpy(buf, D_004B0190, 35);
        } else if (!(arg & 2)) {
            func_L00_004F84C8(0x20, 0x6E, 0x64, 0, 0);
            r = 0;
            break;
        } else {
            flags = 1;
            __builtin_memcpy(buf, D_004B01B8, 11);
        }
        open.flags = flags;
        open.name = (char *)arg3;
        open.desc = buf;
        goto do_open;
    case 104:
        func_L00_0053C320((S_00500510 *)p);
        p[7] = *arg3;
        p[4] = (arg & 1) ? 1 : 0;
        p[3] = 1;
        break;
    case 105:
        if (p[3] == 0) {
            r = -1;
        } else {
            if (arg3 != 0) {
                *arg3 = p[7];
            }
            r = p[7];
        }
        break;
    case 136:
        open.name = ((S_00500680 *)arg3)->name;
        open.desc = ((S_00500680 *)arg3)->desc;
    do_open:
        func_L00_0053C320((S_00500510 *)p);
        p[7] = *arg3;
        p[4] = (arg & 1) ? 1 : 0;
        fd = func_0012B338(open.name, open.flags);
        if (fd < 0) {
            r = 0;
            break;
        }
        p[7] = fd;
        p[3] = 1;
        break;
    case 8:
        r = p[4];
        break;
    case 9:
        p[4] = (arg & 1) ? 1 : 0;
        break;
    case 11:
    case 12:
        r = 1;
        break;
    case 2:
    case 106:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    default:
        r = 0;
        break;
    }
    return r;
}
