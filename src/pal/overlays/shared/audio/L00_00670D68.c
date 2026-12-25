#include "common.h"

typedef struct Ent {
    s32 x0;
    void (*fn)(struct Ent *);
    u8 pad8[0x88];
} Ent;

typedef struct Mgr {
    u8 pad0[0x2B0];
    s32 count;
    Ent *ents;
} Mgr;

typedef struct Obj {
    u8 pad0[0x40];
    u8 active;
    u8 pad41[0xF];
} Obj;

s32 D_0021F664 = 0;
extern Mgr D_001D2280;
extern Obj D_0032AD20[];

void func_L00_00671060(Obj *);

void func_L00_00670D68(void) {
    s32 i;
    Obj *o;

    if (D_0021F664 != 0) {
        for (i = 0; i < D_001D2280.count; i++) {
            if (D_001D2280.ents[i].fn != 0) {
                D_001D2280.ents[i].fn(&D_001D2280.ents[i]);
            }
        }
        for (i = 0; i < 12; i++) {
            o = &D_0032AD20[i];
            if (o->active != 0) {
                func_L00_00671060(o);
            }
        }
    }
}
