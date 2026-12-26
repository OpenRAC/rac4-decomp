#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Pad Pad;
struct Pad {
    u8 pad0[0x188], motors[16];
    s32 step, state, clear;
    u8 pad1[8];
    s32 prior, current;
    u8 pad2[8];
    s32 old;
    u8 pad3[0x1c];
    s32 type;
    u8 pad4[0x168];
    s32 sample;
    u8 pad5[0x200];
    u8 port, gap[3], status, lost, align[6], slot, ready, gap2[2];
    s32 last, id, extended, unused;
    void (*callback)(Pad *, u8 *, s32, void *);
    void *arg;
    u8 data[32];
};

extern s32 is_online_game, D_0021EE58;
extern Pad *first_player_pad;
extern u8 pad_first_player_disconnected_short, pad_neutral_input[];
extern s32 mtap_get_connection(s32);
extern s32 sce_pad_get_state(s32, s32);
extern void pad_process_input(Pad *, u8 *, s32);
extern s32 pad_info_mode(s32, s32, s32, s32);
extern s32 pad_set_main_mode(s32, s32, s32, s32);
extern u8 sce_pad_get_req_state(s32, s32);
extern s32 pad_info_act(s32, s32, s32, s32);
extern s32 pad_set_actuator_align(s32, s32, u8 *);
extern s32 pad_info_press_mode(s32, s32);
extern s32 sce_pad_enter_press_mode(s32, s32);
extern s32 sce_pad_read(s32, s32, void *);
extern s32 pad_set_actuators(s32, s32, u8 *);

void pad_update(Pad *p) {
    s32 a = p->port, b = p->slot, i, n;
    if (!p->port && !p->slot)
        p->status = mtap_get_connection(a);
    p->prior = p->sample;
    p->old = p->current;
    p->clear = 0;
    p->current = 0;
    p->state = sce_pad_get_state(a, b);
    if (!p->state) {
        p->step = 0;
        p->lost = 1;
    }
    if (!is_online_game && !D_0021EE58 && p == first_player_pad)
        pad_first_player_disconnected_short = 0;
    switch (p->step) {
    case 0:
        if (!is_online_game && !D_0021EE58 && p == first_player_pad)
            pad_first_player_disconnected_short = 1;
        if (p->state != 6 && p->state != 2) {
            if (p->callback)
                p->callback(p, pad_neutral_input, 32, p->arg);
            pad_process_input(p, pad_neutral_input, 32);
            p->ready = 0;
            break;
        }
        p->id = pad_info_mode(a, b, 1, 0);
        if (!p->id)
            break;
        p->extended = pad_info_mode(a, b, 2, 0);
        if (p->extended > 0)
            p->id = p->extended;
        p->last = 0;
        switch (p->id) {
        case 4:
            p->step = 40;
            break;
        case 7:
            p->step = 70;
            break;
        default:
            p->step = 99;
        }
        break;
    case 40:
        if (!pad_info_mode(a, b, 2, 0)) {
            p->step = 99;
            break;
        }
        p->step++;
        /* Fall through to the mode request. */
    case 41:
        if (pad_set_main_mode(a, b, 1, 3) == 1)
            p->step++;
        break;
    case 42:
        if (sce_pad_get_req_state(a, b) == 1)
            p->step--;
        if (!sce_pad_get_req_state(a, b))
            p->step = 0;
        break;
    case 70:
        if (!pad_info_act(a, b, -1, 0))
            p->step = 99;
        p->align[1] = 1;
        p->align[0] = 0;
        for (i = 2; i < 6; i++)
            p->align[i] = 255;
        if (pad_set_actuator_align(a, b, p->align))
            p->step++;
        break;
    case 72:
        if (!pad_info_press_mode(a, b)) {
            p->last = 0;
            p->step = 99;
        } else
            p->step = 76;
        break;
    case 76:
        if (sce_pad_enter_press_mode(a, b))
            p->step++;
        else
            p->step = 72;
        break;
    case 71:
    case 77:
        if (sce_pad_get_req_state(a, b) == 1)
            p->step--;
        if (!sce_pad_get_req_state(a, b))
            p->step++;
        break;
    case 78:
        p->step = 99;
        break;
    default:
        if (!p->ready && (p->port || p->slot))
            p->status = mtap_get_connection(p->port);
        p->ready = 1;
        if (p->state != 6 && p->state != 2)
            break;
        if (!sce_pad_read(a, b, p->data))
            break;
        p->lost = 0;
        if (!p->data[0]) {
            n = 2 * (p->data[1] & 15) + 2;
            if (n > 20)
                n = 20;
            if (p->callback)
                p->callback(p, p->data, n, p->arg);
            pad_process_input(p, p->data, n);
            p->type = p->data[1];
        }
        if (p->type > 0) {
            if (p->last && p->type != p->last) {
                p->last = 0;
                p->step = 0;
            } else if (p->type > 0)
                p->last = p->type;
        }
        pad_set_actuators(a, b, p->motors);
        p->motors[0] = 0;
        p->motors[1] = 0;
    }
}
