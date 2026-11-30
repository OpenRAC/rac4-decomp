/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"

typedef struct {
    u8 pad00[4];
    s32 f04;
    s32 f08;
} PalMenuBufferMethods;

struct PalMenuBufferHandle {
    PalMenuBufferMethods *methods;
    u8 pad04[4];
    u32 length;
    void *data;
};

extern void *func_0011A518(void *, s32, u32);
extern s32 func_L00_0051C998(s32 mode);

s32 func_L00_0051ABE8(PalMenuBufferHandle *handle)
{
    return handle->methods->f08;
}

s32 func_L00_0051AC08(PalMenuBufferHandle *handle)
{
    return handle->methods->f04;
}

void func_L00_0051ACB8(PalMenuBufferHandle *handle)
{
    if (handle->data != NULL) {
        func_0011A518(handle->data, 0, handle->length);
        func_L00_004FB228(handle->data);
    }
    func_L00_004FB228(handle);
}

void func_L00_0051AE90(void)
{
    func_L00_0051C998(2);
    func_L00_0051C998(1);
}

void func_L00_0051AEF0(void *buffer)
{
    if (buffer != NULL) {
        func_L00_004FB228(buffer);
    }
}
