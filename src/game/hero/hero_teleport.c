/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

struct Hero;

typedef struct {
    u8 pad00[0x38];
    void (*reset)(struct Hero *);
    void (*set_state)(struct Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*pad_index)(struct Hero *);
} Actions;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x94];
    s32 f94;
} Follow;

typedef struct {
    u8 pad000[0x50];
    Follow *follow;
    u8 pad054[0x460 - 0x54];
    s32 f460;
    s32 f464;
    s32 f468;
    u8 pad46C[4];
} View;

typedef struct Hero {
    u8 pad0000[0x14];
    Actions *actions;
    u8 pad0018[8];
    vu0_q basis[4];
    u8 pad0060[0xA0 - 0x60];
    vu0_q position;
    f32 angle[4];
    u8 pad00C0[0xF0 - 0xC0];
    vu0_q center;
    u8 pad0100[0x280 - 0x100];
    vu0_q ground_position;
    u8 pad0290[0x2FE - 0x290];
    s16 airborne_frames;
    u8 pad0300[0x360 - 0x300];
    s32 f360;
    s32 f364;
    u8 pad0368[0x634 - 0x368];
    s32 f634;
    u8 pad0638[0x1970 - 0x638];
    u8 camera[0x40];
    f32 camera_heading;
    u8 pad19B4[0x19D0 - 0x19B4];
    s32 f19D0;
    u8 pad19D4[0x1A50 - 0x19D4];
    u16 view_flags;
    u8 pad1A52[0x1A60 - 0x1A52];
    vu0_q look_direction;
    u8 pad1A70[0x1A90 - 0x1A70];
    f32 aim_distance;
    u8 pad1A94[0x1A9C - 0x1A94];
    s32 view_pad_index;
    u8 pad1AA0[0x1AA8 - 0x1AA0];
    s32 view_player_index;
    u8 pad1AAC[0x1AFC - 0x1AAC];
    f32 camera_height;
    u8 pad1B00[4];
    s32 camera_jump_dip_over;
    u8 pad1B08[0x2030 - 0x1B08];
    u8 afterimages_a[0x150];
    u8 afterimages_b[0x170];
    Moby *item;
    u8 pad22F4[0x2314 - 0x22F4];
    s32 weapon_equip_state;
    u8 pad2318[0x25D4 - 0x2318];
    s32 state_type;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 gravity_mode;
    u8 pad265A[0x266D - 0x265A];
    u8 local;
    u8 f266E;
    u8 pad266F[0x2C7C - 0x266F];
    s32 position_history_count;
    u8 pad2C80[0x2DEC - 0x2C80];
    s32 look_target;
    u8 pad2DF0[0x2E88 - 0x2DF0];
    s32 red;
    s32 green;
    s32 blue;
    u8 pad2E94[0x2EE8 - 0x2E94];
    s32 carried_moby;
    u8 pad2EEC[4];
    Moby *body;
    s32 vehicle;
    u8 pad2EF8[4];
    View *view;
    s32 pad;
    f32 sent[3];
    s32 player;
    u8 pad2F14[0x31CD - 0x2F14];
    u8 packet_number;
} Hero;

typedef struct {
    u8 player;
    u8 f1;
    u8 cleared;
    u8 f3;
    f32 position[3];
    f32 angle[3];
    s16 state;
    u8 extra;
} Message;

typedef struct {
    u8 pad000[8];
    s32 f8;
    u8 pad00C[0x258 - 0xC];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Session;

typedef struct {
    u8 pad00[0xA8];
    u8 fA8[8];
} Options;

extern void camera_reset(s32, s32);
extern void copy_aligned(void *, const void *, s32);
extern void camera_state_reset(void *, vu0_q *, f32, f32, s32);
extern void camera_place_at_heading(void *, vu0_q *, f32, f32);
extern void moby_get_rgb(Moby *, s32 *, s32 *, s32 *);
extern s32 moby_find_light_volume(Moby *);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void afterimage_clear(u8 *);
extern void pad_clear_history(s32);
extern void camera_cut_refresh(s32);
extern void hero_remove_joint_modifiers(Hero *);
extern void hero_cancel_weapon_action(Hero *);
extern s32 func_0051ADF0(Hero *, Moby *);
extern void hero_update_ground_probe(Hero *, s32);
extern void hero_restore_current_weapon(Hero *, s32);
extern void hero_update_camera_height(Hero *);
extern void dme_send_app(s32, s32, s32, s32, s32, Message *);
extern Options game_settings;
extern Session online_session_state;
extern s32 hero_teleport_message_id[];
extern View cameras[];

/* Sets the hero's three basis rows from three Euler angles. */
static __inline__ void euler_hero(Hero *hero, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    hero->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    hero->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    hero->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Sets a moby's three basis rows from three Euler angles. */
static __inline__ void euler_moby(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Whether any of x, y or z is below 2 or above 1021. */
static __inline__ s32 is_outside(vu0_q v) {
    s32 outside = 0;

    if (vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f ||
        vec_z(v) > 1021.0f) {
        outside = 1;
    }
    return (u8)outside;
}

/* v with its x raised to at least x's x. */
static __inline__ vu0_q max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* v with its x lowered to at most x's x. */
static __inline__ vu0_q min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* v with its y raised to at least x's x. */
static __inline__ vu0_q max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* v with its y lowered to at most x's x. */
static __inline__ vu0_q min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* v with its z raised to at least x's x. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* v with its z lowered to at most x's x. */
static __inline__ vu0_q min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* The distance between two points over x, y and z. */
static __inline__ vu0_q distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q from = *b, d = vu0_sub_xyz(*a, from);
    s32 acc;

    return vu0_sqrt(vu0_sum_acc(vu0_square(d), vu0_ones(), acc), saved);
}

/* The camera record of a player index. */
static __inline__ View *view_of(s32 index) {
    return &cameras[index];
}

/* Turns a vector by a matrix into out. */
static __inline__ void rotate(vu0_q *out, vu0_q v, const vu0_q *m) {
    *out = vu0_turn4(v, m);
}

/* Sets out to an offset turned into the hero's axes and added to his position. */
static __inline__ void place_point(const Hero *hero, const vu0_q *basis, vu0_q *out, vu0_q offset) {
    vu0_q turned[1];

    *out = offset;
    rotate(&turned[0], *out, basis);
    *out = turned[0];
    *out = vu0_add_xyz(*out, hero->position);
}

/* Puts the hero at a place with a rotation. The place is held inside 2 to 1021 on each axis; then the matrices, the
 * trails, the camera and the movement start again from there, and a hero of this machine tells the other players. */
void hero_teleport(Hero *hero, vu0_q *position, vu0_q *rotation, s32 state, s32 reset_camera, s32 clear_pad, s32 extra,
                   s32 drop) {
    f32 kept;
    Moby *item;
    vu0_q point, xy;
    vu0_q *basis;

    if (drop != 0 && hero->local != 0 && hero->carried_moby != 0) {
        hero_restore_current_weapon(hero, 1);
    }
    if (clear_pad != 0) {
        pad_clear_history(hero->pad);
    }
    if (hero->vehicle != 0) {
        moby_find_light_volume(hero->body);
        if (hero->local != 0) {
            camera_cut_refresh(hero->actions->pad_index(hero));
        }
        return;
    }
    if (is_outside(*position)) {
        *position = max_x(*position, vu0_const_x(0x40000000));
        *position = min_x(*position, vu0_const_x(0x447F4000));
        *position = max_y(*position, vu0_const_x(0x40000000));
        *position = min_y(*position, vu0_const_x(0x447F4000));
        *position = max_z(*position, vu0_const_x(0x40000000));
        *position = min_z(*position, vu0_const_x(0x447F4000));
    }
    hero->position_history_count = 0;
    hero->position = *position;
    hero->body->position = *position;
    *(vu0_q *)hero->angle = *rotation;
    euler_hero(hero, hero->angle);
    vu0_store_axis3(hero->basis);
    euler_moby(hero->body, hero->angle);
    hero->look_direction = hero->basis[0];
    hero->camera_heading = hero->angle[2];
    hero->f19D0 = 0;
    if (vu0_lane_z(hero->basis[2]) < 0.866f) {
        hero->gravity_mode = 1;
    }
    xy = vu0_pair_const_q(0, 0);
    place_point(hero, hero->basis, &hero->center, vu0_join(xy, vu0_pair_const_q(0x3F333333, 0)));
    hero->actions->reset(hero);
    afterimage_clear(hero->afterimages_a);
    afterimage_clear(hero->afterimages_b);
    hero->f364 &= ~1;
    hero->f360 = 0;
    hero->airborne_frames = 1;
    hero->f364 &= ~2;
    hero->look_target = 0;
    hero_cancel_weapon_action(hero);
    hero_remove_joint_modifiers(hero);
    if (state != -1) {
        hero->actions->set_state(hero, state, 1, 1, 1);
    }
    item = 0;
    if (hero->weapon_equip_state == 2) {
        item = hero->item;
    }
    if (func_0051ADF0(hero, item) != 0) {
        moby_set_anim_frame(item, 1, 0.0f);
    }
    if (hero->state_type == 0x11) {
        if (hero->local != 0) {
            view_of(hero->actions->pad_index(hero))->f460 = 1;
        }
    } else if (hero->local != 0) {
        view_of(hero->actions->pad_index(hero))->f460 = 0;
    }
    hero_update_ground_probe(hero, 1);
    if (vu0_read_x(distance(&hero->position, &hero->ground_position)) < 1.0f) {
        hero->position = hero->ground_position;
    }
    kept = hero->aim_distance;
    basis = hero->basis;
    if (game_settings.fA8[hero->player] == 1) {
        hero->camera_height = 2.0f;
    } else {
        hero->camera_height = 1.15f;
    }
    point = vu0_resize_at(&basis[2], hero->camera_height);
    point = vu0_add_xyz(point, hero->position);
    camera_state_reset(hero->camera, &point, hero->angle[2], 0.0f, hero->f634);
    if (hero->local != 0) {
        hero->view_pad_index = hero->actions->pad_index(hero);
    } else {
        hero->view_pad_index = 0;
    }
    hero->camera_jump_dip_over = 0;
    hero->view_player_index = hero->player;
    if (((f32 *)hero->basis)[10] > 0.99f) {
        hero->view_flags |= 2;
    } else {
        hero->view_flags &= ~2;
    }
    camera_place_at_heading(hero->camera, &point, hero->angle[2], 0.0f);
    hero_update_camera_height(hero);
    hero->view->f468 = 1;
    hero->aim_distance = kept;
    if (reset_camera != 0 && hero->local != 0) {
        camera_reset(hero->view->follow->f94, 1);
    }
    moby_find_light_volume(hero->body);
    moby_get_rgb(hero->body, &hero->red, &hero->green, &hero->blue);
    if (hero->local != 0) {
        Message message;
        vu0_q place;

        message.player = hero->player;
        copy_aligned(message.position, position, 12);
        copy_aligned(message.angle, rotation, 12);
        message.cleared = clear_pad;
        message.state = state;
        message.extra = extra;
        message.f1 = hero->f266E;
        message.f3 = hero->packet_number;
        if (online_session_state.f258 == 0) {
            dme_send_app(online_session_state.f7F8 | 0x40, online_session_state.f8, -1, hero_teleport_message_id[0], 0x20, &message);
        }
        place = hero->position;
        hero->sent[0] = vec_x(place);
        hero->sent[1] = vec_y(place);
        hero->sent[2] = vec_z(place);
        camera_cut_refresh(hero->actions->pad_index(hero));
    }
}
