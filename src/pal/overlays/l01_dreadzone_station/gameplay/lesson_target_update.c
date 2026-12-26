#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x290];
    Moby *f290;
} MobyVars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 collision;
    u8 pad9C[4];
    u8 fA0[0xC];
    MobyVars *vars;
    u8 padB0[0xC];
    s16 class_id;
};

extern Moby *hero_pointers_pal[];

extern s32 lesson_target_init(Moby *moby);
extern s32 lesson_target_handle_hit(Moby *moby);
extern s32 moby_mover_hold_position_ntsc(Moby *moby);
extern s32 lesson_target_is_aimed_at(Moby *player, Moby *moby, s32 arg2);
extern s32 sound_play_class_at(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void moby_set_phase(Moby *moby, s8 arg1);
extern void moby_delete(Moby *moby);
extern void lesson_target_update_shield(Moby *moby);
extern void moby_motion_update(Moby *moby);
extern void moby_set_far_drawing(Moby *moby, f32, f32, f32);

/* Returns early if `lesson_target_init` is nonzero. State 2: switches the moby on or off (byte 0x67) depending on
 * whether a player slot passes `lesson_target_is_aimed_at`. State 4 with byte 0x23 zero: calls `moby_delete` on the linked moby
 * and itself, clears 0x98, sets bit 2 of both flag fields and returns.
 * Otherwise calls `lesson_target_update_shield`, `moby_motion_update` and `moby_set_far_drawing`(moby, 32.0f, -1.0f, 0.0f). */
void lesson_target_update(Moby *moby)
{
    MobyVars *vars = moby->vars;
    Moby *player;
    Moby *found;
    s32 i;

    if (lesson_target_init(moby) != 0) {
        return;
    }
    lesson_target_handle_hit(moby);
    switch (moby->state) {
    case 2:
        moby_mover_hold_position_ntsc(moby);
        found = NULL;
        for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
            if (player != NULL && lesson_target_is_aimed_at(player, moby, 0) != 0) {
                found = player;
            }
        }
        if (moby->f67 == 0 && found != NULL) {
            sound_play_class_at(2, 0, (s32)moby, (s32)found->fA0, moby->class_id);
            moby_set_phase(moby, 1);
        } else if (moby->f67 == 1 && found == NULL) {
            moby_set_phase(moby, 0);
        }
        break;
    case 4:
        moby_mover_hold_position_ntsc(moby);
        if (moby->alpha == 0) {
            moby_delete(vars->f290);
            moby_delete(moby);
            moby->collision = 0;
            vars->f290->flags |= 2;
            moby->flags |= 2;
            return;
        }
        break;
    }
    lesson_target_update_shield(moby);
    moby_motion_update(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
}
