#include "common.h"
#include "names/core.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    u32 f4;
};

s32 libc_sprintf(s32, void *, s32, u32);
extern s32 D_002217F8_[];
#define D_002217F8 (D_002217F8_[0])

/* Writes the request's tag string (record index and serial number) into the given buffer. */
void func_L00_0076DEA0(Type1 *request, s32 output) {
    u32 temp_a2;

    temp_a2 = request->f4;
    libc_sprintf(output, &D_002217F8, temp_a2 & 0xFFF, temp_a2 >> 0xC);
}
