/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    s32 offset;
    s32 size;
} Block;

typedef struct {
    s32 handle;
    s32 f4;
    s32 used;
    u8 padC[0x14 - 0xC];
    s32 arguments;
    s32 argument_text[0x50];
    u8 loaded;
    u8 pad159[0x15C - 0x159];
    s32 address;
    Block *block;
    u32 key;
} IopModule;

typedef struct {
    s32 count;
    s32 f4;
    s32 used;
    s32 needed;
    IopModule modules[25];
} IopModuleList;

extern void libc_memset(void *, s32, s32);
extern s32 sce_sif_alloc_iop_heap(s32);
extern void sif_free_iop_heap(s32);
extern s32 sif_query_max_free_memory_size(void);
extern s32 sif_query_total_free_memory_size(void);
extern s32 sif_load_iop_module_buffer(s32, s32, s32 *);
extern s32 (*service_find_query(u32))(void);
extern void (*service_find_start(u32))(void);
extern void sif_dma_send_chunked(s32, s32, s32);
extern void func_00460018(void);

/* Loads every module of a list through a buffer and counts the memory that each of them takes. */
void iop_module_list_load(IopModuleList *list, s32 buffer)
{
    u8 name[0x80];
    s32 own = 0;
    s32 i = 0;
    s32 start;
    s32 wanted;
    s32 (*query)(void);
    void (*begin)(void);
    s32 aligned;

    libc_memset(name, 0, 0x80);
    if (buffer == 0) {
        s32 largest = sif_query_max_free_memory_size();

        own = 1;
        buffer = sce_sif_alloc_iop_heap(largest - list->needed);
        if (buffer == 0) {
            return;
        }
    }
    aligned = (buffer + 3) & ~3;
    for (; i < list->count; i++) {
        if (list->modules[i].block->offset >= 0 && list->modules[i].block->size > 0) {
            query = service_find_query(list->modules[i].key);
            wanted = query != 0 ? query() : 1;
            if (wanted != 0) {
                sif_dma_send_chunked(list->modules[i].address + list->modules[i].block->offset, aligned,
                              list->modules[i].block->size);
                start = sif_query_total_free_memory_size();
                list->modules[i].handle = sif_load_iop_module_buffer(aligned, list->modules[i].arguments, list->modules[i].argument_text);
                if (list->modules[i].handle < 0) {
                    list->modules[i].loaded = 0;
                } else {
                    list->modules[i].loaded = 1;
                    begin = service_find_start(list->modules[i].key);
                    if (begin != 0) {
                        begin();
                    }
                    list->modules[i].used = start - sif_query_total_free_memory_size();
                    list->used += list->modules[i].used;
                }
                func_00460018();
            }
        }
    }
    if (own != 0) {
        sif_free_iop_heap(buffer);
    }
}
