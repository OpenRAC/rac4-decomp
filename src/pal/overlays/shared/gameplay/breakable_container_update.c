/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x50];
    f32 health;
    s32 f54;
    u8 pad58[0x22];
    u16 f7A;
    u8 pad7C[0x104];
    u16 f180;
    u16 contents_flags;
    s32 content_classes[2];
    Moby *support;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 mode_flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0xC];
    u16 f74;
    u8 pad76[0x36];
    Vars *pvars;
    u8 padB0[0x30];
    vu0_q up_direction;
    vu0_q fF0;
};

typedef struct {
    u8 pad0[0x18];
    Moby *hit_moby;
} Hit;

typedef struct {
    u8 pad0[0x20];
    f32 shake_strength;
    s32 f24;
    s32 shake_duration;
    s32 f2C;
} Shake;

extern Hit D_L01_00242440;
extern Shake cameras;
extern u8 D_L01_0026B690[];
extern s32 zone_point_is_in_current_zone(vu0_q);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 moby_handle_hit(Moby *);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void container_release_contents(void *);
extern void moby_delete_pal(Moby *);
extern s32 vector_is_near(vu0_q *, vu0_q *);
extern f32 rand_range_pal(f32, f32);

static __inline__ s32 is_below(f32 a, f32 b)
{
    return a < b;
}

/* Updates a breakable container: sets it on the ground or on the moby below, breaks it into
   debris and releases its contents when health is gone, and drops it with a camera shake when
   its support disappears. */
void breakable_container_update(Moby *moby)
{
    Vars *pvars;
    s32 mask, count;
    vu0_q top, bottom;
    u16 old_mask;
    vu0_q *start, *end;
    s32 i, j;
    f32 ground;

    if (!zone_point_is_in_current_zone(moby->position)) {
        return;
    }
    pvars = moby->pvars;
    switch (moby->state) {
    case 0:
        moby->mode_flags |= 0x100;
        pvars->contents_flags = 0;
        for (i = 0; i < 2; i++) {
            if (pvars->content_classes[i] != -1) {
                pvars->contents_flags++;
            }
        }
        for (j = 0; j < 2; j++) {
            if (D_L01_0026B690[pvars->content_classes[j]] == 0xFF) {
                pvars->contents_flags = 0;
            }
        }
        ground = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
        moby->position = vu0_set_z(moby->position, vu0_float_x(ground));
        moby_get_bangle_mask(moby, &mask, &count);
        bottom = moby->position;
        top = moby->position;
        moby->f74 = mask;
        end = &bottom;
        *end = vu0_sub_z(*end, vu0_const_x(0x3F800000));
        start = &top;
        *start = vu0_add_z(*start, vu0_const_x(0x3F000000));
        if (coll_test_line(start, end, 0, moby, 0) && D_L01_00242440.hit_moby != 0) {
            pvars->contents_flags = 0;
            pvars->support = D_L01_00242440.hit_moby;
            moby->fF0 = pvars->support->position;
        }
        pvars->contents_flags |= 0x80;
        if (pvars->health <= 0.0f) {
            pvars->health = 30.0f;
        }
        if (pvars->f54 <= 0) {
            pvars->health = 30.0f;
        }
        func_00474368(moby, 1, -1);
    case 1:
        old_mask = moby->f74;
        if (moby_handle_hit(moby)) {
            pvars->f7A = pvars->f180;
        }
        if (old_mask != moby->f74 && moby->f67 == 0) {
            sound_play_moby_pal(0, 0, moby);
            moby->f67 = 17;
        }
        if (moby->f67 != 0) {
            moby->f67--;
        }
        if (pvars->health <= 0.0f) {
            vu0_q speed = moby->up_direction;

            speed = vu0_resize_at(&speed, 0.040000003f);
            moby_break_into_pieces(moby, 0xFFFF, speed, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0,
                          -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
            sound_play_moby_pal(0, 0, moby);
            container_release_contents(moby);
            moby_delete_pal(moby);
            return;
        }
        if (pvars->support != 0) {
            u8 state = pvars->support->state;

            if (state == 0xFE) {
                goto gone;
            }
            if (state == 0xFD) {
            gone:
                pvars->support = 0;
                pvars->contents_flags &= 0xFF7F;
            }
        }
        if ((pvars->support == 0 || vector_is_near(&pvars->support->position, &moby->fF0)) && (pvars->contents_flags & 0x80)) {
            return;
        }
        pvars->contents_flags &= 0xFF7F;
        ground = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);
        if ((u8)is_below(ground, vec_z(moby->position))) {
            moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3DC8B43B));
            if ((u8)is_below(vec_z(moby->position), ground)) {
                cameras.shake_strength = rand_range_pal(0.0f, 0.25f);
                cameras.shake_duration = 17;
                cameras.f2C = 0;
                moby->position = vu0_set_z(moby->position, vu0_float_x(ground));
                pvars->contents_flags |= 0x80;
            }
        }
        break;
    case 2:
        break;
    }
}
