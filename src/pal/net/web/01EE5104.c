/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { void *vt; } Obj;
extern void http_connection_init();
typedef s32 (*Allocate)(u32);
typedef s32 (*Release)(s32);
typedef u32 (*NextWord)(void);
typedef s32 (*RegisterCallbacks)(Allocate, Release, NextWord, s32, s32);

extern s32 https_heap_alloc(s32);
extern s32 https_heap_free(s32);
extern s32 ssl_set_config(Allocate, Release, NextWord, s32, s32);
extern void ssl_add_trusted_certificate();
extern void func_01EDF5B8();
extern void ssl_link_create();
extern void ssl_link_destroy();
extern void ssl_link_pump();
extern void ssl_shutdown();
extern u32 dme_random_word(void);
extern u8 https_connection_vtable[];
extern s32 https_hooks_registered;
extern void (*https_ssl_hook_table[])();

/* Constructor: base constructor, sets the vtable, and on first use fills the callback table and calls its first entry. */
void func_01EE5104__pal(Obj *connection) {
    http_connection_init(connection);
    connection->vt = https_connection_vtable;
    if (https_hooks_registered == 0) {
        void (**t)() = &https_ssl_hook_table[2];
        RegisterCallbacks first = ssl_set_config;
        t[-2] = (void (*)())first;
        t[-1] = ssl_add_trusted_certificate;
        t[3] = ssl_link_pump;
        t[4] = ssl_shutdown;
        t[1] = ssl_link_create;
        t[2] = ssl_link_destroy;
        t[0] = func_01EDF5B8;
        first((Allocate)https_heap_alloc, https_heap_free, dme_random_word, 0x4000, 0x4000);
        https_hooks_registered = 1;
    }
}
