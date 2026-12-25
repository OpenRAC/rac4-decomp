#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 id;
    u8 unknown2[0x12];
    u32 value;
    u8 tail[4];
} Record;

typedef struct {
    u8 unknown0[0x158];
    s32 selected;
    u8 tail[0x14];
} State;

typedef struct {
    s32 count;
} Count;

extern u8 D_00308C60[];
extern State map_views[];
extern Record map_marks[64];
extern Count *hero_count_ptr;
extern void fill_words(void *, s32, u32);
extern void *func_004A37A8(s32);
extern s32 func_004A3AF0(void *, s32, s32);
extern void *func_00497120(void);

/* Initializes the map system: clears the view and mark records, deselects every player and
   clears the map image buffer. */
void map_init(void)
{
    Record *mark;
    s32 i;

    fill_words(D_00308C60, 0, 0x20);
    fill_words(map_views, 0, 0x5C0);
    mark = map_marks;
    do {
        mark->id = -1;
        mark->value = 0;
        mark++;
    } while ((s32)mark < (s32)(map_marks + 64));
    for (i = 0; i < hero_count_ptr->count; i++) {
        map_views[i].selected = -1;
    }
    func_004A3AF0(func_004A37A8(0), 0, 0);
    fill_words(func_00497120(), 0, 0x20);
}
