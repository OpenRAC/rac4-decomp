/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q pos;
    vu0_q normal;
} Shadow;

extern s32 shadow_blob_count;
extern Shadow shadow_blobs[];
extern vu0_q coll_hit_normal[];
extern f32 collision_ground_height(vu0_q, s32, f32, f32, s32);
extern s32 collision_hit_material(void);

static __inline__ f32 shade(f32 gap) {
    return fmax_asm((8.0f - fabs_asm(gap)) * 0.125f, 0.25f);
}


/* Adds a shadow blob under a moby, at most 32 a frame, smaller the higher the moby is off the ground. */
void shadow_blob_add(u8 *moby, f32 size, f32 ground_z) {
    f32 height_factor;
    Shadow *shadow;
    s32 count;
    f32 height;

    if (moby[0x31] != 0 && shadow_blob_count < 32) {
        shadow_blobs[shadow_blob_count].pos = *(vu0_q *)(moby + 0x10);
        height = ground_z;
        if (height <= 0.0f) {
            height = collision_ground_height(*(vu0_q *)(moby + 0x10), 0, 0.5f, 32.0f, 0);
        }
        if (collision_hit_material() != 0) {
            count = shadow_blob_count;
            shadow = &shadow_blobs[count];
            shadow->pos = vu0_set_z(shadow->pos, vu0_float_x(height + 0.025f));
            shadow_blobs[count].normal = coll_hit_normal[0];
            height_factor = shade(vu0_lane_z(*(vu0_q *)(moby + 0x10)) - height);
            shadow_blob_count = count + 1;
            shadow->pos = vu0_set_w(shadow->pos, vu0_w_float(size * height_factor));
        }
    }
}
