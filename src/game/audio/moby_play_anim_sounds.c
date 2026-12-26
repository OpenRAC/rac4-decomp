#include "common.h"
#include "names/game.h"

extern s32 sound_play_moby(s32 arg0, s32 arg1, void *arg2);

typedef struct AnimSound {
    u16 sound;
    u16 time;
} AnimSound;

typedef struct AnimSequence {
    u8 pad0[0x12];
    u8 sound_count;
    u8 pad13;
    AnimSound *sounds;
} AnimSequence;

typedef struct MobyClass {
    u8 pad0[0xC];
    u8 anim_count;
    u8 padD[0x48 - 0xD];
    AnimSequence *sequences[1];
} MobyClass;

/* Plays, on a moby, the sounds listed for one of its class's animations whose time (in
   sixteenths of a frame) has been reached by the given frame. */
void moby_play_anim_sounds(u8 *moby, s32 anim, u16 frame) {
    MobyClass *moby_class;
    AnimSequence *sequence;
    AnimSound *sounds;
    s32 i;

    moby_class = *(MobyClass **)(moby + 0x24);
    if (moby_class != 0 && anim < moby_class->anim_count) {
        sequence = moby_class->sequences[anim];
        if (sequence->sound_count != 0) {
            sounds = sequence->sounds;
            for (i = 0; i < sequence->sound_count && (frame << 4) >= sounds[i].time; i++) {
                sound_play_moby(sounds[i].sound, 0, moby);
            }
        }
    }
}
