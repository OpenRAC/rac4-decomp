/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_state.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebHost WebHost;
typedef struct { char _p0[0xC]; void (*report_error)(WebHost *, s32); } Vt;
struct WebHost { char _p0[0x10]; Vt *methods; };
s32 web_get_manager(void);
WebHost *web_get_host();
/* Records the first network error and reports it to the host interface; does nothing if one is
   already set or the code is 0. */
void web_set_error(s32 error) {
    WebHost *host;
    if (web_error_code != 0) {
        return;
    }
    if (error == 0) {
        return;
    }
    web_error_code = error;
    if (web_get_manager() == 0) {
        return;
    }
    host = web_get_host();
    if (host == 0) {
        return;
    }
    host->methods->report_error(host, error);
}
