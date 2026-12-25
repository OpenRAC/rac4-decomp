#include "common.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 f10;
} Target00493190;

typedef struct {
    u8 pad000[0x50];
    u128 f50;
    s32 f60;
    u8 pad064[0x74 - 0x64];
    s32 f74;
    u8 pad078[0xA0 - 0x78];
    Target00493190 *fA0[1];
    u8 pad0A4[0x38F - 0xA4];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x498 - 0x48B];
    s32 f498;
    u8 pad49C[0x4B0 - 0x49C];
    s32 f4B0;
    u8 pad4B4[0x4E0 - 0x4B4];
    u128 f4E0;
} Data00493190;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Data00493190 *fAC;
} Obj00493190;

extern void func_L01_00598028(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *);
extern void func_L00_005F15B8(s32 arg0);
extern s32 func_L01_005A5EB0(void *);
extern s32 func_00453CE8(s32 *);

/* Returns 0 in states 10, 12 and 13; else runs the update calls, copies f50 or the f74 target's f10 into f4E0, and polls the 0x4B0 timer. */
s32 func_L01_00493190(Obj00493190 *obj)
{
    Data00493190 *data = obj->fAC;
    Target00493190 *target;

    data->f48A = 0;
    if ((u32)(obj->f20 - 12) < 2) {
        return 0;
    }
    if (obj->f20 == 10) {
        return 0;
    }
    data->f498 = 0;
    func_L01_00598028(obj, 32.0f, -1.0f, 0.0f);
    moby_handle_hit(obj);
    func_L00_005F15B8((s32)obj);
    func_L01_005A5EB0(obj);
    if (data->f60 != 0) {
        data->f4E0 = data->f50;
        data->f498 = 1;
    } else if (data->f74 >= 0 && (target = data->fA0[data->f74]) != NULL) {
        data->f4E0 = target->f10;
        data->f498 = 1;
    }
    if (data->f4B0 >= 0) {
        if (func_00453CE8(&data->f4B0) != 0) {
            data->f38F = 0;
            data->f4B0 = -1;
        }
    }
    return 1;
}
