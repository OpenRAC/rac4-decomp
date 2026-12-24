/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2F10 - 0x2E24];
    s32 index;
} Player;

extern Player *D_003367B8[];
extern struct {
    u8 pad00[0x544];
    u16 nearby[10];
} D_00354630;
extern s32 func_00512748(u8 *);
extern s32 func_0053F550(Player *);
extern s32 func_00526470(void *);

/* Count players near this one: enemies that are down count once, teammates are added when one did. */
void func_00534A18(Player *self) {
    union { vu0_q q; f32 x; } sum;
    vu0_q ones = vu0_ones();
    f32 dist;
    Player *p;
    s32 i, id, found, count;

    found = 0;
    count = 0;
    for (i = 0; i < 10; i++) {
        p = D_003367B8[i];
        if (!p || p == self)
            continue;
        { vu0_q d = vu0_sub_xyz(self->position, p->position);
        sum.q = vu0_reduce_scheduled_xyz(vu0_square(d), ones); }
        dist = vu0_read_x(sum.q);
        if (func_00512748((u8 *)p) != func_00512748((u8 *)self)) {
            if (p->health <= 0.f || (id = p->state) == 0x39 || id == 0x68 || id == 0x6a || id == 0x76 ||
                id == 0x7a || id == 0x7b || id == 0x7e || id == 0x7f || id == 0x94 || id == 0x99 ||
                func_0053F550(p)) {
                if (func_00526470(p) && dist < 2.25f) {
                    D_00354630.nearby[self->index]++;
                    found = 1;
                }
            }
        } else if (func_00512748((u8 *)D_003367B8[i]) == func_00512748((u8 *)self) && dist < 6.25f)
            count++;
    }
    if (found && count > 0)
        D_00354630.nearby[self->index] += count;
}
