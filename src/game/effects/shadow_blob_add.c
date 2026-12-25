/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "common.h"
#include "names/game.h"

typedef struct {
    vu0_q pos;
    vu0_q normal;
} Shadow;

extern s32 D_00221228;
extern Shadow D_00237540[];
extern vu0_q D_00239780[];
extern f32 collision_ground_height(vu0_q, s32, f32, f32, s32);
extern s32 func_00445488(void);

static __inline__ f32 shade(f32 gap) {
    return fmax_asm((8.0f - fabs_asm(gap)) * 0.125f, 0.25f);
}


/* Adds a shadow blob under a moby, at most 32 a frame, smaller the higher the moby is off the ground. */
void shadow_blob_add(u8 *moby, f32 size, f32 ground_z) {
    f32 height_factor;
    Shadow *shadow;
    s32 count;
    f32 height;

    if (moby[0x31] != 0 && D_00221228 < 32) {
        D_00237540[D_00221228].pos = *(vu0_q *)(moby + 0x10);
        height = ground_z;
        if (height <= 0.0f) {
            height = collision_ground_height(*(vu0_q *)(moby + 0x10), 0, 0.5f, 32.0f, 0);
        }
        if (func_00445488() != 0) {
            count = D_00221228;
            shadow = &D_00237540[count];
            shadow->pos = vu0_set_z(shadow->pos, vu0_float_x(height + 0.025f));
            D_00237540[count].normal = D_00239780[0];
            height_factor = shade(vu0_lane_z(*(vu0_q *)(moby + 0x10)) - height);
            D_00221228 = count + 1;
            shadow->pos = vu0_set_w(shadow->pos, vu0_w_float(size * height_factor));
        }
    }
}
