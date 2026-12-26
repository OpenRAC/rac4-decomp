#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
/* The list has capacity 50 and contains nonnull records at 30AC28+n*16.
 * This scan runs before selection is clamped. Its explicit index starts
 * at zero, so it does not consume the helper's negative-selection path.
 */
typedef struct Data {
    u32 unused;
    s32 id;
    s32 kind;
} Data;
typedef struct Item {
    u8 pad00[8];
    Data *data;
    u8 tail[12];
} Item;
typedef struct List {
    u8 pad00[0x34];
    Item *items;
    u8 pad38[0x18];
    s32 count;
    s32 index;
    u8 tail[0x14];
} List;
typedef struct State {
    u8 pad00[0x4C8];
    List list;
} State;
extern u8 arena_menus[];
/* Retail LUI 0022 + signed displacement F218 is address 0021F218. */
extern s32 current_challenge_index;
extern s32 gui_context_current_pal(void);
static inline s32 count(List *list)
{
    return list->count;
}
static inline Item *item(List *list, s32 index)
{
    if (index < 0) {
        index = list->index;
        if (index < 0) {
            return NULL;
        }
    }
    return (Item *)((u32)list->items + (u32)index * 24);
}
/* Returns the index of the list entry that matches the active challenge (`current_challenge_index`) and is not
   a separator, or -1. */
s32 arena_menu_find_active_entry(void)
{
    State *state = (State *)((u32)arena_menus + (u32)gui_context_current_pal() * 0x534);
    s32 target = current_challenge_index;
    s32 result = -1;
    s32 searching = 1;
    s32 i;
    if (target != -1) {
        for (i = 0; i < count(&state->list); i++) {
            if (searching) {
                Data *data = item(&state->list, i)->data;
                if (data->kind != 1 && data->id == target) {
                    result = i;
                    searching = 0;
                }
            }
        }
    }
    return result;
}
