/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D5030 (src/levels/39_multiplayer_menu/L39_004D4700.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_file_get_size_menu(char *);
extern s32 sceOpen(char *, s32);
extern s32 file_lseek(s32, s32, s32);
extern s32 sceRead(s32, void *, s32);
extern s32 sceClose(s32);

/* Read the last 160 bytes of path into field and signature. Return zero
 * only on complete reads and close, otherwise -1. */
s32 dnas_read_file_trailer_menu(char *path, void *field, void *signature) {
    s32 fd = -1;
    s32 ret = -1;
    s32 size;

    DNAS_BEGIN(func_L00_00510E30, 0, func_L00_005336A0);
    size = dnas_file_get_size_menu(path);
    if (size >= 0) {
        fd = sceOpen(path, 1);
        if (fd >= 0 && file_lseek(fd, size - 0xA0, 0) >= 0
            && sceRead(fd, field, 0x20) == 0x20
            && file_lseek(fd, size - 0x80, 0) >= 0
            && sceRead(fd, signature, 0x80) == 0x80
            && sceClose(fd) >= 0) {
            fd = -1;
            ret = 0;
        }
    }
    if (fd >= 0) {
        sceClose(fd);
    }
    DNAS_END(func_L00_00510E30, 0, func_L00_005336A0);
    return ret;
}
