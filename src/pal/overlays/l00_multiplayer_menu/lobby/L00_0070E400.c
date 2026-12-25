/* cflags: @ee296 -O2 -G8 -fno-schedule-insns */
#include "pal/request_761c88.h"
#include "names/pal/level_00.h"

extern s32 mp_clan_challenge_game;
extern s32 mp_clan_challenge_target;
extern s32 D_L00_00220AFC;

extern s32 D_L00_00220B04;
extern s32 D_L00_00220B08;
extern u8 D_L00_00220B0C;
extern u8 D_L00_00220B0D;
extern u8 D_L00_00220B0E;
extern u8 D_L00_00220B0F;
extern u8 D_L00_00220B10;
extern u8 D_L00_003F3D78[];
extern u8 D_L00_003F3E78[];

void func_L00_0070E400(void)
{
    D_L00_00220B08 = -1;
    D_L00_003F3D78[0] = 0;
    D_L00_003F3E78[0] = 0;

    mp_clan_challenge_game = -1;
    mp_clan_challenge_target = -1;
    D_L00_00220AFC = -1;
    D_L00_00220B00 = -1;
    D_L00_00220B04 = -1;

    D_L00_00220B0C = 0;
    D_L00_00220B0D = 0;
    D_L00_00220B0E = 0;
    D_L00_00220B0F = 0;
    D_L00_00220B10 = 0;
}
