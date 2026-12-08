/* cflags: -mvu0-use-vf0-vf2 */
/* MATCH (136 bytes, masked).
 * The level 01 call and global targets agree. The two GP-relative globals
 * differ in the catalogue's other 12 copies and need placement-specific
 * bindings.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_0063ABC0 nonmatching/shared/func_L01_0063ABC0.c --diff
 */
#include "vu0.h"

extern void *func_00510BE8(s32);
extern void func_00478568(void *, void *, s32, vu0_q *);
s32 D_002202CC = 0;
extern s32 D_0021E824;

/* Add the selected object's offset to a vector when that offset is enabled. */
void func_L01_0063ABC0(vu0_q *out, const vu0_q *position, s32 joint, u8 *player)
{
    vu0_q offset;

    if (player == NULL)
        player = func_00510BE8(0);
    if (D_002202CC != 0) {
        if (D_0021E824 != 1) {
            vu0_q vec;
            func_00478568(*(void **)(player + 0x2EF0), (void *)D_002202CC, joint, &offset);
            vec = *position;
            __asm__("vadd.xyz %0, %0, %1" : "+j"(vec) : "j"(offset));
            *out = vec;
        }
    } else {
        *out = *position;
    }
}
