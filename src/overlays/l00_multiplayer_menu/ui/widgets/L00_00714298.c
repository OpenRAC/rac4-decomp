#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x10E74];
    s32 f10E74;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the first visible entry index. */
s32 func_L00_00714298(Type1 *list) {
    return list->f10E74;
}
