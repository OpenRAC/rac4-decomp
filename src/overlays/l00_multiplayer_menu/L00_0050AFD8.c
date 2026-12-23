/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CF1D8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_00509DE0(s32 path);
extern s32 D_00499E48;
extern s32 func_0012B338(char *, s32);
extern s32 func_0012B740(s32, s32, s32);
extern s32 func_0012B980(s32, void *, s32);
extern s32 func_0012B5C8(s32);
extern void *func_L00_004F3548(u32);
extern void func_L00_004F3880(void *);
extern s32 func_L00_0050B520(s8 *);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, s8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe(char *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = 0;
    }
}

/* Read the first line of the title file and copy the identifier to out
 * without separators. Return 9 or a negative error. */
s32 func_L00_0050AFD8(u8 *out) {
    char path[24];
    s8 *buf = 0;
    s32 fd = -1;
    s32 ret;
    s32 size;
    s8 *cursor;
    s32 i;

    DNAS_BEGIN(func_L00_0050AFD8, 0, func_L00_005336A0);
    if (D_00499E48 != 1) {
        ret = -8;
        goto out;
    }
    if (func_L00_00509DE0((s32)path) < 0) {
        ret = -0x192;
        goto out;
    }
    fd = func_0012B338(path, 1);
    if (fd < 0) {
        ret = -0x192;
        goto out;
    }
    size = func_0012B740(fd, 0, 2);
    if (size < 0) {
        ret = -0x192;
        goto out;
    }
    buf = func_L00_004F3548(size);
    if (buf == 0) {
        ret = -0x192;
        goto out;
    }
    if (func_0012B740(fd, 0, 0) < 0) {
        ret = -0x192;
        goto out;
    }
    if (func_0012B980(fd, buf, size) < 0) {
        ret = -0x192;
        goto out;
    }
    if (func_0012B5C8(fd) < 0) {
        ret = -0x192;
        goto out;
    }
    fd = -1;
    cursor = buf;
    i = 0;
    while (*cursor != '\n' && i < size) {
        cursor++;
        i++;
    }
    if (i == size) {
        ret = -0x192;
        goto out;
    }
    *cursor = 0;
    cursor = buf;
    i = 0;
    while (*cursor != ':' && i < size) {
        cursor++;
        i++;
    }
    if (i == size) {
        ret = -0x192;
        goto out;
    }
    cursor += 2;
    if ((u32)func_L00_0050B520(cursor) < 11) {
        ret = -0x192;
        goto out;
    }
    copy(out, cursor, 4);
    copy(out + 4, cursor + 5, 3);
    copy(out + 7, cursor + 9, 2);
    func_L00_004F3880(buf);
    buf = 0;
    ret = 9;
out:
    if (buf != 0) {
        func_L00_004F3880(buf);
    }
    if (fd >= 0) {
        func_0012B5C8(fd);
    }
    wipe(path, 24);
    DNAS_END(func_L00_0050AFD8, 0, func_L00_005336A0);
    return ret;
}
