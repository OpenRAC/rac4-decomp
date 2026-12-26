#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x120];
    vu0_q f120;
    u8 pad130[0x28A];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    u8 *pad;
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
extern s32 current_mission;
extern s32 game_state;
extern s32 D_0021E814;
extern Moby *moby_array_short;
extern Moby *moby_array_end_short;
extern Hero *hero_pointers_short[];
extern s32 control_layout_short[];
extern void func_L00_006068B0();
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_005D72F8(s32, s32);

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
    if (current_mission != 8 && game_state != 2 && game_state != 1 &&
        D_0021E814 != 2 && D_0021E814 != 1) {
        return;
    }
    for (obj = moby_array_short; obj < moby_array_end_short; ++obj) {
        if (obj->class_id != 0x2120) {
            continue;
        }
        state = obj->pvars;
        owner = state->hero;
        if (owner == NULL || state->saved_pad == NULL || obj->state >= 0xE) {
            continue;
        }
        owner->pad = state->saved_pad;
        state->saved_pad = NULL;
        func_L00_006068B0(state->hero->pad);
        func_L00_005BCAE0(state->hero->pad + 0x354, 0, 0x1C);
        state->hero->f120 = 0;
        slot = hero_pointers_short;
        for (i = 0, player = slot[0]; i < 10; player = hero_pointers_short[++i]) {
            if (player != NULL) {
                player->f3BA = 30;
                func_005D72F8(player->player_index, 30);
            }
        }
        control_layout_short[state->hero->player_index] = state->saved_control_layout;
    }
}
