/* cflags: -O2 -G0 -fno-gcse -mno-split-addresses */
#include "pal/render_context.h"
#include "pal/object_data.h"

typedef struct {
    u8 bytes[0x80];
} PalDrawRecord;

typedef struct {
    u8 pad00[0x34];
    PalDrawParameters *parameters[4];
    u8 pad44[0x60 - 0x44];
    PalDrawRecord records[4];
} EffectDrawData;

void func_L01_0044C5B0(PalObject *object)
{
    EffectDrawData *data = (EffectDrawData *)object->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        func_004520F8(&D_00222C28, &data->records[i], 2, data->parameters[i], 1.0f);
    }
}

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x24];
    s32 enabled;
    u8 pad28[8];
    Hero *hero;
} EffectData;

extern s32 func_L00_006CE468(void *hero);
extern void func_004E9CF8(void *first, void *second, s32 flags, s32 reserved, Hero *hero, f32 scale);

void func_L01_0044BD90(PalObject *object)
{
    EffectData *data = (EffectData *)object->data;

    if (data == NULL || data->enabled == 0 || !func_L00_006CE468(data->hero)) {
        return;
    }
    func_004E9CF8(data, (u8 *)data + 0x10, 0, 1, NULL, 1.0f);
}
