/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x30C4];
    NetworkStringTable *f30C4;
};

extern WebManager *web_manager;
extern char D_0019C400[];

/* Passes a key to the manager's string table, probably removing its entry. */
void func_01EEFB08(s32 key) {
    WebManager *p;
    if (web_manager == NULL) {
        assert_fail(D_0019C400, 0x6B4);
    }
    p = web_manager;
    if (p->f30C4 == 0) {
        assert_fail(D_0019C400, 0x6B5);
    }
    p = web_manager;
    func_01F0443C(p->f30C4, (const char *)key);
}
