/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
} Hit;
typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;
struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB];
    u8 slot;
    u8 pad2D[0x33];
    s32 color;
    u8 pad64[4];
    f32 pulse;
    u8 pad6C[4];
    f32 scale;
};


extern s32 current_level;
extern s32 D_0021EAD8;
extern HitSlot D_0023F040[];
extern s32 D_002226A0[2];
extern s32 D_002226D0[2];

extern s32 color_pulse_step(f32 *, s32, s32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);

/* Lets the object glow while `current_level` is 14 and D_0021EAD8 is 3. When something hits it, it breaks: pieces thrown along
   the hit, an explosion, three sparks and a sound, and the object is removed. */
void glowing_breakable_update_l14(Moby *moby)
{
    Hit *hit;

    if (moby->state == 0) {
        moby->pulse = 0.0f;
        moby->state = 1;
    }
    if (current_level == 0xE && D_0021EAD8 == 3) {
        moby->color = color_pulse_step(&moby->pulse, 0xFF102010, 0xFF40C040, 0.36969435f);
    }
    if (moby->slot == 0xFF || (&D_0023F040[0] + moby->slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed;
        f32 spread;
        vu0_q direction, from, to;
        s32 first, second;

        speed = (f32)hit->damage * 4.0f;
        spread = speed * 0.25f;
        speed = rand_range_pal(speed - spread, speed + spread);
        direction = vector_limit_length(vu0_resize_at(&hit->velocity, speed * 0.020000001f), 0.34000003f);
        moby_get_bangle_mask(moby, &first, &second);
        moby_break_into_pieces(moby, first, direction, 7.0f, 12.0f, 0.0f, 0.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        explosion_spawn(moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 17.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002226D0);
        vector_random_speed_pal(&from, moby->scale * 17.0f, moby->scale * 17.0f);
        vector_random_speed_pal(&to, moby->scale * 17.0f, moby->scale * 17.0f);
        from = vu0_add_xyz(from, moby->position);
        to = vu0_add_xyz(to, moby->position);
        ribbon_moby_request_spawn(D_002226A0, &from, &to, rand_int_pal(0xF, 0x19), rand_int_pal(2, 5), 0, 0, 0, 0, 0x7F7F2000);
        vector_random_speed_pal(&from, moby->scale * 17.0f, moby->scale * 17.0f);
        vector_random_speed_pal(&to, moby->scale * 17.0f, moby->scale * 17.0f);
        from = vu0_add_xyz(from, moby->position);
        to = vu0_add_xyz(to, moby->position);
        ribbon_moby_request_spawn(D_002226A0, &from, &to, rand_int_pal(0xF, 0x19), rand_int_pal(2, 5), 0, 0, 0, 0, 0x7F7F2000);
        vector_random_speed_pal(&from, moby->scale * 17.0f, moby->scale * 17.0f);
        vector_random_speed_pal(&to, moby->scale * 17.0f, moby->scale * 17.0f);
        from = vu0_add_xyz(from, moby->position);
        to = vu0_add_xyz(to, moby->position);
        ribbon_moby_request_spawn(D_002226A0, &from, &to, rand_int_pal(0xF, 0x19), rand_int_pal(2, 5), 0, 0, 0, 0, 0x7F7F2000);
        breakable_drop_bolts(moby);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
