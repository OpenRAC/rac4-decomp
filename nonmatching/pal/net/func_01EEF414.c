/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 652 / disc 660.
 *
 * Uses the provider arities for 01EEF28C, 01F09218 and 01EF072C and applies the evidenced signed option-word contract. See func_01EEF414.md for the follow-up.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EEF414 nonmatching/pal/net/func_01EEF414.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"
#include "net_registry.h"

typedef struct {
    u8 pad00[0x3A30];
    s32 active;
} NetworkChannel;

typedef struct NetworkClock NetworkClock;
typedef struct {
    u8 pad00[0x64];
    void (*advance)(NetworkClock *);
} ClockMethods;
struct NetworkClock {
    const ClockMethods *methods;
};

typedef struct NetworkOptions NetworkOptions;
typedef struct {
    u8 pad00[0x1C];
    void (*setOption)(NetworkOptions *, u32);
} OptionsMethods;
struct NetworkOptions {
    u8 pad00[0x10];
    const OptionsMethods *methods;
};

typedef struct NetworkRouter NetworkRouter;
typedef struct NetworkOptionSource NetworkOptionSource;

typedef struct {
    u8 pad00[0x18];
    s32 selectChannel;
    u8 pad1C[8];
    s32 tickClock;
    u8 pad28[0x54];
    NetworkClock *clock;
    u8 pad80[0x24];
    NetworkChannel *local;
    NetworkChannel *alternate;
    NetworkRouter *router;
    u8 padB0[0x30C8 - 0xB0];
    RegistryEntry *registry;
    s32 online;
    char *callbackRecord;
    s64 selected;
} NetworkModule;

extern char D_0019C480[];
extern s32 func_01EED598__pal(void);
extern s32 func_01EEE13C(void);
extern s32 func_01EEF164(void *);
extern s32 func_01EF072C(void);
extern s32 func_01EE635C(void *);
extern s32 func_01F07C34(void);
extern s32 func_01F07BCC(NetworkOptionSource *, s32 *);
extern s32 func_01EEE45C(void);
extern s32 func_01EEFD40(NetworkModule *);
extern void func_01EEF25C(NetworkModule *);
extern void func_01EEF28C(u8 *, s32 *);
extern s32 func_01F09218(NetworkRouter *);
extern void func_01EEF358(s32, s32);
extern void func_01F04C74(char *, s32);
extern s32 func_01EEF3F8(s32, s32);

/* Service pending network channels and dispatch the current update mode. */
void func_01EEF414(NetworkModule *module, s32 mode)
{
    struct {
        s32 address;
        s32 option;
    } event;
    s32 callbackMode;
    char *callbackRecord;
    s64 selected;

    if (func_01EED598__pal() != 0)
        return;

    if (module->local == NULL || module->alternate == NULL)
        func_01F0C090(D_0019C480, 0x4E6);

    func_01EEE13C();
    func_01EF072C();
    if (func_01EEF164(module) != 0) {
        s32 alternateStatus;
        s32 localStatus;
        event.address = 0;
        alternateStatus = func_01EE635C(module->alternate);
        localStatus = func_01EE635C(module->local);
        if (alternateStatus == 0 && localStatus == 0) {
            event.option = 1;
            if (func_01F07BCC((NetworkOptionSource *)func_01F07C34(), &event.option) != 0) {
                NetworkOptions *options;
                if ((u32)event.option >= 2u)
                    func_01F0C090(D_0019C480, 0x508);
                options = (NetworkOptions *)func_01EEE45C();
                options->methods->setOption(options, event.option);
            }
        }
        if (module->online != 0)
            func_01EEFD40(module);
        func_01EEF25C(module);

        switch (mode) {
        case 0:
            func_01EEF28C((u8 *)module, &event.address);
            selected = event.address;
            if (module->selectChannel != 0) {
                if (selected == 0)
                    goto dispatchZero;
                if (module->online != 0) {
                    if (func_01F09218(module->router) == 0)
                        goto dispatchZero;
                }
                func_01EEF358((s32)module, event.address);
            }
        dispatchZero:
            callbackRecord = module->callbackRecord;
            callbackMode = 0;
            goto tick;
        case 1:
            func_01EEF28C((u8 *)module, &event.address);
            callbackRecord = module->callbackRecord;
            callbackMode = 1;
        tick:
            func_01F04C74(callbackRecord, callbackMode);
            if (module->tickClock != 0)
                module->clock->methods->advance(module->clock);
            break;
        case 2:
            if (module->local->active != 0)
                event.address = (s32)module->local;
            else if (module->alternate->active != 0)
                event.address = (s32)module->alternate;
            selected = event.address;
            if (module->selectChannel != 0) {
                if (selected == 0)
                    goto dispatchTwo;
                if (module->online != 0) {
                    if (func_01F09218(module->router) == 0)
                        goto dispatchTwo;
                }
                func_01EEF358((s32)module, event.address);
            }
        dispatchTwo:
            func_01F04C74(module->callbackRecord, 2);
            break;
        }
        if (module->local != NULL)
            func_01EEF3F8((s32)module, (s32)module->local);
        if (module->alternate != NULL)
            func_01EEF3F8((s32)module, (s32)module->alternate);
    }
    func_01EEE13C();
    func_01EF072C();
}
