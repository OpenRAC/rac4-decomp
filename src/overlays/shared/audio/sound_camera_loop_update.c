#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u8 playing;
    u8 pad11[0x20 - 0x11];
    u128 position;
    u8 pad30[0x40 - 0x30];
    void *owner;
} SoundInstance;

typedef struct {
    s32 sound_index;
    s32 sound_handle;
} SoundLoopVars;

typedef struct {
    u8 pad0[8];
    SoundLoopVars *vars;
} SoundLoopEmitter;

extern SoundInstance *func_L00_005BD3C0(s16);
extern void func_L00_0066CD78(s32);
extern s32 sound_def_play_level(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u128 camera_position_l00_menu[];
extern s32 D_0022CEE0[];

/* Keeps a moby's looping sound placed at the camera: starts it while a global sound switch is on
   and stops it when the switch is off. */
void sound_camera_loop_update(SoundLoopEmitter *self) {
    SoundLoopVars *pvars = self->vars;
    SoundInstance *sound;
    s32 playing;

    if (func_L00_005BD3C0(pvars->sound_handle) != NULL) {
        u128 *camera_position_ptr = camera_position_l00_menu;
        sound = func_L00_005BD3C0(pvars->sound_handle);
        if (sound != NULL) {
            sound->position = *camera_position_ptr;
        }
    }
    playing = 0;
    sound = func_L00_005BD3C0(pvars->sound_handle);
    if (sound != NULL && self == sound->owner) {
        playing = sound->playing != 0;
    }
    if (D_0022CEE0[0] != 0) {
        if (!playing) {
            pvars->sound_handle = sound_def_play_level(pvars->sound_index, 0x15, (s32)self, 0x400);
        }
    } else if (playing) {
        func_L00_0066CD78(pvars->sound_handle);
        pvars->sound_handle = -1;
    }
}
