#include "common.h"
#include "names/core.h"
typedef struct {
    u8 p0[0xC];
    s32 fC;
    u8 p10[0x2338 - 0x10];
} Item;
extern u8 D_0021EF28[];
extern void libc_memset(void *, s32, s32);
extern void libc_sprintf(void *, void *);
extern s32 sce_sif_alloc_iop_heap(s32);
extern void func_0012C3A8(s32);
extern s32 func_0012C3C8();
extern void func_00460018();
extern void func_00460700(void *, s32);
/* Loads the modules of each list: finds the largest free IOP block, reserves the space the
   modules need and uses a buffer above that reservation for the loads. The name string is only
   formatted into a local buffer. */
void func_004608E8(Item *lists, s32 count, void *label)
{
    u8 text[0x80];
    Item *list;
    s32 remaining;
    void *src;
    s32 free_size, reserved, load_buffer;
    libc_memset(text, 0, 0x80);
    src = label;
    if (src == 0) {
        src = D_0021EF28;
    }
    libc_sprintf(text, src);
    if (count > 0) {
    list = lists;
    remaining = count;
    do {
        s32 needed;
        free_size = func_0012C3C8();
        needed = list->fC;
        free_size -= needed;
        func_00460018();
        reserved = sce_sif_alloc_iop_heap(needed + 0x800);
        func_00460018();
        load_buffer = sce_sif_alloc_iop_heap(free_size - 0x800);
        func_00460018();
        if (reserved != 0) {
            func_0012C3A8(reserved);
        }
        func_00460018();
        func_00460700(list, load_buffer);
        if (load_buffer != 0) {
            func_0012C3A8(load_buffer);
        }
        func_00460018();
        list++;
    } while (--remaining != 0);
    }
}
