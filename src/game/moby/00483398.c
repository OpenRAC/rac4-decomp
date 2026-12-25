#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
struct Type3 {
    char _p0[0x38];
    s32 f38;
};
struct Type2 {
    char _p0[0xBC];
    s32 fBC;
};
struct Type1 {
    char _p0[0x48];
    s32 f48;
};

void *(**class_vtable_get(s16, s32, s32))(void *);

/* Returns the value at +0x48 of the record; when that is -1, asks the class's hook 0xE and
   returns the value at +0x38 of what it gives back, or -1. */
s32 func_00483398(Type2 *moby, Type1 *motion) {
    s32 value;
    s32 hook_value;
    s32 var_v0;
    void *(**hook)(void *);
    void *(*get_record)(void *);
    Type3 *record;

    value = (*(s32 *)((u8 *)(motion) + 0x48));
    if (value != -1) {
        return value;
    }
    hook = class_vtable_get((*(s32 *)((u8 *)(moby) + 0xBC)), 0xE, 0x1C);
    if ((hook != 0) && (get_record=*hook, get_record!=0) && (record=get_record(moby),record!=0)) {
       hook_value=(*(s32 *)((u8 *)record+0x38));
       if(hook_value!=value)return hook_value;
    }
    return -1;
}
