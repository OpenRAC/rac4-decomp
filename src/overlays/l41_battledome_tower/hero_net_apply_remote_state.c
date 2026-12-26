/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 f;
} Flag;

typedef struct {
    u8 pad0[0xC];
    void (*xC)(Player *);
} PVt;

typedef struct {
    u8 pad0[0x2DC];
    s16 x2DC;
} Moby;

typedef struct {
    u8 pad0[0x27B];
    u8 x27B;
} Cam;

struct Player {
    u8 pad0[0x14];
    PVt *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 x2662;
    u8 pad2663[0x266E - 0x2663];
    u8 x266E;
    u8 pad266F[0x2EF4 - 0x266F];
    Moby *vehicle;
    u8 pad2EF8[4];
    Cam *view_camera;
    u8 pad2F00[0x2F10 - 0x2F00];
    s32 player_index;
    u8 pad2F14[4];
    s32 seat_state;
    u8 pad2F1C[0x2F28 - 0x2F1C];
    u8 **net_player;
    u8 pad2F2C[0x3A78 - 0x2F2C];
    s32 x3A78;
};

extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 camera_turn_speed_setting[][10];
extern s32 match_player_stats[];
extern s32 online_session_state[];
extern s32 D_002225A0;

extern void hero_entry_queue_update(Player *);
extern void hero_respawn(Player *);
extern s32 func_0044E060(s32 unused, Player *owner, vu0_q arg, s32 pass);
extern void vehicle_exit_driver(Moby *, Player *, s32, s32);
extern void vehicle_exit_passenger(Moby *, Player *, s32, s32);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern void hero_play_sound(Player *, s32, s32);

/* Tells the player object about a position. */
static __inline__ void notify(Player *p, vu0_q v, s32 pass) {
    func_0044E060((s32)&D_002225A0, p, v, pass);
}

/* Whether the player is in state id while its camera flag is set. */
static __inline__ s32 check(Player *p, s32 id) {
    Flag r;

    r.f = 0;
    if (p->view_camera != 0 && p->view_camera->x27B != 0) {
        r.f = p->state == id;
    }
    return r.f;
}

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Applies the camera settings and any queued placement received for a remote player. */
void hero_net_apply_remote_state(Player *p) {
    f32 rot[4];
    vu0_q pos;
    u8 *info = p->net_player[1];
    u8 *net;
    u8 *event;
    u32 *pa;
    s32 i;
    s32 mode;
    s32 found;
    s32 frame;
    s32 sent;
    s32 *invert_y, *invert_x, *speeds;

    if (info == 0) {
        return;
    }
    speeds = (s32 *)(info + 0x70);
    invert_x = (s32 *)(info + 0x64);
    invert_y = (s32 *)(info + 0x58);
    for (i = 0; i < 3; i++) {
        camera_invert_pitch[i][p->player_index] = *invert_y++;
        camera_invert_yaw[i][p->player_index] = *invert_x++;
        camera_turn_speed_setting[i][p->player_index] = *speeds++;
    }
    if (match_player_stats[1] > 0 && online_session_state[0x88] + 20000 < online_session_state[0x86]
        && *(s32 *)(p->net_player[1] + 0x4C) < online_session_state[0x86] - 7200) {
        if (!(p->x3A78 & 1)) {
            p->x3A78 |= 1;
        }
        hero_entry_queue_update(p);
        return;
    }
    p->x3A78 &= ~1;
    net = (u8 *)p->net_player;
    event = net + 0x38;
    if (*(s32 *)(net + 0x14) & 2) {
        sent = *(s32 *)(net + 0xA9C);
        frame = event[3];
        if (sent >= frame || sent + 100 < frame) {
            *(u32 *)(net + 0x14) &= ~2;
            p->x266E = event[1];
            pa = (u32 *)(net + 0x3C);
            pos = join(vu0_load_pair(pa[0], pa[1]), vu0_load_pair(pa[2], 0));
            __asm__("vmove.w %0, $vf0" : "=j"(pos) : "0"(pos)); /* w = 1.0 */
            {
                f32 x = *(f32 *)(event + 0x10), y = *(f32 *)(event + 0x14), z = *(f32 *)(event + 0x18);
                rot[0] = x;
                rot[1] = y;
                rot[2] = z;
            }
            ((s32 *)rot)[3] = 0;
            if (event[0x1E]) {
                hero_respawn(p);
            }
            found = 0;
            mode = p->seat_state;
            if (mode == 5 || mode == 3) {
                if (p->vehicle != 0 && p->vehicle->x2DC == 6) {
                    notify(p, p->position, 0);
                }
                vehicle_exit_driver(p->vehicle, p, 1, 0);
                found = 1;
            } else if (mode == 6 || mode == 4) {
                vehicle_exit_passenger(p->vehicle, p, 1, 0);
                found = 1;
            }
            if (*(s16 *)(event + 0x1C) == 0x31 && check(p, 0x31)) {
                hero_teleport(p, &pos, rot, *(s16 *)(event + 0x1C), 0, event[2], 0, 1);
                p->x2662 = 1;
            } else {
                hero_teleport(p, &pos, rot, *(s16 *)(event + 0x1C), 0, event[2], 0, 1);
            }
            if (found) {
                notify(p, pos, 1);
            }
            if (event[0x1E]) {
                hero_play_sound(p, 0x1A, 0);
            }
        }
    }
    p->methods->xC(p);
}
