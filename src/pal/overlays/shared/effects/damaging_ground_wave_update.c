/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[2];
    u16 age_frames;
    u8 pad6C[2];
    s16 sound_handle;
    u8 pad70[0x50];
    vu0_q forward_axis;
} Type1;

extern vu0_q collision_hit_point;
extern s32 moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void *moby_2609_spawn(void *, vu0_q);
extern void sound_stop_handle(s32);
extern void moby_delete_pal(void *);

/* Lets a wave run along the ground for three seconds, hurting what it meets, until there is no ground under it. */
void damaging_ground_wave_update(Type1 *self) {
    if (++self->age_frames >= 0x97) {
        sound_stop_handle(self->sound_handle);
        moby_delete_pal(self);
        return;
    }
    moby_damage_sphere(self, self->position, 1, 0, 0.7f, self->f67, 1.0f, 1, 0);
    if ((self->age_frames & 3) == 0) {
        vu0_q from = self->position;
        vu0_q to = self->position;

        from = vu0_add_z(from, vu0_const_x(0x40400000));
        to = vu0_sub_z(to, vu0_const_x(0x40400000));
        if (coll_test_line(&from, &to, 2, NULL, NULL) == 0) {
            sound_stop_handle(self->sound_handle);
            moby_delete_pal(self);
            return;
        }
        moby_2609_spawn(self, collision_hit_point);
        self->position = collision_hit_point;
    }
    self->position = vu0_add_xyz(self->position, vu0_scale_xyz(self->forward_axis, vu0_const_x(0x3F000001)));
}
