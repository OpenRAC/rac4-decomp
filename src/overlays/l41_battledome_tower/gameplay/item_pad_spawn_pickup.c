/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC];
    u8 frames;
    u8 pad0D[0x17];
    f32 size;
} Class;

typedef struct {
    u8 pad0[0x20];
    s16 pickup_class;
} WeaponDef;

typedef struct Moby Moby;

typedef struct {
    s32 state;
    u8 pad4[0xC];
    s32 pad_kind;
    u8 pad14[4];
    Moby *spawned;
    u8 pad1C[0x5A];
    s16 h76;
    u8 pad78[0xC];
    f32 size;
} Vars;

struct Moby {
    vu0_q sphere;
    vu0_q position;
    u8 pad20[4];
    Class *cls;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    u16 h32;
    u16 flags;
    u8 pad36[0x2E];
    u8 b64;
    u8 b65;
    u8 pad66;
    u8 b67;
    u8 pad68[8];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[0x38];
    f32 angle;
};

extern s32 weapon_pad_kind_to_item(s32);
extern s32 match_rules_allow_item(s32);
extern WeaponDef *weapon_def_get(s32, s32);
extern void moby_delete(void *);
extern Moby *moby_spawn(s32, s32);
extern s32 pickup_class_keeps_angle(s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_update_bounds(Moby *);
extern void weapon_pad_create_display(Moby *);

/* Puts `spawned` beside `moby`, its bounding sphere's centre at the owner's height. */
static __inline__ void place_beside(Moby *spawned, const Moby *moby, vu0_q one, vu0_q unit) {
    vu0_q sphere = vu0_scale_xyz(vu0_scale_xyz(spawned->sphere, one), unit);
    vu0_q place = vu0_add_xyz(spawned->position, vu0_sub_xyz(moby->position, sphere));

    spawned->position = place;
    spawned->position = vu0_add_z(place, vu0_float_x(vec_w(sphere) * 0.0009765625f));
}

/* Once the owner is ready, spawns the pickup of the chosen kind beside it; the owner goes when there is none. */
void item_pad_spawn_pickup(Moby *moby) {
    Vars *vars = moby->vars;
    s32 kind;
    s32 id;
    Moby *spawned;

    if (vars->state == 3 && !match_rules_allow_item(weapon_pad_kind_to_item(vars->pad_kind))) {
        return;
    }
    if (vars->state != 3 && vars->state != 4) {
        return;
    }
    if (vars->pad_kind <= 0) {
        return;
    }
    kind = weapon_pad_kind_to_item(vars->pad_kind);
    if (kind == 0x11) {
        id = 0x1B0C;
    } else {
        id = weapon_def_get(kind, 0)->pickup_class;
    }
    if (id == -1) {
        moby_delete(moby);
        return;
    }
    if (vars->spawned != 0) {
        return;
    }
    if (id == 0x2106) {
        spawned = moby_spawn(0x2106, 0x600);
    } else {
        spawned = moby_spawn(id, 0);
    }
    if (spawned != 0) {
        vu0_q lift;

        spawned->h32 = 0x40;
        spawned->b31 = 1;
        lift = vu0_const_x(0x3ECCCCCD);
        spawned->b65 = 0xA;
        spawned->flags |= 2;
        spawned->b30 = 0;
        spawned->b64 = 0;
        spawned->parent = moby;
        spawned->position = moby->position;
        spawned->position = vu0_add_z(spawned->position, lift);
        if (pickup_class_keeps_angle(id) == 0) {
            spawned->angle = -1.5707964f;
        }
        spawned->scale = spawned->cls->size * 1.2f * vars->size;
        if (spawned->cls->frames >= 2) {
            moby_set_anim(spawned, 1, 0, 0.0f);
        }
        place_beside(spawned, moby, vu0_const_x(0x3F800000), vu0_const_x(0x3A800000));
        spawned->position = vu0_add_z(spawned->position, lift);
        moby_update_bounds(spawned);
        vars->spawned = spawned;
        weapon_pad_create_display(moby);
        moby->b67 = 0;
        vars->h76 = 0x258;
        vars->size = 0;
    }
}
