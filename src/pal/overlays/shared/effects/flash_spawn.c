/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 bone;
    f32 length;
    f32 size;
    s16 life;
    u8 side;
    u8 variant;
    u32 color;
    u32 endColor;
    f32 phase;
    u8 hasDirection;
    u8 f1D;
    u8 pad1E[0x22];
    vu0_q position;
    vu0_q direction;
} FlashVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 alpha;
    u8 mode;
    s16 range;
    u16 flags;
    u8 pad36[0x76];
    FlashVars *vars;
    u8 padB0[8];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q axes[3];
} Moby;

extern s32 random_next_int(void);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_delete_pal(Moby *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_angle_pal(void);
extern void func_00474368(Moby *, s32, s32);

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The vertical axis. */
static __inline__ vu0_q upward(void) {
    vu0_q saved[1];
    vu0_q up = vu0_rotated_axis();

    saved[0] = up;
    return up;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void copy_axes(Moby *moby, const Moby *from) {
    moby->axes[0] = from->axes[0];
    moby->axes[1] = from->axes[1];
    moby->axes[2] = from->axes[2];
}

/* Creates a flash at a place, or at a bone of an object, that points along a direction; without one it takes the object's own axes. */
Moby *flash_spawn(Moby *owner, vu0_q position, vu0_q *direction, s32 bone, u32 color, u32 endColor, f32 length, f32 size, f32 duration) {
    Moby *moby = moby_spawn_pal(0x20B8, 0x80);
    FlashVars *vars;

    if (moby == NULL) {
        return NULL;
    }
    vars = moby->vars;
    moby->alpha = 0xFF;
    moby->range = 0xFF;
    moby->mode = 1;
    moby->flags |= 0x100;
    moby->owner = owner;
    moby->position = position;
    vars->position = position;
    vars->bone = bone;
    if (bone >= 0) {
        if (owner == NULL || owner->state == 0xFE || owner->state == 0xFD) {
            moby_delete_pal(moby);
            return NULL;
        }
        moby->position = owner->position;
        vars->position = vu0_set_w(vars->position, vu0_w_bits(0x3F800000));
    }
    vars->length = length;
    vars->size = size;
    vars->hasDirection = 0;
    if (direction != NULL) {
        vars->direction = *direction;
        vu0_normalize(&vars->direction);
        vars->direction = vu0_set_w(vars->direction, vu0_w_bits(0));
        vars->hasDirection = 1;
        if (vars->bone >= 0) {
            copy_axes(moby, owner);
        } else {
            moby->axes[0] = vars->direction;
            if (owner != NULL) {
                moby->axes[1] = cross(owner->axes[2], moby->axes[0]);
            } else {
                moby->axes[1] = cross(upward(), moby->axes[0]);
            }
            vu0_normalize(&moby->axes[1]);
            moby->axes[2] = cross(moby->axes[0], moby->axes[1]);
            vu0_normalize(&moby->axes[2]);
        }
    } else {
        if (owner == NULL) {
            moby_delete_pal(moby);
            return NULL;
        }
        vars->hasDirection = 0;
        vars->direction = join(vu0_pair_const_q(0x3F800000, 0), vu0_pair_const_q(0, 0));
        copy_axes(moby, owner);
    }
    if (color) {
        vars->color = color;
    } else {
        vars->color = 0x7F808080;
    }
    vars->phase = rand_angle_pal();
    if (endColor) {
        vars->endColor = endColor;
    } else {
        vars->endColor = 0x7F808080;
    }
    vars->side = random_next_int() & 1;
    vars->variant = rand_int_pal(2, 3);
    vars->f1D = 0;
    func_00474368(moby, 1, -1);
    vars->life = duration * 7.0f;
    if (vars->life < 2) {
        moby_delete_pal(moby);
        return NULL;
    }
    return moby;
}
