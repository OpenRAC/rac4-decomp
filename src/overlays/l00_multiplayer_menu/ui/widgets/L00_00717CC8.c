/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"

extern vu0_q D_003B1820[];
extern s32 mp_preview_model_classes[2];
extern s32 D_00223250[2];
extern s32 mp_preview_model_count;
extern void func_L00_00717E48(s32);
extern void func_L00_00717C68(void);
extern void func_L00_00717EC8(void);

static __inline__ vu0_q vec(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Saves the other slots' state, rebuilds the list and stores a class, value and position in the
   slot. */
void func_L00_00717CC8(s32 slot, s32 model_class, s32 value, f32 y, f32 z, f32 x) {
    s32 *pk;

    func_L00_00717E48(slot);
    func_L00_00717C68();
    mp_preview_model_count++;
    pk = &mp_preview_model_classes[slot];
    D_003B1820[slot] = vec(x, y, z);
    *pk = model_class;
    D_00223250[slot] = value;
    func_L00_00717EC8();
}
