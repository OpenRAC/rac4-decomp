#include "common.h"
#include "names/pal/levels.h"

extern s32 net_contexts_release_mp(s32 id);

s32 func_L00_005667C8(s32 id)
{
    return net_contexts_release_mp(id);
}

typedef struct RequestResult RequestResult;
extern RequestResult *gethostbyname_mp(s32 id);

RequestResult *func_L00_005667F0(s32 id)
{
    return gethostbyname_mp(id);
}

extern s32 inet_aton_mp(const char *input, u32 *address);

s32 func_L00_00566818(const char *input, u32 *address)
{
    return inet_aton_mp(input, address);
}

typedef struct RequestParameters RequestParameters;
extern s32 net_socket_connect_mp(s32 id, RequestParameters *params, s32 mode);

s32 func_L00_005668B0(s32 id, RequestParameters *params, s32 mode)
{
    return net_socket_connect_mp(id, params, mode);
}

extern s32 func_L00_00567E10(s32 handle, void *output, u32 count, u32 flags);

/* Read into the output buffer and return the byte count or error status. */
s32 func_L00_005668E8(s32 handle, void *output, u32 count, u32 flags)
{
    return func_L00_00567E10(handle, output, count, flags);
}

extern s32 func_L00_00567C40(s32 handle, const void *data, u32 count, u32 flags);

s32 func_L00_00566910__pal(s32 handle, const void *data, u32 count, u32 flags)
{
    return func_L00_00567C40(handle, data, count, flags);
}
