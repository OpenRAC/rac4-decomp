/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"


typedef struct { void *vt; } NetObj;
typedef s32 (*Allocate)(u32);
typedef s32 (*Release)(s32);
typedef u32 (*NextWord)(void);
typedef s32 (*RegisterCallbacks)(Allocate, Release, NextWord, s32, s32);

extern void http_connection_init();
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

/* Constructs a secure HTTP connection on top of the plain one and, the first time, fills the
   crypto library's hook table and registers the allocation and random number callbacks. */
void https_connection_init(NetObj *connection) {
    http_connection_init(connection);
    connection->vt = https_connection_vtable;
    if (https_hooks_registered == 0) {
        void (**t)() = &https_ssl_hook_table[2];
        RegisterCallbacks first = (RegisterCallbacks)ssl_set_config;
        t[-2] = (void (*)())first;
        t[-1] = ssl_add_trusted_certificate;
        t[3] = ssl_link_pump;
        t[4] = ssl_shutdown;
        t[1] = ssl_link_create;
        t[2] = ssl_link_destroy;
        t[0] = func_01EDF5B8;
        first((Allocate)https_heap_alloc, (Release)https_heap_free, dme_random_word, 0x4000, 0x4000);
        https_hooks_registered = 1;
    }
}
