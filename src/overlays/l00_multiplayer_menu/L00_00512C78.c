/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D6E78 (src/levels/39_multiplayer_menu/L39_004D6488.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(char *);
extern s32 func_001294A8(char *, s32, char *, s32);
extern s32 func_L00_00512288(s32, char *);
extern s32 func_L00_0050CA78(void);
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
    func_0011A9EC(base, part);
    cursor = base + func_0011AB04(part);
    DNAS_END(func_L00_00512C78, 0, func_L00_004F9150);
    n = func_L00_00512288(mode, cursor);
    if (n < 0) {
        return n;
    }
    cursor += n;
    DNAS_BEGIN(func_L00_00512C78, 1, func_L00_004F9150);
    part = DNAS_STRING(" HTTP/1.0\r\n");
    func_0011A9EC(cursor, part);
    cursor += func_0011AB04(part);
    part = DNAS_STRING("User-Agent: open sesame asdfjkl\r\n");
    func_0011A9EC(cursor, part);
    cursor += func_0011AB04(part);
    part = DNAS_STRING("Content-Type: image/gif\r\n");
    func_0011A9EC(cursor, part);
    cursor += func_0011AB04(part);
    part = DNAS_STRING("Content-Length: ");
    func_0011A9EC(cursor, part);
    cursor += func_0011AB04(part);
    part = DNAS_STRING("\r\n");
    ((s32 (*)(char *, s32, char *, s32, char *))func_001294A8)(decimal, 16, D_004AD098, content_length, part);
    func_0011A9EC(cursor, decimal);
    n = func_0011AB04(decimal);
    cursor += n;
    func_0011A9EC(cursor, part);
    cursor += func_0011AB04(part);
    DNAS_END(func_L00_00512C78, 1, func_L00_004F9150);
    {
        u8 *d = (u8 *)&n;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)func_L00_0050CA78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)decimal;
        u32 i;
        for (i = 0; i < 16; i++) {
            d[i] = (u32)((f32)func_L00_0050CA78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)&part;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)func_L00_0050CA78() / 2147483647.0f * 256.0f);
        }
    }
    return cursor - base;
}
