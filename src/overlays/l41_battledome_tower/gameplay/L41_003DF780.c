/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x28];
    s32 prompts;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} Gun;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Gun *f2EF0;
    u8 pad2EF4[0x1C];
    s32 f2F10;
} Player;

extern u8 *moby_array_start;
extern Player *local_hero_get(s32);
extern s32 func_L41_003E06E8(u8 *, u8 *);
extern s32 func_L00_006EBFC0(void *, s32);
extern void func_L41_003DF440(void *, s32, void *, s32, s32, f32);

static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

/* Callback for a player's shot: when it hit a part of a class 0x10C3 moby, creates the network
   event for it and clears the player's prompt bit. */
void func_L41_003DF780(s32 player_index, u8 *shot, Moby *moby) {
    Vars *vars;
    Player *player;
    u8 *entry;
    s32 part;
    vu0_q hit_position;

    if (moby != NULL && moby->fBC == 0x10C3) {
        vars = moby->fAC;
        player = local_hero_get(player_index);
        if (player != NULL && shot != NULL) {
            entry = NULL;
            if (vars->f1C >= 0) {
                entry = moby_array_start + (vars->f1C << 8);
            }
            part = func_L41_003E06E8((u8 *)moby, shot);
            if (func_L00_006EBFC0(moby, player->f2F10) == 0 && player->f25CC != 0x66 && part != -1) {
                hit_position = moby->f10;
                raise(&hit_position, vu0_const_x(0x3E4CCCCD));
                func_L41_003DF440(moby, player->f2F10, &hit_position, entry != NULL, part, player->f2EF0->fF8);
                vars->prompts &= ~(1 << player_index);
            }
        }
    }
}
