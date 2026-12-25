/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L08_00676190.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xBC];
    s16 oclass;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct {
    s32 f0;
    void (*f4)(Moby *);
    s32 f8;
    s32 (*fC)(Moby *);
} Handler;

extern s32 D_002226E0;
extern Moby *D_L08_00222694;
extern s16 *D_L08_00288A20[];

/* Runs the handler of each moby of a group list until the list end mark */
void func_L08_006710E8(s32 group)
{
    s16 *p;
    Moby *moby;
    Handler *h;

    if (group == -1)
        return;
    p = D_L08_00288A20[group];
    if ((group & 0xFF) == 0xFF || D_002226E0 < group || p == NULL)
        return;
    for (;;) {
        moby = &D_L08_00222694[*p & 0x7FFF];
        if (moby == NULL)
            return;
        h = class_vtable_get(moby->oclass, 0xC, 0x28);
        if (h != NULL && h->fC(moby) == 0)
            h->f4(moby);
        p++;
        if ((group & 0xFF) == 0xFF || D_002226E0 < group || p == NULL)
            return;
        if (p[-1] < 0 && p != D_L08_00288A20[group])
            return;
    }
}
