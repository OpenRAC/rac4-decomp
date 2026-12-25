#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xBC];
    s32 fBC;
};


/* Returns 1 when the moby's class is 0x10E, 0xE7D, 0x1BC3, 0x2569 or 0x2692, and 0 otherwise or
   without a moby. */
s32 func_00477770(Type1 *moby) {
    s16 object_class;

    if ((moby != NULL) && ((object_class = moby->fBC, (object_class == 0x10E)) || (object_class == 0xE7D) || (object_class == 0x1BC3) || (object_class == 0x2569) || (object_class == 0x2692))) {
        return 1;
    }
    return 0;
}
