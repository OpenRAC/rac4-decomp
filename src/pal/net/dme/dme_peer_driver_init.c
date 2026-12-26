/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u8 bytes[8]; } NetAddress;

typedef struct {
    s32 words[10];
    void *optional;
    void (*callback1)(s32, NetAddress, s32, s32, s32);
    void (*callback2)(s32, s32, s32);
    void (*callback3)(void);
    s32 reserved;
} NetSetup;

typedef struct {
    u8 pad00[0x6C];
    s32 (*setup)(NetSetup *, void *);
    u8 pad70[0x14];
    s32 port;
    s32 f88;
    s32 f8C;
    s32 f90;
} NetDriver;

extern NetDriver *D_00167FC0;
extern u8 *dme_runtime_pal;
extern s32 dme_peer_transport_initialized;
extern s32 dme_peer_keys_enabled;
extern u8 dme_peer_key_block[];
extern void *libc_memset(void *dest, s32 value, u32 size);
extern void dme_inject_packet(s32, NetAddress, s32, s32, s32);
extern void func_01EA5688(s32, s32, s32);
extern void func_01EA56D0(void);

/* Initializes the network driver once and records successful setup. */
s32 dme_peer_driver_init(void)
{
    NetSetup setup;
    NetDriver *driver;
    s32 enable;

    if (dme_peer_transport_initialized == 0 && D_00167FC0 != NULL) {
        libc_memset(&setup, 0, sizeof(setup));
        driver = D_00167FC0;
        enable = dme_peer_keys_enabled;
        setup.words[0] = driver->port;
        setup.words[6] = driver->f88;
        setup.words[7] = driver->f8C;
        setup.words[8] = driver->f90;
        setup.callback1 = dme_inject_packet;
        setup.callback2 = func_01EA5688;
        setup.callback3 = func_01EA56D0;
        setup.words[1] = 0x100;
        setup.words[2] = 0x202;
        setup.words[3] = 0x2000;
        setup.words[4] = 0x2000;
        setup.words[5] = 0x1E;
        if (enable) {
            setup.optional = dme_peer_key_block;
        } else {
            setup.optional = NULL;
        }
        if (D_00167FC0->setup(&setup, dme_runtime_pal + 0x14) != 0) {
            return 0x25;
        }
        dme_peer_transport_initialized = 1;
    }
    return 0;
}
