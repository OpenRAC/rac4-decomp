/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    u32 length;
} PalRecordBuffers;

extern void func_00403440(void *buffer);
extern void func_00403308(void *buffer, s32 fill, u32 length);

s32 func_003FDBC0__pal(PalRecordBuffers *buffers)
{
    if (buffers == NULL) {
        return 0;
    }
    if (buffers->f08 != NULL) {
        func_00403308(buffers->f08, 0, buffers->length);
        func_00403440(buffers->f08);
    }
    if (buffers->f00 != NULL) {
        func_00403308(buffers->f00, 0, buffers->length);
        func_00403440(buffers->f00);
    }
    if (buffers->f04 != NULL) {
        func_00403308(buffers->f04, 0, buffers->length);
        func_00403440(buffers->f04);
    }
    return 0;
}
