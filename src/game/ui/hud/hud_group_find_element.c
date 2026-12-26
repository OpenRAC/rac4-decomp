/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/hud_group_find_element.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u16 f0; u16 element_count; u16 first_element; u16 f6; } HudGroup;
typedef struct { s16 f0; s16 f2; } HudElement;
typedef struct { u32 address; u32 unknown4; } HudEntry;
typedef struct {
    u8 unknown0[0x10];
    HudGroup *groups;
    HudElement *elements;
    HudEntry *table2;
    HudEntry *table1;
} HudTextureTables;

extern HudTextureTables hud_texture_tables;
u8 hud_group_lookup_failed = 0;
extern s32 hud_id_find_index(s32);

/* Looks up group id, and returns the index of its n-th element when both of its entries are loaded, else 0; a failed lookup sets `hud_group_lookup_failed`, which disables later lookups. */
s32 hud_group_find_element(s32 id, s32 n)
{
    s32 g;
    HudGroup *grp;
    HudElement *p;
    s32 idx;

    if (hud_group_lookup_failed == 0) {
        g = hud_id_find_index(id);
        hud_group_lookup_failed = (u32)g >> 31;
        grp = (HudGroup *)(g * 8 + (u32)hud_texture_tables.groups);
        if (grp->f0 == 0xFFFF || n >= grp->element_count) {
            return 0;
        }
        idx = grp->first_element + n;
        p = (HudElement *)(idx * 4 + (u32)hud_texture_tables.elements);
        if (!(hud_texture_tables.table1[p->f0].address & 0x80000000)) {
            return (hud_texture_tables.table2[p->f2].address & 0x80000000) ? 0 : idx;
        }
    }
    return 0;
}
