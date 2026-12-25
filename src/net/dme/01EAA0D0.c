/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u32 f0, f4, f8, fc, f10; } Type1;
/* Initializes a context and validates its bounds. */
s32 func_01EAA0D0(Type1 *cursor, u32 start, u32 end) {
    s32 result = 0;
    if (cursor != NULL) {
        cursor->f10 = 0;
        cursor->f0 = start;
        cursor->f8 = start;
        cursor->f4 = end;
        cursor->fc = 0;
        if (start == 0) {
            cursor->f10 = 2;
            return 0;
        }
        if (end == 0 || start >= end) {
            cursor->f10 = 2;
            return 0;
        }
        result = 1;
    }
    return result;
}
