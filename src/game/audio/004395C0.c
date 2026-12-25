#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct Stream {
    s32 state : 8;
    s32 id : 4;
    s32 rest : 20;
    s32 count;
} Stream;

typedef struct Voice {
    u8 pad0[0x4];
    u8 *obj;
    u8 pad8[0x8];
    u8 active;
    u8 pad11[0x6F];
} Voice;

extern Voice D_001D24C0[];
typedef struct Sound {
    u8 pad0[0x90];
    s32 banks[16];
} Sound;
extern Sound D_001D2200;
extern void sound_voice_stop(Voice *);
extern void snd_queue_command_06(s32, void *, Stream *);
extern void func_004397E0(void);

/* Counts down the matching voice of a stream, or queues its bank when none plays, then marks it queued. */
void func_004395C0(Stream *s) {
    Voice *v;
    s32 i;
    s32 found;

    if (s->state == 1) {
        found = 0;
        v = D_001D24C0;
        i = 0;
        do {
            if (v->active != 0 && *(s32 *)(v->obj + 0x1C) == s->id) {
                found = 1;
                if (s->count == 0 || --s->count == 0) {
                    sound_voice_stop(v);
                }
                break;
            }
            i++;
            v++;
        } while (i < 0x34);
        if (found == 0) {
            snd_queue_command_06(D_001D2200.banks[s->id], func_004397E0, s);
            s->state = 3;
        }
    }
    if (s->state == 2) {
        snd_queue_command_06(D_001D2200.banks[s->id], func_004397E0, s);
        s->state = 3;
    }
}
