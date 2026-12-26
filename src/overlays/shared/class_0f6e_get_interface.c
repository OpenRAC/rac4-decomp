/* cflags: -G16 */
#include "common.h"
#include "names/levels.h"

extern void func_L01_003C9A68();
extern void func_L01_003C9C18();
extern void func_L01_003C9CA8();
extern void func_L01_003C9CD8();
extern void dnas_heap_report_error();
extern void func_L01_003C9CF0();
extern void func_L01_003C9D20();
extern void func_L00_004FB908();

void (*D_L01_00220B30[2])() = {func_L01_003C9A68, func_L01_003C9C18};
void (*D_L01_00220B38[2])() = {func_L01_003C9CA8, func_L01_003C9CD8};
void (*D_L01_00220B40[3])() = {dnas_heap_report_error, func_L01_003C9CF0, func_L01_003C9D20};
void (*D_L01_00220B50[3])() = {func_L01_003C9CD8, func_L00_004FB908, 0};

/* Returns the small-data block (a table of functions) for the given type and writes its size to *size; 0 for an unknown type. */
s32 *class_0f6e_get_interface(s32 a0, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 8;
        return (s32 *)D_L01_00220B30;
    case 0x14:
        *size = 8;
        return (s32 *)D_L01_00220B38;
    case 0x13:
        *size = 12;
        return (s32 *)D_L01_00220B40;
    case 0x11:
        *size = 12;
        return (s32 *)D_L01_00220B50;
    }
    return 0;
}
