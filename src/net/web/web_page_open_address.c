/* cflags: @ee296 @eeas -Os -fno-rerun-cse-after-loop -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_cpage_cpp[];
extern char str_get[];
extern s32 web_page_resolve_relative_path(u8 *, char *, char *);
extern char *web_page_get_current_url(u8 *);
extern s32 web_page_load_url(u8 *, char *, void *, s32, s32, char *);
extern s32 web_page_find_link_prefix(u8 *, char *);
extern s32 web_page_close(u8 *);
extern void *web_copy_string(void *, const void *, s32);
extern u8 *web_get_manager(void);
extern char *url_history_get_current(void *);
extern void assert_fail(const char *, s32);

/* Opens an address in the page that its target names, first made absolute with the path of the page it stands on.
 * The do { } while (0) keeps the address and the path in registers of their own. */
s32 web_page_open_address(u8 *page, char *address, u32 target) {
    char full[0x101];
    char *path;
    u8 *window;
    s32 keep;
    s32 i;

    if (address == NULL) {
        assert_fail(str_cpage_cpp, 0x2BF);
    }
    keep = 1;
    for (i = 0; i < 0x101; i++) {
        full[i] = 0;
    }
    path = address;
    window = page;
    switch (target) {
    case 0:
    case 1:
        break;
    case 3:
        window = *(u8 **)(web_get_manager() + 0xA8);
        break;
    case 2:
        if (web_page_find_link_prefix(page, address) == 0) {
            web_copy_string(full, web_page_get_current_url(*(u8 **)(web_get_manager() + 0xA4)), 0x101);
            web_page_resolve_relative_path(page, full, address);
            path = full;
        } else {
            path = address;
        }
        window = *(u8 **)(web_get_manager() + 0xA8);
        *(s32 *)(window + 0x3A30) = 1;
        break;
    case 5:
        web_copy_string(full, url_history_get_current(*(u8 **)(web_get_manager() + 0xA4) + 0x3AD8), 0x101);
        path = full;
        window = *(u8 **)(web_get_manager() + 0xA4);
        web_page_close(page);
        break;
    case 6:
        do {
            path = address;
            web_copy_string(full, url_history_get_current(*(u8 **)(web_get_manager() + 0xA8) + 0x3AD8), 0x101);
        } while (0);
        if (web_page_find_link_prefix(page, address) == 0) {
            web_page_resolve_relative_path(page, full, address);
            path = full;
        }
        window = *(u8 **)(web_get_manager() + 0xA4);
        web_page_close(page);
        break;
    case 4:
        web_page_close(page);
        return 1;
    case 7:
    case 8:
        keep = 0;
        break;
    default:
        assert_fail(str_cpage_cpp, 0x301);
        break;
    }
    return web_page_load_url(window, path, NULL, 0, keep, str_get);
}
