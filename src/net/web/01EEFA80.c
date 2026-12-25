/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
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

/* Sets a key and value in the manager's string table. */
void func_01EEFA80(s32 key, s32 value) {
    WebManager *p;
    if (web_manager == NULL) {
        assert_fail(D_0019C400, 0x6AD);
    }
    p = web_manager;
    if (p->f30C4 == 0) {
        assert_fail(D_0019C400, 0x6AE);
    }
    p = web_manager;
    func_01F0435C(p->f30C4, (char *)key, (char *)value);
}
