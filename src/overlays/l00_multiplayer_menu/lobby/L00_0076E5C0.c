#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the request's record index, the low 12 bits of its tag word. */
s32 func_L00_0076E5C0(Type1 *request) {
    return request->f4 & 0xFFF;
}
