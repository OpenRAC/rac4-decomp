#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Mode;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Sizes;

typedef struct {
    void *(*allocate)(s32);
    s32 (*resize)(void);
    void (*release)(s32);
} Memory;

typedef struct {
    u8 pad0[0xC];
    s32 address;
    u8 pad10[0x48];
    char *name;
    char *device;
    s32 f60;
    void (*callback)(void *);
    u8 pad68[4];
} Settings;

typedef struct {
    u8 data[0x18];
} Extra;

typedef struct {
    u8 pad0[0x261];
    u8 f261;
    u8 pad262[0x1538 - 0x262];
    s32 port;
} State;

extern s32 current_level;
extern State online_session_state;

extern void func_001633C0(s32);
extern s32 func_001633D0(void);
extern s32 func_01E9EB98(Mode *);
extern s32 func_01EC9288(Sizes *);
extern s32 func_01EA0200(void);
extern s32 func_01EC3408(void);
extern s32 func_01EB6918(Mode *);
extern s32 func_01EB2CB0(void);
extern s32 func_01EC92E8(Sizes *);
extern s32 func_01EB4B40(void);
extern s32 func_01ED2DF8(void);
extern s32 dme_set_allocator(Memory *);
extern void *libc_memset(void *, s32, s32);
extern s32 func_01E9DDD0(Settings *);
extern s32 func_00146D1C(char *, char *);
extern s32 func_00146D10(void);
extern s32 dme_initialize(Settings *, Extra *);
extern void func_01EA01F0(s32);
extern void net_set_address_rebind(s32);
extern void *func_0015DAC8(s32);
extern s32 func_0015DB08(void);
extern void func_0015DB48(s32);
extern void func_0015C778(void *);

static __inline__ s32 read_cycles(void) {
    s32 count = CpuGetCount();

    CpuSyncP();
    return count;
}

/* Starts the network library: seeds the random numbers, picks a port, hands over the buffer sizes and the memory
 * functions, and opens the session. Only for some values of the network state; 1 if the session cannot be opened. */
s32 net_library_start(void) {
    Mode mode;
    Sizes sizes;
    Memory memory;
    Settings settings;
    Extra extra;
    char name[0x40];
    char device[0x40];
    s32 state = current_level;
    char *used;

    if (state <= 0 || (state >= 0x29 && state < 0x51) || state == 0x1A0A || state == 0x25EC) {
        func_001633C0(read_cycles());
        online_session_state.port = func_001633D0() % 500 + 6000;
        func_01E9EB98(&mode);
        mode.f8 = 0;
        func_01EC9288(&sizes);
        sizes.f0 = 8;
        sizes.f4 = 0x20;
        sizes.fC = 0x10;
        sizes.f8 = 0x40;
        sizes.f10 = 0x40;
        func_01EA0200();
        func_01EC3408();
        func_01EB6918(&mode);
        func_01EB2CB0();
        func_01EC92E8(&sizes);
        func_01EB4B40();
        func_01ED2DF8();
        memory.allocate = func_0015DAC8;
        memory.resize = func_0015DB08;
        memory.release = func_0015DB48;
        dme_set_allocator(&memory);
        libc_memset(&settings, 0, sizeof(settings));
        libc_memset(&extra, 0, sizeof(extra));
        func_01E9DDD0(&settings);
        func_00146D1C(name, device);
        settings.address = func_00146D10();
        used = online_session_state.f261 ? name : 0;
        settings.name = used;
        settings.device = used;
        settings.callback = func_0015C778;
        settings.f60 = 1;
        if (dme_initialize(&settings, &extra) != 0) {
            return 1;
        }
        func_01EA01F0(3000);
        net_set_address_rebind(1);
    }
    return 0;
}
