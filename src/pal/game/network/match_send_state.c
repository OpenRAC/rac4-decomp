/* PAL version of func_00540B40: one more 20-byte row is copied. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"

extern s32 dme_send_app(s32 kind, void *obj, s32 c, s32 e, s32 f, s32 g);
extern s32 D_0021218C[];
typedef struct { s16 x[9]; } Rec;
typedef struct { s32 x[5]; } T20;
typedef struct { s16 x[5]; } T10;
typedef struct { s32 x[10]; } T40;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 p9[3];
    u8 fC;
    u8 pD[0xA8 - 0xD];
    Rec rec[4][10];
} Type1;

typedef struct {
    u8 b;
    u8 p1[3];
} Type2;

typedef struct {
    T40 a;
    T20 c[12];
    T10 d[6];
    T40 e;
    T40 p17C;
    T40 f;
    T20 g;
    T20 h;
    u8 p1F4[0xEC];
    Type2 *f2E0;
} Type3;

typedef struct {
    u8 p0[8];
    s32 f8;
    u8 pC[0x194 - 0xC];
    u8 f194;
    u8 p195[0x258 - 0x195];
    s32 f258;
    u8 p25C[0x7F8 - 0x25C];
    u8 f7F8;
} Type4;

typedef struct {
    u8 p0[4];
    s32 f4;
    s32 f8;
    u8 fC;
    u8 fD;
    u8 pE[0x22 - 0xE];
    u8 f22[8];
    u8 p2A[2];
    s32 f2C;
    s32 f30;
    s32 f34;
    Rec rec[4][10];
    T40 a;
    T20 c[12];
    T10 d[6];
    T40 e;
    T40 f;
    T20 g;
    T20 h;
    u8 p4D4[0x4E8 - 0x4D4];
} Type5;

extern Type1 match_stats;
extern Type3 D_003549A8;
extern Type4 D_001721E0;

/* When this console is the host, packs the match counters and result tables into a 0x4E8-byte
   block and sends it to a client (-1 for all). */
void match_send_state(s32 client) {
    Type5 buf;
    Rec (*s)[10];
    s32 i;

    buf.f2C = -1;
    buf.fC = match_stats.f8;
    buf.fD = match_stats.fC;
    buf.f4 = match_stats.f0;
    buf.f8 = match_stats.f4;
    buf.f30 = -1;
    D_001721E0.f194 = 0;
    buf.f34 = 0;
    s = match_stats.rec;
    for (i = 0; i < 9; i++) {
        buf.rec[0][i] = s[0][i];
        buf.rec[1][i] = s[1][i];
        buf.rec[2][i] = s[2][i];
        buf.rec[3][i] = s[3][i];
    }
    buf.a = D_003549A8.a;
    buf.c[0] = D_003549A8.c[0];
    buf.c[1] = D_003549A8.c[1];
    buf.c[2] = D_003549A8.c[2];
    buf.c[3] = D_003549A8.c[3];
    buf.c[4] = D_003549A8.c[4];
    buf.c[5] = D_003549A8.c[5];
    buf.c[6] = D_003549A8.c[6];
    buf.c[7] = D_003549A8.c[7];
    buf.c[8] = D_003549A8.c[8];
    buf.c[9] = D_003549A8.c[9];
    buf.c[10] = D_003549A8.c[10];
    buf.c[11] = D_003549A8.c[11];
    buf.d[0] = D_003549A8.d[0];
    buf.d[1] = D_003549A8.d[1];
    buf.d[2] = D_003549A8.d[2];
    buf.d[3] = D_003549A8.d[3];
    buf.d[4] = D_003549A8.d[4];
    buf.d[5] = D_003549A8.d[5];
    buf.e = D_003549A8.e;
    buf.f = D_003549A8.f;
    buf.g = D_003549A8.g;
    buf.h = D_003549A8.h;
    for (i = 0; i < 8; i++) {
        buf.f22[i] = D_003549A8.f2E0[i + 0x20].b;
    }
    if (D_001721E0.f258 == 0) {
        dme_send_app(D_001721E0.f7F8 | 0x40, (void *)D_001721E0.f8, client, D_0021218C[0], 0x4E8, (s32)&buf);
    }
}
