#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* passes a buffer and the global values to `libc_sprintf`, then hands a 3-word block to `mp_message_send` */
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void mp_message_send(void *arg0);
extern s8 match_results_destination_format[];
extern s32 match_results_destination_message_type;

/* Builds a request holding the current request type, a target value and a text formatted from
   two arguments, and sends it. */
void mp_match_results_send_destination(s32 target, s32 arg1, s32 arg2) {
    struct {
        s32 sp[3];
        s8 pad[15];
        s8 buf[0x185];
    } request;

    request.sp[0] = match_results_destination_message_type;
    request.sp[1] = 1;
    libc_sprintf(request.buf, match_results_destination_format, arg1, arg2);
    request.sp[2] = target;
    mp_message_send(request.sp);
}
