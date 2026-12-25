#include "common.h"

typedef int u128 __attribute__((mode(TI)));
typedef u128 Quadword;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
extern Quadword func_L01_0045B2F8(const u8 *object);
extern Vec func_L01_0045B358(void *arg0);
extern s32 func_L01_0045BEE0(void *arg0);
extern s32 func_L01_0056EE18(u128 a0, s32 a1, Quadword a2, void *a3, void *a4, s32 a5);
extern s32 func_L01_005A8B48(u128 a0);

/* When a record is linked at pvars +0x410, runs func_L01_0056EE18 with the aim position,
   rotation and attack parameters to fill pvars +0x5A0, stores func_L01_005A8B48 of that at
   +0x5F4 and returns 1; otherwise returns 0. */
s32 func_L01_0045BC08(u8 *moby, u128 start)
{
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 record = *(s32 *)(pvars + 0x410);
    s32 key;
    u8 *result;
    Quadword aim_position;
    Vec rotation;
    s32 params;

    if (record != 0) {
        key = record + 0x2A0;
        aim_position = func_L01_0045B2F8(moby);
        result = pvars + 0x5A0;
        rotation = func_L01_0045B358(moby);
        params = func_L01_0045BEE0(moby);
        if (func_L01_0056EE18(start, key, aim_position, &rotation, result, params) != 0) {
            *(s32 *)(pvars + 0x5F4) = func_L01_005A8B48(*(u128 *)(pvars + 0x5A0));
            return 1;
        }
    }
    return 0;
}
