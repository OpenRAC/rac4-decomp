#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Sub { s32 x0; s32 x4; s32 x8; s32 xC; } Sub;
typedef struct Vars { u8 pad0[0x50]; s32 x50; u8 pad54[0x1AC]; Sub x200; } Vars;

extern void sound_stop_moby_voices(void *, s32);
extern void func_00474368(void *, s32, s32);
extern s32 level_game_time_pal[];
extern s32 D_002206E8;

void node_vehicle_destroy(u8 *arg0) {
    Vars *s1;
    Sub *s2;
    s32 t;

    *(s32 *)(arg0 + 0x98) = 0;
    s1 = *(Vars **)(arg0 + 0xAC);
    s2 = &s1->x200;
    *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) | 0x41) & 0xEFFF;
    sound_stop_moby_voices(arg0, 1);
    s2->x4 = 1;
    t = D_002206E8;
    s2->x8 = level_game_time_pal[0];
    s1->x200.xC = 0;
    s1->x50 = 0;
    s1->x200.x0 = t;
    func_00474368(arg0, 6, -1);
}
