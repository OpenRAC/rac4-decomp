/* Not matching yet: BYTES 5/176 (tools/try_func.py func_00512940 --diff). Not part of the build. */
#include "vu0.h"
typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u8 pad00;
    u8 active;
    u8 pad02[0x3E];
    u128 v0;
    u8 pad50[0x10];
    u128 v1;
    u8 pad70[0x20];
    u128 v2;
    u8 padA0[2];
    s16 fA2;
    u8 padA4[8];
    f32 scale;
} Entry;

typedef struct {
    u8 pad0[0x820];
    Entry entries[18];
    u8 pad1480[0x19D6];
    s16 f2E56;
} Obj;

extern void func_0046C7D0(void *owner, void *entry);
extern void *func_00512908(void *owner, s32 index);

// Once per object: unlinks every active entry (18 of them) from its owner and resets its vectors and scale.
void func_00512940(Obj *obj) {
    s32 i;
    Entry *e;

    if (obj->f2E56 == 0) {
        e = obj->entries;
        for (i = 0; i < 18; i++, e++) {
            if (obj->entries[i].active) {
                void *owner = func_00512908(obj, obj->entries[i].fA2);
                if (owner) {
                    func_0046C7D0(owner, e);
                }
            }
            qzero(&obj->entries[i].v0);
            qzero(&obj->entries[i].v1);
            qzero(&obj->entries[i].v2);
            obj->entries[i].scale = 1.0f;
        }
        obj->f2E56 = 1;
    }
}
