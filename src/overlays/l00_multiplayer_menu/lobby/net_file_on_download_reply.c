/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session[];
extern s32 net_file_find_request(s32, s32, s32);
extern void net_file_handle_download_reply(s32, s32, s32);

/* Finds the file request named by the tag in the download reply and hands the reply to its
   handler. */
void net_file_on_download_reply(s32 reply, s32 arg1) {
    s32 request;

    request = net_file_find_request(*(s32 *)((u32)mp_session[0] + 0x40), reply + 0x1E4, 0);
    if (request != 0) {
        net_file_handle_download_reply(request, reply, arg1);
    }
}
