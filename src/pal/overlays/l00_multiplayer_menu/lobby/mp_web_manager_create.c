#include "common.h"
#include "menu_network_session.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Type1 {
    s8 f0[11];
} Type1;

typedef struct WebAddressSettings {
    s8 f0[0x101];
    Type1 f101;
    s8 pad10C[0xF6];
    u8 pad202[2];
    s32 f204;
} WebAddressSettings;

typedef struct Type7 {
    s8 f0[16];
    s32 f10;
} Type7;

typedef struct Type3 {
    s32 f0;
    Type7 f4;
    u8 pad18[0x30];
    s32 f48;
} Type3;

typedef struct Type4 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type4;

typedef struct WebManagerConfig {
    Type3 *f0;
    Type4 *f4;
    Type4 *f8;
    s32 fC;
    WebAddressSettings *f10;
    void *f14;
    const char *f18;
    void *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} WebManagerConfig;

typedef struct WebManagerSetup {
    WebAddressSettings f0;
    u8 pad208[8];
    WebManagerConfig f210;
    Type3 f240;
    u8 pad28C[4];
    Type4 f290;
    u8 pad2A4[0xC];
    Type4 f2B0;
    u8 pad2C4[0xC];
} WebManagerSetup;

extern const Type1 str_index_html;
extern s8 str_static_gargbage[];
extern char mp_web_client_version_text[];
extern const Type7 str_abcdefghijklmnopqrst;
extern s32 D_0021DFF4__pal;
extern s32 D_0021DFF8__pal;
extern s32 D_0021DFFC__pal;
extern s32 D_0021E000__pal;
extern s32 D_0021E004__pal;
extern void web_address_settings_init(void *);
extern s32 libc_sprintf(s8 *, s8 *, ...);
extern void web_manager_settings_init(u8 *);
extern s32 func_00146D10(void);
extern u8 *web_manager_create(WebManagerConfig *);

/* Builds the web manager's configuration on the stack (name, five values from globals, an
   application id) and creates it, keeping the handle. */
void mp_web_manager_create(void) {
    WebManagerSetup config;
    s32 value;
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;

    web_address_settings_init(&config.f0);
    libc_sprintf(config.f0.f0, str_static_gargbage);
    config.f0.f204 = 0;
    config.f0.f101 = str_index_html;

    web_manager_settings_init((u8 *)&config.f210);
    config.f240.f0 = 1;
    config.f240.f4 = str_abcdefghijklmnopqrst;
    value = func_00146D10();

    config.f240.f48 = value;
    fC = D_0021DFF4__pal;
    f0 = D_0021DFF8__pal;
    f4 = D_0021DFFC__pal;
    f8 = D_0021E000__pal;
    f10 = D_0021E004__pal;
    config.f2B0.fC = fC;
    config.f2B0.f0 = f0;
    config.f2B0.f4 = f4;
    config.f2B0.f8 = f8;
    config.f2B0.f10 = f10;
    config.f290.fC = fC;
    config.f290.f0 = f0;
    config.f290.f4 = f4;
    config.f290.f8 = f8;
    config.f290.f10 = f10;
    config.f210.f0 = &config.f240;
    config.f210.f4 = &config.f290;
    config.f210.f8 = &config.f2B0;
    config.f210.fC = 3;
    config.f210.f18 = mp_web_client_version_text;
    config.f210.f10 = &config.f0;
    config.f210.f14 = NULL;
    config.f210.f1C = NULL;
    mp_web_manager_ntsc = web_manager_create(&config.f210);
}
