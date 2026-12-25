/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

extern s32 mp_session[];
extern s32 func_L00_0076D220(s32, s32, s32);
extern void func_L00_0076E188(s32, s32, s32);

/* Finds the file request named by the tag in the download reply and hands the reply to its
   handler. */
void func_L00_0076D050(s32 reply, s32 arg1) {
    s32 request;

    request = func_L00_0076D220(*(s32 *)((u32)mp_session[0] + 0x40), reply + 0x1E4, 0);
    if (request != 0) {
        func_L00_0076E188(request, reply, arg1);
    }
}
