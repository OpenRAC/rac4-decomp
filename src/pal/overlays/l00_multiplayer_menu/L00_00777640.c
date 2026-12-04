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
extern Slot_00777640 D_001721E0[];
s32 D_002218FC = 0;
s32 D_00221900 = 0;
extern s32 func_0015BEF8(s32, s32, Blk *);

s32 func_L00_00777640(s32 arg0, s32 id, s32 which, Blk *buf) {
    s32 r;

    if (which == 0 && id == D_002218FC) {
        *buf = D_003DD338;
        return 1;
    }
    if (which == 1 && id == D_00221900) {
        *buf = D_003DD4C8;
        return 1;
    }
    r = func_0015BEF8(id, which, buf);
    if (which == 0 && r == 1 && id == D_001721E0[0].x34) {
        D_003DD338 = *buf;
        D_002218FC = D_001721E0[0].x34;
    } else if (which == 1 && r == 1 && id == D_001721E0[1].x34) {
        D_003DD4C8 = *buf;
        D_00221900 = D_001721E0[1].x34;
    }
    return r;
}
