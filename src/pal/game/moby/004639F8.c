#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    char pad0[0x2D];
    u8 f2D;
} ClassData;

extern u8 moby_class_slot[];
extern s16 extra_class_ids[];
extern s16 empty_class_ids[];
extern ClassData *extra_class_data[];
extern s32 D_00246AF0[];
extern s32 D_002214F8__pal;
extern s32 empty_class_count;

extern void func_00488BC8(s32, s32);
extern void func_004636C0(ClassData *, s32, s32, s32);

/* Registers id in the slot tables: without an object in the secondary list, with one in the primary list, then sets it up. */
void func_004639F8(ClassData *class_data, s32 textures, s32 mapping, s32 class_id)
{
    if (class_data == 0) {
        func_00488BC8(class_id, 1);
        moby_class_slot[class_id] = empty_class_count;
        empty_class_ids[empty_class_count] = class_id;
        empty_class_count++;
    } else {
        extra_class_ids[D_002214F8__pal] = class_id;
        moby_class_slot[class_id] = D_002214F8__pal;
        extra_class_data[D_002214F8__pal] = class_data;
        D_00246AF0[D_002214F8__pal] = class_data->f2D << 10;
        if (class_data->f2D == 0xFF) {
            D_00246AF0[D_002214F8__pal] = 0x100000;
        }
        func_004636C0(class_data, textures, mapping, class_id);
        func_00488BC8(class_id, 0);
        D_002214F8__pal++;
    }
}
