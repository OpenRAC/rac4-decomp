#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef union FloatWord {
    u32 bits;
    f32 value;
} FloatWord;
typedef struct Flags {
    u32 active : 1, b1 : 1, mode : 2, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1, rest : 23;
} Flags;
typedef struct Resource {
    u32 references, reserved;
    const void *methods;
    Flags flags;
    u32 field10;
    FloatWord x, y, width, height, unitx, unity, scale;
    u32 color, blend;
    s32 texture;
    void *field3C;
} Resource;

typedef struct Transform {
    u32 first, second;
    f32 x, y;
    u32 fifth, sixth;
} Transform;
typedef struct List {
    Resource base;
    Resource *items[104];
    u32 field1E0;
    Resource *selected;
    s32 count;
    u8 flags, pad[3];
    Transform transform;
} List;
extern u8 gui_group_vtable[];
extern Resource *gui_element_init(Resource *resource);
extern u32 gui_object_release_pal(Resource *resource);
extern void gui_group_set_flag_bits(List *list, s32 mask, s32 enabled);
static inline void initializeTransform(Transform *transform)
{
    transform->first = 0;
    transform->second = 0;
    transform->x = 1.0f;
    transform->y = 1.0f;
    transform->fifth = 0;
    transform->sixth = 0;
}
static inline Resource **initializeItems(Resource **begin)
{
    Resource **cursor = begin;
    s32 i;
    for (i = 103; i != -1; i--)
        *cursor++ = 0;
    return begin;
}
/* Constructs an element group: an empty 104-slot child list, a content rectangle covering the
   whole group and all group flags clear. */
List *gui_group_init(List *list)
{
    Resource **base, **cursor;
    Transform *transform;
    Resource *selected;
    s32 i;
    gui_element_init(&list->base);
    list->base.methods = gui_group_vtable;
    base = initializeItems(list->items);
    *(Resource **)((u32)base + 0x1A4) = 0;
    transform = (Transform *)((u32)base + 0x1B0);
    initializeTransform(transform);
    i = 103;
    cursor = list->items + 103;
    for (; i >= 0; i--) {
        *cursor = 0;
        cursor = (Resource **)((u32)cursor - 4);
    }
    selected = list->selected;
    list->field1E0 = 0;
    list->transform.second = 0;
    list->transform.y = 1.0f;
    list->transform.x = 1.0f;
    list->transform.first = 0;
    if (selected != 0)
        gui_object_release_pal(selected);
    list->selected = 0;
    list->count = 0;
    gui_group_set_flag_bits(list, 1, 0);
    gui_group_set_flag_bits(list, 2, 0);
    gui_group_set_flag_bits(list, 4, 0);
    gui_group_set_flag_bits(list, 8, 0);
    return list;
}
