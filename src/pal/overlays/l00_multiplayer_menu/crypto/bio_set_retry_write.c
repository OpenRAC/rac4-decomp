#include "common.h"
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

void bio_set_retry_write(PalConnectionRequest *request)
{
    request->flags |= 0xA;
}

s32 bio_should_io_special(PalConnectionRequest *request)
{
    return request->flags & 4;
}

void bio_set_callback(PalConnectionRequest *request, PalRequestCallback callback)
{
    request->callback = callback;
}
