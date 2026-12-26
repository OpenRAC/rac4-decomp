/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct LobbyListMenu LobbyListMenu;
typedef struct LobbyListMethods LobbyListMethods;
struct LobbyListMethods {
    char _p0[0x164];
    s32 (*f164)();
};
struct LobbyListMenu {
    char _p0[0x58];
    LobbyListMethods *vtable;
};

/* Calls the method at offset 0x164 of the object's method table. */
void lobby_list_menu_dispatch_update(LobbyListMenu *object) {
    object->vtable->f164();
}
