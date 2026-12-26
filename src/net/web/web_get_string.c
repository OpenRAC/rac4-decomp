/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x30C4];
    NetworkStringTable *string_table;
};

extern WebManager *web_manager;
extern char str_svbrowser_cpp[];

/* Passes a key to the manager's string table, probably removing its entry. */
s32 web_get_string(s32 key) {
    WebManager *p;
    if (web_manager == NULL) {
        assert_fail(str_svbrowser_cpp, 0x6B4);
    }
    p = web_manager;
    if (p->string_table == 0) {
        assert_fail(str_svbrowser_cpp, 0x6B5);
    }
    p = web_manager;
    return ui_string_table_find(p->string_table, (const char *)key);
}
