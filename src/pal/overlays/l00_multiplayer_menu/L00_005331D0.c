/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_004A2FC0[];
extern char D_004A2FC8[];
extern char D_004A2FB8[];
extern s32 func_00408490(void *, PalMethodBuffer *, const char *);
extern s32 func_L00_00544930(void *);
extern void func_L00_005337F8(void *, s32, u32);
extern void func_00403440(void *);

s32 func_L00_005334F0(PalMethodBuffer *object)
{
    object->data = D_004A2FC0;
    return 1;
}

s32 func_L00_005335C0(PalMethodBuffer *object)
{
    object->data = D_004A2FC8;
    return 1;
}

s32 func_L00_00533570(PalMethodBuffer *object, void *source)
{
    s32 status = func_00408490(source, object, D_004A2FB8);
    if (status == 0) {
        return func_L00_00544930(object->data);
    }
    return status;
}

void func_L00_00533720(PalMethodBuffer *object)
{
    if (object->release != NULL) {
        object->release(object->data);
    }
    func_L00_005337F8(object->data, 0, object->length);
    object->length = 0;
    func_00403440(object->data);
}

extern s32 func_L00_00533318(void *object);
extern s32 func_00408458(void *object, void *descriptor, s32 kind);

s32 func_L00_005332A0(void *object, s32 (*read)(void **), s32 kind)
{
    void *descriptor;
    s32 result = func_L00_00533318(object);
    if (result == 0) {
        if (!read(&descriptor)) {
            return 0x205;
        }
        result = func_00408458(object, descriptor, kind);
    }
    return result;
}

typedef struct PalRecordObject PalRecordObject;
struct PalRecordObject {
    u8 pad00[0x14];
    u8 f14[0x14];
    const char *f28;
    PalRecordObject *f2C;
};

extern void *func_004033B0(u32 size);
extern void func_003FE6C0(PalRecordObject *object);
extern void func_003FD508(void *record);
extern const char D_004A2FA8[];

s32 func_L00_005331D0(PalRecordObject **result)
{
    PalRecordObject *object = func_004033B0(sizeof(*object));
    *result = object;
    if (object == NULL) {
        return 0x206;
    }
    func_003FE6C0(object);
    func_003FD508(object->f14);
    object->f28 = D_004A2FA8;
    object->f2C = object;
    return 0;
}
