#include "common.h"
#include "names/game.h"

typedef struct {
    u8 prefix[0x44];
    s32 kind, count;
} Config;
typedef struct {
    u8 prefix[0xAC];
    Config *config;
} Object;
typedef struct {
    u8 prefix[0x14];
    u32 flags;
    u8 unused18;
    u8 count;
} Message;

/* Adds the damage flags that match the weapon modification in the object's pvars, and adds its
   extra count with flag 0x20. */
void weapon_mod_add_damage_flags(Object *moby, Message *damage)
{
    Config *pvars = moby->config;
    switch (pvars->kind) {
    case 3:
        damage->flags |= 0x800000;
        break;
    case 7:
        damage->flags |= 0x80;
        break;
    case 8:
        damage->flags |= 0x40;
        break;
    case 6:
        damage->flags |= 0x100;
        break;
    case 5:
        damage->flags |= 0x400;
        break;
    }
    if (pvars->count > 0) {
        damage->flags |= 0x20;
        damage->count += pvars->count;
    }
}
