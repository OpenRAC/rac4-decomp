/* cflags: */
/* C from the PAL source src/pal/game/moby/moby_extra_class_pop.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct State {
    s32 count;
    s32 a[40];
    s32 b[40];
    s32 c[40];
    s32 d[40];
    s32 e[40];
} State;

extern State extra_class_stack;
extern u8 moby_class_slot[];
extern s16 extra_class_ids[];
extern s16 empty_class_ids[];
extern s32 extra_class_data[];
extern s32 D_002469F0[];
extern s32 extra_class_count;
extern s32 empty_class_count;
extern s32 D_00221400;
extern s32 vram_alloc_base;

/* Removes the most recently added extra moby class: frees its slot in the class tables, restores
   two saved allocator values and clears its stack record. */
void moby_extra_class_pop(void)
{
    s32 *pc;
    s32 *pd;
    s32 class_id;
    s32 a;
    s32 b;
    s32 c;
    u8 slot;

    if (extra_class_stack.count == 0) {
        return;
    }
    extra_class_stack.count--;
    class_id = extra_class_stack.a[extra_class_stack.count];
    slot = moby_class_slot[class_id];
    if (extra_class_ids[slot] == class_id) {
        extra_class_count--;
        moby_class_slot[class_id] = 0xFF;
        extra_class_ids[extra_class_count] = -1;
        extra_class_data[extra_class_count] = 0;
    } else if (empty_class_ids[slot] == class_id) {
        moby_class_slot[class_id] = 0xFF;
        empty_class_count--;
        empty_class_ids[empty_class_count] = -1;
    }
    pd = &extra_class_stack.d[extra_class_stack.count];
    pc = &extra_class_stack.c[extra_class_stack.count];
    a = extra_class_stack.a[extra_class_stack.count];
    b = *pd;
    c = *pc;
    extra_class_stack.a[extra_class_stack.count] = 0;
    moby_class_slot[a] = 0xFF;
    D_002469F0[extra_class_count] = 0;
    extra_class_stack.b[extra_class_stack.count] = 0;
    D_00221400 = c;
    vram_alloc_base = b;
    extra_class_stack.c[extra_class_stack.count] = 0;
    extra_class_stack.d[extra_class_stack.count] = 0;
    extra_class_stack.e[extra_class_stack.count] = 0;
}
