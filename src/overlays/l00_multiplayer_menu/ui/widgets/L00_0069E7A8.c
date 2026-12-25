/* cflags: -O2 -G8 */
#include "names/level_00.h"
typedef struct Node { int x[5]; int index; } Node;
typedef struct Root { int pad; Node *node; } Root;
typedef struct Obj Obj;
typedef struct Vtable { int pad[5]; int (*check)(Obj *, int); } Vtable;
struct Obj { int pad[2]; Vtable *vt; };
extern Root gui_manager_level[];
extern int gui_text_type_level;
extern Root *func_00698D80(void);
extern Obj *func_00698288(int, int);
extern void func_006A68E0(Obj *, int, int);
/* Calls func_006A68E0 with mode 1 and the second argument on the GUI element with this id when
   it is of the right type. Returns 1 if it was found. */
int func_L00_0069E7A8(int element_id, int argument) {
    Root *r;
    Node *n;
    int value;
    Obj *o, *p;
    int result = 0;
    if (gui_manager_level->node) r = gui_manager_level; else r = func_00698D80();
    n = r->node;
    value = n ? *(int *)((unsigned int)n + ((unsigned int)n->index << 2)) : 0;
    o = func_00698288(value, element_id);
    if (o && o->vt->check(o, gui_text_type_level)) p = o; else p = 0;
    if (p) { result = 1; func_006A68E0(p, 1, argument); }
    return result;
}
