/* cflags: @divpad */
#include "common.h"
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct Type4 {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} Type4;
extern Type4 D_00172160;

typedef struct Player {
    u8 pad00[0xA];
    s8 busy;
    u8 pad0B[0x20];
    u8 rate;
} Player;

typedef struct Timer {
    s32 id;
    s32 pad04;
    s32 last;
    s32 kind;
} Timer;

typedef struct Stats {
    u8 pad000[0x580];
    s16 counts[10];
    u8 pad594[0x624 - 0x594];
    f32 accum[10];
} Stats;

extern Player *D_0021DFF0;
extern Timer D_00355080[];
extern Stats D_00354630;

void func_00546C48(void) {
    Player *pl;
    f32 unit;
    s32 i;
    s16 q;
    s32 now;

    pl = D_0021DFF0;
    if (pl->busy != 0) {
        return;
    }
    unit = pl->rate;
    if (unit <= 0.0f) {
        return;
    }
    unit *= 1000.0f;
    for (i = 0; i < 16; i++) {
        if (D_00355080[i].id != -1 && D_00355080[i].kind != 10) {
            now = D_00172160.region20.words.f218;
            D_00354630.accum[D_00355080[i].kind] += (f32)(now - D_00355080[i].last);
            D_00355080[i].last = now;
        }
    }
    for (i = 0; i < 10; i++) {
        if (unit < D_00354630.accum[i]) {
            q = D_00354630.accum[i] / unit;
            D_00354630.counts[i] += q;
            D_00354630.accum[i] -= q * unit;
        }
    }
}
