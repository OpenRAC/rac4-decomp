/* cflags: -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u64 flags;
    u8 pad38[0x98 - 0x38];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *vars;
} Moby;

typedef struct Link {
    Moby *from;
    Moby *to;
    struct Link *next;
    f32 strength;
    f32 wave;
    f32 flicker;
} Link;

typedef struct Vars {
    u8 pad0[0x264];
    Link *links;
} Vars;

typedef struct {
    s32 count;
    s32 f4[23];
} Texture;

extern s32 draw_callbacks;
extern Texture flyer_link_texture;
extern Texture flyer_link_texture_defaults;
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void func_L05_00494228(void *);
extern void flyer_link_damage_along_beam(Moby *, Moby *, vu0_q, vu0_q);

/* Moves the beams from an object to the objects it is linked with a step further, drops the ones with a missing end and draws the rest. */
void flyer_links_update(Moby *moby)
{
    Vars *vars;
    Link **place;
    Link *link;

    flyer_link_texture = flyer_link_texture_defaults;
    flyer_link_texture.count = 4;
    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    vars = moby->vars;
    if (vars == 0) {
        return;
    }
    place = &vars->links;
    link = *place;
    while (link != 0) {
        if (((link->from->flags & 0x104100000000) == 0x4100000000 && link->from->collision == 0) ||
            ((link->to->flags & 0x104100000000) == 0x4100000000 && link->to->collision == 0)) {
            *place = link->next;
            link->from = 0;
            link = *place;
        } else {
            link->strength += 0.083333336f;
            if (link->strength > 1.0f) {
                link->strength = 1.0f;
            }
            link->flicker += 0.02f;
            while (link->flicker > 1.0f) {
                link->flicker -= 1.0f;
            }
            link->wave += 0.04f;
            while (link->wave > 1.0f) {
                link->wave -= 1.0f;
            }
            flyer_link_damage_along_beam(moby, link->from, link->from->position, link->to->position);
            place = &link->next;
            link = link->next;
        }
    }
    callback_list_append_pal(&draw_callbacks, func_L05_00494228, moby);
}
