/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x28];
    s32 prompts;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} Gun;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Gun *moby;
    u8 pad2EF4[0x1C];
    s32 player_index;
} Player;

extern u8 *moby_array_start;
extern Player *local_hero_get(s32);
extern s32 moby_get_pool_number(u8 *, u8 *);
extern s32 guber_event_exists_level(void *, s32);
extern void prompt_pad_send_event(void *, s32, void *, s32, s32, f32);

static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

/* Callback for a player's shot: when it hit a part of a class 0x10C3 moby, creates the network
   event for it and clears the player's prompt bit. */
void prompt_pad_shot_hit(s32 player_index, u8 *shot, Moby *moby) {
    Vars *vars;
    Player *player;
    u8 *entry;
    s32 part;
    vu0_q hit_position;

    if (moby != NULL && moby->class_id == 0x10C3) {
        vars = moby->pvars;
        player = local_hero_get(player_index);
        if (player != NULL && shot != NULL) {
            entry = NULL;
            if (vars->f1C >= 0) {
                entry = moby_array_start + (vars->f1C << 8);
            }
            part = moby_get_pool_number((u8 *)moby, shot);
            if (guber_event_exists_level(moby, player->player_index) == 0 && player->state != 0x66 && part != -1) {
                hit_position = moby->position;
                raise(&hit_position, vu0_const_x(0x3E4CCCCD));
                prompt_pad_send_event(moby, player->player_index, &hit_position, entry != NULL, part, player->moby->fF8);
                vars->prompts &= ~(1 << player_index);
            }
        }
    }
}
