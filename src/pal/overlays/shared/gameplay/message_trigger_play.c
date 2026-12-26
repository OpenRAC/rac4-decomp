#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x60];
    s32 unk60[4];
    u8 pad70[0x91 - 0x70];
    u8 request_mode;
    u8 pad92[0x96 - 0x92];
    u8 play_count;
} MessageTriggerPvars;

typedef struct {
    u8 pad0[0xAC];
    MessageTriggerPvars *pvars;
} Moby;

extern s32 message_request(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
extern s32 message_request_once(s16 a, s16 b, s32 c);
extern s32 message_request_after_count(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
extern s32 message_is_pending(s16 id);
extern void message_cancel(s16 a, s32 b);

/* Requests message id in the way chosen by pvar+0x91; on success bumps the play count and
   notifies the four linked entries. Returns 1 when a request was made. */
s32 message_trigger_play(Moby *moby, s32 id, s32 message_arg) {
    MessageTriggerPvars *pvars;
    s32 started;
    s32 played;
    s32 i;

    if (id == -1) {
        return 0;
    }
    pvars = moby->pvars;
    started = 0;
    played = 0;
    switch (pvars->request_mode) {
        case 0:
            if (message_request(id, message_arg, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f)) {
                played = 1;
            }
            started = 1;
            break;
        case 1:
            message_request_once(id, message_arg, 2);
            if (message_is_pending(id)) {
                played = 1;
            }
            started = 1;
            break;
        case 2:
            message_request_after_count(id, message_arg, 1, 2);
            if (message_is_pending(id)) {
                played = 1;
            }
            started = 1;
            break;
    }
    if (played) {
        pvars->play_count++;
        for (i = 0; i < 4; i++) {
            if (pvars->unk60[i] != -1) {
                message_cancel(pvars->unk60[i], 0);
            }
        }
    }
    return started;
}
