#include "common.h"

extern void *func_005010E0();
extern void func_004FFD60(s32, s32);
extern s32 D_222038_[];

/* Releases the object held in the numbered slot of the current page (func_004FFD60). Returns 1
   when there is a current page. */
s32 func_00505D30(s32 slot) {
    void *manager;
    void *temp_v1;
    s32 page;
    s32 released;

    released = 0;
    temp_v1 = D_222038_;
    if (*(void **)((u8 *)temp_v1 + 4) != NULL) {
        manager = temp_v1;
    } else {
        manager = func_005010E0();
    }
    temp_v1 = *(void **)((u8 *)manager + 4);
    page = 0;
    if (temp_v1 != NULL) {
        page = *(s32 *)((u8 *)temp_v1 + (*(s32 *)((u8 *)temp_v1 + 0x14) << 2));
    }
    if (page != 0) {
        released = 1;
        func_004FFD60(page, slot);
    }
    return released;
}
