/* RAC3 reference: OpenRAC/rac3-decomp func_L39_006DE2D0. */
#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"

typedef struct {
    u8 pad00[0x18];
    s32 value;
} RequestData;

typedef struct {
    u8 pad00[0x2F4C];
    u8 active;
    u8 pad2F4D[3];
    s32 value;
} RequestState;

typedef struct {
    u8 pad00[0x68];
    RequestState *request;
} RequestContext;

void func_L00_00781988(const RequestData *data)
{
    const RequestContext *context = mp_session_pal;
    RequestState *request = context->request;

    request->active = 0;
    request->value = data->value;
}
