/* cflags: @ee296 -Os -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 name[0x101];
    char path[0x103];
    s32 port;
} Address;

typedef struct {
    u8 pad0[0x280];
    char url[4];
} Room;

typedef void (*OpenHandler)(void);
typedef s32 (*CloseHandler)(void);
typedef void (*ReadHandler)(s32);
typedef s32 (*WriteHandler)(s32);

typedef struct {
    OpenHandler f0;
    CloseHandler f4;
    s32 f8;
    ReadHandler fC;
    WriteHandler f10;
} Handlers;

typedef struct {
    s32 *key;
    Handlers *handlers;
    Handlers *more;
    s32 mode;
    Address *address;
    Room *room;
    void *f18;
    s32 f1C;
    s32 f20;
} Settings;

typedef struct {
    char host[0x40];
    s32 port;
    char path[0x100];
    s32 valid;
} Config;

typedef struct {
    u8 pad0[0x18];
    s32 enabled;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    s32 f28;
    u8 pad2C[0x78 - 0x2C];
    OpenHandler f78;
    OpenHandler f7C;
    CloseHandler f80;
    s32 f84;
    ReadHandler f88;
    WriteHandler f8C;
    u8 pad90[0xA4 - 0x90];
    void *fA4;
    void *fA8;
    void *fAC;
    s32 fB0;
    s32 fB4;
    u8 buffer[0x3000];
    s32 f30B8;
    s32 f30BC;
    s32 f30C0;
    void *f30C4;
    void *f30C8;
    s32 f30CC;
    u8 pad30D0[0x30D8 - 0x30D0];
    void *f30D8;
    u8 pad30DC[0x3140 - 0x30DC];
} Session;

extern void func_01EED528(s32);
extern void *func_01EF04A4(s32, s32, s32, s32, char *);
extern void func_01EEE0BC(Session *);
extern void *func_01F0BFDC(void *);
extern void func_01EEFE4C(Session *);
extern void func_01EEEC8C(Session *, Handlers *);
extern void *libc_memset(void *, s32, s32);
extern void func_01EEE588(Session *, s32 *);
extern s32 func_01EEE51C(s32);
extern s32 func_01EEE558(s32);
extern void func_01EE4DD8(s32 (*)(s32));
extern void func_01EE4DE4(s32 (*)(s32));
extern void func_01EEDA60(Config *);
extern s32 func_01EEDAA8(Config *, char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern void *func_01F07100(void);
extern void func_01F074CC(void *, s32);
extern void func_01EEF8F4(Session *);
extern void *func_01F042B8(s32);
extern void func_01F042F4(void *);
extern void *func_01F09F0C(s32);
extern void func_01F09F48(void *);
extern void *func_01EE5B64(s32);
extern void func_01EE5CF0(void *, char *, s32, s32);
extern s32 web_get_error(void);
extern void *func_01F0845C(s32);
extern void func_01F085A8(void *, char *, s32, s32, s32, void *, s32, s32);
extern void func_01EF2E24(void);
extern void func_01EEF16C(Session *);
extern void func_01EEF83C(Session *);
extern void *func_01EF0B3C(s32);
extern void func_01EF0ADC(void *, s32);
extern void func_01EED628(CloseHandler, s32);
extern void func_01EED7A8(CloseHandler);
extern Session *func_01EEE12C(void);
extern s32 func_01EEF074(Session *, Room *);
extern void func_01EEEE20(Session *);
extern Session *web_manager;
extern char D_0019C400[];
extern char D_0019C410[];
extern char D_0019C418[];
extern char D_0019C428[];
extern char D_0019C438[];
extern char D_0019C440[];

/* Host name of a configuration that was read. */
static inline char *config_host(Config *config) {
    if (!config->valid)
        assert_fail(D_0019C428, 0x23);
    return config->host;
}

/* Port of a configuration that was read. */
static inline s32 config_port(Config *config) {
    if (!config->valid)
        assert_fail(D_0019C428, 0x2D);
    return config->port;
}

/* Path of a configuration that was read. */
static inline char *config_path(Config *config) {
    if (!config->valid)
        assert_fail(D_0019C428, 0x37);
    return config->path;
}

/* A new list. */
static inline void *new_list(void) {
    void *list = func_01F042B8(0x204);
    func_01F042F4(list);
    return list;
}

/* A new timer. */
static inline void *new_timer(void) {
    void *timer = func_01F09F0C(0x28);
    func_01F09F48(timer);
    return timer;
}

/* A new link to an address; role tells the first from the second. */
static inline void *new_link(char *url, s32 role) {
    void *link = func_01EE5B64(0x637C);
    func_01EE5CF0(link, url, role, -1);
    return link;
}

/* Writes an address: host, port and path. */
static inline void print_address(char *url, char *host, s32 port, char *path) {
    libc_sprintf(url, D_0019C438, host, port, path);
}

/* Writes an address that is one string already. */
static inline void print_name(char *url, char *name) {
    libc_sprintf(url, D_0019C440, name);
}

/* A new voice object on the first link. */
static inline void *new_voice(char *url, Settings *settings) {
    void *voice = func_01F0845C(0x8CD8);
    func_01F085A8(voice, url, 0, 0, 0, web_manager->fA4, web_manager->f84, settings->f20);
    return voice;
}

/* A new lock. */
static inline void *new_lock(void) {
    void *lock = func_01EF0B3C(0x10);
    func_01EF0ADC(lock, 0);
    return lock;
}

/* Opens the network session: allocates it, copies the handlers, builds the address of the server and creates the links. */
Session *func_01EEE654(Settings *settings) {
    Config config;
    char url[0x104];
    char *text;
    Handlers *handlers;
    char *address;

    func_01EED528(0);
    web_manager = func_01EF04A4(settings->handlers->f8, sizeof(Session), 0, 0, D_0019C410);
    if (web_manager == NULL)
        assert_fail(D_0019C400, 0x134);
    handlers = settings->handlers;
    if (handlers == NULL || handlers->f0 == NULL || handlers->f4 == NULL || handlers->f8 == 0 || handlers->fC == NULL
        || handlers->f10 == NULL)
        assert_fail(D_0019C400, 0x13B);
    func_01EEE0BC(web_manager);
    web_manager->f78 = settings->handlers->f0;
    web_manager->f88 = settings->handlers->fC;
    web_manager->f84 = settings->handlers->f8;
    web_manager->f80 = settings->handlers->f4;
    web_manager->f8C = settings->handlers->f10;
    web_manager->f7C = settings->handlers->f0;
    func_01F0BFDC(settings->f18);
    func_01EEFE4C(web_manager);
    text = url;
    if (settings->more->f8 != settings->handlers->f8)
        assert_fail(D_0019C400, 0x153);
    handlers = settings->handlers;
    settings->more->f8 = handlers->f8;
    func_01EEEC8C(web_manager, settings->more);
    web_manager->f30C0 = 0;
    web_manager->f30B8 = 0;
    libc_memset(web_manager->buffer, 0, 0x3000);
    web_manager->fB0 = 0;
    web_manager->fB4 = 0;
    web_manager->f30BC = 0;
    if (settings->key == NULL)
        assert_fail(D_0019C400, 0x163);
    func_01EEE588(web_manager, settings->key);
    func_01EE4DD8(func_01EEE51C);
    func_01EE4DE4(func_01EEE558);
    func_01EEDA60(&config);
    switch (settings->mode) {
    case 1:
        func_01EEDAA8(&config, D_0019C418);
        print_address(text, config_host(&config), config_port(&config), config_path(&config));
        break;
    case 2:
        if (settings->room == NULL)
            assert_fail(D_0019C400, 0x183);
        print_name(text, settings->room->url);
        break;
    case 3:
        print_address(text, settings->address->name, settings->address->port, settings->address->path);
        break;
    default:
        assert_fail(D_0019C400, 0x190);
        break;
    }
    func_01F074CC(func_01F07100(), web_manager->f84);
    func_01EEF8F4(web_manager);
    {
        Session *s = web_manager;

        s->fA4 = NULL;
        s->fA8 = NULL;
        s->fAC = NULL;
        s->f30C4 = new_list();
    }
    {
        Session *s = web_manager;

        if (s->f30CC != 0) {
            s->f30C8 = new_timer();
            if (web_manager->f30C8 == NULL)
                assert_fail(D_0019C400, 0x1A0);
        }
    }
    if (web_manager->f30C4 == NULL)
        assert_fail(D_0019C400, 0x1AC);
    {
        Session *s = web_manager;
        void *link;

        link = func_01EE5B64(0x637C);
        address = url;
        func_01EE5CF0(link, address, 0, -1);
        s->fA4 = link;
    }
    if (web_manager->fA4 == NULL)
        assert_fail(D_0019C400, 0x1B4);
    if (web_get_error() != 0)
        return NULL;
    {
        Session *s = web_manager;

        s->fA8 = new_link(NULL, 1);
    }
    if (web_manager->fA8 == NULL)
        assert_fail(D_0019C400, 0x1C4);
    {
        Session *s = web_manager;

        if (s->f30CC != 0) {
            s->fAC = new_voice(address, settings);
            if (web_manager->fAC == NULL)
                assert_fail(D_0019C400, 0x1C9);
        }
    }
    func_01EF2E24();
    func_01EEF16C(web_manager);
    web_manager->enabled = 1;
    web_manager->f20 = 0;
    web_manager->f24 = 0;
    web_manager->f28 = 0;
    func_01EEF83C(web_manager);
    {
        Session *s = web_manager;

        s->f30D8 = new_lock();
    }
    func_01EED628(web_manager->f80, settings->f1C);
    func_01EED7A8(web_manager->f80);
    switch (settings->mode) {
    case 1:
    case 3:
        break;
    case 2:
        if (func_01EEF074(func_01EEE12C(), settings->room) == 0) {
            func_01EEEE20(func_01EEE12C());
            web_manager = NULL;
        }
        break;
    default:
        assert_fail(D_0019C400, 0x1F5);
        break;
    }
    return web_manager;
}
