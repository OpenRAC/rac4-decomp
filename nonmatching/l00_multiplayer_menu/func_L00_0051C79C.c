/* cflags: @ee29 -O2 -G0 */
/*
 * SIZE ours 64 / disc 68. Catalogue starts one word before the callback entry used by existing C; decrement uses a different load register.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0051C79C nonmatching/l00_multiplayer_menu/func_L00_0051C79C.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 refs;
} Type2;

typedef struct {
    u8 pad0[4];
    Type2 *object;
} Type1;

extern void func_L00_00535898(Type2 *);
extern void func_L00_004FAD28(void *);

/* Release the object reference and free its wrapper. */
void func_L00_0051C79C(Type1 *wrapper) {
    if (--wrapper->object->refs == 0) {
        func_L00_00535898(wrapper->object);
    }
    func_L00_004FAD28(wrapper);
}

