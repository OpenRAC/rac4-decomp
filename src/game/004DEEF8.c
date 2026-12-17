/* cflags: -O2 -G8 */
#include "common.h"

#include "vu0.h"

extern u8 *D_00221E20;
extern s32 D_0021DA34;
extern u8 *D_00221CF4;
extern s32 D_0021DA30;
extern s32 D_00221204;
extern u8 *D_00221CF0;

void func_004DEEF8(void) {
    u8 *ptr0;
    s32 value1;
    int i;

    ptr0 = D_00221E20;
    value1 = D_0021DA34;
    D_00221CF4 = ptr0;
    ptr0 += 16;
    D_0021DA30 = value1;
    D_00221E20 = ptr0;
    D_00221204 = 0;
    for (i = 0; i < *(s16 *)(D_00221CF0 + 0xC); i++) {
        *(s64 *)(*(u8 **)(D_00221CF0 + 0x10) + i * 16) = 0;
    }
}
