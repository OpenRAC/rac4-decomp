/* cflags: -ffast-math */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 sound_handle;
    u8 pad04[3];
    u8 flags;
    u8 state;
    u8 prev;
    u8 pad0A[0x0E];
    u32 unk18;
    u8 pad1C[8];
    f32 envelope;
    f32 fade_time_left;
    f32 fade_rate;
    u8 pad30[0x20];
} SoundStream;

extern SoundStream voice_streams[];

extern void func_001587E0(s32 arg0);
extern void snd_queue_command_19(s32 arg0, void *arg1, u64 arg2);
extern void func_001592D8(s32 arg0);
extern void func_00159308(s32 arg0);
extern void snd_queue_command_4f(s32 arg0, void *arg1, u64 arg2);
extern void voice_stream_free(void *arg0);
extern s32 func_0048AA30(s32 arg0, SoundStream *arg1);
extern void func_0048AC48(s32 arg0, SoundStream *arg1);
extern void sound_stream_apply_volume(s32 arg0, SoundStream *arg1);
extern void sound_stream_on_buffered(void);
extern void sound_stream_on_status(void);

/* Advances the state machine of the three sound streams: starts pending ones, applies the stop,
   pause and resume flags, updates their volume and fades out stopping ones by dt. */
void sound_stream_update_all(s32 manager, f32 dt) {
    s32 i;
    SoundStream *stream;
    f32 time_left;

    for (i = 0; i < 3; i++) {
        stream = &voice_streams[i];
        if (stream->state == 1) {
            if ((stream->flags & 8) || !func_0048AA30(manager, stream)) {
                voice_stream_free(stream);
                continue;
            }
            stream->state = 2;
        }
        if (stream->state == 2 && (stream->flags & 8)) {
            voice_stream_free(stream);
            continue;
        }
        if (stream->state == 3) {
            if (stream->flags & 8) {
                stream->state = 7;
                stream->flags &= ~8;
            } else {
                snd_queue_command_4f(stream->sound_handle, sound_stream_on_buffered, stream->unk18);
            }
        }
        if (stream->state == 4) {
            if (stream->flags & 8) {
                stream->state = 7;
                stream->flags &= ~8;
            } else if (stream->flags & 2) {
                stream->prev = stream->state;
                stream->flags &= ~2;
                stream->state = 6;
            } else if (stream->flags & 1) {
                sound_stream_apply_volume(manager, stream);
                func_0048AC48(manager, stream);
                stream->state = 5;
                stream->flags &= ~1;
            }
        }
        if (stream->state == 5) {
            if (stream->flags & 8) {
                stream->state = 7;
                stream->flags &= ~8;
            } else if (stream->flags & 2) {
                func_001592D8(stream->sound_handle);
                stream->prev = stream->state;
                stream->state = 6;
                stream->flags &= ~2;
            } else {
                sound_stream_apply_volume(manager, stream);
            }
            snd_queue_command_19(stream->sound_handle, sound_stream_on_status, stream->unk18);
        }
        if (stream->state == 7) {
            if (stream->fade_time_left > 0.0f) {
                time_left = stream->fade_time_left - dt;
                time_left = (time_left > 0.0f) ? time_left : 0.0f;
                stream->fade_time_left = time_left;
                stream->envelope = time_left * stream->fade_rate;
                sound_stream_apply_volume(manager, stream);
            } else {
                func_001587E0(stream->sound_handle);
            }
            snd_queue_command_19(stream->sound_handle, sound_stream_on_status, stream->unk18);
        }
        if (stream->state == 6) {
            if (stream->flags & 8) {
                stream->state = 7;
                stream->flags &= ~8;
            } else if (stream->flags & 4) {
                if (stream->prev == 5) {
                    func_00159308(stream->sound_handle);
                }
                stream->state = stream->prev;
                stream->flags &= ~4;
            }
        }
    }
}
