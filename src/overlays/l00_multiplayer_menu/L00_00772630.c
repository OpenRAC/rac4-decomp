#include "common.h"

typedef struct {
    s32 x[100];
} Blk;

typedef struct {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0xA4 - 0x38];
} Slot_00777640;

extern Blk D_003DD338;
extern Blk D_003DD4C8;
extern Slot_00777640 D_00172160[];
s32 D_0022183C = 0;
s32 D_00221840 = 0;
extern s32 func_0015BEE8(s32, s32, Blk *);

s32 func_L00_00772630(s32 arg0, s32 id, s32 which, Blk *buf) {
    s32 r;

    if (which == 0 && id == D_0022183C) {
        *buf = D_003DD338;
        return 1;
    }
    if (which == 1 && id == D_00221840) {
        *buf = D_003DD4C8;
        return 1;
    }
    r = func_0015BEE8(id, which, buf);
    if (which == 0 && r == 1 && id == D_00172160[0].x34) {
        D_003DD338 = *buf;
        D_0022183C = D_00172160[0].x34;
    } else if (which == 1 && r == 1 && id == D_00172160[1].x34) {
        D_003DD4C8 = *buf;
        D_00221840 = D_00172160[1].x34;
    }
    return r;
}
