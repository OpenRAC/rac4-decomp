/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x8B7C];
    s32 f8B7C;
} NetDownload;

typedef struct {
    u8 pad0[0xAC];
    NetDownload *downloader;
    u8 padB0[0x30C8 - 0xB0];
    RegistryEntry *form_fields;
    s32 has_downloader;
} WebManager;

extern void web_set_error(s32);
extern void net_download_update(NetDownload *);
extern void ui_form_fields_take_first(RegistryEntry *, char *, s32, char *, s32);
extern void web_manager_open_url(WebManager *, char *, char *);
extern char str_svbrowser_cpp[];

/* Returns 0 after asking for module 0x1F to start when it is not loaded yet. Otherwise polls the
   pending connection and, once two strings have arrived, hands them on; returns 1. */
s32 web_manager_update_downloads(WebManager *session) {
    char first_string[0x101];
    char second_string[0x101];

    if (session->has_downloader == 0) {
        web_set_error(0x1F);
        if (session->has_downloader == 0) {
            assert_fail(str_svbrowser_cpp, 0x753);
        }
        return 0;
    }
    if (session->downloader != 0) {
        net_download_update(session->downloader);
        if (session->downloader->f8B7C == 0 && ui_form_fields_has_value(session->form_fields) != 0) {
            ui_form_fields_take_first(session->form_fields, first_string, 0x101, second_string, 0x101);
            web_manager_open_url(session, first_string, second_string);
        }
    }
    return 1;
}
