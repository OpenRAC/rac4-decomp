/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00531350 (same code), renamed to the US addresses retail uses. */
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
extern void func_00403440(void *buffer);
extern void func_L00_00533820(void *destination, const void *source, u32 length);
extern void func_L00_005332F8(void *buffer, s32 fill, u32 length);


s32 func_L00_005313A0(PalRecordBuffers *buffers)
{
    if (buffers == NULL) {
        return 0;
    }
    if (buffers->f08 != NULL) {
        func_L00_005332F8(buffers->f08, 0, buffers->length);
        func_00403440(buffers->f08);
    }
    if (buffers->f00 != NULL) {
        func_L00_005332F8(buffers->f00, 0, buffers->length);
        func_00403440(buffers->f00);
    }
    if (buffers->f04 != NULL) {
        func_L00_005332F8(buffers->f04, 0, buffers->length);
        func_00403440(buffers->f04);
    }
    return 0;
}
