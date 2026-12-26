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
} WebManagerSettings;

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

extern void web_set_error(s32);
extern void *heap_alloc(s32, s32, s32, s32, char *);
extern void web_manager_reset(Session *);
extern void *web_library_check_version(void *);
extern void web_sockets_startup(Session *);
extern void web_set_alt_interfaces(Session *, Handlers *);
extern void *libc_memset(void *, s32, s32);
extern void web_manager_copy_key(Session *, s32 *);
extern s32 web_manager_heap_alloc(s32);
extern s32 web_manager_heap_free(s32);
extern void xml_install_allocator(s32 (*)(s32));
extern void xml_install_deallocator(s32 (*)(s32));
extern void web_settings_init(Config *);
extern s32 web_load_settings_file(Config *, char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern void *urischeme_mgr_get_instance(void);
extern void urischeme_mgr_reset(void *, s32);
extern void web_create_connections(Session *);
extern void *ui_string_table_alloc(s32);
extern void ui_string_table_init(void *);
extern void *ui_form_alloc(s32);
extern void ui_form_fields_reset(void *);
extern void *web_page_heap_alloc(s32);
extern void web_page_init(void *, char *, s32, s32);
extern s32 web_get_error(void);
extern void *net_download_alloc(s32);
extern void net_download_construct(void *, char *, s32, s32, s32, void *, s32, s32);
extern void ui_register_widget_factories(void);
extern void web_manager_set_active(Session *);
extern void web_manager_create_plugin_manager(Session *);
extern void *timer_alloc(s32);
extern void timer_construct(void *, s32);
extern void web_input_set_mapping(CloseHandler, s32);
extern void web_input_apply_mapping(CloseHandler);
extern Session *web_get_manager(void);
extern s32 web_manager_load_state(Session *, Room *);
extern void web_manager_shutdown(Session *);
extern Session *web_manager;
extern char str_svbrowser_cpp[];
extern char str_none[];
extern char str_svo_browser_cfg[];
extern char str_cconfig_h[];
extern char web_manager_host_url_format[];
extern char D_0019C440[];

/* Host name of a configuration that was read. */
static inline char *config_host(Config *config) {
    if (!config->valid)
        assert_fail(str_cconfig_h, 0x23);
    return config->host;
}

/* Port of a configuration that was read. */
static inline s32 config_port(Config *config) {
    if (!config->valid)
        assert_fail(str_cconfig_h, 0x2D);
    return config->port;
}

/* Path of a configuration that was read. */
static inline char *config_path(Config *config) {
    if (!config->valid)
        assert_fail(str_cconfig_h, 0x37);
    return config->path;
}

/* A new list. */
static inline void *new_list(void) {
    void *list = ui_string_table_alloc(0x204);
    ui_string_table_init(list);
    return list;
}

/* A new timer. */
static inline void *new_timer(void) {
    void *timer = ui_form_alloc(0x28);
    ui_form_fields_reset(timer);
    return timer;
}

/* A new link to an address; role tells the first from the second. */
static inline void *new_link(char *url, s32 role) {
    void *link = web_page_heap_alloc(0x637C);
    web_page_init(link, url, role, -1);
    return link;
}

/* Writes an address: host, port and path. */
static inline void print_address(char *url, char *host, s32 port, char *path) {
    libc_sprintf(url, web_manager_host_url_format, host, port, path);
}

/* Writes an address that is one string already. */
static inline void print_name(char *url, char *name) {
    libc_sprintf(url, D_0019C440, name);
}

/* A new voice object on the first link. */
static inline void *new_voice(char *url, WebManagerSettings *settings) {
    void *voice = net_download_alloc(0x8CD8);
    net_download_construct(voice, url, 0, 0, 0, web_manager->fA4, web_manager->f84, settings->f20);
    return voice;
}

/* A new lock. */
static inline void *new_lock(void) {
    void *lock = timer_alloc(0x10);
    timer_construct(lock, 0);
    return lock;
}

/* Opens the network session: allocates it, copies the handlers, builds the address of the server and creates the links. */
Session *web_manager_create(WebManagerSettings *settings) {
    Config config;
    char url[0x104];
    char *text;
    Handlers *handlers;
    char *address;

    web_set_error(0);
    web_manager = heap_alloc(settings->handlers->f8, sizeof(Session), 0, 0, str_none);
    if (web_manager == NULL)
        assert_fail(str_svbrowser_cpp, 0x134);
    handlers = settings->handlers;
    if (handlers == NULL || handlers->f0 == NULL || handlers->f4 == NULL || handlers->f8 == 0 || handlers->fC == NULL
        || handlers->f10 == NULL)
        assert_fail(str_svbrowser_cpp, 0x13B);
    web_manager_reset(web_manager);
    web_manager->f78 = settings->handlers->f0;
    web_manager->f88 = settings->handlers->fC;
    web_manager->f84 = settings->handlers->f8;
    web_manager->f80 = settings->handlers->f4;
    web_manager->f8C = settings->handlers->f10;
    web_manager->f7C = settings->handlers->f0;
    web_library_check_version(settings->f18);
    web_sockets_startup(web_manager);
    text = url;
    if (settings->more->f8 != settings->handlers->f8)
        assert_fail(str_svbrowser_cpp, 0x153);
    handlers = settings->handlers;
    settings->more->f8 = handlers->f8;
    web_set_alt_interfaces(web_manager, settings->more);
    web_manager->f30C0 = 0;
    web_manager->f30B8 = 0;
    libc_memset(web_manager->buffer, 0, 0x3000);
    web_manager->fB0 = 0;
    web_manager->fB4 = 0;
    web_manager->f30BC = 0;
    if (settings->key == NULL)
        assert_fail(str_svbrowser_cpp, 0x163);
    web_manager_copy_key(web_manager, settings->key);
    xml_install_allocator(web_manager_heap_alloc);
    xml_install_deallocator(web_manager_heap_free);
    web_settings_init(&config);
    switch (settings->mode) {
    case 1:
        web_load_settings_file(&config, str_svo_browser_cfg);
        print_address(text, config_host(&config), config_port(&config), config_path(&config));
        break;
    case 2:
        if (settings->room == NULL)
            assert_fail(str_svbrowser_cpp, 0x183);
        print_name(text, settings->room->url);
        break;
    case 3:
        print_address(text, settings->address->name, settings->address->port, settings->address->path);
        break;
    default:
        assert_fail(str_svbrowser_cpp, 0x190);
        break;
    }
    urischeme_mgr_reset(urischeme_mgr_get_instance(), web_manager->f84);
    web_create_connections(web_manager);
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
                assert_fail(str_svbrowser_cpp, 0x1A0);
        }
    }
    if (web_manager->f30C4 == NULL)
        assert_fail(str_svbrowser_cpp, 0x1AC);
    {
        Session *s = web_manager;
        void *link;

        link = web_page_heap_alloc(0x637C);
        address = url;
        web_page_init(link, address, 0, -1);
        s->fA4 = link;
    }
    if (web_manager->fA4 == NULL)
        assert_fail(str_svbrowser_cpp, 0x1B4);
    if (web_get_error() != 0)
        return NULL;
    {
        Session *s = web_manager;

        s->fA8 = new_link(NULL, 1);
    }
    if (web_manager->fA8 == NULL)
        assert_fail(str_svbrowser_cpp, 0x1C4);
    {
        Session *s = web_manager;

        if (s->f30CC != 0) {
            s->fAC = new_voice(address, settings);
            if (web_manager->fAC == NULL)
                assert_fail(str_svbrowser_cpp, 0x1C9);
        }
    }
    ui_register_widget_factories();
    web_manager_set_active(web_manager);
    web_manager->enabled = 1;
    web_manager->f20 = 0;
    web_manager->f24 = 0;
    web_manager->f28 = 0;
    web_manager_create_plugin_manager(web_manager);
    {
        Session *s = web_manager;

        s->f30D8 = new_lock();
    }
    web_input_set_mapping(web_manager->f80, settings->f1C);
    web_input_apply_mapping(web_manager->f80);
    switch (settings->mode) {
    case 1:
    case 3:
        break;
    case 2:
        if (web_manager_load_state(web_get_manager(), settings->room) == 0) {
            web_manager_shutdown(web_get_manager());
            web_manager = NULL;
        }
        break;
    default:
        assert_fail(str_svbrowser_cpp, 0x1F5);
        break;
    }
    return web_manager;
}
