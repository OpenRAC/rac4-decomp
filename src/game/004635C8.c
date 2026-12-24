#include "common.h"

typedef struct {
    u8 pad0[0x64C];
    u32 f64C;
    u8 pad650[0x18];
    u32 f668;
    u32 f66C;
} Disc;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Block;

extern Disc D_001C2040;
extern u8 *D_0023ABBC[];
extern s32 D_0021DA20[2];
extern u8 D_01E99F80[];
extern void func_001634A8(s32);
extern u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);

/* Places the read buffer right below the end of memory (or below D_0023ABBC) and starts reading into it. */
s32 func_004635C8(void) {
    u32 size = ((D_001C2040.f66C * 2048) + 0x106F) & ~0xFFF;
    s32 to;

    if (D_0023ABBC[0] != 0) {
        u32 end = (u32)(D_0023ABBC[0] - 0x80);

        D_0021DA20[1] = (end - size) & ~0xF;
    } else {
        D_0021DA20[1] = ((u32)D_01E99F80 - size) & ~0xF;
    }
    ((Block *)D_0021DA20[1])->f8 = 0x80;
    to = D_0021DA20[1] + ((Block *)D_0021DA20[1])->f8;
    func_001634A8(1);
    func_00163808(0, to, D_001C2040.f668 + D_001C2040.f64C, D_001C2040.f66C, 0, 0, 0);
    return 1;
}
