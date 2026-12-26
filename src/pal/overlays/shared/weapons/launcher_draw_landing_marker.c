/* cflags: -O2 -G0 -fno-gcse -mno-split-addresses */
#include "pal/render_context.h"
#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 bytes[0x80];
} PalDrawRecord;

typedef struct {
    u8 pad00[0x34];
    PalDrawParameters *parameters[4];
    u8 pad44[0x60 - 0x44];
    PalDrawRecord records[4];
} EffectDrawData;

/* Draws the four ribbons of a beam moby, one for each of its four strand records. */
void tether_beam_draw(PalObject *object)
{
    EffectDrawData *data = (EffectDrawData *)object->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        ribbon_draw(&draw_camera, &data->records[i], 2, data->parameters[i], 1.0f);
    }
}

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x24];
    s32 enabled;
    u8 pad28[8];
    Hero *hero;
} EffectData;

extern s32 hero_current_weapon_has_ammo(void *hero);
extern void weapon_landing_marker_draw(void *first, void *second, s32 flags, s32 reserved, Hero *hero, f32 scale);

/* Draws the marker where the launcher's throw will land, if there is one and the owner passes
   `hero_current_weapon_has_ammo`. */
void launcher_draw_landing_marker(PalObject *object)
{
    EffectData *data = (EffectData *)object->data;

    if (data == NULL || data->enabled == 0 || !hero_current_weapon_has_ammo(data->hero)) {
        return;
    }
    weapon_landing_marker_draw(data, (u8 *)data + 0x10, 0, 1, NULL, 1.0f);
}
