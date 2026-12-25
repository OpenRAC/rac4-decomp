#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x34];
    s32 ends[16];
    s32 loaded[16];
} HudCounts;
typedef struct {
    u32 address;
    u16 page;
    u8 width;
    u8 height;
} HudImage;
typedef struct {
    u8 pad0[0xC];
    HudCounts *counts;
    void *f10;
    void *f14;
    HudImage *images;
} HudState;

extern HudState D_0023F430;
extern s32 D_001DFD38[];
extern s32 D_0021EEF0;
extern void func_0045E860(s32, s32);
extern void gs_upload_image(u32, s32, s32, s32, s32, s32);

/* Sends the images of one HUD bank to video memory one after the other, loading the resident bank first when this one is not in. */
void func_0045E9C8(s32 bank, s32 base, s32 immediate) {
    HudCounts *counts;
    s32 address;
    s32 first;
    s32 offset;
    s32 i;
    s32 end;

    if (D_0023F430.counts->loaded[bank] == 0) {
        func_0045E860(0, base);
        address = D_001DFD38[0];
    } else {
        address = D_001DFD38[0];
    }
    counts = D_0023F430.counts;
    offset = bank << 2;
    first = bank == 0 ? 0 : counts->ends[bank - 1];
    i = first;
    end = *(s32 *)((u8 *)D_0023F430.counts + offset + 0x34);
    for (; i < end; i++) {
        s32 page = address >> 8;
        s32 width = D_0023F430.images[i].width;
        s32 height = D_0023F430.images[i].height;
        s32 size = 1 << (width + height);

        gs_upload_image(D_0023F430.images[i].address, page, 0x1B, width, height, immediate);
        address += size * 4;
        D_0023F430.images[i].page = page;
        D_0021EEF0 = address;
    }
}
