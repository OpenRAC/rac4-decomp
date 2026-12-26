#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 p0[0xC];
    s32 needed_size;
    u8 p10[0x2338 - 0x10];
} IopModuleList;
extern u8 str_iopload_warning[];
extern void libc_memset(void *, s32, s32);
extern void libc_sprintf(void *, void *);
extern s32 sce_sif_alloc_iop_heap(s32);
extern void sif_free_iop_heap(s32);
extern s32 sif_query_max_free_memory_size();
extern void func_00460018();
extern void iop_module_list_load(void *, s32);
/* Loads the modules of each list: finds the largest free IOP block, reserves the space the
   modules need and uses a buffer above that reservation for the loads. The name string is only
   formatted into a local buffer. */
void iop_module_lists_load(IopModuleList *lists, s32 count, void *label)
{
    u8 text[0x80];
    IopModuleList *list;
    s32 remaining;
    void *src;
    s32 free_size, reserved, load_buffer;
    libc_memset(text, 0, 0x80);
    src = label;
    if (src == 0) {
        src = str_iopload_warning;
    }
    libc_sprintf(text, src);
    if (count > 0) {
    list = lists;
    remaining = count;
    do {
        s32 needed;
        free_size = sif_query_max_free_memory_size();
        needed = list->needed_size;
        free_size -= needed;
        func_00460018();
        reserved = sce_sif_alloc_iop_heap(needed + 0x800);
        func_00460018();
        load_buffer = sce_sif_alloc_iop_heap(free_size - 0x800);
        func_00460018();
        if (reserved != 0) {
            sif_free_iop_heap(reserved);
        }
        func_00460018();
        iop_module_list_load(list, load_buffer);
        if (load_buffer != 0) {
            sif_free_iop_heap(load_buffer);
        }
        func_00460018();
        list++;
    } while (--remaining != 0);
    }
}
