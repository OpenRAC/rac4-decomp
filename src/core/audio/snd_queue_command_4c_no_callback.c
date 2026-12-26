#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 f12;
    s32 f16;
    s32 f20;
    s32 f24;
} SoundCommand4cPayload;

extern void snd_queue_command(s32, s32, void *, s32, s32);

/* Queues sound command 0x4C with seven words and no callback. */
void snd_queue_command_4c_no_callback(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    SoundCommand4cPayload payload;
    payload.f0 = a0;
    payload.f4 = a1;
    payload.f8 = a2;
    payload.f12 = a3;
    payload.f16 = a4;
    payload.f20 = a5;
    payload.f24 = a6;
    snd_queue_command(0x4C, 0x1C, &payload, 0, 0);
}
