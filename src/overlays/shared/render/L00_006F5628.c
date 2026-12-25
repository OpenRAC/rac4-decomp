#include "common.h"

typedef struct { u8 a; u8 b; u8 c; } Ent;
extern Ent D_004CEFB0[];
/* Returns entry `index` of a three-byte color table as a packed 32-bit color with alpha 0x80. */
s32 func_L00_006F5628(s32 index) {
    return (((D_004CEFB0[index].c << 16) | 0x80000000) | (D_004CEFB0[index].b << 8)) | D_004CEFB0[index].a;
}
