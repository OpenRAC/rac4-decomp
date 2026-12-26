/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad0[0xB8];
    char http_connection[0x8B7C - 0xB8];
    s32 state;
    s32 request_active;
} NetDownload;

extern s32 web_get_error(void);
extern void net_download_set_state(void *arg0, s32 arg1);
extern void net_download_close(s32 arg0, s32 arg1);
extern void http_connection_step(void *o);
extern s32 net_download_writes_done(NetDownload *a0);
extern void net_download_poll_write(NetDownload *a0);
extern void assert_fail(char *, s32);
extern char str_svdownload_manager_cpp[];

/* Download manager step: runs the sync hook, flushes a pending request, dispatches on state f8B7C (1 restarts, 3 finishes when `net_download_writes_done` is done, others assert), then runs the sync hook again. */
void net_download_update(NetDownload *a0) {
    s32 state = a0->state;

    if (web_get_error()) {
        net_download_set_state(a0, -1);
    }
    if (a0->request_active) {
        net_download_poll_write(a0);
    }
    switch (state) {
    case -1:
    case 0:
    case 2:
        break;
    case 1:
        net_download_close((s32)a0, 1);
        http_connection_step(a0->http_connection);
        break;
    case 3:
        if (net_download_writes_done(a0)) {
            a0->request_active = 0;
            net_download_close((s32)a0, 0);
            net_download_set_state(a0, 0);
        }
        break;
    default:
        assert_fail(str_svdownload_manager_cpp, 0xCA);
        break;
    }
    if (web_get_error()) {
        net_download_set_state(a0, -1);
    }
}
