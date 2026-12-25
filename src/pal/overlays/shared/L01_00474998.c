/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x47];
    u8 f67;
    u8 pad68[2];
    u16 f6A;
    u8 pad6C[2];
    s16 f6E;
    u8 pad70[0x50];
    vu0_q fC0;
} Type1;

extern vu0_q D_00239860;
extern s32 func_00474BB0(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, void *);
extern void *func_L01_00474E50(void *, vu0_q);
extern void func_004E2A48(s32);
extern void func_0046C6B0(void *);

/* Lets a wave run along the ground for three seconds, hurting what it meets, until there is no ground under it. */
void func_L01_00474998(Type1 *self) {
    if (++self->f6A >= 0x97) {
        func_004E2A48(self->f6E);
        func_0046C6B0(self);
        return;
    }
    func_00474BB0(self, self->f10, 1, 0, 0.7f, self->f67, 1.0f, 1, 0);
    if ((self->f6A & 3) == 0) {
        vu0_q from = self->f10;
        vu0_q to = self->f10;

        from = vu0_add_z(from, vu0_const_x(0x40400000));
        to = vu0_sub_z(to, vu0_const_x(0x40400000));
        if (func_004416B0(&from, &to, 2, NULL, NULL) == 0) {
            func_004E2A48(self->f6E);
            func_0046C6B0(self);
            return;
        }
        func_L01_00474E50(self, D_00239860);
        self->f10 = D_00239860;
    }
    self->f10 = vu0_add_xyz(self->f10, vu0_scale_xyz(self->fC0, vu0_const_x(0x3F000001)));
}
