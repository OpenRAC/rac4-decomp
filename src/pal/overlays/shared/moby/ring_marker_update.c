/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x30];
    s32 link_state;
    u8 pad34[8];
    s32 linked_moby_index;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 padBE[2];
    vu0_q m[3];
    f32 angles[4];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Moby *moby;
    void *vehicle;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 index;
    u8 pad2F14[0x2FEA - 0x2F14];
    u8 f2FEA;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

typedef struct {
    u16 count;
    u16 pad2;
    u32 last;
    u32 shown;
} Hint;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern u8 D_00171E60[];
extern Hint message_records[];
extern s32 *hero_count_ptr;
extern s32 game_state;
extern Player *current_hero;
extern s32 multiplayer_match_mode;
extern s32 D_0021EEA8;
extern s32 draw_callbacks;
extern Moby *D_002214F4;
extern Player hero_list_full_pal[];

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern void message_request_once_pal(s32, s32, s32);
extern const char *text_get(s32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern void matrix_turn_half_away(vu0_q *, vu0_q, vu0_q *);
extern void ring_effect_draw_both_sides(Moby *);
extern void ring_effect_draw(Moby *);
extern void camera_look_up_reset(s32);
extern void camera_offer_look_up(s32, Moby *);
extern void func_L01_005DBEC8(s32, const char *, s32);
extern s32 func_L01_0055D7C0(Moby *, vu0_q *, f32 *, s32, s32);
extern vu0_q moby_get_gravity_direction(Moby *, s32);

/* The three rows of a turn by three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q lanes, xy;
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* The rows of a matrix turned by another one. */
static __inline__ void turn_rows(vu0_q *m, const vu0_q *by) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q a = by[0], b = by[1], c = by[2];
    s32 acc;

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Turns an object about its own z axis. */
static __inline__ void turn_z(Moby *moby, f32 angle) {
    vu0_q turn[3];
    Vec angles;

    angles.q = 0;
    angles.f[2] = angle;
    euler_rows(turn, angles.f);
    turn_rows(moby->m, turn);
}

/* The squared length of a vector's x and y. */
static __inline__ f32 squared_xy(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(saved[0]);
}

/* 1 if a player on foot stands up to 6 below an object, within 17 of it, and faces it. */
static __inline__ u8 faces(const Moby *moby, const Player *player) {
    struct {
        u8 v;
    } result;
    f32 height = vec_z(moby->pos) - vec_z(player->pos);

    result.v = 0;
    if (player->vehicle == 0 && squared_xy(vu0_sub_xyz(player->pos, moby->pos)) <= 289.0f && height >= 0.0f && height <= 6.0f) {
        const Moby *body = player->moby;

        if (angle_distance(body->angles[2], math_atan2_pal(vec_x(moby->pos) - vec_x(body->pos), vec_y(moby->pos) - vec_y(body->pos))) < 0.7853982f)
            result.v = 1;
    }
    return result.v;
}

/* Tells how often a hint was shown. */
static __inline__ s32 shown(s32 hint) {
    return message_records[hint].count;
}

/* Counts a hint as shown once more. */
static __inline__ void count_hint(s32 hint) {
    if (message_records[hint].count < 0xFFFF)
        message_records[hint].count++;
}

/* Updates a turning object that stays hidden while the object it is linked to is alive; it asks for the hint that fits when a player looks up at
 * it, and sets one of two callbacks to draw it. */
void ring_marker_update(Moby *moby) {
    Vars *pvars = moby->vars;
    Moby *target;
    s32 i, n;
    Player *player;

    if (game_state == 2)
        return;
    switch (moby->state) {
    case 0:
        moby->flags |= 0x1000;
        if (pvars->link_state == -1) {
            if (pvars->linked_moby_index == -1)
                goto show;
            target = &D_002214F4[pvars->linked_moby_index];
            if (target == 0 || target->state == 0xFE || target->state == 0xFD)
                goto show;
        }
        moby->f30 = 0xFF;
        moby->flags |= 0x41;
        moby->state = 2;
        break;
    show:
        moby_set_rgb_pal(moby, 0xC0, 0xC0, 0xC0);
        for (n = 0; n < 4; n++)
            camera_look_up_reset(n);
        if (D_0021EEA8 != 0) {
            vu0_q up;

            moby->flags |= 0x100;
            up = moby_get_gravity_direction(moby, 1);
            matrix_turn_half_away(moby->m, up, 0);
        }
        moby->state = 1;
        break;
    case 1:
        if (moby->classId == 0x323 || moby->classId == 0x19C4 || moby->classId == 0x2F6) {
            if (D_0021EEA8 != 0) {
                turn_z(moby, 0.06283186f);
            } else {
                moby->angles[2] = angle_add_pal(moby->angles[2], 0.06283186f);
            }
            if (multiplayer_match_mode == 1) {
                for (i = 0; player = &hero_list_full_pal[i], i < *hero_count_ptr; i++) {
                    if (D_00171E60[player->index]) {
                        if (!shown(0x31F) && faces(moby, player))
                            message_request_once_pal(0x29A8, 0x31F, 2);
                    } else {
                        if (!shown(0x813) && faces(moby, player)) {
                            func_L01_005DBEC8(player->f2FEA, text_get(0x3543), 0x96);
                            count_hint(0x813);
                        }
                    }
                }
            }
        }
        if (current_hero->state != 0x2B)
            camera_offer_look_up(0, moby);
        break;
    case 2:
        if (pvars->linked_moby_index == -1)
            break;
        target = &D_002214F4[pvars->linked_moby_index];
        if (target != 0 && target->state != 0xFE && target->state != 0xFD)
            break;
        moby->flags = (moby->flags | 0x1000) & 0xFFBE;
        func_L01_0055D7C0(moby, &moby->pos, moby->angles, 0, 0);
        pvars->link_state = -1;
        moby->state = 0;
        break;
    }
    if (moby->visible) {
        if (moby->classId != 0x2F6)
            callback_list_append_pal(&draw_callbacks, ring_effect_draw_both_sides, moby);
        else
            callback_list_append_pal(&draw_callbacks, ring_effect_draw, moby);
    }
}
