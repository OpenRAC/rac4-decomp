/* cflags: */
/* C from the PAL source src/pal/game/moby/moby_class_register_slot.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad0[0x2D];
    u8 texture_kilobytes;
} ClassData;

extern u8 moby_class_slot[];
extern s16 extra_class_ids[];
extern s16 empty_class_ids[];
extern ClassData *extra_class_data[];
extern s32 D_002469F0[];
extern s32 extra_class_count;
extern s32 empty_class_count;

extern void moby_class_bind_vtable(s32, s32);
extern void moby_class_relocate(ClassData *, s32, s32, s32);

/* Registers id in the slot tables: without an object in the secondary list, with one in the primary list, then sets it up. */
void moby_class_register_slot(ClassData *class_data, s32 textures, s32 mapping, s32 class_id)
{
    if (class_data == 0) {
        moby_class_bind_vtable(class_id, 1);
        moby_class_slot[class_id] = empty_class_count;
        empty_class_ids[empty_class_count] = class_id;
        empty_class_count++;
    } else {
        extra_class_ids[extra_class_count] = class_id;
        moby_class_slot[class_id] = extra_class_count;
        extra_class_data[extra_class_count] = class_data;
        D_002469F0[extra_class_count] = class_data->texture_kilobytes << 10;
        if (class_data->texture_kilobytes == 0xFF) {
            D_002469F0[extra_class_count] = 0x100000;
        }
        moby_class_relocate(class_data, textures, mapping, class_id);
        moby_class_bind_vtable(class_id, 0);
        extra_class_count++;
    }
}
