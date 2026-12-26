/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x31];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x76];
    void *vars;
} Moby;

typedef struct {
    vu0_q pos;
    vu0_q f10;
} Point;

typedef struct {
    u8 pad00[0x80];
} Trail;

typedef struct {
    u8 pad00[0x58];
    u8 damage;
    u8 pad59[0xC7];
    Point points[7];
    Trail trails[6];
    Trail last;
    u8 pad580[0x28];
    s16 sound_handle;
    u8 disabled;
    Moby *glow;
} Vars;

/* The colors of the trails' two ends, inner and outer. */
u32 D_L01_00222280[2] = {0x80007EFF, 0x40805040};
u32 D_L01_00222288[2] = {0x40000080, 0x20803020};
extern Moby *moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void hazard_emitter_pieces_init(void *, u32 *, u32 *);
extern void moby_set_interact_record(void *, s32, s32, s32, s32);

/* Sets an object up: its seven trails, its six points and the glow that goes with it. */
void hazard_emitter_init(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    moby_set_interact_record(moby, 4, 1, 1, 0);
    for (i = 0; i < 6; i++) {
        hazard_emitter_pieces_init(&vars->trails[i], D_L01_00222280, D_L01_00222288);
        vars->points[i].pos = vu0_set_w(vars->points[i].pos, vu0_w_const(0x3F80));
    }
    hazard_emitter_pieces_init(&vars->last, D_L01_00222280, D_L01_00222288);
    vars->sound_handle = -1;
    vars->disabled = 0;
    vars->glow = moby_spawn(0x2746, 0);
    if (vars->damage == 0) {
        vars->damage = 1;
    }
    if (vars->glow) {
        vars->glow->flags |= 1;
        vars->glow->f31 = 0;
        vars->glow->flags |= 2;
    }
    moby_set_state(moby, 2, -1);
}
