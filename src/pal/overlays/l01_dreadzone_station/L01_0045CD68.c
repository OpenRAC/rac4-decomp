#include "pal/station_object.h"
#include "pal/l01_object_callback.h"

typedef struct StationSound {
    u8 pad00[0x10];
    u8 active;
    u8 pad11[0xB];
    StationObject *object;
} StationSound;

extern void func_L01_0045C980(void *object);
extern void func_L01_0045D7D8(void *object);
extern void *func_004546C8(s16 index);
extern s32 func_004E1F90(s32 sound, s32 flags, void *object);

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
    sound = func_004546C8(vars->sound.index);
    if (sound != 0 && object == sound->object) {
        active = sound->active != 0;
    }
    if (active == 0) {
        vars->sound.value = func_004E1F90(11, 4, object);
    }
    func_004493E8(&D_L01_00222B98, func_L01_0045D7D8, object);
}
