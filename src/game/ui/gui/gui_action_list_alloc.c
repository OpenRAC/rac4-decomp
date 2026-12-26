#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 placement_new(s32, s32);
extern void *gui_manager_init(void);
extern void *gui_manager_get_heap(void *, s32);
extern s32 gui_action_list_construct(s32);
extern u8 gui_manager_short[];
/* Allocates a list of 16 events from the manager's second pool and constructs it; returns 0 on
   failure. */
s32 gui_action_list_alloc(void) {
    u8 *object = gui_manager_short;
    u8 *entry;
    u8 *table;
    s32 (*method)(void *, s32);
    s32 value;
    if (*(s32 *)(object + 4) == 0) object = gui_manager_init();
    entry = gui_manager_get_heap(object, 2);
    table = *(u8 **)entry;
    method = *(s32 (**)(void *, s32))(table + 8);
    value = method(entry, 0xC0);
    if (value != 0) return gui_action_list_construct(placement_new(0xC0, value));
    return 0;
}
