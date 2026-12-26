/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0xD81C]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x74]; StreamChannel channel[3]; } StreamState;
extern u8 music_state_short[];
extern u8 disc_file_table_short[];
extern int snd_queue_command_2c(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void music_transition_start_callback(int, long);

/* Starts transition piece `index` on its own channel, leading into music track `track`; returns
   0 if that channel is busy or the piece has no disc location. */
int music_start_transition(int track, int index, int mode, int volume)
{
    StreamState *stream = (StreamState *)music_state_short;
    SoundTable *toc;
    long sector;
    int offset;
    if (stream->channel[2].handle == 0) {
        toc = (SoundTable *)disc_file_table_short;
        offset = toc->entries[index].offset;
        if (offset) {
            stream->channel[2].flags = mode;
            stream->channel[2].handle = 0xffffffffU;
            stream->channel[2].track = track;
            stream->channel[2].poll_interval = 10;
            stream->channel[2].sample_rate = 48000;
            stream->channel[2].state = 1;
            stream->channel[2].crossfade = 1;
            stream->channel[2].volume = volume;
            sector = offset + toc->base;
            snd_queue_command_2c(sector, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          music_transition_start_callback, (unsigned int)&stream->channel[2]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
