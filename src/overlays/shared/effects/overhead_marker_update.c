/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x2F28 - 0xB0];
    s32 net_player;
} Hero;

typedef struct {
    Hero *owner;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

extern void moby_delete(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void owner_marker_hide_from_owner(void *);
extern void func_L01_00426BF8(void *);
extern s32 D_00222AA4;
extern s32 D_00222A90;

/* Keeps the object two units above its owner and queues its drawing; it goes away with the owner. */
void overhead_marker_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars->owner != 0 && vars->owner->net_player == 0) {
        moby_delete(moby);
        return;
    }
    if (moby->state == 0) {
        callback_list_append(&D_00222AA4, owner_marker_hide_from_owner, moby);
        moby->state = 1;
    }
    moby->position = vars->owner->position;
    moby->position = vu0_add_z(moby->position, vu0_const_x(0x40000000));
    callback_list_append(&D_00222A90, func_L01_00426BF8, moby);
}
