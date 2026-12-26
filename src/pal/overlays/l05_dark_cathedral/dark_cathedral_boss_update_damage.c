/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 moby_flags;
} Class;

typedef struct {
    u8 pad0[0x280];
    f32 health;         /* 0x280 */
    s32 max;            /* 0x284 */
    u8 pad288[0x1F0];
    u8 f478;            /* 0x478 */
    u8 pad479[0x29];
    u8 f4A2;            /* 0x4A2 */
    u8 pad4A3[0x99];
    s32 f53C;           /* 0x53C */
    u8 pad540[9];
    u8 variant;         /* 0x549 */
    u8 fight_started;
    u8 f54B;
    u8 pad54C[0xC];
    s32 stage;          /* 0x558 */
    s32 pieces_thrown;  /* 0x55C */
    u8 pad560[0xC];
    s32 timer;          /* 0x56C */
    s32 voice_muted;    /* 0x570 */
} DarkCathedralBossVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;          /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[3];
    Class *cls;         /* 0x24 */
    u8 pad28[0xC];
    u16 flags;          /* 0x34 */
    u8 pad36[0x1E];
    u8 anim;            /* 0x54 */
    u8 pad55[0x12];
    u8 f67;             /* 0x67 */
    u8 pad68;
    u8 mode;             /* 0x69 */
    u8 pad6A[0xA];
    u16 part_mask;           /* 0x74 */
    u8 pad76[0x22];
    s32 collision;            /* 0x98 */
    u8 pad9C[0x10];
    DarkCathedralBossVars *vars;         /* 0xAC */
    u8 padB0[0xC];
    s16 id;             /* 0xBC */
    u8 padBE[0x32];
    Vec rot;            /* 0xF0 */
} Moby;

typedef struct {
    u8 pad0[0x2E20];
    f32 health;
} Hud;

typedef struct {
    u8 pad0[0xA8];
    void *update;
} Piece;

typedef struct {
    u8 pad0[0x158];
    f32 yaw;
} Cam;

typedef struct {
    u8 pad0[0x144];
    Moby *moby;
    s32 f148;
    u8 pad14C[0x324];
} BossPieceSlot;

extern s64 dark_cathedral_boss_is_in_death_state(void *);
extern s32 route_trooper_update_has_target(void *);
extern void boss_moby_reset(void *);
extern void cannon_boss_scale_damage(void *);
extern s32 moby_handle_hit(void *);
extern void moby_update_tint(void *, s32);
extern void sound_play_moby_pal(s32, s32, void *);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern Piece *moby_spawn_debris(void *, s32, s32, s32, vu0_q, void *, vu0_q, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_006219E0(f32);
extern void func_L00_005EE5E8__pal(void *, s32, s32);
extern s32 timer_tick_pal(void *);
extern s32 rand_below_pal(s32);
extern void message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void sound_stop_moby_voices(void *, s32);
extern void moby_set_anim(void *, s32, f32, s32);
extern void func_00474368(void *, s32, s32);
extern void target_list_update(void *);
extern void frame_queue_push(void *);

extern Hud *hero_list[];
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern f32 dark_cathedral_boss_high_health_scales[];
extern f32 dark_cathedral_boss_low_health_scales[];
extern Cam view_camera_state_l05;
extern s32 D_00171CA0[];
extern s32 *hero_count_ptr;
extern BossPieceSlot view_cameras[];
extern void fading_attachment_update_pal(void);

/* The level vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[4];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    *v = vu0_set_xyz(*v, at_angle(angle, length));
}

/* A random angle from a range in degrees. */
#define random_angle(low, high)                                          \
    __extension__({                                                      \
        f32 low_ = (low), high_ = (high);                                \
        func_00472F10(low_, high_) * 0.017453292f;                       \
    })

/* A random speed per frame from a range per second. */
#define random_speed(low, high)                                          \
    __extension__({                                                      \
        f32 low_ = (low), high_ = (high);                                \
        func_00472EB8(low_, high_) * 0.020000001f;                       \
    })

static __inline__ Piece *spawn(Moby *moby, s32 id, s32 part, vu0_q pos, vu0_q rot, vu0_q vel, f32 size, f32 time) {
    vu0_q dir[1];

    dir[0] = rot;
    return moby_spawn_debris(moby, 1, id, part, pos, dir, vel, size, time, 0xFF, 0x3C, 0, 0x80, 0);
}

/* Throws one part of the model off to a side of the camera, as a piece of its own. */
#define throw_piece(moby, part)                                          \
    {                                                                    \
        vu0_q vel;                                                       \
        f32 angle, speed;                                                \
        f32 size, time;                                                  \
        Piece *piece;                                                    \
                                                                         \
        angle = func_00454328(random_angle(90.0f, 120.0f), D_0022D0C0.yaw); \
        speed = random_speed(2.0f, 4.0f);                                \
        set_level(&vel, angle, speed);                               \
        speed = random_speed(5.0f, 8.0f);                                \
        size = 90.0f;                                                    \
        time = 15.0f;                                                    \
        piece = spawn(moby, (moby)->id, part, (moby)->pos, *(vu0_q *)&(moby)->rot, \
                      vu0_set_z(vel, vu0_float_x(speed)), size, time);   \
        if (piece != 0)                                                  \
            piece->update = func_004144E0;                               \
    }

static __inline__ void show(Moby *moby) {
    moby->flags &= 0xFFBE;
    moby->flags |= moby->cls->moby_flags & 0x1000;
    moby->collision = moby->cls->collision;
}

static __inline__ void show_still(Moby *moby) {
    moby->flags &= 0xFFBE;
    moby->flags |= moby->cls->moby_flags & 0x1000;
    moby->collision = 0;
}

static __inline__ void hide(Moby *moby) {
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
}

static __inline__ s64 is_on(s32 mask) {
    return (D_00171CA0[0] & mask) != 0;
}

/* Updates the boss's health side: handles hits, throws off body parts when health falls below a
   tenth, plays its hurt voice lines, hides or shows it, and starts the death states at zero
   health. Always returns 0; vel in throw_piece is read before it is set, so only its w is left
   over. */
s32 dark_cathedral_boss_update_damage(Moby *moby) {
    DarkCathedralBossVars *vars = moby->vars;

    if (dark_cathedral_boss_is_in_death_state(moby) != 0) {
        if (vars->f478 != 0 && route_trooper_update_has_target(moby) != 0) boss_moby_reset(moby);
        return 0;
    }
    {
        s32 old_health;
        s32 take_hits;
        f32 health_fraction;
        f32 scale;
        f32 health_left;

        if (vars->variant >= 2 && vars->f53C == -1) moby->f67 = 1;
        cannon_boss_scale_damage(moby);
        take_hits = 1;
        old_health = (s32)vars->health;
        if (hero_list[0]->health <= 0.0f) {
            if (is_multiplayer != 0 || (local_play_mode == 1 && hero_list[1]->health <= 0.0f))
                take_hits = 0;
            else if (is_multiplayer != 0 || local_play_mode != 1)
                take_hits = 0;
        }
        if (take_hits) moby_handle_hit(moby);
        moby_update_tint(moby, 0);
        if (vars->health < (f32)old_health && moby->state != 3) sound_play_moby_pal(0xD, 0, moby);
        health_fraction = vars->health / (f32)vars->max;
        scale = lerp_float_pal(dark_cathedral_boss_low_health_scales[vars->variant], dark_cathedral_boss_high_health_scales[vars->variant], health_fraction);
        if (vars->pieces_thrown == 0 && health_fraction < 0.1f) {
            switch (vars->stage) {
            case 0:
                throw_piece(moby, 0xE);
                moby->part_mask &= 0xBFFF;
                break;
            case 1:
                throw_piece(moby, 0xC);
                moby->part_mask &= 0xEFFF;
                throw_piece(moby, 0xD);
                moby->part_mask &= 0xDFFF;
                break;
            case 2:
                throw_piece(moby, 6);
                moby->part_mask &= 0xFFBF;
                throw_piece(moby, 7);
                moby->part_mask &= 0xFF7F;
                break;
            case 3:
                throw_piece(moby, 0xA);
                moby->part_mask &= 0xFBFF;
                break;
            case 4:
                throw_piece(moby, 8);
                moby->part_mask &= 0xFEFF;
                throw_piece(moby, 9);
                moby->part_mask &= 0xFDFF;
                break;
            case 5:
                throw_piece(moby, 0xB);
                moby->part_mask &= 0xF7FF;
                break;
            }
            vars->pieces_thrown = 1;
        }
        if (moby->mode != 0) {
            func_L00_006219E0(scale);
            func_L00_005EE5E8__pal(moby, 0x11, -1);
        }
        health_left = vars->health / (f32)vars->max;
        if (health_left > 0.25f && moby->state != 3) {
            if (moby->mode != 0 && vars->voice_muted == 0 && vars->health > 0.0f && moby->mode == 1 &&
                timer_tick_pal(&vars->timer)) {
                vars->timer = 0x8CA;
                switch (rand_below_pal(5)) {
                case 0:
                    message_request_pal(0x2AF1, 0x445, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 1:
                    message_request_pal(0x2AF2, 0x446, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 2:
                    message_request_pal(0x2AF8, 0x44C, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 3:
                    message_request_pal(0x2AFC, 0x450, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 4:
                    message_request_pal(0x2AFE, 0x452, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                }
            }
        }
        if (vars->variant == 0) {
            if (moby->mode != 2) {
                s64 on = is_on(0x20000000);
                if (!on)
                    hide(moby);
                else if ((u8)on && vars->fight_started == 0)
                    show_still(moby);
                else if (vars->fight_started != 0)
                    show(moby);
            }
        } else if (moby->mode != 2) {
            if (vars->f54B != 0 && vars->fight_started == 0)
                hide(moby);
            else
                show(moby);
        }
        if (vars->health <= 0.0f && moby->state != 3) {
            if (moby->anim != 0xD) moby_set_anim(moby, 0xD, 0.0f, 8);
            func_00474368(moby, 0x11, -1);
            if (vars->f53C != -1) {
                if (moby->anim != 0x18) moby_set_anim(moby, 0x18, 0.0f, 5);
                func_00474368(moby, 3, -1);
                sound_play_moby_pal(7, 0, moby);
            }
        }
        if (vars->f54B == 0 || vars->fight_started != 0) func_L00_005EE5E8__pal(moby, 5, -1);
        target_list_update(moby);
        frame_queue_push(moby);
        if (moby->state >= 3) {
            s32 i;
            for (i = 0; i < *hero_count_ptr; i++) {
                BossPieceSlot *slot = &view_cameras[i];
                if (slot->moby == 0) {
                    slot->moby = moby;
                    slot->f148 = 0;
                }
            }
        }
        vars->f4A2 = 0;
    }
    return 0;
}
