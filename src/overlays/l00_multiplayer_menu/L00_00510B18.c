/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4D18 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_0012B338(char *, s32);
extern s32 func_0012B740(s32, s32, s32);
extern s32 func_0012B5C8(s32);

/* Open path and seek to the end. Return the file size or -1. */
s32 func_L00_00510B18(char *path) {
    s32 ret = -1;
    s32 fd;
    s32 size;

    DNAS_BEGIN(func_L00_00510B18, 0, func_L00_005336A0);
    fd = func_0012B338(path, 1);
    if (fd >= 0) {
        size = func_0012B740(fd, 0, 2);
        if (size >= 0 && func_0012B5C8(fd) >= 0) {
            ret = size;
            fd = -1;
        }
        if (fd >= 0) {
            func_0012B5C8(fd);
        }
    }
    DNAS_END(func_L00_00510B18, 0, func_L00_005336A0);
    return ret;
}
