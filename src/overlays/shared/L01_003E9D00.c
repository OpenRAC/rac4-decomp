/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef struct {
    u8 pad0[0x44];
    s32 value;
} Vars;

typedef struct Obj Obj;

struct Obj {
    u8 pad0[0xA8];
    void (*handler)(Obj *);
    Vars *vars;
};

extern Obj *func_L01_003E7248(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_003E9D50(Obj *);

Obj *func_L01_003E9D00(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 value) STACK_ARGS;

/* Creates the object, then installs its handler and value. */
Obj *func_L01_003E9D00(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 value) {
    Obj *obj = func_L01_003E7248(a, b, c, d, e, 1, g, h, value);
    if (obj == NULL)
        return NULL;
    obj->handler = func_L01_003E9D50;
    obj->vars->value = value;
    return obj;
}
