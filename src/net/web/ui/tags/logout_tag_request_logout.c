/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B10];
    s32 state;
};

s32 web_get_manager();
void web_manager_request_logout(s32);
void assert_fail(void *, s32);
extern s32 str_logout_tag_cpp[];

/* Asserts that the state is not null and, unless it is flagged at +0x5B10, passes the object
   from `web_get_manager` to `web_manager_request_logout`. */
void logout_tag_request_logout(s32 arg0, WebPage *arg1) {
    s32 temp_v0;

    if (arg1 == NULL) {
        assert_fail(str_logout_tag_cpp, 0x36);
    }
    if (arg1->state == 0) {
        temp_v0 = web_get_manager();
        if (temp_v0 == 0) {
            assert_fail(str_logout_tag_cpp, 0x3B);
        }
        web_manager_request_logout(temp_v0);
    }
}
