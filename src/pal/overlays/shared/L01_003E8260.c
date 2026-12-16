/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "ee_color.h"
extern f32 func_004725D8(f32, f32);
extern s32 *D_0021DE2C;
typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x31F0 - 0xB0];
} Entity;
extern Entity D_L01_00368F60[];
extern s32 func_0047F640(s32);
extern void func_L01_004478E8(vu0_q, vu0_q, s32, u32, f32, f32, f32, f32, f32, f32);
void func_L01_003E8260(vu0_q pos, vu0_q dir, s32 randomColor) {
    vu0_q v, origin;
    union {
        vu0_q vector;
        f32 value[4];
    } saved, root;
    f32 a = func_004725D8(1.06f, 1.085f);
    f32 b = func_004725D8(1.01f, 1.02f);
    s32 i, nearby = 0;
    Entity *p;
    for (i = 0, p = D_L01_00368F60; i < *D_0021DE2C; i++, p = &D_L01_00368F60[i]) {
        origin = vu0_from_quad(pos);
        v = vu0_sub_xyz(p->position, origin);
        root.vector = vu0_sqrt_x(&saved.vector, vu0_reduce_xyz(vu0_square(v), vu0_ones()));
        if (vu0_read_x(root.vector) < 6.f)
            nearby = 1;
    }
    if (nearby) {
        u32 color = ee_rgb(255, 128, 64) | ee_alpha(127);
        if (randomColor)
            color = func_0047F640(127);
        func_L01_004478E8(pos, dir, 25, color, 2.f, 2.f, 3.f, 1.f, a, b);
    }
}
