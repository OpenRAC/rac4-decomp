#include "common.h"
#include "names/pal/levels.h"

extern s32 net_contexts_release_mp(s32 id);

s32 net_contexts_release_forward(s32 id)
{
    return net_contexts_release_mp(id);
}

typedef struct RequestResult RequestResult;
extern RequestResult *gethostbyname_mp(s32 id);

RequestResult *gethostbyname_forward(s32 id)
{
    return gethostbyname_mp(id);
}

extern s32 inet_aton_mp(const char *input, u32 *address);

s32 inet_aton_forward(const char *input, u32 *address)
{
    return inet_aton_mp(input, address);
}

typedef struct RequestParameters RequestParameters;
extern s32 net_socket_connect_mp(s32 id, RequestParameters *params, s32 mode);

s32 func_L00_005668B0(s32 id, RequestParameters *params, s32 mode)
{
    return net_socket_connect_mp(id, params, mode);
}

extern s32 net_socket_receive_mp(s32 handle, void *output, u32 count, u32 flags);

/* Read into the output buffer and return the byte count or error status. */
s32 net_socket_receive_call_mp(s32 handle, void *output, u32 count, u32 flags)
{
    return net_socket_receive_mp(handle, output, count, flags);
}

extern s32 net_socket_send_mp(s32 handle, const void *data, u32 count, u32 flags);

s32 net_socket_send_call_mp(s32 handle, const void *data, u32 count, u32 flags)
{
    return net_socket_send_mp(handle, data, count, flags);
}
