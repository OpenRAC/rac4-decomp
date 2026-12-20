/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_005001E8 (src/levels/39_multiplayer_menu/L39_005000E0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

typedef struct S_005000F8 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 pad14[2];
    s32 f1C;
    s32 f20;
} S_005000F8;

/* OpenSSL BIO file_ctrl (crypto/bio/bss_file.c): seek, eof, tell, set/get file pointer, set filename
   (the fopen mode chain), get/set close, flush. */
extern s32 func_0011CB08(s32, long, s32);
extern s32 func_0011CF18(s32);
extern s32 func_0011C920(s32, s32);
extern s32 func_0011C2D8(s32);
extern s32 *func_0011A1A0(void);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_L00_0051A148(s32, void *, s32, void *, s32, void *);

typedef struct T3_005001E8 {
    u16 h;
    u8 b;
} T3_005001E8;

extern T3_005001E8 D_004AFEE0[];
extern u16 D_004AFEE8[];
extern T3_005001E8 D_004AFEF0[];
extern u16 D_004AFEF8[];
extern u16 D_004AFF00[];
extern u8 D_004AFF08[];
extern u8 D_004AFF10[];
extern u8 D_004AFF18[];

typedef struct S_005001E8 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 pad14[2];
    s32 f1C;
    s32 f20;
} S_005001E8;

s32 func_L00_0053BFF8(S_005001E8 *s, s32 cmd, long flags, s32 *ptr) {
    s32 ret;
    s32 h;
    s32 v;
    T3_005001E8 mode;
    s32 args[2];

    ret = 1;
    h = s->f20;
    switch (cmd) {
    case 1:
    case 128:
        v = func_0011CB08(h, flags, 0);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 2:
        {
            unsigned long fl = *(u16 *)(h + 0xC);
            ret = (fl & 0x20) >> 5;
        }
        break;
    case 3:
    case 133:
        ret = func_0011CF18(h);
        break;
    case 106:
        func_L00_0053BF08((S_005000F8 *)s);
        s->f10 = flags & 1 ? 1 : 0;
        s->f20 = (s32)ptr;
        s->f0C = 1;
        break;
    case 108:
        if (flags & 8) {
            if (flags & 2) {
                mode.h = D_004AFEE0[0].h;
                mode.b = D_004AFEE0[0].b;
            } else {
                mode.h = D_004AFEE8[0];
            }
        } else if ((flags & 2) && (flags & 4)) {
            mode.h = D_004AFEF0[0].h;
            mode.b = D_004AFEF0[0].b;
        } else if (flags & 4) {
            mode.h = D_004AFEF8[0];
        } else if (flags & 2) {
            mode.h = D_004AFF00[0];
        } else {
            func_L00_004F84C8(0x20, 0x6E, 0x64, 0, 0);
            ret = 0;
            break;
        }
        args[0] = (s32)ptr;
        args[1] = (s32)&mode;
        if (0) {
    case 136:
            args[0] = ptr[0];
            args[1] = ptr[1];
        }
        func_L00_0053BF08((S_005000F8 *)s);
        s->f10 = flags & 1 ? 1 : 0;
        h = func_0011C920(args[0], args[1]);
        if (h == 0) {
            ret = 0;
            func_L00_004F84C8(2, 1, *func_0011A1A0(), 0, 0);
            func_L00_0051A148(5, D_004AFF08, args[0], D_004AFF10, args[1], D_004AFF18);
            func_L00_004F84C8(0x20, 0x6E, 0x802, 0, 0);
            break;
        }
        s->f20 = h;
        s->f0C = 1;
        break;
    case 107:
        if (ptr != 0) {
            *ptr = h;
        }
        break;
    case 8:
        ret = s->f10;
        break;
    case 9:
        s->f10 = flags & 1 ? 1 : 0;
        break;
    case 11:
        v = func_0011C2D8(s->f20);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 12:
        ret = 1;
        break;
    case 4:
    default:
        ret = 0;
        break;
    }
    return ret;
}
