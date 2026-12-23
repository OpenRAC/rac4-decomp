/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D5030 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_00510B18(char *);
extern s32 func_0012B338(char *, s32);
extern s32 func_0012B740(s32, s32, s32);
extern s32 func_0012B980(s32, void *, s32);
extern s32 func_0012B5C8(s32);

/* Read the last 160 bytes of path into field and signature. Return zero
 * only on complete reads and close, otherwise -1. */
s32 func_L00_00510E30(char *path, void *field, void *signature) {
    s32 fd = -1;
    s32 ret = -1;
    s32 size;

    DNAS_BEGIN(func_L00_00510E30, 0, func_L00_005336A0);
    size = func_L00_00510B18(path);
    if (size >= 0) {
        fd = func_0012B338(path, 1);
        if (fd >= 0 && func_0012B740(fd, size - 0xA0, 0) >= 0
            && func_0012B980(fd, field, 0x20) == 0x20
            && func_0012B740(fd, size - 0x80, 0) >= 0
            && func_0012B980(fd, signature, 0x80) == 0x80
            && func_0012B5C8(fd) >= 0) {
            fd = -1;
            ret = 0;
        }
    }
    if (fd >= 0) {
        func_0012B5C8(fd);
    }
    DNAS_END(func_L00_00510E30, 0, func_L00_005336A0);
    return ret;
}
