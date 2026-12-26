#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    char pad0[0x1C];
    s32 f1C;
    char pad20[0xC];
    s32 f2C;
} Type1;

typedef struct Type2 {
    char pad0[0xAC];
    Type1 *fAC;
    char padB0[0x50];
} Type2;

typedef struct Type3 {
    char pad0[0x80];
    s32 f80[8];
    s32 fA0[8];
} Type3;

typedef struct Type4 {
    char pad0[0x31C];
    s32 f31C;
    char pad320[0x1C];
    s32 f33C;
} Type4;

extern Type2 *moby_array;
extern Type3 *D_0038F118[];
extern s32 moby_is_class_0cbe(u8 *object);
extern s32 moby_is_class_1a47(u8 *object);

/* Returns the table word selected by the linked object's type (0xCBE or 0x1A47), -1 for another
   type, or the stored value at +0x31C when no object is linked. */
s32 node_turret_get_team_color(Type4 *o) {
    s32 r = -1;
    if (o->f33C >= 0) {
        if (moby_is_class_0cbe((u8 *)(moby_array + o->f33C))) {
            r = D_0038F118[0]->f80[moby_array[o->f33C].fAC->f1C];
        } else if (moby_is_class_1a47((u8 *)(moby_array + o->f33C))) {
            r = D_0038F118[0]->fA0[moby_array[o->f33C].fAC->f2C];
        }
    } else {
        r = o->f31C;
    }
    return r;
}
