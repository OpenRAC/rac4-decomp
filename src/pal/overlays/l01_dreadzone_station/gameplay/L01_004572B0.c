/* PAL version of func_L01_00455FD8: frame counts for 50 Hz. */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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
extern s32 D_L01_0021EC58;
extern s32 D_0021DE3C;
extern s32 D_0021E894;
extern Type3 *D_L01_00222E14;
extern Type3 *D_L01_00222E2C;
extern Type1 *D_L01_003660F8[];
extern s32 control_layout[];
extern void pad_reset_input();
extern void fill_words(void *, s32, s32);
extern void func_L01_005D72F8(s32, s32);

/* Restores a saved buffer to each eligible object in the pool. */
void func_L01_004572B0(void)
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
    if (D_L01_0021EC58 != 8 && D_0021DE3C != 2 && D_0021DE3C != 1 &&
        D_0021E894 != 2 && D_0021E894 != 1) {
        return;
    }
    for (obj = D_L01_00222E14; obj < D_L01_00222E2C; ++obj) {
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
        pad_reset_input(state->f48->f2F00);
        fill_words(state->f48->f2F00 + 0x354, 0, 0x1C);
        state->f48->f120 = 0;
        slot = D_L01_003660F8;
        for (i = 0, player = slot[0]; i < 10; player = D_L01_003660F8[++i]) {
            if (player != NULL) {
                player->f3BA = 25;
                func_L01_005D72F8(player->f2F10, 25);
            }
        }
        control_layout[state->f48->f2F10] = state->f3E;
    }
}
