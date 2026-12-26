#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_skin_names_get(void);
extern void mp_profile_editor_sync_fields(void *, s32);
extern s32 mp_unlockable_skin_ids[];

typedef void (*Vfunc80)(void *, s32, s32);
typedef void (*VfuncCC)(void *, s32);

typedef struct {
    s32 pad00[32];
    Vfunc80 f80;
    s32 pad84[18];
    VfuncCC fCC;
} Vtbl;

typedef struct {
    s32 pad00[22];
    Vtbl *vtable;
} Obj;

typedef struct {
    s32 pad00[54];
    Obj *fD8;
    s32 padDC[98];
    s32 f264;
} ProfileEditorScreen;

/* clears the lobby counter, pushes the two menu parameters and fires the five notification slots */
void mp_profile_editor_fill_skin_options(ProfileEditorScreen *arg0) {
    s32 v;
    s32 w;
    s32 val;
    s32 i;
    s32 *tbl;

    arg0->f264 = 0;
    v = mp_skin_count();
    w = mp_skin_names_get();
    arg0->fD8->vtable->f80(arg0->fD8, v, w);

    tbl = mp_unlockable_skin_ids;
    i = 4;
    do {
        i--;
        val = *tbl;
        tbl++;
        arg0->fD8->vtable->fCC(arg0->fD8, val);
    } while (i >= 0);

    mp_profile_editor_sync_fields(arg0, 0);
}
