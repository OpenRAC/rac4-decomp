/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    u32 length;
} PalRecordBuffers;

typedef struct {
    const void *data;
    u32 length;
} PalRecordBytes;

extern void *func_004033B0(u32 length);
extern void func_L00_00533320(void *destination, const void *source, u32 length);

s32 func_L00_00530E50(PalRecordBuffers *buffers, s32 option, const PalRecordBytes *bytes)
{
    u32 length = bytes->length;

    buffers->length = length;
    buffers->f00 = func_004033B0(length);
    if (buffers->f00 == NULL) {
        return 0x10;
    }
    buffers->f04 = func_004033B0(length);
    if (buffers->f04 == NULL) {
        return 0x10;
    }
    buffers->f08 = func_004033B0(length);
    if (buffers->f08 == NULL) {
        return 0x10;
    }
    func_L00_00533320(buffers->f00, bytes->data, length);
    func_L00_00533320(buffers->f04, bytes->data, length);
    return 0;
}
