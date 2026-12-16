#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 f10;
} Target004C5600;

typedef struct {
    u8 pad000[0x50];
    u128 f50;
    s32 f60;
    u8 pad064[0x74 - 0x64];
    s32 f74;
    u8 pad078[0xA0 - 0x78];
    Target004C5600 *fA0[1];
    u8 pad0A4[0x348 - 0xA4];
    f32 f348;
    u8 pad34C[0x38F - 0x34C];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x4B0 - 0x48B];
    s32 f4B0;
    u8 pad4B4[9];
    u8 f4BD;
    u8 pad4BE[0x4E0 - 0x4BE];
    u128 f4E0;
} Data004C5600;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Data004C5600 *fAC;
} Obj004C5600;

extern int func_L01_005B2560(void *);
extern s32 func_004E1F90(int, int, void *);
extern int func_L01_004C5168(void *);
extern int func_L01_00598028(void *, f32, f32, f32);
extern void func_L00_005F15B8(void *);
extern int func_L01_005A5EB0(void *);
extern int func_00453CE8(s32 *);

int func_L01_004C5600(Obj004C5600 *obj)
{
    Data004C5600 *data = obj->fAC;
    Target004C5600 *target;

    int status;
    data->f48A = 0;
    if (obj->f20 == 11 || obj->f20 == 9 || obj->f20 == 8)
        return 0;
    data->f4BD = 0;
    status = func_L01_005B2560(obj);
    if (status == 2)
        func_004E1F90(5, 0, obj);
    else if (status >= 2)
        func_004E1F90(0, 0, obj);
    if (data->f348 <= 0.0f) {
        func_L01_004C5168(obj);
        return 1;
    }
    func_L01_00598028(obj, 32.0f, -1.0f, 0.0f);
    func_L00_005F15B8(obj);
    func_L01_005A5EB0(obj);
    if (data->f60 != 0) {
        data->f4E0 = data->f50;
        data->f4BD = 1;
    } else if (data->f74 >= 0 && (target = data->fA0[data->f74]) != NULL) {
        data->f4E0 = target->f10;
        data->f4BD = 1;
    }
    if (data->f4B0 >= 0) {
        if (func_00453CE8(&data->f4B0) != 0) {
            data->f38F = 0;
            data->f4B0 = -1;
        }
    }
    return 0;
}
