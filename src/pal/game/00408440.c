/* cflags: @ee296 -O2 -G0 */
#include "common.h"

struct RecordStorage;

typedef struct {
    char _p0[8];
    void (*f8)(struct RecordStorage *);
} Methods;

extern void func_004094E0__pal(struct RecordStorage *);

s32 func_00408440__pal(Methods *methods)
{
    methods->f8 = func_004094E0__pal;
    return 0;
}
