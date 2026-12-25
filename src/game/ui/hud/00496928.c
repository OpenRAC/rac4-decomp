#include "common.h"
#include "names/game.h"

extern s32 gui_page_event_queue(s32 *arg0);
extern s32 func_00500818(s32 arg0);
extern void func_00500F00(void *manager);
extern void *func_005010E0(void);
extern s32 gui_sweep_step(void *s, s32 n);
extern void gui_event_init(void *state, u32 value, u32 low, u32 high, u32 extra);
extern s32 gui_event_queue_push(void *p, void *entry);
extern s32 gui_context_select(s32 a);

typedef struct {
    s32 *f0[5];
    s32 f14;
} Type2;

typedef struct {
    s32 f0;
    Type2 *f4;
} Type1;

extern Type1 D_222038[];

u8 D_0021F54D = 0;
u8 D_0021F54E = 0;
u32 D_0021F550 = 0;

static inline Type1 *get_mgr(void) {
    Type1 *x = D_222038;
    if (x->f4 != NULL) {
        return x;
    }
    return (Type1 *)func_005010E0();
}

/* Submits a pending event when D_0021F54E is set, then updates manager state unless D_0021F54D is set. */
void func_00496928(s32 context) {
    s32 local[4];
    Type2 *p;

    if (D_0021F54D != 0) {
        return;
    }
    if (D_0021F54E != 0) {
        D_0021F54E = 0;
        gui_event_init(local, 0, 1, D_0021F550, 0);
        p = get_mgr()->f4;
        gui_event_queue_push((void *)gui_page_event_queue(p != NULL ? p->f0[p->f14] : NULL), local);
    }
    gui_context_select(context);
    func_00500F00(get_mgr());
    gui_sweep_step((void *)func_00500818(0), 0x14);
}
