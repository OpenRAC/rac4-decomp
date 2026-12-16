/* cflags: -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 14/124 (4 words differ).
 * First differing words at +0x0, +0x4, +0x18, +0x28.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_004F5928 nonmatching/pal/l05_dark_cathedral/func_L05_004F5928.c --diff
 */
#include "vu0.h"
#include "ee_color.h"
extern u8 D_00222A28;
extern void func_L00_005B89A0(void *, vu0_q *, int, u32, int, int, f32);

void func_L05_004F5928(const vu0_q *obj) {
    vu0_q m[5];
    vu0_q v;
    m[4] = v = vu0_clear_xyz(v);
    v = vu0_set_w(v, vu0_upper((u64)0x3F00 << 48));
    vu0_store_axis(&m[3]);
    m[2] = vu0_rotate_lanes(v);
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
    m[3] = obj[1];
    func_L00_005B89A0(&D_00222A28, m, 22, ee_rgb(128, 128, 128) | ee_alpha(128), 10, 0, 0.0f);
}
