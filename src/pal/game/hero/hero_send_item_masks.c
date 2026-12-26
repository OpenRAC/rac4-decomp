#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x1C0];
    vu0_q pos270;
    u8 pad280[0x2464];
    u8 *gadget_box;
} Hero;

typedef void (*Handler)(Hero *obj, f32 *a, f32 *b, s32 mask1, s32 mask2);

extern s32 is_online_game;
extern s32 weapon_is_owned_ntsc(u8 *a0, s32 a1);
extern s16 weapon_get_level(s32 arg0, s32 arg1);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);

/* Builds a bit mask of the items 1 to 19 the hero owns and one of those above level 0, skipping
   a few, and passes both with two hero positions to the handler of class 0x1AFC. */
void hero_send_item_masks(Hero *hero)
{
    s32 i;
    s32 owned_mask = 0;
    s32 leveled_mask = 0;
    Handler *handler;
    f32 position[3];
    f32 position_270[3];

    for (i = 1; i < 0x14; i++) {
        if (i == 0x10 || i == 0xD || i == 0xE) {
            continue;
        }
        if (is_online_game == 1 && (i == 0x12 || i == 0x13)) {
            continue;
        }
        if (weapon_is_owned_ntsc(hero->gadget_box, i)) {
            owned_mask |= 1 << i;
        }
        if (weapon_get_level((s32)hero->gadget_box, i) > 0) {
            leveled_mask |= 1 << i;
        }
    }
    if (owned_mask) {
        handler = class_vtable_get(0x1AFC, 0, 0xC);
        if (handler != NULL && *handler != NULL) {
            vec_unpack(position, hero->position);
            vec_unpack(position_270, hero->pos270);
            (*handler)(hero, position, position_270, owned_mask, leveled_mask);
        }
    }
}
