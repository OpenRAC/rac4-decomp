#include "common.h"
#include "names/game.h"

extern char *sound_from_handle(int);
/* Writes the stream's volume (gain times envelope in 1/1024 units, at most 1024) into its
   playing sound. */
void sound_stream_apply_volume(void *unused, char *stream)
{
    int volume = (int)(*(float *)(stream + 0x20) * *(float *)(stream + 0x24) * 1024.0f);
    char *sound;
    if (volume > 1024)
        volume = 1024;
    sound = sound_from_handle(*(short *)(stream + 0xC));
    if (sound)
        *(short *)(sound + 0xC) = volume;
}
