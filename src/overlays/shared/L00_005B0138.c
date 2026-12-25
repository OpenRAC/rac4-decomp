/* cflags: @divpad -G16 -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position; /* w is the size */
    vu0_q normal;
} Mark;

typedef struct {
    vu0_q *corners;
    s32 *colors;
    void *tex;
} Quad;

extern s32 D_00222208;
extern Quad D_00222250;
extern u8 D_004B1210[];
extern vu0_q D_004C4930[];
extern Mark D_0023C940[];

extern void func_0044D538(void *context, s32 texture);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *context, s32 flags);

static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The three lanes of a vector times the w lane of another. */
static __inline__ vu0_q vu0_scale_w(vu0_q v, vu0_q w) {
    __asm__("vmulw.xyz %0, %0, %1w" : "+j"(v) : "j"(w));
    return v;
}

static __inline__ void set_color(s32 color) {
    D_00222250.colors[0] = color;
    D_00222250.colors[1] = color;
    D_00222250.colors[2] = color;
    D_00222250.colors[3] = color;
}

/* A copy of a vector that is read by its address. */
static __inline__ vu0_q copy_of(const vu0_q *v) {
    return *v;
}

/* Draws the marks as flat squares that face along their normals. */
void func_L00_005B0138(void) {
    s32 i, j;
    vu0_q *corners;

    if (D_00222208 != 0) {
        func_0044D538(&D_00222250, 0);
        func_0044D2B8(&D_00222250, 2, 2, 1);
        func_00453718(D_00222250.tex, entry(D_004B1210, 3), 0x20);
        corners = D_004C4930;
        set_color(0x40808080);
        for (i = 0; i < D_00222208; i++) {
            vu0_q normal = (&D_0023C940[0].normal)[i * 2];
            vu0_q mark, position, zero;

            vu0_normalize(&normal);
            mark = (&D_0023C940[0].position)[i * 2];
            position = copy_of(&mark);
            zero = vu0_const_x(0);
            for (j = 0; j < 4; j++) {
                vu0_q corner = vu0_set_z(corners[j], zero);

                D_00222250.corners[j] = vu0_add_xyz(position, vu0_scale_w(vu0_cross_xyz(normal, corner, normal), mark));
            }
            func_0044DAB0(&D_00222250, 1);
        }
    }
}
