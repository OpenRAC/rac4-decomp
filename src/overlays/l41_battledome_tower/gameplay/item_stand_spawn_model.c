/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC];
    u8 sequence_count;
    u8 padD[0x17];
    f32 scale;
} MobyClass;

typedef struct Moby Moby;

typedef struct {
    s32 slot;
    Moby *item;
    u8 pad8[0x1C];
    f32 direction[3];
    u8 pad30[0x10];
    f32 scale;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *model;
    u8 pad28[8];
    u8 update_distance;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x2E];
    u8 f64;
    u8 f65;
    u8 pad66[0xA];
    f32 size;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[0x24];
    vu0_q up;
    f32 fF0;
    f32 pitch;
    f32 yaw;
};

typedef struct {
    u8 pad0[0x20];
    s16 model;
} Item;

extern s32 item_stand_is_empty(void *);
extern s32 item_stand_get_weapon_id(s32);
extern s32 match_rules_allow_item(s32);
extern void *weapon_def_get(s32, s32);
extern s32 item_stand_has_item(void *);
extern Moby *moby_spawn(s32, s32);
extern f32 math_atan2(f32, f32);
extern void moby_set_anim(void *, s32, s32, f32);
extern void moby_update_bounds(void *);
extern void item_stand_attach_weapon_model(void *);
extern void moby_set_state(void *, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The model an item stand has to show, or -1. */
static __inline__ s32 item_model(Moby *moby, Vars *vars) {
    s32 model = -1;

    if (item_stand_is_empty(moby) == 0) {
        s32 item = item_stand_get_weapon_id(vars->slot);

        if (item != 0 && match_rules_allow_item(item) != 0) {
            if (item == 0x11) {
                model = 0x1B0C;
            } else {
                model = ((Item *)weapon_def_get(item, 0))->model;
            }
        }
    }
    return model;
}

static __inline__ Moby *spawn(s32 model) {
    if (model == 0x2106) {
        return moby_spawn(0x2106, 0x600);
    }
    return moby_spawn(model, 0);
}

/* Spawns the model of an item stand's item above it, turned the way the stand's offset points,
   and moves the stand to state 1. */
void item_stand_spawn_model(Moby *moby) {
    Vars *vars = moby->vars;
    s32 model = item_model(moby, vars);
    vu0_q lift;
    Moby *item;

    if (model != -1) {
        if (vars->item == 0) {
            lift = moby->up;
            lift = vu0_resize_at(&lift, 0.75f);
            if (item_stand_is_empty(moby) == 0 && item_stand_has_item(moby) != 0) {
                item = spawn(model);
                if (item != 0) {
                    vu0_q raw, v;

                    item->update_distance = 0;
                    item->f32 = 0x40;
                    item->f31 = 1;
                    item->flags |= 2;
                    item->f64 = 0;
                    item->f65 = 10;
                    item->parent = moby;
                    item->position = moby->position;
                    {
                        f32 *by = vars->direction;

                        raw = join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0));
                    }
                    v = vu0_to_quad(raw);
                    if (length2(raw) > 0.0f) {
                        item->pitch = math_atan2(vec_z(raw), length_xy(raw));
                        item->yaw = math_atan2(vec_x(v), vec_y(v));
                        lift = vu0_resize_at(&v, 0.75f);
                    }
                    item->position = vu0_add_xyz(item->position, lift);
                    if (model != 0x1B0C) {
                        item->pitch += -1.5707964f;
                    }
                    item->size = (item->model->scale + item->model->scale) * vars->scale;
                    if (item->model->sequence_count >= 2) {
                        moby_set_anim(item, 1, 0, 0.0f);
                    }
                    moby_update_bounds(item);
                    vars->item = item;
                    item_stand_attach_weapon_model(moby);
                }
            }
        }
        moby_set_state(moby, 1, -1);
    }
}
