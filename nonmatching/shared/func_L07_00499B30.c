/* cflags: -mvu0-use-vf0-vf2 */
/* SIZE ours 228 / disc 256. Different outgoing argument, vector save, and global address codegen; the initializer's small-data binding needs review.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L07_00499B30 nonmatching/shared/func_L07_00499B30.c --diff
 */
#include "vu0.h"

extern u8 D_00221CE0[];
extern void func_L07_0053ECC0(u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32, s32, u8 *);
extern void func_004DFF28(s32 *, u8 *, s32);
extern void func_L07_0053EFC0(u8 *, u8 *, s32);
extern void func_L01_00599C28(u8 *, vu0_q, const vu0_q *, const vu0_q *);
extern void func_L07_00499C30(u8 *);

void func_L07_00499B30(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    vu0_q old[2];
    vu0_q delta, prior;

    if (p == NULL) {
        return;
    }
    old[0] = *(vu0_q *)(object + 0xF0);
    old[1] = *(vu0_q *)(object + 0x10);
    if (object[0x20] == 0) {
        func_L07_0053ECC0(object, p + 0x50, 0, 0, 0, 0, 0, 0, 0, 0, D_00221CE0);
        object[0x20] = 1;
        *(s32 *)(p + 0x44) = -1;
    }
    func_004DFF28((s32 *)(p + 0x44), object, 0);
    func_L07_0053EFC0(object, p + 0x50, 0);
    delta = *(vu0_q *)(object + 0x10);
    prior = old[1];
    __asm__("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(prior));
    func_L01_00599C28(p + 0x120, delta, old, (const vu0_q *)(object + 0xF0));
    func_L07_00499C30(object);
}
