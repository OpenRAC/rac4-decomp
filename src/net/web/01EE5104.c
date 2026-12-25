/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"


typedef struct { void *vt; } NetObj;
typedef s32 (*Allocate)(u32);
typedef s32 (*Release)(s32);
typedef u32 (*NextWord)(void);
typedef s32 (*RegisterCallbacks)(Allocate, Release, NextWord, s32, s32);

extern void func_01EE9D90();
extern s32 func_01EE5000(s32);
extern s32 func_01EE503C(s32);
extern s32 ssl_set_config(Allocate, Release, NextWord, s32, s32);

extern void ssl_add_trusted_certificate();
extern void func_01EDF5B8();
extern void ssl_link_create();
extern void ssl_link_destroy();
extern void ssl_link_pump();
extern void ssl_shutdown();
extern u32 dme_random_word(void);
extern u8 D_0016FC48[];
extern s32 D_0016E370;
extern void (*D_0016E380[])();

/* Constructs a secure HTTP connection on top of the plain one and, the first time, fills the
   crypto library's hook table and registers the allocation and random number callbacks. */
void func_01EE5104(NetObj *connection) {
    func_01EE9D90(connection);
    connection->vt = D_0016FC48;
    if (D_0016E370 == 0) {
        void (**t)() = &D_0016E380[2];
        RegisterCallbacks first = (RegisterCallbacks)ssl_set_config;
        t[-2] = (void (*)())first;
        t[-1] = ssl_add_trusted_certificate;
        t[3] = ssl_link_pump;
        t[4] = ssl_shutdown;
        t[1] = ssl_link_create;
        t[2] = ssl_link_destroy;
        t[0] = func_01EDF5B8;
        first((Allocate)func_01EE5000, (Release)func_01EE503C, dme_random_word, 0x4000, 0x4000);
        D_0016E370 = 1;
    }
}
