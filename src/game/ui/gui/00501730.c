#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    u8 ***f4;
} Type1;

extern s32 func_004FF8E0(u8 **a0);
extern void *func_005010E0(void);
extern s32 func_00503EE0(void *context, u32 id, f32 time);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);

extern Type1 D_222038[];

/* In context `context` (the current one when negative), sets the animation of element *element_id to frame
   `frame`, then restores the context. Does nothing when the id is zero. */
void func_00501730(u32 *element_id, s32 context, f32 frame) {
    s32 previous_context;
    Type1 *mgr;
    s32 idx;
    u8 ***arr;
    u8 **entry;

    if (*element_id != 0) {
        if (context < 0) {
            context = gui_context_current();
        }
        previous_context = gui_context_current();
        gui_context_select(context);
        mgr = (D_222038[0].f4 != 0) ? D_222038 : (Type1 *)func_005010E0();
        idx = gui_context_current();
        arr = mgr->f4;
        if (arr != 0 && (u32)idx < 8) {
            entry = *(u8 ***)((u32)arr + (idx << 2));
        } else {
            entry = 0;
        }
        func_00503EE0((void *)func_004FF8E0(entry), *element_id, frame);
        gui_context_select(previous_context);
    }
}
