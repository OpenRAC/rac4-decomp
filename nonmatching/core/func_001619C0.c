/* cflags: -fno-schedule-insns */
/* BYTES 2/212 (2 words differ): the buffer-loop comparison uses v0 instead of v1.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_001619C0 nonmatching/core/func_001619C0.c --diff
 */
#include "common.h"

typedef struct {
    u8 bytes[0x780];
} Type1;

extern s32 D_00212710[10];
extern Type1 D_0021B2D0;
extern Type1 D_002130B0[16];
extern s32 D_0021E0A0;
extern s32 D_0021E05C;
extern void func_001631D8(void);
extern void *func_0011A518(void *, s32, u32);

s32 D_0021E088 = 0;
s32 D_0021E08C = 0;
s32 D_0021E07C = 0;
s32 D_0021E080 = 0;
s32 D_0021E084 = 0;
s32 D_0021E078 = 0;
s32 D_0021E058 = 0;

void func_001619C0(void) {
    s32 *base = D_00212710;
    s32 empty = -1;
    s32 *entry = base + 9;
    s32 i = 9;
    Type1 *buffer;
    Type1 *end;

    do {
        *entry = empty;
        --i;
        --entry;
    } while (i >= 0);
    func_001631D8();
    func_0011A518(&D_0021B2D0, 0, sizeof(Type1));
    D_0021E0A0 = 6;
    D_0021E088 = 0;
    D_0021E08C = 0;
    D_0021E07C = 0;
    D_0021E080 = 0;
    buffer = D_002130B0;
    end = buffer + 16;
    do {
        func_0011A518(buffer, 0, sizeof(Type1));
        ++buffer;
    } while ((s32)buffer < (s32)end);
    D_0021E084 = 0x140;
    D_0021E078 = 0x780;
    D_0021E058 = 0;
    D_0021E05C = 0;
}
