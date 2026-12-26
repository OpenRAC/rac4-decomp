#include "common.h"
#include "names/levels.h"

extern s32 *net_file_request_alloc(s32 arg0);
extern void net_file_request_download(void *object, s32 text, s32 value_bc, s32 value_14, s32 value_18, s32 value_cc, s32 value_d0);

/* Finds the file request for the given id and starts a download (probably) on it. Returns the
   request's tag word, or -1 when there is no such request. */
s32 net_file_download(s32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u32 tag = 0xFFFFFFFF;
    s32 *request;

    request = net_file_request_alloc(id);
    if (request != 0) {
        net_file_request_download(request, arg1, arg2, arg3, arg4, arg5, arg6);
        tag = request[1];
    }
    return tag;
}
