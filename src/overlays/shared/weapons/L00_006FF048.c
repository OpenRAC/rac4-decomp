#include "common.h"

typedef struct {
    u8 pad[0xB0];
} __attribute__((aligned(16))) Type1;

typedef struct {
    s16 a[20];
    f32 b[20];
    f32 c[20];
    f32 d[20];
    f32 e[20];
    u8 pad[0x14];
    s32 id;
} Type2;

extern Type2 D_1738A0;

s32 func_L00_006FEDE8(void);
void func_L00_006FEF10(s32, void *, s32);
void func_L00_006FEFA0(s32, void *, f32);
Type1 *func_L00_00700690(s32, s32);
u8 *func_L00_007006D0(s32, s32);

/* When the checksum of the override block matches its stored value, applies the positive
   per-weapon overrides for all 20 weapons. Changes to the first record go into a local copy, so
   only those to the second record persist. */
void func_L00_006FF048(void) {
    Type1 weapon_copy;
    u8 *level_record;
    s32 weapon;
    f32 *b;

    if (func_L00_006FEDE8() == D_1738A0.id) {
        b = D_1738A0.b;
        for (weapon = 0; weapon < 20; weapon++) {
            weapon_copy = *func_L00_00700690(weapon, 0);
            level_record = func_L00_007006D0(weapon, 0);
            if (D_1738A0.a[weapon] > 0) {
                func_L00_006FEF10(weapon, weapon_copy.pad + 0x42, D_1738A0.a[weapon]);
            }
            if (b[weapon] > 0.0f) {
                func_L00_006FEFA0(weapon, weapon_copy.pad + 0x48, b[weapon]);
            }
            if (D_1738A0.c[weapon] > 0.0f) {
                func_L00_006FEFA0(weapon, weapon_copy.pad + 0x4C, D_1738A0.c[weapon]);
            }
            if (D_1738A0.d[weapon] > 0.0f) {
                func_L00_006FEFA0(weapon, level_record + 0x10, D_1738A0.d[weapon]);
            }
            if (D_1738A0.e[weapon] > 0.0f) {
                func_L00_006FEFA0(weapon, level_record + 0x14, D_1738A0.e[weapon]);
            }
        }
    }
}
