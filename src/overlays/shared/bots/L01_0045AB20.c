/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xBC];
    s16 xBC;
} Moby;

extern void sound_play_moby(s32, s32, Moby *);
extern vu0_q func_L01_0045B2F8(Moby *);
extern void func_L01_0045AD58(Moby *, s32, vu0_q, vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern void func_L01_0045AC80(Moby *, vu0_q, vu0_q);

/* Draws the three beams of a moby's effect from its computed frame. */
void func_L01_0045AB20(Moby *m) {
    vu0_q mat[4];
    vu0_q pos[1];
    vu0_q aim[1];

    if (m->xBC == 0x26D1 || m->xBC == 0x26D7) {
        sound_play_moby(0x11, 0, m);
    }
    if (m->xBC == 0x26CF || m->xBC == 0x26D3) {
        sound_play_moby(0x10, 0, m);
    } else {
        sound_play_moby(7, 0, m);
    }
    func_L01_0045AD58(m, 3, func_L01_0045B2F8(m), pos, aim, mat, 0.52359879f, 0.52359879f);
    func_L01_0045AC80(m, vu0_add_xyz(pos[0], vu0_scale_xyz(mat[0], vu0_const_x(0xBDF5C28F))), aim[0]);
    pos[0] = vu0_add_xyz(pos[0], vu0_scale_xyz(mat[0], vu0_const_x(0x3DF5C28F)));
    func_L01_0045AC80(m, vu0_add_xyz(pos[0], vu0_scale_xyz(mat[2], vu0_const_x(0xBE23D70A))), aim[0]);
    func_L01_0045AC80(m, vu0_add_xyz(pos[0], vu0_scale_xyz(mat[2], vu0_const_x(0x3E23D70A))), aim[0]);
}
