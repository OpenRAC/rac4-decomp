/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 14/300 (12 words differ).
 * First differing words at +0x8, +0x14, +0x20, +0x44.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L41_003DFF18 nonmatching/pal/l41_battledome_tower/func_L41_003DFF18.c --diff
 */
#include "vu0.h"
typedef struct {
    u8 pad[28];
    int index;
    u8 gap[40];
    u32 mask;
} State;
typedef struct {
    u8 pad[16];
    vu0_q pos;
    u8 gap[140];
    State *state;
    u8 b[12];
    s16 type;
    u8 c[66];
} Obj;
extern Obj *D_L41_00222894;
extern u8 *func_00511CC0(int);
extern int func_L41_003E0E80(Obj *, Obj *);
extern int func_L00_006EFB80(Obj *, int);
extern void func_L41_003DFBD8(Obj *, int, vu0_q *, int, int, f32);
void func_L41_003DFF18(int id, Obj *target, Obj *self) {
    vu0_q pos;
    State *s;
    u8 *player;
    Obj *other;
    int slot;
    if (!self || self->type != 0x10C3)
        return;
    s = self->state;
    player = func_00511CC0(id);
    if (!player || !target)
        return;
    other = NULL;
    if (s->index >= 0)
        other = &D_L41_00222894[s->index];
    slot = func_L41_003E0E80(self, target);
    if (func_L00_006EFB80(self, *(int *)(player + 0x2F10)))
        return;
    if (*(int *)(player + 0x25CC) == 102 || slot == -1)
        return;
    pos = self->pos;
    pos = vu0_add_z(pos, vu0_scalar(0x3E4CCCCD));
    func_L41_003DFBD8(self, *(int *)(player + 0x2F10), &pos, other != NULL, slot,
                      *(f32 *)(*(u8 **)(player + 0x2EF0) + 0xF8));
    s->mask &= ~(1U << id);
}
