/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 source;
    s32 destination;
    s32 size;
    s32 fC;
} Type2;

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 sif_dma_status();
extern s32 sif_set_dma(Type2 *, s32);
extern s32 sce_sif_alloc_sys_memory(s32 a0, s32 a1, s32 a2);
extern s32 sif_free_sys_memory(s32 arg0);
extern s32 func_0012CBE0(s32 a0, s32 a1, char *a2, u32 *a3);
extern u8 embedded_iop_module[];
extern u8 embedded_iop_module_end[];

/* Packs one or two strings, null-separated, copies the module image embedded in the program to
   IOP memory and executes it with those arguments. The module's result shifted down 8 bits is
   written to the last argument. */
s32 net_load_embedded_iop_module(char *first_arg, char *second_arg, u32 *module_result) {
    Type2 dma;
    char buf[0x100];
    u32 status;
    char *cursor;
    s32 args_size;
    s32 module_size;
    s32 iop_address;

    status = 0;
    *module_result = 0;
    cursor = buf;
    if (second_arg != NULL) {
        args_size = libc_strlen((u8 *)first_arg) + libc_strlen((u8 *)second_arg) + 2;
        if (args_size >= 0xFB) {
            return 0;
        }
        libc_strncpy(cursor, first_arg, 0xFB);
        cursor += libc_strlen((u8 *)first_arg);
        *cursor++ = '\0';
        libc_strncpy(cursor, second_arg, 0xFB);
        cursor += libc_strlen((u8 *)second_arg);
        *cursor = '\0';
    } else {
        args_size = libc_strlen((u8 *)first_arg) + 1;
        if (args_size >= 0xFB) {
            return 0;
        }
        libc_strncpy(cursor, first_arg, 0xFB);
        cursor += libc_strlen((u8 *)first_arg);
        *cursor = '\0';
    }
    module_size = ((s32)(embedded_iop_module_end - embedded_iop_module) + 0xF) & -0x10;
    iop_address = sce_sif_alloc_sys_memory(0, module_size, 0);
    if (iop_address != 0) {
        s32 id;
        dma.source = (s32)embedded_iop_module;
        dma.destination = iop_address;
        dma.size = module_size;
        dma.fC = 0;
        id = sif_set_dma(&dma, 1);
        if (id != 0) {
            while (sif_dma_status(id) >= 0) {
            }
            func_0012CBE0(iop_address, args_size, buf, &status);
            *module_result = status >> 8;
        }
        sif_free_sys_memory(iop_address);
    }
    return 0;
}
