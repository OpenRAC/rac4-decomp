#include "menu_io_callbacks.h"

s32 func_L00_005212C8(void *object, s32 bufferAddress, s32 length)
{
    return menuIoDispatch(object, 0, bufferAddress, length);
}
