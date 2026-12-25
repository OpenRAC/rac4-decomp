#include "vu0.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x120];
    vu0_q f120;
    u8 pad130[0x28A];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    u8 *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
} Type1;

typedef struct {
    u8 pad0[0x3E];
    u8 f3E;
    u8 pad3F[9];
    Type1 *f48;
    u8 *f4C;
} Type2;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Type2 *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[0x42];
} Type3;

extern s32 current_level;
extern s32 current_mission;
extern s32 game_state;
extern s32 D_0021E814;
extern Type3 *moby_array_short;
extern Type3 *D_222D2C;
extern Type1 *D_3660F8[];
extern s32 D_1711D0[];
extern void func_L00_006068B0();
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_005D72F8(s32, s32);

/* Restores a saved buffer to each eligible object in the pool. */
void func_L01_00455FD8(void)
{
    Type3 *obj;
    Type2 *state;
    Type1 *owner;
    Type1 *player;
    Type1 **slot;
    s32 i;

    if (current_level != 1 && current_level != 0x15) {
        return;
    }
    if (current_mission != 8 && game_state != 2 && game_state != 1 &&
        D_0021E814 != 2 && D_0021E814 != 1) {
        return;
    }
    for (obj = moby_array_short; obj < D_222D2C; ++obj) {
        if (obj->fBC != 0x2120) {
            continue;
        }
        state = obj->fAC;
        owner = state->f48;
        if (owner == NULL || state->f4C == NULL || obj->f20 >= 0xE) {
            continue;
        }
        owner->f2F00 = state->f4C;
        state->f4C = NULL;
        func_L00_006068B0(state->f48->f2F00);
        func_L00_005BCAE0(state->f48->f2F00 + 0x354, 0, 0x1C);
        state->f48->f120 = 0;
        slot = D_3660F8;
        for (i = 0, player = slot[0]; i < 10; player = D_3660F8[++i]) {
            if (player != NULL) {
                player->f3BA = 30;
                func_005D72F8(player->f2F10, 30);
            }
        }
        D_1711D0[state->f48->f2F10] = state->f3E;
    }
}
