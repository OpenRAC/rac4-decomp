#include "common.h"
#include "names/game.h"
typedef struct {
    u8 prefix[0x1E8];
    s32 count;
} Container;
extern s32 gui_object_release(void *);
/* Releases every child of a group and clears the slots; the count is left unchanged. */
void gui_group_release_children(Container *group)
{
    s32 i;
    for (i = 0; i < group->count; i++) {
        void **slot = (void **)((u32)group + 0x40 + (u32)i * 4);
        if (*slot)
            gui_object_release(*slot);
        *slot = 0;
    }
}
