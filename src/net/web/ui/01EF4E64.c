/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad00[8];
    void *f08;
    s32 f0C;
    u8 pad10[0x70];
    void *f80;
} Obj;

extern u8 D_0016FFB8[];
extern u8 D_00170010[];
extern void func_01EF58AC(Obj *, s32);
extern void func_01EF588C(Obj *, s32);

static inline void set_vt(Obj *o, void *a, void *b)
{
    o->f08 = a;
    o->f80 = b;
}

/* Constructs the object: runs the base constructor, sets its two tables and enables it. It is declared with a result it never sets. */
s32 func_01EF4E64(Obj *object, s32 heap)
{
    func_01EF58AC(object, heap);
    set_vt(object, D_0016FFB8, D_00170010);
    func_01EF588C(object, 1);
    object->f0C = 0;
}
