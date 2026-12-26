#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 base;
    u8 pad4[0x4];
    u8 f8;
    u8 pad9[0x2];
    u8 fB;
    u8 padC[0x14];
    f32 height;
    u8 pad24[0x4];
    s8 f28;
} DropshipVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0x78];
    DropshipVars *vars;
} Moby;

Moby *item_dropship_moby = 0;
extern s32 current_level;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s16 D_003BAB60[];
extern u32 tip_seen_bits[];
extern u8 D_001F8DF4[];
extern void moby_set_state(void *object, u8 state, s32 type);

/* Whether an item has been taken. */
static __inline__ s32 is_taken(u32 id) {
    return (tip_seen_bits[id >> 5] & (1 << (id & 0x1F))) != 0;
}

/* The number of the first item of the level that is running. */
static __inline__ s16 first_item(void) {
    return D_003BAB60[multiplayer_match_mode == 0 && coop_campaign_active == 1 ? current_level - 20 : current_level];
}

/* Whether bit 2 of the flags is set. */
static __inline__ s32 is_flag_set(s32 flags) {
    return (flags >> 2) & 1;
}

/* First update of the moby: records it, then picks state 1 or 4 from whether its item is already taken.
 * Returns 1 while in the first state. */
s32 item_dropship_first_update(Moby *moby) {
    DropshipVars *vars;

    if (moby->state != 0) {
        return 0;
    }
    vars = moby->vars;
    item_dropship_moby = moby;
    moby->f30 = 0xFF;
    moby->f32 = 0x3E8;
    moby->f31 = 1;
    vars->height = vu0_lane_z(moby->position);
    vars->f28 = -1;
    if (vars->f8 && (!vars->fB || is_taken(first_item() + vars->base)
        || ((current_level == 1 || current_level == 0x15) && is_flag_set(D_001F8DF4[0])))) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 4, -1);
    }
    return 1;
}
