/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern vu0_q D_003B1820[];
extern s32 D_00223240[2];
extern s32 D_00223250[2];
extern s32 D_00223260;
extern void func_L00_00717E48(s32);
extern void func_L00_00717C68(void);
extern void func_L00_00717EC8(void);

static __inline__ vu0_q vec(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Puts a point with a kind and a value into slot i of the list, then rebuilds the list. */
void func_L00_00717CC8(s32 i, s32 kind, s32 value, f32 y, f32 z, f32 x) {
    s32 *pk;

    func_L00_00717E48(i);
    func_L00_00717C68();
    D_00223260++;
    pk = &D_00223240[i];
    D_003B1820[i] = vec(x, y, z);
    *pk = kind;
    D_00223250[i] = value;
    func_L00_00717EC8();
}
