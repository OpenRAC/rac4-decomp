#include "common.h"
#include "names/levels.h"

extern void *func_00595D00(void *);
extern void *func_00595D70(void *);
extern void *func_L00_005EAC30(void *);
extern void *func_L00_005EB4F0(void *);
extern void func_L00_005EB6C0(void *, s32);
extern void moby_target_slots_release(void *);
extern void func_L00_0066CCE8(void *, s32);
extern void moby_apply_class_replacement(void *);
extern void moby_disable_interaction(void *);

void moby_unit_disable(u8 *obj);

/* Reset an object's state, recursing into its linked child first. */
void moby_unit_disable(u8 *obj) {
    u8 *record;
    u8 *r;
    u8 *t;
    u8 *q;
    s16 *h;
    s32 i;

    obj[0xBF] = 0;
    func_L00_005EB6C0(obj, 0);
    record = func_00595D00(obj);
    if (record != 0 && *(void **)(record + 0x5C) != 0) {
        moby_unit_disable(*(u8 **)(record + 0x5C));
    }
    moby_disable_interaction(obj);
    r = func_L00_005EAC30(obj);
    if (r != 0) {
        r[0x47] = 1;
        *(f32 *)r = (f32)*(s32 *)(r + 4);
    }
    moby_target_slots_release(obj);
    t = func_00595D70(obj);
    if (t != 0) {
        *(s32 *)t = 0;
        *(s32 *)(t + 0x28) = 0;
        *(s16 *)(t + 0x5C) = 0;
        for (i = 8; i >= 0; i--) {
            ((s16 *)(t + 0x60))[i] = 0;
        }
    }
    q = func_L00_005EB4F0(obj);
    if (q != 0) {
        *(s32 *)(q + 4) = 0;
    }
    *(s32 *)(obj + 0x98) = 0;
    obj[0x2C] = 0xFF;
    *(u16 *)(obj + 0x34) = (*(u16 *)(obj + 0x34) | 0x45) & 0xAFFF;
    func_L00_0066CCE8(obj, 1);
    moby_apply_class_replacement(obj);
}
