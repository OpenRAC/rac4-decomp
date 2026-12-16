/* cflags: -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 14/148 (5 words differ).
 * First differing words at +0x2C, +0x74, +0x78, +0x7C.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0048CE50 nonmatching/pal/shared/func_L01_0048CE50.c --diff
 */
#include "vu0.h"
typedef struct {
    int count;
    u8 pad[12];
    vu0_q points[2];
} Path;
typedef struct {
    u8 pad[0xda0];
    vu0_q before, after, last;
} State;
void func_L01_0048CE50(State *s, Path *p, int i, f32 t, vu0_q *out) {
    vu0_q a, b;
    if (i >= p->count) {
        a = s->after;
        b = s->last;
    } else if (i == p->count - 2) {
        a = p->points[i];
        b = ((Path *)((u8 *)p + 16 * (i + 1)))->points[0];
    } else if (i == p->count - 1) {
        a = ((Path *)((u8 *)p + 16 * i))->points[0];
        b = s->after;
    } else {
        if (i < 0)
            a = s->before;
        else
            a = ((Path *)((u8 *)p + 16 * i))->points[0];
        b = ((Path *)((u8 *)p + 16 * i))->points[1];
    }
    *out = vu0_lerp_xyz(a, b, vu0_from_float(t));
}
