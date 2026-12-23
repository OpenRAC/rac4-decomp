/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Sink Sink;

typedef struct {
    s32 (*f0)(Sink *, void *, u32);
} SinkOperations;

struct Sink {
    SinkOperations *f0;
};

typedef struct {
    void *f0;
    s32 f4;
    char _p8[4];
    s32 fC;
    u32 f10;
    void *f14;
    char _p18[4];
    Sink *f1C;
} Object;

extern s32 func_0040AA60(u32 *, s32 *, s32);
extern void func_00403308(void *, s32, u32);
extern void *func_004033D0(void *, u32);
extern void func_0040AC40(void *, u32 *, u32, s32 *, s32, s32);
extern void func_004137F0(void *, s32);

s32 func_0040E728__pal(Object *object)
{
    u32 size;
    s32 extra;
    s32 result;
    void *data;

    if (object->f4 == 0) {
        return 0;
    }
    result = func_0040AA60(&size, &extra, object->fC);
    if (result != 0) {
        return result;
    }
    if (object->f10 < size) {
        if (object->f14 != NULL) {
            func_00403308(object->f14, 0, object->f10);
        }
        data = func_004033D0(object->f14, size);
        object->f14 = data;
        if (data == NULL) {
            return 0x803;
        }
        object->f10 = size;
    }
    func_0040AC40(object->f14, &size, size, &extra, object->fC, object->f4 - 1);
    func_004137F0(object->f0, 1);
    object->f4 = 0;
    return object->f1C->f0->f0(object->f1C, object->f14, size);
}
