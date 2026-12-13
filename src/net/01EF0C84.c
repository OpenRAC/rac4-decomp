/* cflags: -mcheck-zero-division */
#include "common.h"

typedef struct Type1 Type1;
extern s32 func_01EF0CB4(Type1 *);

s32 func_01EF0C84(void *timer) {
    return func_01EF0CB4((Type1 *)timer) / 1000;
}
