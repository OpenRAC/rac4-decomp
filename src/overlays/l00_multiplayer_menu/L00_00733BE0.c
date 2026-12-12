/* cflags: -G16 */
/* Seeded by Claude (Opus 5.5), 2026-12-10: name is a 0x20-byte buffer (retail's frame is 0x40, entry at sp+0x20) and the call takes name + 5; 11/144 bytes off (the 6-byte prefix copy's registers left). */
#include "common.h"
typedef struct { s32 f0; s32 f4; s32 f8; } Type3;
typedef struct { s32 f0; u16 f4; } Type4;
extern s32 D_171830[];
extern s32 D_00221020[];
extern u8 D_00221028[];
extern s32 D_004BC538[];
extern void func_001579F0();
extern void func_L00_005CB638();
Type3 D_002232A8 = {0};
s32 D_002232B4 = 0;
void func_L00_00733BE0(void) {
    char name[0x20];
    Type3 entry;
    if (D_002232B4 == 0) {
        entry.f0 = (s32)D_171830;
        entry.f4 = (s32)name;
        entry.f8 = (s32)D_00221020;
        D_002232B4 = 1;
        D_002232A8 = entry;
    }
    *(s32 *)name = *(s32 *)D_00221028;
    *(u16 *)(name + 4) = *(u16 *)(D_00221028 + 4);
    func_001579F0(name + 5);
    func_L00_005CB638(D_004BC538, 3, &D_002232A8); }
