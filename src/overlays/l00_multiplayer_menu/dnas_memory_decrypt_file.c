/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_004A3B30[];
extern s32 dnas_memory_source_offset[];
extern s32 dnas_memory_source_buffer[];
extern s32 D_004B0B28[];
extern s32 D_004B0B30[];
extern s32 D_004B0B38[];
extern s32 dnas_read_file_length_mp();
extern s32 dnas_decrypt_file_mp();
extern void func_L00_00556FD8();

/* Stores two arguments in globals, calls `dnas_read_file_length_mp` with a local buffer and a callback
   and, on success, calls `dnas_decrypt_file_mp`. */
s32 dnas_memory_decrypt_file(s32 arg0, s32 arg1, s32 arg2) {
    s32 local[4];
    s32 status;
    s32 *p34 = dnas_memory_source_offset;
    s32 *p38 = dnas_memory_source_buffer;

    D_004A3B30[0] = arg2;
    *p34 = 0;
    *p38 = arg0;
    status = dnas_read_file_length_mp(D_004B0B28, D_004B0B30, D_004B0B38, local, func_L00_00556FD8);
    *p38 = arg0;
    *p34 = 0;
    if (status >= 0) {
        local[0] = status = dnas_decrypt_file_mp(arg2, arg1);
    }
    return status;
}
