#include "menu_io_callbacks.h"

s32 func_L00_00520D90(void *object, s32 bufferAddress, s32 length)
{
    return menuIoDispatch(object, 1, bufferAddress, length);
}
