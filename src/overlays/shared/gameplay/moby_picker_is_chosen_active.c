#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_array;

typedef struct {
    s32 id;
    s32 unused;
} LevelSlot;

typedef struct {
    void *unused;
    s32 (*callback)(u8 *);
} CallbackTable;

typedef struct {
    LevelSlot slots[16];
    CallbackTable *callbacks;
    s16 mode;
    s16 selected;
} LevelData;

typedef struct {
    u8 padding[0xAC];
    LevelData *data;
} LevelObject;

/* Forwards to the second function of the chosen moby's table and returns its result; returns 0
   when there is no table or no selection. */
s32 moby_picker_is_chosen_active(LevelObject *moby)
{
    LevelData *vars = moby->data;
    CallbackTable *callbacks = vars->callbacks;
    s16 selected;

    if (callbacks == 0) {
        return 0;
    }

    selected = vars->selected;

    if (selected >= 0) {
        return callbacks->callback(
            moby_array + (vars->slots[selected].id << 8)
        );
    }

    return 0;
}
