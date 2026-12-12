/* PAL SCES_532.85 near miss. BYTES 81/472 (34 words differ).
 * First differing words at +0xC, +0x10, +0x14, +0x1C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0071BD10 nonmatching/pal/l00_multiplayer_menu/func_L00_0071BD10.c --diff
 */
#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    u32 f0;
    u32 first;
    u32 f8;
    u32 second;
} AssetOffsets;

extern u8 *D_L00_002400B8[];
extern u8 *D_L00_00220A70[];
extern const Quadword D_L00_003B1820[];
extern s32 D_L00_00223340[];
extern s32 D_L00_00223350[];
extern s32 D_L00_00223368[];
extern const AssetOffsets *D_L00_004D7210[];
extern s32 D_L00_004D78E8[];

extern u32 func_0046A500(const void *, void *);
extern void func_004648E0(s32, void *, void *, s32, s32);
extern void func_L00_005E8E68(s32, s32, s32);
extern char *func_0046DFE8(s32, s32, const Quadword *);
extern void func_0047F490(char *, s32);
extern void func_004740D0(u8 *, s32, f32);
extern void func_0046F008(void *);
extern void func_0046F6B8(u8 *);
extern s32 func_L00_005F1170(s32);
extern void func_00479EB8(void *, s32);
extern void func_00470FD0(void *);

void func_L00_0071BD10(void)
{
    u8 *scratch = D_L00_002400B8[0];
    const Quadword *position = D_L00_003B1820;
    s32 *selected = D_L00_00223340;
    s32 slot = 0;

    do {
        s32 index = *selected;

        if (index != -1) {
            u32 slotOffset = (u32)slot * sizeof(s32);
            s32 classId = D_L00_004D78E8[index];
            char *object;

            if (index != 0) {
                const AssetOffsets *offsets = D_L00_004D7210[index];
                u32 size = func_0046A500(D_L00_00220A70[0] + offsets->first, scratch);
                u8 *second = (u8 *)(((u32)scratch + size + 63) & 0xFFFFFFC0u);

                size = func_0046A500(D_L00_00220A70[0] + offsets->second, second);
                func_004648E0(classId, scratch, second, 0, 1);
                func_L00_005E8E68(classId, 0x2752, 1);
                scratch = (u8 *)(((u32)second + size + 63) & 0xFFFFFFC0u);
            }

            object = func_0046DFE8(slot, classId, position);
            func_0047F490(object, *(s32 *)((u8 *)D_L00_00223350 + slotOffset));
            func_004740D0((u8 *)object, 1, (f32)*(s32 *)((u8 *)D_L00_00223368 + slotOffset));
            *(f32 *)(object + 0x48) = 0.9f;
            func_0046F008(object);
            func_0046F6B8((u8 *)object);
            func_00479EB8(object, (s32)((u32)func_L00_005F1170((s32)object) * 3u) / 2);
            func_00470FD0(object);
        }
        ++slot;
        ++position;
        ++selected;
    } while (slot < 4);
}
