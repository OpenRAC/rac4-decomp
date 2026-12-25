#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    s16 indices[64];
} Type1;

typedef struct {
    u8 pad0[0xA0];
    s32 fA0;
    u8 padA4[0x1C];
    s16 fC0;
    s16 fC2;
} Type2;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Type2 *fAC;
} Type3;

typedef struct {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x76];
    u8 *f26E4;
    u8 pad26E8[0x828];
    s32 f2F10;
    u8 pad2F14[0x2B9];
    u8 f31CD;
    u8 f31CE;
    u8 pad31CF[3];
    s16 f31D2;
} Type4;

typedef struct {
    u8 pad0[0xC];
    Type4 *fC;
} Type5;

typedef struct {
    u8 pad0[0xAC];
    Type5 *fAC;
} Type6;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 f4;
    u8 pad5[7];
    s32 fC;
    f32 f10;
} Type7;

extern Type1 mine_lists[];
extern u8 *moby_array;
extern s16 func_0054BD48(u8 *a0, s32 a1);

/* Packs the sequence counter and two wrapped counters into msg+0xC, adds func_0054BD48(..., 6) * 10 to msg+4, then sets msg+0x10 to the +0xC2 of the lowest-+0xA0 team member when the team has at least 8 live members, else -1.0f. */
void func_0041FA20(Type6 *self, Type7 *msg)
{
    Type5 *vars;
    Type4 *hero;
    Type3 *member;
    Type3 *best_member;
    Type2 *q;
    s32 sequence;
    s32 counter;
    s32 member_count;
    s32 bestValue;
    s32 i;
    s32 team;

    vars = self->fAC;
    hero = vars->fC;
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
    msg->fC = (hero->f31D2 << 16) | (counter << 8) | sequence;
    hero->f31D2 = (s16)(hero->f31D2 + 1) % 0x2000;
    msg->f4 += func_0054BD48(vars->fC->f26E4, 6) * 10;
    member_count = 0;
    best_member = NULL;
    bestValue = 0;
    team = hero->f2F10;
    i = 1;
    if (mine_lists[team].indices[0] >= 1) {
        do {
            member = (Type3 *)(moby_array + mine_lists[team].indices[i] * 256);
            if (member != NULL && member->f20 != 0xFE && member->f20 != 0xFD) {
                q = member->fAC;
                if (q != NULL && q->fC0 == hero->f2F10) {
                    if (best_member == NULL || q->fA0 < bestValue) {
                        best_member = member;
                        bestValue = q->fA0;
                    }
                    member_count++;
                }
            }
            team = hero->f2F10;
            i++;
        } while (i <= mine_lists[team].indices[0]);
    }
    if (member_count >= 8) {
        msg->f10 = best_member->fAC->fC2;
    } else {
        msg->f10 = -1.0f;
    }
}
