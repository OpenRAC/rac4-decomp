#ifndef RAC4_PAL_MENU_BUFFER_HANDLE_H
#define RAC4_PAL_MENU_BUFFER_HANDLE_H

#include "pal/menu_connection.h"

typedef struct {
    u8 pad00[4];
    s32 f04;
    s32 f08;
    u8 pad0C[8];
    void (*process)(PalMenuBufferHandle *, u8 *, u8 *, s32);
} PalMenuBufferMethods;

struct PalMenuBufferHandle {
    PalMenuBufferMethods *methods;
    u8 pad04[4];
    u32 length;
    void *data;
};

s32 func_L00_0051AC08(PalMenuBufferHandle *handle);
void func_L00_00540D40(PalMenuBufferHandle *handle, u8 *source, u8 *output, s32 length);

#endif
