#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 progress_group_class_values[];

typedef struct {
    s32 id;
    s32 val;
} Pair;

typedef struct {
    char pad0[0x20];
    Pair own[8];
    char pad60[4];
    u8 flag;
} Obj;

/* Returns the value a moby's class counts for: 1 by default, replaced by the shared table when
   the flag at pvars +0x64 is set, then by the group's own pairs; 0 for no moby. */
s32 progress_group_get_class_value(void *group, void *member) {
    Obj *p = *(Obj **)((char *)group + 0xAC);
    s32 value = 1;
    s32 i;
    u16 id;
    s32 key;
    if (member == 0) {
        return 0;
    }
    id = *(u16 *)((char *)member + 0xBC);
    if (p->flag != 0) {
        for (i = 0; i < 14; i++) {
            if (((Pair *)progress_group_class_values)[i].id == (s16)id) {
                value = ((Pair *)progress_group_class_values)[i].val;
                i = 14;
            }
        }
    }
    key = (s16)id;
    for (i = 0; i < 8; i++) {
        if (p->own[i].id == key) {
            value = p->own[i].val;
            i = 8;
        }
    }
    return value;
}
