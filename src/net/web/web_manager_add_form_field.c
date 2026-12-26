/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x30C8];
    void *form_fields;
    s32 has_downloader;
} WebManager;
extern void web_set_error(s32);
extern void ui_form_fields_set(void *, s32, s32);
extern WebManager *web_manager;
extern char str_svbrowser_cpp[];

/* Returns the session object, complaining when the module or the session is missing. */
static inline void *session(void) {
    if (web_manager == 0) {
        assert_fail(str_svbrowser_cpp, 0x6C2);
    }
    if (web_manager->form_fields == 0) {
        assert_fail(str_svbrowser_cpp, 0x6C3);
    }
    return web_manager->form_fields;
}

/* Forwards the request to the session object once the module is started. */
void web_manager_add_form_field(s32 a0, s32 a1) {
    if (web_manager->has_downloader == 0) {
        web_set_error(0x1F);
        if (web_manager->has_downloader == 0) {
            assert_fail(str_svbrowser_cpp, 0x6BE);
            return;
        }
    } else {
        ui_form_fields_set(session(), a0, a1);
    }
}
