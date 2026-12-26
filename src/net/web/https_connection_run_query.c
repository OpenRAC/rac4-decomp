/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HttpsConnection HttpsConnection;
struct HttpsConnection {
    char _p0[0x8AC4];
    s32 secure_session;
    s32 secure_state;
};

s32 assert_fail(void *, s32);
extern s32 (*https_link_pump_hook)(s32 *, s32);
extern s32 str_http_secure_cpp;

/* Passes `value` and the object's secure session handle to a crypto library hook and records the
   result, asserting when the hook returns non-zero. */
void https_connection_run_query(HttpsConnection *connection, s32 *value) {
    s32 temp_v0;
    s32 t;

    t = connection->secure_session;
    *value = connection->secure_state;
    temp_v0 = https_link_pump_hook(value, t);
    connection->secure_state = (s32) *value;
    if (temp_v0 != 0) {
        assert_fail(&str_http_secure_cpp, 0x162);
    }
}
