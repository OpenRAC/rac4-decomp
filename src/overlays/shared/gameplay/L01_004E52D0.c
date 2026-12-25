#include "common.h"
#include "names/level_01.h"

extern u8 *moby_array;

typedef struct {
    s32 id;
    s32 unused;
} LevelSlot;

typedef struct {
    void *unused[3];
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

/* Forwards to the fourth function of the chosen moby's table and returns its result; returns 1
   when there is no table or no selection. */
s32 func_L01_004E52D0(LevelObject *moby)
{
    LevelData *vars = moby->data;
    CallbackTable *callbacks = vars->callbacks;
    s16 selected;

    if (callbacks == 0) {
        return 1;
    }

    selected = vars->selected;

    if (selected >= 0) {
        return callbacks->callback(
            moby_array + (vars->slots[selected].id << 8)
        );
    }

    return 1;
}
