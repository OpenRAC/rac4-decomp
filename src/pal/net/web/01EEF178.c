/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad0[0xAC];
    void *fAC;
    u8 padB0[0x30C8 - 0xB0];
    const RegistryEntry *f30C8;
    s32 f30CC;
} WebManager;

extern void func_01EED528(s32);
extern s32 func_01F088D0(void *, char *, s32, s32, char *);
extern char D_0019C480[];

/* Opens an address in the web interface, first mapping it through the manager's string table.
   Returns 0 and sets error 0x1F if the manager is not ready. */
s32 func_01EEF178__pal(WebManager *manager, char *url, char *b) {
    const char *mapped_url;

    if (url == 0) {
        assert_fail(D_0019C480, 0x427);
    }
    if (manager->f30CC == 0) {
        func_01EED528(0x1F);
        if (manager->f30CC == 0) {
            assert_fail(D_0019C480, 0x42B);
        }
        return 0;
    }
    mapped_url = ui_form_fields_find_value(manager->f30C8, url);
    if (mapped_url != 0) {
        return func_01F088D0(manager->fAC, (char *)mapped_url, 0, 0, b);
    }
    return func_01F088D0(manager->fAC, url, 0, 0, b);
}
