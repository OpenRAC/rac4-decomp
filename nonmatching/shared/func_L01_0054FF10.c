/*
 * BYTES 78/272 (35 words differ). The matrix loads are repeated inside the loop instead of being scheduled before it.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_0054FF10 nonmatching/shared/func_L01_0054FF10.c --diff
 */
#include "vu0.h"

typedef struct {
    const vu0_q *vertices;
    u32 colors;
    u32 flags;
} Polygon;

extern u8 D_00242140[];
extern s32 D_00222B98;
extern void func_0044AD28(void);
extern void func_L00_005B5040(void *);
extern void func_0044CE08(s32, vu0_q *, u32, u32, s32, s32);

/* Transform a quadrilateral and submit its four vertices. */
void func_L01_0054FF10(Polygon *polygon, const vu0_q *matrix, s32 options)
{
    vu0_q vertices[4];
    const vu0_q *source;
    vu0_q *dest;
    s32 i;

    if (D_00242140[0] == 0) {
        func_0044AD28();
    } else if (D_00222B98 != 8) {
        func_0044AD28();
        func_L00_005B5040(D_00242140);
    }

    for (i = 3; i >= 0; i--) {
    }
    source = polygon->vertices;
    dest = vertices;
    for (i = 3; i >= 0; i--) {
        __asm__(
            "lqc2 $vf6, %3\n\t"
            "lqc2 $vf5, %4\n\t"
            "lqc2 $vf4, %1\n\t"
            "lqc2 $vf3, %2\n\t"
            "lqc2 $vf2, %5\n\t"
            "vmulax.xyzw ACC, $vf4, $vf2x\n\t"
            "vmadday.xyzw ACC, $vf3, $vf2y\n\t"
            "vmaddaz.xyzw ACC, $vf6, $vf2z\n\t"
            "vmaddw.xyzw $vf1, $vf5, $vf0w\n\t"
            "sqc2 $vf1, %0"
            : "=m"(*dest)
            : "m"(matrix[0]), "m"(matrix[1]), "m"(matrix[2]), "m"(matrix[3]), "m"(*source)
            : "vf1", "vf2", "vf3", "vf4", "vf5", "vf6");
        source++;
        dest++;
    }
    func_0044CE08(4, vertices, polygon->colors, polygon->flags, options, 1);
}
