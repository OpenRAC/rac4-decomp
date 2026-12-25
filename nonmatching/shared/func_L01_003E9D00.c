/* Not matching yet: BYTES 4/80 (4 words differ) (tools/try_func.py func_L01_003E9D00 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
#include "common.h"

typedef struct {
    u8 pad0[0x44];
    s32 value;
} Vars;

typedef struct {
    u8 pad0[0xA8];
    void (*handler)(void);
    Vars *vars;
} Obj;

extern Obj *func_L01_003E7248(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_003E9D50(void);

/* Creates the object, then installs its handler and value. */
Obj *func_L01_003E9D00(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 value) {
    Obj *obj = func_L01_003E7248(a, b, c, d, e, 1, g, h, value);
    if (obj == NULL)
        return NULL;
    obj->handler = func_L01_003E9D50;
    obj->vars->value = value;
    return obj;
}
