/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L08_00676190.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/level_08.h"

typedef struct {
    u8 pad0[0xBC];
    s16 oclass;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct {
    s32 f0;
    void (*early_update)(Moby *);
    s32 f8;
    s32 (*fC)(Moby *);
} GroupHandler;

extern s32 moby_group_max;
extern Moby *moby_list_l08;
extern s16 *moby_group_lists_l08[];

/* Runs the handler of each moby of a group list until the list end mark */
void func_L08_006710E8(s32 group)
{
    s16 *p;
    Moby *moby;
    GroupHandler *h;

    if (group == -1)
        return;
    p = moby_group_lists_l08[group];
    if ((group & 0xFF) == 0xFF || moby_group_max < group || p == NULL)
        return;
    for (;;) {
        moby = &moby_list_l08[*p & 0x7FFF];
        if (moby == NULL)
            return;
        h = class_vtable_get(moby->oclass, 0xC, 0x28);
        if (h != NULL && h->fC(moby) == 0)
            h->early_update(moby);
        p++;
        if ((group & 0xFF) == 0xFF || moby_group_max < group || p == NULL)
            return;
        if (p[-1] < 0 && p != moby_group_lists_l08[group])
            return;
    }
}
