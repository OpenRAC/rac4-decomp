/* cflags: -mvu0-use-vf0-vf5 */
/* NTSC-U: SIZE ours 212 / disc 200.
 * The transform loop has extra VU loads and global-address setup.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_003CD200 nonmatching/shared/func_L01_003CD200.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q basis[4];
    u8 pad40[0x40];
} Type1;

extern u8 *D_00220B70;
extern vu0_q *D_00220BA8;
extern s32 D_00390250[];
extern u8 *D_00222C18;
extern Type1 *D_00222DA0;
extern vu0_q *D_00222B10;
extern void func_0044DAB0(vu0_q **, s32);

/* Transforms four vectors with the basis selected by the indexed object. */
void func_L01_003CD200(s32 index)
{
    u8 *state = *(u8 **)(D_00220B70 + 0xAC);
    s32 slot = *(s32 *)(state + 0x54);
    s32 *remap = *(s32 **)(D_00222C18 + slot * 0x30 + 0x40);
    Type1 *transform = &D_00222DA0[remap[D_00390250[index]]];
    vu0_q result;
    s32 i;

    for (i = 0; i < 4; ++i) {
        __asm__("vmulax.xyzw ACC, %1, %5x\n\t"
                "vmadday.xyzw ACC, %2, %5y\n\t"
                "vmaddaz.xyzw ACC, %3, %5z\n\t"
                "vmaddw.xyzw %0, %4, vf0w"
                : "=j"(result)
                : "j"(transform->basis[0]), "j"(transform->basis[1]),
                  "j"(transform->basis[2]), "j"(transform->basis[3]),
                  "j"(D_00220BA8[i]));
        D_00222B10[i] = result;
    }
    func_0044DAB0(&D_00222B10, 1);
}
