/* cflags: -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 field00;
    s32 index;
    u8 remaining[12];
} CursorContext;

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 itemA;
    s32 itemB;
    s32 itemC;
    void (*action)(s32 direction);
} CursorAction;

extern u8 D_30A490[];
extern u8 D_003D9528[];
extern s32 gui_context_current(void);

void func_004BB638(s32 decrement)
{
    s32 slot = gui_context_current();
    const CursorAction *action = (const CursorAction *)D_003D9528;
    const CursorContext *context = (const CursorContext *)D_30A490;
    u32 direction = 0xFFFFFFFFu;
    s32 selection;

    selection = context[slot].index;

    if (decrement == 0) {
        direction = 1;
    }
    {
        u32 offset = (u32)selection * sizeof(*action);
        const CursorAction *entry = (const CursorAction *)((u32)action - (0u - offset));
        entry->action((s32)direction);
    }
}
