/* cflags: -O2 -G16 -fopt-stack -mno-check-zero-division -ffunction-sections */
#include "common.h"
/* The existing word grid and the independently observed word at +0x58. */
typedef struct {
    u8 bytes_00[0x18];
    s32 value[4][4];
    s32 word_58;
    u8 bytes_5c[8];
} HudRecord;
typedef char HudRecordSizeCheck[(sizeof(HudRecord) == 0x64) ? 1 : -1];
typedef char HudRecordAlignmentCheck[(__alignof__(HudRecord) == 4) ? 1 : -1];
extern HudRecord D_003092A0[];

typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
extern Entry D_003D92A0[];
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
s32 D_0021F73C = 0;
extern s32 func_00505B20(void);
s32 D_0021F728[4] = {13, 12, 11, 16};
typedef int Quad __attribute__((mode(TI)));
typedef struct Player {
    u8 pad[0xA0];
    Quad position;
} Player;
extern Player *D_0021EDB8;
extern s32 D_002216B0;
f32 D_0021F738 = 0.0f;

extern void func_0047D038(u8 *, s32);
/* The caller passes the full position in a0. The callee ignores it. */
extern void func_0047CE78(Quad, s32, s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505410(u32, f32);
extern s32 func_0047CE20(u32);
extern s32 func_00505238(s32, u32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_00498158(s32, s32);
extern void func_004AF168(void);
extern void func_004A90A0(void);
extern s32 func_004981F8(s32, s32);

/* Activate one of the four HUD rows for the current player. */
void func_004AF338(s32 row)
{
    s32 player = func_00505B20();
    HudRecord *hud = &D_003092A0[player];

    if (!D_0021EDD4 && !D_0021EDD8) {
        s32 handle;

        if (D_003D92A0[row].b)
            func_0047D038((u8 *)D_003D92A0[row].b, 0);
        else
            func_0047CE78(D_0021EDB8->position, D_003D92A0[row].a, 0);
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        D_0021F738 = 4.0f;
        D_0021F73C |= 8;
        func_00505410(func_004A1A60(&D_002216B0, 100), 1.0f);
        handle = func_004A1A60(&D_002216B0, 100);
        func_00505238(handle, func_0047CE20(D_003D92A0[row].a));
        func_00504238(func_004A1A60(&D_002216B0, 100), 0.128f, 0.7f);
    } else if (func_00498158(player, D_0021F728[row])) {
        func_004AF168();
        func_004A90A0();
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        func_004981F8(player, D_0021F728[row]);
    }
}
