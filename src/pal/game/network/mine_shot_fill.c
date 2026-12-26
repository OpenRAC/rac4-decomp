#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s16 indices[64];
} Type1;

typedef struct {
    u8 pad0[0xA0];
    s32 fA0;
    u8 padA4[0x1C];
    s16 owner_index;
    s16 fC2;
} MineVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    MineVars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x76];
    u8 *gadget_box;
    u8 pad26E8[0x828];
    s32 player_index;
    u8 pad2F14[0x2B9];
    u8 f31CD;
    u8 f31CE;
    u8 pad31CF[3];
    s16 shot_sequence;
} Hero;

typedef struct {
    u8 pad0[0xC];
    Hero *hero;
} WeaponVars;

typedef struct {
    u8 pad0[0xAC];
    WeaponVars *pvars;
} Type6;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 f4;
    u8 pad5[7];
    s32 packed_counters;
    f32 replaced_mine_id;
} MineShotMessage;

extern Type1 mine_lists[];
extern u8 *moby_array;
extern s16 weapon_get_omega_mod(u8 *a0, s32 a1);

/* Packs the sequence counter and two wrapped counters into msg+0xC, adds `weapon_get_omega_mod`(..., 6) * 10 to msg+4, then sets msg+0x10 to the +0xC2 of the lowest-+0xA0 team member when the team has at least 8 live members, else -1.0f. */
void mine_shot_fill(Type6 *self, MineShotMessage *msg)
{
    WeaponVars *vars;
    Hero *hero;
    Moby *member;
    Moby *best_member;
    MineVars *q;
    s32 sequence;
    s32 counter;
    s32 member_count;
    s32 bestValue;
    s32 i;
    s32 team;

    vars = self->pvars;
    hero = vars->hero;
    if (hero == NULL || hero->f266D == 0) {
        return;
    }
    sequence = hero->f31CE;
    counter = hero->f31CD;
    if (sequence == 3) {
        counter += 2;
    } else {
        counter += 1;
    }
    sequence = (sequence + 1) % 4;
    counter = counter % 256;
    if (msg->f3 != 8) {
        return;
    }
    msg->packed_counters = (hero->shot_sequence << 16) | (counter << 8) | sequence;
    hero->shot_sequence = (s16)(hero->shot_sequence + 1) % 0x2000;
    msg->f4 += weapon_get_omega_mod(vars->hero->gadget_box, 6) * 10;
    member_count = 0;
    best_member = NULL;
    bestValue = 0;
    team = hero->player_index;
    i = 1;
    if (mine_lists[team].indices[0] >= 1) {
        do {
            member = (Moby *)(moby_array + mine_lists[team].indices[i] * 256);
            if (member != NULL && member->state != 0xFE && member->state != 0xFD) {
                q = member->pvars;
                if (q != NULL && q->owner_index == hero->player_index) {
                    if (best_member == NULL || q->fA0 < bestValue) {
                        best_member = member;
                        bestValue = q->fA0;
                    }
                    member_count++;
                }
            }
            team = hero->player_index;
            i++;
        } while (i <= mine_lists[team].indices[0]);
    }
    if (member_count >= 8) {
        msg->replaced_mine_id = best_member->pvars->fC2;
    } else {
        msg->replaced_mine_id = -1.0f;
    }
}
