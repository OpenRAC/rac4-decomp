/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebPage WebPage;
typedef struct RedirectTag RedirectTag;
struct RedirectTag {
    char _p0[0xB4];
    s32 url;
    s32 has_redirected;
};
struct WebPage {
    char _p0[0x5B10];
    s32 f5B10;
};

void web_page_open_address(void *, s32, s32);
void assert_fail(void *, s32);
extern s32 str_redirect_tag_cpp[];

/* Runs the action at +0xB4 once, marking +0xB8, unless the state is flagged at +0x5B10. */
void redirect_tag_update(RedirectTag *self, WebPage *state) {
    if (state == NULL) {
        assert_fail(str_redirect_tag_cpp, 0x40);
    }
    if ((state->f5B10 == 0) && (self->has_redirected == 0)) {
        web_page_open_address(state, self->url, 0);
        self->has_redirected = 1;
    }
}
