/* Not matching yet: SIZE ours 428 / disc 432 (tools/try_func.py func_01F0316C --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad0[0xB4];
    s32 fB4;
    s32 fB8;
    u8 padBC[0xE8 - 0xBC];
    s32 fE8;
    s32 fEC;
    s32 *fF0;
} Obj_1F0316C;

extern void func_01F0C090(void *, s32);
extern void func_01F0331C(Obj_1F0316C *, s32);
extern void func_01F03110(Obj_1F0316C *);
extern char D_0019DC20[];

/* Sets the list's selected index and, when it lies outside the shown range, scrolls the list and
   redraws it. */
void func_01F0316C(Obj_1F0316C *obj, s32 index) {
    s32 count;
    s32 first;
    s32 shown;

    if (index < 0 || index >= obj->fB8) {
        func_01F0C090(D_0019DC20, 0x689);
    }
    count = obj->fEC;
    obj->fE8 = index;
    if (count <= 0) {
        first = obj->fF0[0];
        if (index < first) {
            func_01F0331C(obj, index);
            func_01F03110(obj);
        } else if (index >= first + obj->fB4) {
            func_01F0331C(obj, index - obj->fB4 + 1);
            func_01F03110(obj);
        }
    } else {
        shown = count;
        if (index < shown) {
            if (index < 0) {
                func_01F0C090(D_0019DC20, 0x6AA);
            }
            func_01F0331C(obj, shown);
            func_01F03110(obj);
        } else if (index < obj->fF0[shown]) {
            func_01F0331C(obj, index);
            func_01F03110(obj);
        } else if (obj->fF0[obj->fB4 - 1] < index) {
            func_01F0331C(obj, index + (count - obj->fB4) + 1);
            func_01F03110(obj);
        }
    }
}
