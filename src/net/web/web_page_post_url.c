/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_post[];
extern s32 web_page_load_url(s32, char *, void *, s32, s32, u8 *);

/* Starts a page request with the default data at `str_post`. */
s32 web_page_post_url(s32 page, char *url, void *fields, s32 option, s32 flag)
{
    return web_page_load_url(page, url, fields, option, flag, str_post);
}
