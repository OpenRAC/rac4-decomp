#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005DE048(void *, s32, void *);
extern s32 current_view;
void func_00412008(void *, void *, s32, f32, f32, f32, f32);

// Queries the object's vtable slot 0x4C and, when the result equals the global, sends two calls.
void scoped_rifle_draw_scope_overlay(void *arg0) {
    void *obj;
    void *vt;
    s32 buf[4];

    obj = *(void **)((u8 *)*(void **)((u8 *)arg0 + 0xAC) + 0x40);
    vt = *(void **)((u8 *)obj + 0x14);
    if ((*(s32 (**)(void *))((u8 *)vt + 0x4C))(obj) == current_view) {
        func_L00_005DE048(arg0, 0, buf);
        func_00412008(arg0, buf, 0x76, 1.0f, 0.0f, 0.0f, 0.9f);
    }
}
