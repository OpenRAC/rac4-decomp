#include "pal/station_object.h"
#include "pal/l01_object_callback.h"
#include "names/pal/game.h"

typedef struct StationSound {
    u8 pad00[0x10];
    u8 active;
    u8 pad11[0xB];
    StationObject *object;
} StationSound;

extern void func_L01_0045C980(void *object);
extern void func_L01_0045D7D8(void *object);
extern void *sound_from_handle(s16 index);
extern s32 sound_play_moby(s32 sound, s32 flags, void *object);

void func_L01_0045CD68(StationObject *object)
{
    StationVars *vars = object->vars;
    StationSound *sound;
    s32 active;

    func_L01_0045C980(object);
    if (vars->actor->flags != 0) {
        return;
    }
    active = 0;
    sound = sound_from_handle(vars->sound.index);
    if (sound != 0 && object == sound->object) {
        active = sound->active != 0;
    }
    if (active == 0) {
        vars->sound.value = sound_play_moby(11, 4, object);
    }
    callback_list_append(&D_L01_00222B98, func_L01_0045D7D8, object);
}
