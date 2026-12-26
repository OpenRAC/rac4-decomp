/* cflags: -G16 */
#include "common.h"
#include "names/levels.h"

extern void tip_marker_create();
extern void tip_marker_link_is_unlocked();
extern void tip_marker_get_progress();
extern void tip_marker_is_done();
extern void dnas_heap_report_error();
extern void tip_marker_flag_unlocked();
extern void tip_marker_is_complete();
extern void ssl23_pending();

void (*D_L01_00220B30[2])() = {tip_marker_create, tip_marker_link_is_unlocked};
void (*D_L01_00220B38[2])() = {tip_marker_get_progress, tip_marker_is_done};
void (*D_L01_00220B40[3])() = {dnas_heap_report_error, tip_marker_flag_unlocked, tip_marker_is_complete};
void (*D_L01_00220B50[3])() = {tip_marker_is_done, ssl23_pending, 0};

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
