/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);
extern s32 web_page_find_link_prefix(s32 arg0, char *arg1);
extern void web_copy_string(char *dst, char *src, u32 size);
extern s32 web_get_manager(void);
extern s32 url_history_is_current(s32 arg0, const void *arg1);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_page_history_cpp[];

typedef struct {
    char e[32][0x101];
    s32 n;
} UrlHistory;

// Appends the 0x101-byte name url to the 32-entry history at history, shifting out the oldest when full.
void url_history_push(UrlHistory *history, char *url) {
    s32 i;
    char *p;
    char *q;

    if (url == 0 || (u32)libc_strlen((u8 *)url) > 0x100) {
        assert_fail(str_page_history_cpp, 0x3A);
    }
    if (history->n != 0 && url_history_is_current((s32)history, url) != 0) {
        return;
    }
    if (web_page_find_link_prefix(*(s32 *)(web_get_manager() + 0xA4), url) == 0) {
        assert_fail(str_page_history_cpp, 0x57);
    }
    if (history->n >= 0x20) {
        if (history->n != 0x20) {
            assert_fail(str_page_history_cpp, 0x5D);
        }
        history->n--;
        p = (char *)history;
        i = 0x1E;
        do {
            q = p + 0x101;
            i--;
            web_copy_string(p, q, 0x101);
            p = q;
        } while (i >= 0);
    }
    web_copy_string(history->e[history->n], url, 0x101);
    history->n++;
}
