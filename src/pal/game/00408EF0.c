/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    Pair pair;
    s32 status;
} Record;

typedef struct {
    s32 f0;
    Buffer *name;
    Buffer *value;
    Record *record;
} Output;

extern char D_003CD230[];
extern void func_00403308(void *, s32, s32);
extern s32 func_0040D0B8__pal(s32, s32, s32, s32, s32 *, s32);
extern s32 func_0040B410__pal(s32);

s32 func_00408EF0__pal(Buffer *name, Buffer *value, Pair *pair, s32 arg3)
{
    Record record;
    Output output;
    Pair *input = (Pair *)arg3;
    s32 result;

    func_00403308(&output, 0, sizeof(output));
    output.name = name;
    output.value = value;
    output.record = &record;
    result = func_0040B410__pal(func_0040D0B8__pal((s32)D_003CD230, 0, input->f0, input->f4, NULL, (s32)&output));
    if (result != 0) {
        return result;
    }
    if (record.status != 0) {
        return 0x20C;
    }
    pair->f0 = record.pair.f0;
    pair->f4 = record.pair.f4;
    return 0;
}
