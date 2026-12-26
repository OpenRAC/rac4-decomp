#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern Voice sound_voices_full[];
typedef struct Sound {
    u8 pad0[0x90];
    s32 banks[16];
} Sound;
extern Sound sound_system;
extern void sound_voice_stop(Voice *);
extern void snd_queue_command_06(s32, void *, Stream *);
extern void sound_bank_slot_unload_callback(void);

/* Counts down the matching voice of a stream, or queues its bank when none plays, then marks it queued. */
void sound_bank_slot_update_unload(Stream *s) {
    Voice *v;
    s32 i;
    s32 found;

    if (s->state == 1) {
        found = 0;
        v = sound_voices_full;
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
            snd_queue_command_06(sound_system.banks[s->id], sound_bank_slot_unload_callback, s);
            s->state = 3;
        }
    }
    if (s->state == 2) {
        snd_queue_command_06(sound_system.banks[s->id], sound_bank_slot_unload_callback, s);
        s->state = 3;
    }
}
