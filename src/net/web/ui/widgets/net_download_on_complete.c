/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct NetDownload NetDownload;
struct NetDownload {
    char _p0[0x8B88];
    s32 total_size;
    s32 received_size;
};

void web_set_error(s32);
void timer_pause(void *);
void net_download_set_state(void *, s32);
void net_download_start_request(void *);

/* Finishes the download: when `succeeded` is zero or the byte count is short of the total, raises
   error 0x1D and sends the request again; then enters state 3. */
void net_download_on_complete(NetDownload *download, s32 arg1, s32 succeeded) {
    if ((succeeded == 0) || (download->received_size != download->total_size)) {
        web_set_error(0x1D);
        net_download_start_request(download);
    }
    timer_pause((u8 *)download + 0x8BC4);
    net_download_set_state(download, 3);
}
