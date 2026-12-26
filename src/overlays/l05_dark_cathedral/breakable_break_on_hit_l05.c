/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC];
    u8 slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x48];
    u16 kind;
    u8 padBE[2];
    vu0_q axes[3];
} Moby;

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

typedef struct {
    vu0_q direction;
    Moby *moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 kind;
    f32 damage;
    s32 f20;
    u8 pad24[0xC];
} Record;

extern HitSlot damage_queue[];
extern s32 zero_vector[2];
extern f32 D_0022298C;
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Record *);
extern void moby_delete(void *);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern f32 rand_range(f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void breakable_drop_bolts(Moby *);
extern vu0_q moby_local_to_world(void *, vu0_q, f32, f32, f32);

/* The vector (x, y, z), w kept. */
static __inline__ void set(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
}

/* Breaks an object that was hit: throws it along the hit, hurts what stands behind it and sometimes adds a cloud.
 * point is read before it is set, as on the disc: the lq $a1 in front of `moby_local_to_world`. */

void breakable_break_on_hit_l05(Moby *moby) {
    Hit *hit;

    if (moby->slot == 0xFF || (&damage_queue[0] + moby->slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = hit->damage * 12.0f;
        f32 spread = speed * 0.25f;
        vu0_q saved[2];
        vu0_q velocity;
        s32 first, second;

        speed = rand_range(speed - spread, speed + spread);
        velocity = vector_limit_length(vu0_resize_copy_in(hit->velocity, speed * 0.016666668f, saved), 0.28333336f);
        moby_get_bangle_mask(moby, &first, &second);
        moby_break_into_pieces(moby, first, velocity, 5.0f, 9.0f, 5.0f, 9.0f, 0xFF, 0xB4, 0, 0, 24.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        {
            Record record;
            vu0_q point[1];
            vu0_q vector;
            vu0_q end;
            vu0_q way;

            record.moby = moby;
            record.flags = 0x80800;
            record.direction = *(vu0_q *)zero_vector;
            record.damage = 1.0f;
            record.f20 = 1;
            way = record.direction;
            vu0_normalize_apart(&way, saved, &saved[1]);
            record.direction = way;
            record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
            record.f18 = 3;
            record.f19 = 2;
            record.kind = moby->kind;
            end = vu0_scale_xyz(moby->axes[2], vu0_float_x(moby->scale * 50.0f));
            set(&end, -vec_x(end), -vec_y(end), -vec_z(end));
            end = vu0_add_xyz(end, moby->position);
            coll_test_line(&moby->position, &end, 9, moby, &record);
            if (D_0022298C < 0.9f) {
                vector = moby_local_to_world(moby, point[0], 0.0f, 0.0f, moby->scale * 23.0f);
                point[0] = vector;
                vector = *(vu0_q *)zero_vector;
                explosion_spawn(point[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 0.8f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                              0x808080, 0x808080, 0x808080, 0, 0, 0, vector);
            }
        }
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
