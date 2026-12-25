/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    vu0_q place;
    u8 pad10[0x20];
    u8 linked;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern vu0_q D_00221A20[];
/* The up direction. */
vu0_q *D_00221A30 = D_00221A20;
extern void func_L01_0047BF18(Moby *);
extern void func_L01_0047D2E0(Moby *);
extern void func_L01_0047C6B8(Moby *);
extern void func_L01_0047CD20(Moby *);
extern void growing_sheets_draw(Moby *, vu0_q);

/* Updates the object and its beam, which starts a little above it and may end a little below another place. */
void func_L01_0047D5C8(Moby *moby) {
    vu0_q lift = vu0_const_x(0x3E4CCCCD);
    Vars *vars = moby->vars;

    func_L01_0047BF18(moby);
    func_L01_0047D2E0(moby);
    func_L01_0047C6B8(moby);
    growing_sheets_draw(moby, vu0_add_xyz(moby->position, vu0_scale_xyz(*D_00221A30, lift)));
    func_L01_0047CD20(moby);
    if (vars->linked != 0) {
        growing_sheets_draw(moby, vu0_sub_xyz(vars->place, vu0_scale_xyz(*D_00221A30, lift)));
    }
}
