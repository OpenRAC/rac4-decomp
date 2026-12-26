#include "common.h"
#include "names/pal/levels.h"

extern s32 *net_file_request_alloc(s32 arg0);
extern void net_file_request_list(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Finds the file request for the given id and starts a file list (state 6) on it. Returns the
   request's tag word, or -1 when there is no such request. */
s32 func_L00_00771EE0(s32 id, s32 arg1, s32 arg2, s32 arg3) {
    u32 tag = 0xFFFFFFFF;
    s32 *request;

    request = net_file_request_alloc(id);
    if (request != 0) {
        net_file_request_list(request, arg1, arg2, arg3);
        tag = request[1];
    }
    return tag;
}
