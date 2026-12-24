/* Not matching yet: SIZE ours 872 / disc 868 (tools/try_func.py func_L02_004C9AC8 --diff). Not part of the build. */
/* cflags: -ffast-math */
#include "vu0.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) vu0_v4;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_L02_004C9230(u8 *moby);
typedef int Q_00530490 __attribute__((mode(TI)));
extern void func_L01_00448690(void *, s32, f32, f32);
extern void func_L02_004C9230(u8 *);

void func_L02_004C9AC8(u8 *moby) {
    vu0_v4 offset;
    u8 *pvars;
    u8 *handling;
    u8 *vehicle;
    u8 *driver;
    f32 distance;
    f32 pull;
    f32 turn_speed;
    f32 yaw_diff;

    pvars = *(u8 **)(moby + 0x68);
    handling = *(u8 **)(pvars + 0x720);
    vehicle = *(u8 **)(pvars + 0x6D0);
    if (handling == 0) {
        return;
    }
    if (moby[0xBC] == 0xB && (*(u16 *)(pvars + 0x710) & 8)) {
        return;
    }
    if (!(*(s32 *)(vehicle + 0x2D8) & 2)) {
        driver = *(u8 **)(vehicle + 0x2B8);
        if (driver != 0 && driver[0x266D] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2F28) + 0x14) & 4)) {
            vec_sub_ab(&offset, driver + 0x4D30, moby + 0x10);
            distance = func_0038CEA8(&offset);
            pull = 0.0f;
            if (distance < 1.5f) {
                pull = 1.0f;
            } else if (distance < 3.0f) {
                pull = 1.75f;
            } else if (distance < 5.0f) {
                pull = 2.5f;
            }
            if (0.0f < pull) {
                func_0038CE20(&offset, &offset, pull / 10.0f);
            }
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            yaw_diff = func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
            turn_speed = 10.0f;
            if (0.7853982f < yaw_diff) {
                turn_speed = 120.0f;
            }
            func_L01_00448690(moby + 0xF8, 0, *(f32 *)(driver + 0x3A58), turn_speed * 0.017453292f * 0.020000001f);
        } else {
            vec_sub_ba(&offset, vehicle + 0x1F0, moby + 0x10);
            func_0038CE20(&offset, &offset, 0.1f);
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            yaw_diff = func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
            turn_speed = 10.0f;
            if (0.7853982f < yaw_diff) {
                turn_speed = 120.0f;
            }
            func_L01_00448690(moby + 0xF8, 0, *(f32 *)(vehicle + 0x228), turn_speed * 0.017453292f * 0.020000001f);
        }
    }
    if (*(s32 *)(vehicle + 0x2D8) & 2) {
        *(Q_00530490 *)(moby + 0x10) = *(Q_00530490 *)(vehicle + 0xB0);
        func_L01_00448728(moby + 0xF0, *(f32 *)(vehicle + 0x220), pvars + 0x1C0, *(f32 *)(handling + 0x224) * 0.0797460973f, *(f32 *)(handling + 0x20) * 0.0797460973f, *(f32 *)(handling + 0x4) * 0.020000001f, 0);
        func_L01_00448728(moby + 0xF4, *(f32 *)(vehicle + 0x204), pvars + 0x654, *(f32 *)(handling + 0x224) * 0.0797460973f, *(f32 *)(handling + 0x20) * 0.0797460973f, *(f32 *)(handling + 0x4) * 0.020000001f, 0);
        func_L01_00448728(moby + 0xF8, *(f32 *)(vehicle + 0x228), pvars + 0x658, *(f32 *)(handling + 0x224) * 0.0797460973f, *(f32 *)(handling + 0x20) * 0.0797460973f, *(f32 *)(handling + 0x4) * 0.020000001f, 0);
    } else {
        func_L02_004C9230(moby);
    }
}
