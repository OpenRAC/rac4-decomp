/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_005001E8 (src/levels/39_multiplayer_menu/L39_005000E0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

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
extern s32 libc_fseek(s32, long, s32);
extern s32 libc_ftell(s32);
extern s32 libc_fopen(s32, s32);
extern s32 libc_fflush(s32);
extern s32 *func_0011A1A0(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void err_add_error_data(s32, void *, s32, void *, s32, void *);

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

/* Control function of the file stream: seek, end-of-file, tell, set or get the file, open by
   name with a mode built from the flags, get or set the close flag, and flush. */
s32 file_ctrl(S_005001E8 *bio, s32 cmd, long flags, s32 *arg) {
    s32 ret;
    s32 file;
    s32 v;
    T3_005001E8 mode;
    s32 args[2];

    ret = 1;
    file = bio->f20;
    switch (cmd) {
    case 1:
    case 128:
        v = libc_fseek(file, flags, 0);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 2:
        {
            unsigned long fl = *(u16 *)(file + 0xC);
            ret = (fl & 0x20) >> 5;
        }
        break;
    case 3:
    case 133:
        ret = libc_ftell(file);
        break;
    case 106:
        func_L00_0053BF08((S_005000F8 *)bio);
        bio->f10 = flags & 1 ? 1 : 0;
        bio->f20 = (s32)arg;
        bio->f0C = 1;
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
            ERR_put_error(0x20, 0x6E, 0x64, 0, 0);
            ret = 0;
            break;
        }
        args[0] = (s32)arg;
        args[1] = (s32)&mode;
        if (0) {
    case 136:
            args[0] = arg[0];
            args[1] = arg[1];
        }
        func_L00_0053BF08((S_005000F8 *)bio);
        bio->f10 = flags & 1 ? 1 : 0;
        file = libc_fopen(args[0], args[1]);
        if (file == 0) {
            ret = 0;
            ERR_put_error(2, 1, *func_0011A1A0(), 0, 0);
            err_add_error_data(5, D_004AFF08, args[0], D_004AFF10, args[1], D_004AFF18);
            ERR_put_error(0x20, 0x6E, 0x802, 0, 0);
            break;
        }
        bio->f20 = file;
        bio->f0C = 1;
        break;
    case 107:
        if (arg != 0) {
            *arg = file;
        }
        break;
    case 8:
        ret = bio->f10;
        break;
    case 9:
        bio->f10 = flags & 1 ? 1 : 0;
        break;
    case 11:
        v = libc_fflush(bio->f20);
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
