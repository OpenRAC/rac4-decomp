/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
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

extern u8 *D_00222794;
extern Player *func_00510BE8(s32);
extern s32 func_L41_003E06E8(u8 *, u8 *);
extern s32 func_L00_006EBFC0(void *, s32);
extern void func_L41_003DF440(void *, s32, void *, s32, s32, f32);

static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

/* Reports a hit of a player's shot on this object and clears the player's bit. */
void func_L41_003DF780(s32 index, u8 *shot, Moby *moby) {
    Vars *vars;
    Player *player;
    u8 *entry;
    s32 part;
    vu0_q place;

    if (moby != NULL && moby->fBC == 0x10C3) {
        vars = moby->fAC;
        player = func_00510BE8(index);
        if (player != NULL && shot != NULL) {
            entry = NULL;
            if (vars->f1C >= 0) {
                entry = D_00222794 + (vars->f1C << 8);
            }
            part = func_L41_003E06E8((u8 *)moby, shot);
            if (func_L00_006EBFC0(moby, player->f2F10) == 0 && player->f25CC != 0x66 && part != -1) {
                place = moby->f10;
                raise(&place, vu0_const_x(0x3E4CCCCD));
                func_L41_003DF440(moby, player->f2F10, &place, entry != NULL, part, player->f2EF0->fF8);
                vars->f48 &= ~(1 << index);
            }
        }
    }
}
