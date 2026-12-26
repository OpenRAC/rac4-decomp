#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u32 uid;
    u8 pad4[0x24C];
    u128 f250;
    u128 f260;
    u8 pad270[0x40];
    s32 f2B0;
    s32 f2B4;
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x18];
    s32 f2D8;
    s16 f2DC;
    u8 pad2DE[6];
    s16 f2E4;
    s16 f2E6;
    f32 health;
    f32 max_health;
    s32 f2F0;
    u8 pad2F4[4];
    s32 f2F8;
    u8 pad2FC[4];
    s32 f300;
    s32 f304;
    u8 pad308[8];
    s32 f310;
    s32 f314;
    u8 pad318[0x10];
    s32 f328;
    s32 f32C;
    u8 pad330[0x10];
} Vehicle;

extern void func_L00_005BCAE0(void *, s32, s32);
extern Vehicle vehicle_list[];
extern s32 vehicle_list_level[];
s32 vehicle_count = 0;

/* Clear the table of 20 entries and set each one to its empty state. */
void vehicle_list_reset(void) {
    s32 i;
    Vehicle *p = vehicle_list;

    vehicle_count = 0;
    func_L00_005BCAE0(p, 0, 0x4100);
    for (i = 0; i < 20; i++) {
        vehicle_list[i].uid = 0xFFFFFFFF;
        vehicle_list[i].f250 = 0;
        vehicle_list[i].f260 = 0;
        vehicle_list[i].f2B0 = 0;
        vehicle_list[i].f2B4 = 0;
        vehicle_list[i].f2B8 = 0;
        vehicle_list[i].f2BC = 0;
        vehicle_list[i].f328 = 0;
        vehicle_list[i].f32C = 0;
        vehicle_list[i].f2D8 = 0;
        vehicle_list[i].health = 40.0f;
        vehicle_list[i].max_health = 40.0f;
        vehicle_list[i].f2F0 = 0;
        vehicle_list[i].f2DC = -1;
        vehicle_list[i].f2E4 = -1;
        vehicle_list[i].f2F8 = 0;
        vehicle_list[i].f300 = 0;
        vehicle_list[i].f304 = 0;
        vehicle_list[i].f2E6 = 0;
        vehicle_list[i].f310 = 0;
        vehicle_list[i].f314 = 0;
    }
    for (i = 6; i >= 0; i--) {
        vehicle_list_level[i] = 0;
    }
}
