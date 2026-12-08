/* cflags: -fno-opt-stack */
#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} Record;

extern void *(*D_0016F7C0[])(u32 count, u32 bytes);

/* Allocate an 8-byte record through D_0016F7C0[0], store it to *out and set it to {100.0f, 0}; return 1 if the allocation fails. */
s32 func_00149168(Record **out)
{
    Record *record = D_0016F7C0[0](1, 8);

    *out = record;
    if (record == 0) {
        return 1;
    }
    record->f0 = 100.0f;
    (*out)->f4 = 0;
    return 0;
}
