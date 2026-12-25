/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"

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
    s32 f18[0x50];
    u8 loaded;
    u8 pad159[0x15C - 0x159];
    s32 address;
    Block *block;
    u32 key;
} Module;

typedef struct {
    s32 count;
    s32 f4;
    s32 used;
    s32 needed;
    Module modules[25];
} ModuleList;

extern void libc_memset(void *, s32, s32);
extern s32 sce_sif_alloc_iop_heap(s32);
extern void func_0012C3A8(s32);
extern s32 func_0012C3C8(void);
extern s32 func_0012C438(void);
extern s32 sif_load_iop_module_buffer(s32, s32, s32 *);
extern s32 (*func_004603F8(u32))(void);
extern void (*func_00460448(u32))(void);
extern void func_0045FF78(s32, s32, s32);
extern void func_00460018(void);

/* Loads every module of a list through a buffer and counts the memory that each of them takes. */
void func_00460700(ModuleList *list, s32 buffer)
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
        s32 largest = func_0012C3C8();

        own = 1;
        buffer = sce_sif_alloc_iop_heap(largest - list->needed);
        if (buffer == 0) {
            return;
        }
    }
    aligned = (buffer + 3) & ~3;
    for (; i < list->count; i++) {
        if (list->modules[i].block->offset >= 0 && list->modules[i].block->size > 0) {
            query = func_004603F8(list->modules[i].key);
            wanted = query != 0 ? query() : 1;
            if (wanted != 0) {
                func_0045FF78(list->modules[i].address + list->modules[i].block->offset, aligned,
                              list->modules[i].block->size);
                start = func_0012C438();
                list->modules[i].handle = sif_load_iop_module_buffer(aligned, list->modules[i].arguments, list->modules[i].f18);
                if (list->modules[i].handle < 0) {
                    list->modules[i].loaded = 0;
                } else {
                    list->modules[i].loaded = 1;
                    begin = func_00460448(list->modules[i].key);
                    if (begin != 0) {
                        begin();
                    }
                    list->modules[i].used = start - func_0012C438();
                    list->used += list->modules[i].used;
                }
                func_00460018();
            }
        }
    }
    if (own != 0) {
        func_0012C3A8(buffer);
    }
}
