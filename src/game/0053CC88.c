#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"

typedef struct Type1 {
    u8 f00[0x88];
    s32 (*f88)(struct Type1 *);
    u8 f8C[0x30];
    s16 class_id;
} Type1;


// Looks up the table entry for this object's id and dispatches to the handler stored at offset 0x88.
s32 func_0053CC88(Type1 *arg0) {
    Type1 *t = (Type1 *)class_vtable_get(arg0->class_id, 6, 0xD0);
    if (t != 0) {
        s32 (*fp)(Type1 *) = t->f88;
        if (fp != 0) {
            return fp(arg0);
        }
    }
    return 0;
}
