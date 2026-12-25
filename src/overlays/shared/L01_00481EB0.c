#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L01_00598418(vu0_q value);
extern void func_L01_00481F90(void *, s32);
extern void func_L01_004821E0(void *, s32);
extern s32 func_00452D98(f32, f32, void *, void *);
extern void func_L01_00482370(void *);
extern s32 outline_is_solid(s32);
extern void textured_outline_draw(void);
extern void callback_list_append(void *, void (*)(void), void *);
extern s32 current_level;
extern s32 D_00222A90;
extern s32 draw_camera;
extern s32 D_00222A98;


/* Updates an object that is on screen: runs its two steps, draws its marker, and queues its
   callback on one of two lists. */
void func_L01_00481EB0(u8 *obj) {
    s32 data = *(s32 *)(obj + 0xAC);

    if (func_L01_00598418(*(vu0_q *)(obj + 0x10)) != 0) {
        if (*(u8 *)(obj + 0x20) == 0) {
            func_L01_00481F90(obj, data);
        }
        func_L01_004821E0(obj, data);
        if (func_00452D98(256.0f, vu0_lane_w(*(vu0_q *)(data + 0x60)), &draw_camera, (void *)(data + 0x60)) != -1) {
            if (current_level == 4 || current_level == 0x18) {
                func_L01_00482370(obj);
            }
            if (outline_is_solid(data) != 0) {
                callback_list_append(&D_00222A90, textured_outline_draw, obj);
            } else {
                callback_list_append(&D_00222A98, textured_outline_draw, obj);
            }
        }
    }
}
