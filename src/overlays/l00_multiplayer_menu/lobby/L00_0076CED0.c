#include "common.h"

extern s32 *func_L00_0076D158(s32 arg0);
extern void func_L00_0076DD48(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Finds the file request for the given id and starts a file list (state 6) on it. Returns the
   request's tag word, or -1 when there is no such request. */
s32 func_L00_0076CED0(s32 id, s32 arg1, s32 arg2, s32 arg3) {
    u32 tag = 0xFFFFFFFF;
    s32 *request;

    request = func_L00_0076D158(id);
    if (request != 0) {
        func_L00_0076DD48(request, arg1, arg2, arg3);
        tag = request[1];
    }
    return tag;
}
