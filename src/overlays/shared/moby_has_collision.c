#include "common.h"
#include "names/levels.h"

typedef struct Child {
    u8 unknown0[8];
    u32 flag;
} Child;

typedef struct Parent {
    u8 unknown0[0x98];
    Child *child;
} Parent;

/* Returns 1 if the object has a record at +0x98 whose word at +8 is nonzero, else 0. */
s32 moby_has_collision(const Parent *object)
{
    if (object->child != NULL) {
        if (object->child->flag != 0) {
            return 1;
        }
    }
    return 0;
}
