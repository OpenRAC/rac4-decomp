/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RedirectTag RedirectTag;
struct RedirectTag {
    char _p0[0xB4];
    s32 url;
    s32 has_redirected;
};

s32 web_copy_string(s32, void *, s32);
extern s32 str_redirect_tag[];

/* Clears the words at +0xB4 and +0xB8. */
void redirect_tag_set_defaults(RedirectTag *self) {
    web_copy_string((void *)((u8 *)self + 0x38), str_redirect_tag, 0x40);
    self->url = 0;
    self->has_redirected = 0;
}
