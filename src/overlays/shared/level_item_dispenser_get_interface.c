/* cflags: */
/* C from the PAL source src/pal/overlays/shared/level_item_dispenser_get_interface.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void level_item_dispenser_deactivate(void);
extern void level_item_dispenser_activate(void);
extern void level_item_dispenser_is_active(void);
extern void level_item_dispenser_get_progress(void);
extern void level_item_dispenser_is_complete(void);
void *level_item_dispenser_activation_interface[2] = { level_item_dispenser_deactivate, level_item_dispenser_activate };
void *level_item_dispenser_is_active_method = level_item_dispenser_is_active; /* third entry of the 0x13 table (*len = 0xC) */
void *level_item_dispenser_progress_interface[2] = { level_item_dispenser_get_progress, level_item_dispenser_is_complete };
extern u8 level_item_dispenser_interface[];

/* Returns the callback table for this id (0, 0x13 or 0x14) and stores its length in *len; 0 for any other id. */
u8 *level_item_dispenser_get_interface(s32 unused, s32 id, s32 *len)
{
    switch (id) {
    case 0:
        *len = 0x14;
        return level_item_dispenser_interface;
    case 0x13:
        *len = 0xC;
        return (u8 *)level_item_dispenser_activation_interface;
    case 0x14:
        *len = 8;
        return (u8 *)level_item_dispenser_progress_interface;
    }
    return 0;
}
