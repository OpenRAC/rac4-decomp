/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xAC];
    void *downloader;
    u8 padB0[0x30C8 - 0xB0];
    const RegistryEntry *url_table;
    s32 is_ready;
} WebManager;

extern void web_set_error(s32);
extern s32 net_download_open(void *, char *, s32, s32, char *);
extern char str_svbrowser_cpp[];

/* Opens an address in the web interface, first mapping it through the manager's string table.
   Returns 0 and sets error 0x1F if the manager is not ready. */
s32 web_manager_open_url(WebManager *manager, char *url, char *b) {
    const char *mapped_url;

    if (url == 0) {
        assert_fail(str_svbrowser_cpp, 0x427);
    }
    if (manager->is_ready == 0) {
        web_set_error(0x1F);
        if (manager->is_ready == 0) {
            assert_fail(str_svbrowser_cpp, 0x42B);
        }
        return 0;
    }
    mapped_url = ui_form_fields_find_value(manager->url_table, url);
    if (mapped_url != 0) {
        return net_download_open(manager->downloader, (char *)mapped_url, 0, 0, b);
    }
    return net_download_open(manager->downloader, url, 0, 0, b);
}
