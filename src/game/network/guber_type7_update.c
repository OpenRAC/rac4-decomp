/* cflags: */
/* C from the PAL source src/pal/game/network/guber_type7_update.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 online_session_state[];
s32 D_00220DE0 = 0;
f32 guber_control_hand_over_distance = 0;
extern s32 *hero_count_ptr;
extern s32 game_frame_count;

extern s32 guber_type7_elect_client(u8 *);
extern s32 guber_type7_find_controller(u8 *, f32 *, f32 *);
extern void guber_type7_send_grant(u8 *, s32, s32, s32);
extern void guber_type7_send_release(u8 *, s32, s32);
extern void guber_type7_send_hand_over(u8 *, s32, s32, s32);

/* Per-frame update of a type-7 guber: runs its class callback and, on the deciding client, asks
   for the closest player and sends a grant, hand-over or release of control. */
void guber_type7_update(u8 *guber) {
    f32 distances[2];
    s32 closest;
    s32 ok;
    u8 *net;

    if (*(s32 *)(guber + 0x18) == 0) {
        return;
    }
    if (*(void (**)(s32))(guber + 0x20) != NULL) {
        (*(void (**)(s32))(guber + 0x20))(*(s32 *)(guber + 0x18));
    }
    if (guber[0x2C] == 0 || *(s32 *)(guber + 8) == 2) {
        return;
    }
    net = online_session_state;
    if (D_00220DE0 + 3000 >= *(s32 *)(net + 0x218)) {
        return;
    }
    if (*(s32 *)(guber + 0x44) == -1) {
        *(s32 *)(guber + 0x44) = guber_type7_elect_client(guber);
    }
    ok = 1;
    if (*hero_count_ptr >= 3) {
        s32 t = ((*(s32 *)(guber + 0x18) >> 8) ^ game_frame_count) & 0xF;
        ok = t == 0;
    }
    if (!ok) {
        return;
    }
    if (*(s32 *)(guber + 0x44) != *(s32 *)(net + 0x10)) {
        return;
    }
    if (*(s32 *)(guber + 0x30) + 3000 >= *(s32 *)(net + 0x218) && *(s32 *)(guber + 0x48) != -1) {
        return;
    }
    closest = guber_type7_find_controller(guber, &distances[0], &distances[1]);
    if (*(s32 *)(guber + 0x48) == -1) {
        if (closest != -1) {
            guber_type7_send_grant(guber, closest, guber[0x51], net[0x10]);
            *(s32 *)(guber + 0x4C) = -1;
            *(s32 *)(guber + 0x48) = closest;
            guber[0x51]++;
            return;
        }
    } else if (closest == -1) {
        guber_type7_send_release(guber, guber[0x51], net[0x10]);
        *(s32 *)(guber + 0x48) = closest;
        *(s32 *)(guber + 0x4C) = closest;
        guber[0x51]++;
        return;
    }
    if (*(s32 *)(guber + 0x48) == closest || *(s32 *)(guber + 0x48) == -1 || closest == -1) {
        return;
    }
    if (distances[1] > guber_control_hand_over_distance) {
        if (distances[0] < guber_control_hand_over_distance || distances[0] < distances[1] * 0.5f) {
            guber_type7_send_hand_over(guber, closest, guber[0x51], online_session_state[0x10]);
            *(s32 *)(guber + 0x4C) = *(s32 *)(guber + 0x48);
            *(s32 *)(guber + 0x48) = closest;
            guber[0x51]++;
        }
    }
}
