#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void net_set_ignore_list(s32 a, s32 b);
extern void func_0070A5F0();
extern void mp_message_system_shutdown(void);
extern s32 mp_game_settings_construct(void *);
extern void mp_game_settings_destructor(int *arg0, int arg1);
extern void mp_game_list_sync_filters(void *);
extern void mp_lobby_menu_shutdown(void);
extern void mp_lobby_release_storage(void *object);

typedef struct { s32 f0[0x58 / 4]; void **methods; } MenuManager;
void *mp_session = 0;
MenuManager *mp_menu_manager = 0;

/* tears down the menu object and returns the old one */
MenuManager *mp_menu_manager_stop(void) {
    char buf[0x470];
    MenuManager *o;
    mp_game_settings_construct(buf);
    mp_game_list_sync_filters(buf);
    mp_lobby_menu_shutdown();
    func_0070A5F0();
    mp_message_system_shutdown();
    net_set_ignore_list(0, 0);
    mp_lobby_release_storage(mp_session);
    ((void (*)(MenuManager *, s32))mp_menu_manager->methods[2])(mp_menu_manager, 2);
    o = mp_menu_manager;
    mp_menu_manager = 0;
    mp_game_settings_destructor((int *)buf, 2);
    return o;
}
