/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_005102E8. */
typedef struct {
    s32 allocated;
    s32 f04;
    u32 count;
    void **items;
    u32 size;
    void *buffer;
} MenuRecordGroup;

extern void func_00403308(void *, s32, u32);
extern void func_00403440(void *);
extern void func_004137A8__pal(MenuRecordGroup *);

void func_0040DE68__pal(MenuRecordGroup *group)
{
    u32 index;

    if (group->buffer != NULL) {
        func_00403308(group->buffer, 0, group->size);
        func_00403440(group->buffer);
    }
    for (index = 0; index < group->count; index++) {
        func_00403440(group->items[index]);
    }
    func_00403440(group->items);
    if (group->allocated != 0) {
        func_004137A8__pal(group);
    }
}
