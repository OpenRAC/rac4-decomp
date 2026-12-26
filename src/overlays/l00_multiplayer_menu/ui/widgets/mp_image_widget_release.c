/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/widgets/mp_widget_init.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct MenuTextItemPrefix {
    s32 id;
    s32 mode;
    s32 transition;
    s32 pending;
    s32 field_10;
    s32 field_14;
    char text[0x34];
    s32 field_4c;
    s32 field_50;
} MenuTextItemPrefix;

typedef struct MenuTextItem {
    MenuTextItemPrefix base;
    u8 pad54[8];
    u32 field_5c;
    u32 field_60;
    s32 field_64;
    s32 field_68;
    u8 release_both_slots;
    u8 pad6d[3];
    s32 actor_slot;
    s32 field_74;
    u8 field_78;
    u8 pad79[3];
    u32 field_7c;
} MenuTextItem;

typedef struct MenuTextSourcePrefix {
    s32 id;
    s32 field_10;
    s32 field_14;
    char text[0x33];
    u8 pad3f;
} MenuTextSourcePrefix;

typedef struct MenuTextSource {
    MenuTextSourcePrefix base;
    u32 field_40;
    u32 field_44;
    u8 field_48;
} MenuTextSource;

extern char *libc_strncpy(char *destination, const char *source, u32 length);



typedef struct MenuTableChild MenuTableChild;

typedef struct {
    u8 pad00[0x20];
    void (*set_state)(MenuTableChild *, s32, s32);
} MenuTableChildMethods;

struct MenuTableChild {
    u8 pad00[4];
    s32 state;
    u8 pad08[0x50];
    MenuTableChildMethods *vtable;
};

typedef struct {
    MenuTextItemPrefix base;
    u8 pad54[8];
    s32 row_count;
    u32 row_elements[16];
    u32 fA0[16];
    u32 fE0[16];
    s32 item_count;
    MenuTableChild *items[256];
    s32 selected_index;
    u8 pad528[4];
    s32 first_visible;
    u8 is_active;
    u8 is_always_active;
} MenuTableItem;

typedef struct {
    MenuTextSourcePrefix base;
    s32 f40;
    const u32 *f44;
    const u32 *f48;
    const u32 *f4C;
    s32 f50;
    MenuTableChild **f54;
    s32 f58;
    s32 f5C;
} MenuTableSource;


typedef struct Actor Actor;

typedef struct ActorMethods {
    char pad0[0xC];
    s32 (*release)(s32 *);
} ActorMethods;

struct Actor {
    s32 state;
    ActorMethods *methods;
};

extern void *image_loader_get(s32 index);

s32 D_L00_00220C30[2] = {0, 0};

/* Release the active actor slot, or both slots when the text item owns the pair. */
void mp_image_widget_release(MenuTextItem *item)
{
    s32 index;
    s32 cleared;
    Actor *actor;

    index = item->actor_slot;
    if (index < 0) {
        return;
    }
    if (item->release_both_slots != 0) {
        actor = image_loader_get(0);
        actor->methods->release(&actor->state);
        actor = image_loader_get(1);
        actor->methods->release(&actor->state);
        D_L00_00220C30[0] = 0;
        D_L00_00220C30[1] = 0;
        cleared = -1;
    } else {
        ActorMethods *methods;
        u32 slots_address;

        actor = image_loader_get(index);
        slots_address = (u32)D_L00_00220C30;
        methods = actor->methods;
        methods->release(&actor->state);
        cleared = -1;
        *(s32 *)(slots_address + (u32)item->actor_slot * sizeof(s32)) = 0;
    }
    item->actor_slot = cleared;
}
