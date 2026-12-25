/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern u8 D_004A1E98[];
extern u8 D_004A1F88[];
extern u8 D_004A8258[];
extern u8 D_005334F0[];
extern u8 *func_L00_0055A050(u8 *, u8 *);
extern void dnas_init_decrypt_mp(void *, void **, u8 *, u8 *, s32 *, u8 *, void *);

/* Builds two 8-byte keys XORed with D_004A8258 and hands them, a table pair and a length of 8 to `dnas_init_decrypt_mp`. */
void func_L00_0055A770__pal(void *arg0, void *arg1)
{
    void *tables[3] = {D_004A1E98, D_004A1F88, 0};
    u8 key1[8] = {0x14, 0x90, 0x05, 0xDF, 0x74, 0x18, 0xE5, 0x06};
    u8 key2[8] = {0x15, 0x96, 0x14, 0xDF, 0x2D, 0xA5, 0x35, 0x21};
    s32 len = 8;

    dnas_init_decrypt_mp(arg0, tables, func_L00_0055A050(D_004A8258, key1), func_L00_0055A050(D_004A8258, key2), &len, D_005334F0, arg1);
}
