/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_005573D8 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_004A3B30;
extern s32 dnas_memory_source_offset;
extern s32 dnas_memory_source_buffer;
extern char D_004B0B28[];
extern char D_004B0B30[];
extern char D_004B0B38[];
extern void func_L00_00556FD8();
extern s32 dnas_read_file_length_mp();

/* Records two arguments, clears a third word and starts `dnas_read_file_length_mp` with three tables and a callback. */
s32 dnas_memory_read_length(s32 first, s32 second, s32 arg2) {
    D_004A3B30 = second;
    dnas_memory_source_buffer = first;
    dnas_memory_source_offset = 0;
    return dnas_read_file_length_mp(D_004B0B28, D_004B0B30, D_004B0B38, arg2, func_L00_00556FD8);
}
