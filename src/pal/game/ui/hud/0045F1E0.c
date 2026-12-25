/* C adapted from OpenRAC/rac1-decomp Hud_SendResidentBank. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x34];
    s32 f34[16];
    s32 f74[16];
} Type1;

typedef struct {
    s32 f0;
    s16 f4;
    u8 f6;
    u8 f7;
} Type2;

typedef struct {
    u8 pad0[0xC];
    Type1 *fC;
    u8 pad10[8];
    Type2 *f18;
} Type3;

extern Type3 D_0023F530;
extern s32 D_001DFDB8[];
extern s32 D_0021EF70;
extern void func_0045F078(s32);
extern void gs_upload_image(s32, s32, s32, s32, s32, s32);

/* Uploads the images of one bank to GS memory and records the block of each one. Bank 0 is linked first when needed. */
void func_0045F1E0(s32 arg0, s32 arg1, s32 arg2) {
    Type1 *header;
    s32 address;
    s32 offset;
    s32 first;
    s32 end;
    s32 i;
    s32 block;
    s32 width;
    s32 height;
    s32 size;

    if (D_0023F530.fC->f74[arg0] == 0) {
        func_0045F078(0);
        address = D_001DFDB8[0];
    } else {
        address = D_001DFDB8[0];
    }
    offset = arg0 * 4;
    header = D_0023F530.fC;
    first = arg0 != 0 ? header->f34[arg0 - 1] : 0;
    i = first;
    end = *(s32 *)((u8 *)D_0023F530.fC + offset + 0x34);
    for (; i < end; i++) {
        block = address >> 8;
        width = D_0023F530.f18[i].f6;
        height = D_0023F530.f18[i].f7;
        size = 1 << (width + height);
        gs_upload_image(D_0023F530.f18[i].f0, block, 0x1B, width, height, arg2);
        address += size * 4;
        D_0023F530.f18[i].f4 = block;
        D_0021EF70 = address;
    }
}
