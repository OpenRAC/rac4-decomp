#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 unused;
    u8 *state;
} Manager;
typedef struct {
    u8 prefix[0x10];
    u32 handle;
} Object;
extern Manager gui_manager[];
extern Manager *gui_manager_init(void);
extern s32 gui_page_has_element(void *, u32);
static inline Manager *manager(void)
{
    if (gui_manager->state)
        return gui_manager;
    return gui_manager_init();
}
/* Returns whether the current GUI page holds an element with the object's id at +0x10. */
s32 gui_object_element_exists(Object *object)
{
    u8 *state = manager()->state;
    void *table = NULL;
    if (state)
        table = *(void **)((u32)state + ((u32) * (s32 *)(state + 0x14) << 2));
    return gui_page_has_element(table, object->handle);
}
