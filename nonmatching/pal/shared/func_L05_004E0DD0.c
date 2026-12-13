/* cflags: -mvu0-use-vf0-vf4 */
/* PAL SCES_532.85 near miss. BYTES 68/372 (23 words differ).
 * First differing words at +0x7C, +0x84, +0x88, +0x8C.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_004E0DD0 nonmatching/pal/shared/func_L05_004E0DD0.c --diff
 */
#include "vu0.h"
typedef struct Player Player;
typedef struct {
    u8 pad[0x4c];
    int (*index)(Player *);
} Methods;
typedef struct {
    u8 pad[0x1a4];
    int flags;
} Input;
struct Player {
    u8 pad0[0x14];
    Methods *ops;
    u8 pad1[0x2655];
    u8 active;
    u8 pad2[0x892];
    Input *input;
    u8 pad3[0xc];
    int id;
};
typedef struct {
    u8 pad[0x2b8];
    Player *player;
} Link;
typedef struct {
    u8 pad0[0x270];
    s16 mode;
    u8 pad1[0x6];
    Link *link;
    u8 pad2[0x4];
    vu0_q data[14];
    u16 flags;
} State;
typedef struct {
    vu0_q pad, pos;
    u8 rest[140];
    State *s;
    u8 gap[16];
    vu0_q matrix[3];
} Obj;
extern struct {
    u8 pad[0xa8], values[4];
} D_00171DB8;
extern vu0_q D_L05_00222360;
vu0_q *D_L05_00222370 = &D_L05_00222360;
extern vu0_q D_L05_00222A50;
f32 D_L05_00222398[2] = {0, 0};
extern void func_L00_005C33C0(vu0_q *, Input *, vu0_q *, vu0_q *, vu0_q *, int, int, f32);
extern void func_L01_005668D0(vu0_q *, int);
extern void func_0043A710(int, int, int, f32, f32, f32, f32);
void func_L05_004E0DD0(Obj *o) {
    State *s = o->s;
    Player *p = s->link->player;
    u8 mode = D_00171DB8.values[p->id];
    vu0_q pos[1], x, y, v;
    vu0_q *mat;
    if (p) {
        if (p->input->flags & 4)
            s->mode ^= 1;
        if (!mode)
            s->flags |= 8;
        else
            s->flags &= ~8;
    }
    v = *D_L05_00222370;
    mat = o->matrix;
    x = mat[0];
    y = mat[1];
    *pos = vu0_rotate_resident(v, x, y, mat[2]);
    *pos = vu0_add_xyz(*pos, o->pos);
    func_L00_005C33C0(s->data, p->input, pos, &D_L05_00222A50, pos, mode, 0, 1.0f);
    if (p->active) {
        int index;
        p = s->link->player;
        index = p->ops->index(p);
        func_L01_005668D0(s->data, index);
        func_0043A710(index, 0, 0, D_L05_00222398[s->mode] * .0174532924f, .005f, .2f, 0);
    }
}
