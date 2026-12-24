/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xE0 - 0x21];
    vu0_q speed;
} Moby;

typedef struct {
    u8 pad00[0xA8];
    Moby *body;
    Moby *shadow;
    Moby *fB0;
    Moby *fB4;
} Menu;

extern Menu D_00327A60;
extern void func_004ED7F8(Moby *, vu0_q);
extern void func_004EDA48(Moby *);
extern void func_004EDB80(Moby *);

/* Moves the menu's objects; the first two go apart while both are there. */
void func_004EDC48(void) {
    vu0_q step = vu0_zero();

    if (D_00327A60.shadow != 0 && D_00327A60.shadow->state != 0xFE && D_00327A60.shadow->state != 0xFD) {
        step = vu0_scale_xyz(D_00327A60.body->speed, vu0_const_x(0x3ECCCCCD));
        func_004ED7F8(D_00327A60.shadow, vu0_neg_xyz(step));
    }
    func_004ED7F8(D_00327A60.body, step);
    func_004EDA48(D_00327A60.fB0);
    func_004EDB80(D_00327A60.fB4);
}
