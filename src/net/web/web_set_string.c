/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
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

/* Sets a key and value in the manager's string table. */
void web_set_string(s32 key, s32 value) {
    WebManager *p;
    if (web_manager == NULL) {
        assert_fail(str_svbrowser_cpp, 0x6AD);
    }
    p = web_manager;
    if (p->string_table == 0) {
        assert_fail(str_svbrowser_cpp, 0x6AE);
    }
    p = web_manager;
    ui_string_table_add(p->string_table, (char *)key, (char *)value);
}
