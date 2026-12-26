#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
extern Mgr sound_system;
extern Obj sound_instances[];

void line_sound_update(Obj *);

void sound_instances_update(void) {
    s32 i;
    Obj *o;

    if (D_0021F664 != 0) {
        for (i = 0; i < sound_system.count; i++) {
            if (sound_system.ents[i].fn != 0) {
                sound_system.ents[i].fn(&sound_system.ents[i]);
            }
        }
        for (i = 0; i < 12; i++) {
            o = &sound_instances[i];
            if (o->active != 0) {
                line_sound_update(o);
            }
        }
    }
}
