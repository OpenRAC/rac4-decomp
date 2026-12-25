/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D6E78 (src/levels/39_multiplayer_menu/L39_004D6488.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(char *);
extern s32 ksnprintf(char *, s32, char *, s32);
extern s32 func_L00_00512288(s32, char *);
extern s32 dnas_random_menu(void);
extern char D_004AD098[];

/* Build the HTTP POST headers for mode and content_length at output.
 * Return their length or a negative error. */
s32 func_L00_00512C78(s32 mode, s32 content_length, s32 output) {
    char *base = (char *)output;
    char decimal[16];
    s32 n;
    char *part;
    char *cursor;

    DNAS_BEGIN(func_L00_00512C78, 0, func_L00_004F9150);
    part = DNAS_STRING("POST /");
    libc_strcpy(base, part);
    cursor = base + libc_strlen(part);
    DNAS_END(func_L00_00512C78, 0, func_L00_004F9150);
    n = func_L00_00512288(mode, cursor);
    if (n < 0) {
        return n;
    }
    cursor += n;
    DNAS_BEGIN(func_L00_00512C78, 1, func_L00_004F9150);
    part = DNAS_STRING(" HTTP/1.0\r\n");
    libc_strcpy(cursor, part);
    cursor += libc_strlen(part);
    part = DNAS_STRING("User-Agent: open sesame asdfjkl\r\n");
    libc_strcpy(cursor, part);
    cursor += libc_strlen(part);
    part = DNAS_STRING("Content-Type: image/gif\r\n");
    libc_strcpy(cursor, part);
    cursor += libc_strlen(part);
    part = DNAS_STRING("Content-Length: ");
    libc_strcpy(cursor, part);
    cursor += libc_strlen(part);
    part = DNAS_STRING("\r\n");
    ((s32 (*)(char *, s32, char *, s32, char *))ksnprintf)(decimal, 16, D_004AD098, content_length, part);
    libc_strcpy(cursor, decimal);
    n = libc_strlen(decimal);
    cursor += n;
    libc_strcpy(cursor, part);
    cursor += libc_strlen(part);
    DNAS_END(func_L00_00512C78, 1, func_L00_004F9150);
    {
        u8 *d = (u8 *)&n;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)decimal;
        u32 i;
        for (i = 0; i < 16; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)&part;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)dnas_random_menu() / 2147483647.0f * 256.0f);
        }
    }
    return cursor - base;
}
