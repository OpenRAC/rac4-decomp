#include "common.h"
#include "vu0.h"

extern s32 func_L01_00598418(vu0_q value);
extern void func_L01_00481F90(void *, s32);
extern void func_L01_004821E0(void *, s32);
extern s32 func_00452D98(f32, f32, void *, void *);
extern void func_L01_00482370(void *);
extern s32 func_L01_00482F60(s32);
extern void func_L01_00482648(void);
extern void func_004493E8(void *, void (*)(void), void *);
extern s32 D_0021DE10;
extern s32 D_00222A90;
extern s32 D_00222B28;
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
        if (func_00452D98(256.0f, vu0_lane_w(*(vu0_q *)(data + 0x60)), &D_00222B28, (void *)(data + 0x60)) != -1) {
            if (D_0021DE10 == 4 || D_0021DE10 == 0x18) {
                func_L01_00482370(obj);
            }
            if (func_L01_00482F60(data) != 0) {
                func_004493E8(&D_00222A90, func_L01_00482648, obj);
            } else {
                func_004493E8(&D_00222A98, func_L01_00482648, obj);
            }
        }
    }
}
