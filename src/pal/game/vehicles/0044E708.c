#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Hero {
    u8 pad0[0x2F14];
    s32 team;
} Hero;

typedef struct Handler {
    s32 (*x0)(u128, s32, Hero *);
} Handler;

extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);

/* Keep the retail gp-relative load. The strong definition is in src/pal/game/ui/menus/item_select_get_item_description.c. */
s32 is_online_game __attribute__((weak)) = 0;

/* Looks up the handler of class 0x2760 (0 if none) and returns its call with arg, owner's +0x2F14 word when `is_online_game` is 1 (else 0), and owner when pass is nonzero (else 0). */
s32 func_0044E708(s32 unused, Hero *owner, u128 arg, s32 pass)
{
    Handler *h = class_vtable_get(0x2760, 0, 4);
    s32 id;

    if (h == 0) {
        return 0;
    }
    id = is_online_game == 1 ? owner->team : 0;
    if (pass != 0) {
        return h->x0(arg, id, owner);
    }
    return h->x0(arg, id, 0);
}
