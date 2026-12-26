/* PAL version of func_L01_00455FD8: frame counts for 50 Hz. */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x120];
    vu0_q f120;
    u8 pad130[0x28A];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    u8 *f2F00;
    u8 pad2F04[0xC];
    s32 player_index;
} Hero;

typedef struct {
    u8 pad0[0x3E];
    u8 saved_control_layout;
    u8 pad3F[9];
    Hero *hero;
    u8 *saved_pad;
} TurretLessonVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    TurretLessonVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x42];
} Moby;

extern s32 current_level;
extern s32 current_mission_l01;
extern s32 game_state;
extern s32 D_0021E894;
extern Moby *D_L01_00222E14;
extern Moby *D_L01_00222E2C;
extern Hero *D_L01_003660F8[];
extern s32 control_layout[];
extern void pad_reset_input();
extern void fill_words(void *, s32, s32);
extern void water_start_ripple_patch(s32, s32);

/* Restores a saved buffer to each eligible object in the pool. */
void lesson_restore_hero_pads(void)
{
    Moby *obj;
    TurretLessonVars *state;
    Hero *owner;
    Hero *player;
    Hero **slot;
    s32 i;

    if (current_level != 1 && current_level != 0x15) {
        return;
    }
    if (current_mission_l01 != 8 && game_state != 2 && game_state != 1 &&
        D_0021E894 != 2 && D_0021E894 != 1) {
        return;
    }
    for (obj = D_L01_00222E14; obj < D_L01_00222E2C; ++obj) {
        if (obj->class_id != 0x2120) {
            continue;
        }
        state = obj->pvars;
        owner = state->hero;
        if (owner == NULL || state->saved_pad == NULL || obj->state >= 0xE) {
            continue;
        }
        owner->f2F00 = state->saved_pad;
        state->saved_pad = NULL;
        pad_reset_input(state->hero->f2F00);
        fill_words(state->hero->f2F00 + 0x354, 0, 0x1C);
        state->hero->f120 = 0;
        slot = D_L01_003660F8;
        for (i = 0, player = slot[0]; i < 10; player = D_L01_003660F8[++i]) {
            if (player != NULL) {
                player->f3BA = 25;
                water_start_ripple_patch(player->player_index, 25);
            }
        }
        control_layout[state->hero->player_index] = state->saved_control_layout;
    }
}
