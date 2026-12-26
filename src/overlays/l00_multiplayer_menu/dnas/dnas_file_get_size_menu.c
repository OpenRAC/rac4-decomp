/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D4D18 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 sceOpen(char *, s32);
extern s32 file_lseek(s32, s32, s32);
extern s32 sceClose(s32);

/* Open path and seek to the end. Return the file size or -1. */
s32 dnas_file_get_size_menu(char *path) {
    s32 ret = -1;
    s32 fd;
    s32 size;

    DNAS_BEGIN(func_L00_00510B18, 0, func_L00_005336A0);
    fd = sceOpen(path, 1);
    if (fd >= 0) {
        size = file_lseek(fd, 0, 2);
        if (size >= 0 && sceClose(fd) >= 0) {
            ret = size;
            fd = -1;
        }
        if (fd >= 0) {
            sceClose(fd);
        }
    }
    DNAS_END(func_L00_00510B18, 0, func_L00_005336A0);
    return ret;
}
