#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

/* Copies the id, the two words and the name from the descriptor into the base widget and clears
   its state fields. */
void mp_widget_init(MenuTextItemPrefix *item, const MenuTextSourcePrefix *source)
{
    s32 id = source->id;
    item->pending = 0;
    item->id = id;
    item->field_10 = source->field_10;
    item->field_14 = source->field_14;
    libc_strncpy(item->text, source->text, sizeof(item->text) - 1);
    item->text[sizeof(item->text) - 1] = '\0';
    item->field_50 = 0;
    item->field_4c = 0;
}

/* Initializes the base widget, copies the frame element and settings, marks both sprites and the
   image as unset and sets the color to neutral gray. */
void mp_image_widget_init(MenuTextItem *item, const MenuTextSource *source)
{
    mp_widget_init(&item->base, &source->base);
    item->field_5c = source->field_40;
    item->field_60 = source->field_44;
    item->release_both_slots = source->field_48;
    item->field_64 = -1;
    item->field_68 = -1;
    item->actor_slot = -1;
    item->field_74 = 0;
    item->field_78 = 0;
    item->field_7c = 0x80808080U;
}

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

/* Initializes the base widget, fills up to 16 row elements and two word arrays, and adopts up to
   256 child widgets from the descriptor, notifying those not in state 3. */
void mp_menu_init(MenuTableItem *item, const MenuTableSource *source)
{
    s32 i;

    mp_widget_init(&item->base, &source->base);
    item->row_count = source->f40;
    if (item->row_count > 16) {
        item->row_count = 16;
    }
    for (i = 0; i < item->row_count; i++) {
        if (source->f44 != NULL) {
            item->row_elements[i] = source->f44[i];
        } else {
            item->row_elements[i] = 0xFFFFFFFFU;
        }
        if (source->f48 != NULL) {
            item->fA0[i] = source->f48[i];
        } else {
            item->fA0[i] = 0;
        }
        if (source->f4C != NULL) {
            item->fE0[i] = source->f4C[i];
        } else {
            item->fE0[i] = 0;
        }
    }
    item->item_count = source->f50;
    if (item->item_count > 256) {
        item->item_count = 256;
    }
    for (i = 0; i < item->item_count; i++) {
        MenuTableChild *child = source->f54[i];

        if (child != NULL) {
            item->items[i] = child;
            if (child->state != 3) {
                child->vtable->set_state(child, 0, 0);
            }
        } else {
            item->items[i] = NULL;
        }
    }
    item->selected_index = source->f58;
    item->first_visible = source->f5C;
    item->is_active = 1;
    item->is_always_active = 1;
}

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

s32 D_L00_00220CF0[2] = {0, 0};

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
        D_L00_00220CF0[0] = 0;
        D_L00_00220CF0[1] = 0;
        cleared = -1;
    } else {
        ActorMethods *methods;
        u32 slots_address;

        actor = image_loader_get(index);
        slots_address = (u32)D_L00_00220CF0;
        methods = actor->methods;
        methods->release(&actor->state);
        cleared = -1;
        *(s32 *)(slots_address + (u32)item->actor_slot * sizeof(s32)) = 0;
    }
    item->actor_slot = cleared;
}
