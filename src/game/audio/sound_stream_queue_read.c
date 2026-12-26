#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[4];
    u16 sound_id;
    u8 stream_type;
    char _p7[1];
    u8 state;
    char _p9[3];
    s16 voice_handle;
    char _pE[4];
    u16 flags;
    u8 *moby;
    u32 callback_data;
    char _p1C[0x14];
    s32 sound_def[6];
    char _p48[2];
    u16 f4A;
} SoundStreamRecord;

typedef struct {
    u32 handle;
    void *sound;
    u16 f8;
    s16 fA;
    s16 volume;
    s16 fE;
    u8 state;
    char _p11[3];
    s32 f14;
    s32 f18;
    void *moby;
    union { vu0_q q; f32 f[4]; } position;
    vu0_q offset;
    s32 f40;
    char _p44[0x10];
    s32 flags;
    char _p58[0x28];
} SoundVoice;

typedef struct {
    char _p0[0x2C0];
    SoundVoice voices[1];
} SoundSystem;

extern SoundSystem sound_system;
extern void sound_stream_find_sectors(s32, s32, s32, s32 *, s32 *, s32 *);
extern s32 sound_voice_find_free(u8 *);
extern s32 sound_voice_make_handle(s32);
extern void snd_queue_command_2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s64 arg11);
extern void sound_stream_on_queued(s32, s64);

/* Copies a position and lifts it by BY. */
static inline void raise(vu0_q *pos, vu0_q from, f32 by) {
    *pos = from;
    ((f32 *)pos)[2] += by;
}

/* Starts the stream of a sound record: picks the volume group, takes a free voice, fills it in and queues the read. */
s32 sound_stream_queue_read(s32 arg0, SoundStreamRecord *rec) {
    s32 buf[16];
    s32 start;
    s32 end;
    s32 group;
    s32 voice;
    s32 flags;
    s64 mode;
    s32 result = 0;

    sound_stream_find_sectors(arg0, rec->sound_id, rec->stream_type, &start, &end, buf);
    switch (rec->stream_type) {
    case 0:
    case 1:
    case 2:
        if (rec->moby != 0) {
            group = 8;
        } else {
            group = (rec->flags & 1) ? 6 : 7;
        }
        break;
    case 6:
        group = (rec->flags >> 2) & 1;
        break;
    case 4:
        group = 0;
        break;
    case 3:
    case 5:
    default:
        group = 2;
        break;
    }
    if (start != 0) {
        voice = (u8)sound_voice_find_free(rec->moby);
        if (voice != 0xFF) {
            flags = 0;
            rec->voice_handle = sound_voice_make_handle(voice);
            sound_system.voices[voice].sound = rec->sound_def;
            sound_system.voices[voice].f8 = rec->f4A;
            sound_system.voices[voice].fA = -1;
            sound_system.voices[voice].volume = 0x400;
            sound_system.voices[voice].moby = rec->moby;
            sound_system.voices[voice].f40 = 0;
            sound_system.voices[voice].f18 = 0;
            sound_system.voices[voice].offset = 0;
            if (rec->moby != 0) {
                raise(&sound_system.voices[voice].position.q, *(vu0_q *)(rec->moby + 0x10), 1.0f);
            } else {
                flags = 0x11;
                qzero_r(&sound_system.voices[voice].position.q);
            }
            sound_system.voices[voice].handle = 0xFFFFFFFF;
            sound_system.voices[voice].flags = flags;
            sound_system.voices[voice].state = 8;
            sound_system.voices[voice].f14 = 0;
            sound_system.voices[voice].fE = 0;
            mode = (rec->flags & 2) ? 5 : 1;
            snd_queue_command_2c(start, end, 0, 0, 0x400, 0, group, 0, 0, mode, (s32)sound_stream_on_queued, rec->callback_data);
            rec->state = 3;
            result = 1;
        }
    }
    return result;
}
