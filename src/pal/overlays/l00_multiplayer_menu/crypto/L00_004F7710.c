#include "common.h"
#include "pal/menu_connection.h"

void func_L00_004F7710(PalConnectionRequest *request)
{
    request->flags |= 0xA;
}

s32 func_L00_004F7770(PalConnectionRequest *request)
{
    return request->flags & 4;
}

void func_L00_004F7790(PalConnectionRequest *request, PalRequestCallback callback)
{
    request->callback = callback;
}
