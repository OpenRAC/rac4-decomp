#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x104]; u8 f104[10]; u8 f10E[10]; u8 pad2[0x0]; s32 f118; } Type2;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0x23D]; u8 f251; u8 pad3[0x8A]; s32 f2DC; } Type3;
extern s32 func_L00_0071B550(s32, s32);
extern void func_L00_0075F078();
extern Type2 *match_setup;
extern Type2 *mp_menu_manager;
extern Type3 D_172160[];

/* Menu input override: when a game room exists and the local player's slot has state 5, two
   network-state flags are set, or slot 0 has state 7 or more, sets the UI context's field 0x118
   to 0x2A and returns 1; otherwise returns 0 if the local client has no slot, else whether the
   shared menu input handler took the key. */
s32 func_L00_0075EF40(s32 menu, s32 key) {
    Type2 *room;
    s32 i;
    s32 local_slot;

    func_L00_0075F078();
    if (match_setup != 0) {
        local_slot = -1;
        for (i = 0; i < 10; i++) {
            if (match_setup->f104[i] == D_172160[0].f10) {
                local_slot = i;
                break;
            }
        }
        if (local_slot < 0) {
            return 0;
        }
        room = match_setup;
        if ((room != 0 && room->f10E[local_slot] == 5) || D_172160[0].f251 != 0 || D_172160[0].f2DC != 0
            || (room != 0 && room->f10E[0] >= 7)) {
            mp_menu_manager->f118 = 0x2A;
            return 1;
        }
    }
    return func_L00_0071B550(menu, key) != 0;
}
