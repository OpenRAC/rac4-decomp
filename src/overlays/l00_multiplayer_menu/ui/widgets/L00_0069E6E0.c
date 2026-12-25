#include "common.h"
#include "names/level_00.h"

typedef struct Obj Obj;
typedef struct { int f0, f4, f8, fC, f10; int (*check)(Obj *, int); } VT;
struct Obj { int f0, f4; VT *vt; };
typedef struct { int f0, f4, f8, fC, f10, index; } Node;
typedef struct { int f0; Node *node; } Manager;

extern Obj *func_L00_00698288(int a0, int a1);
extern Manager *func_L00_00698D80();
extern void func_L00_006A6928(void *a0, f32 f12, f32 f13);
extern Manager gui_manager_level[];
extern int gui_text_type_level;

// Looks up an entry by id in the manager's current node and applies two floats to it.
s32 func_L00_0069E6E0(int element_id, f32 x, f32 y) {
    Manager *r;
    Node *n;
    int value;
    Obj *o, *p;
    s32 result = 0;
    if (gui_manager_level->node) r = gui_manager_level; else r = func_L00_00698D80();
    n = r->node;
    value = n ? *(int *)((unsigned int)n + ((unsigned int)n->index << 2)) : 0;
    o = func_L00_00698288(value, element_id);
    if (o && o->vt->check(o, gui_text_type_level)) p = o; else p = 0;
    if (p) { result = 1; func_L00_006A6928(p, x, y); }
    return result;
}
