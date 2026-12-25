#include "common.h"
#include "names/core.h"

extern void libc_memset(void *, s32, s32);
extern void func_0011A5D0(void *, u8 *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern u8 D_00220C88[];

/* Stores the text (empty for null), fills the mask buffer with one mask string per character and
   resets the cursor offset. */
void func_L00_00717958(u8 *field, char *text) {
    u8 *s0;

    if (text == 0) {
        field[0x60] = 0;
        s0 = field + 0x60;
    } else {
        s0 = field + 0x60;
        libc_strncpy((char *)s0, text, 0xC8);
        field[0x127] = 0;
    }
    libc_memset(field + 0x3D4, 0, 0xC8);
    {
        s32 t = libc_strlen(s0);
        if (t > 0) {
            s32 n = t;
            do {
                func_0011A5D0(field + 0x3D4, D_00220C88);
            } while (--n != 0);
        }
    }
    *(s32 *)(field + 0x230) = 0;
}
