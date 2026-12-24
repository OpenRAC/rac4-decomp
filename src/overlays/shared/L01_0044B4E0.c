/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0xD4];
    u8 *sprite;
} SpriteTable;

extern SpriteTable D_00298958;
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* The two colors of a spark. */
s32 D_002215F0[2] = {0x80805040, 0x40007EFF};

/* The second row of a moby's basis. */
static __inline__ vu0_q second_row(const vu0_q *basis) {
    return basis[1];
}

/* Throws one spark from a random place near centre, against the second row of the moby's basis. */
void func_L01_0044B4E0(Moby *moby, vu0_q centre) {
    vu0_q place;
    vu0_q speed;
    s32 i;

    for (i = 0; i < 1; i++) {
        vu0_q way;
        u8 *particle;

        func_00472798(&place, 0.0f, 0.2f);
        place = vu0_add_xyz(place, centre);
        func_00472798(&speed, 0.0f, 0.5f);
        way = vu0_add_xyz(speed, second_row(moby->basis));
        speed = vu0_scale_xyz(vu0_scale_xyz(way, vu0_const_x(0xBF800000)),
                              vu0_float_x(func_004725D8(2.4f, 15.0f) * 0.016666668f));
        particle = func_00494FC8(&place, &speed, func_00472590(7, 17), func_00472590(-2, 2),
                                 func_00472560(3) ? D_002215F0[0] : 0x7F002FFF, D_002215F0[func_00472560(2)], 0,
                                 func_004725D8(0.1875f, 0.3125f) * 210000.0f, 0.1f, 15.0f);
        if (particle != 0) {
            particle[2] = D_00298958.sprite[0];
        }
    }
}
