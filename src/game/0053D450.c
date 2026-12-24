/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x1C - 0xC];
} Request;

typedef struct {
    u8 pad[0x34];
    u8 pad34[8];
    void (*set_state)(u8 *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*get_id)(u8 *);
} Methods;

extern s32 D_0021DDB8;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern Request D_003D7D88[];
extern s32 D_0021FD20;
extern void func_00496E78(s32, s32, s32);

static __inline__ s32 eq(s32 a, s32 b) {
    return a == b;
}

static __inline__ s64 is_state(u8 *player, s32 state) {
    s64 r = 0;
    u8 *camera = *(u8 **)(player + 0x2EFC);
    if (camera != 0 && camera[0x27B] != 0)
        r = eq(*(s32 *)(player + 0x25CC), state);
    return r;
}

/* Takes the driver out of the vehicle's seat and restores his state and camera. */
void func_0053D450(u8 *vehicle, u8 *player, s32 clear_flag, s32 swap) {
    u8 saved = player[0x2662];

    *(s32 *)(vehicle + 0x2B8) = 0;
    *(u8 **)(vehicle + 0x328) = 0;
    if (player != 0) {
        if (*(s32 *)(vehicle + 0x2D8) & 0x4800000)
            *(u16 *)(*(u8 **)(player + 0x2EF0) + 0x34) &= 0xF7FF;
        *(s32 *)(player + 0x2F4C) = *(s32 *)(vehicle + 0x2B0);
        *(s32 *)(player + 0x2F50) = D_0021DDB8;
        *(s32 *)(player + 0x3E8) = 0x3C;
        *(s32 *)(player + 0x2EF4) = 0;
        *(s32 *)(player + 0x2F18) = 0;
        *(s32 *)(player + 0xB0) = 0;
        *(s32 *)(player + 0xB4) = 0;
        if (swap != 0) {
            *(u8 **)(vehicle + 0x328) = player;
            player[0x2662] = 1;
        } else if (!(is_state(player, 0x31) & 0xFF)) {
            (*(Methods **)(player + 0x14))->set_state(player, 0, 1, 0, 1);
            if (clear_flag != 0)
                player[0x2662] = 0;
            else
                player[0x2662] = saved;
        }
        vehicle[0x2FC] = 0;
        if (++*(s16 *)(vehicle + 0x2E6) >= 4)
            *(s16 *)(vehicle + 0x2E6) = 0;
        D_003D7D88[*(s32 *)(player + 0x2F10)].w0 = 5;
        D_003D7D88[*(s32 *)(player + 0x2F10)].w8 = 15;
        if (player[0x266D] != 0) {
            func_00496E78((*(Methods **)(player + 0x14))->get_id(player), 1, 1);
            if (D_0021EDD4 == 0 && D_0021EDD8 == 1)
                func_00496E78((*(Methods **)(player + 0x14))->get_id(player), 8, 1);
            if (*(s32 *)(player + 0x25CC) != 0x71) {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&D_0021FD20, *(f32 *)(player + 0x1AFC));
                vu0_q pos = *(vu0_q *)(player + 0xA0);
                *(vu0_q *)(player + 0x1950) = vu0_add_xyz(pos, step);
            }
        }
    }
    if (*(u8 **)(vehicle + 0x2BC) != 0) {
        *(s32 *)(*(u8 **)(vehicle + 0x2B0) + 0xB8) = *(s32 *)(*(u8 **)(vehicle + 0x2BC) + 0x2EF0);
    } else {
        (*(u8 **)(vehicle + 0x2B0))[0xBE] &= 0xF7;
        (*(u8 **)(vehicle + 0x2B0))[0xBE] &= 0xEF;
        *(s32 *)(*(u8 **)(vehicle + 0x2B0) + 0xB8) = 0;
    }
}
