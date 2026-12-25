#include "common.h"
#include "names/level_00.h"

extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_L00_00666DF0(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { s16 h0; s16 h2; } S_98T;
extern s32 D_0032A3E0[];
extern u8 *shrub_classes[];
extern S_98T D_00329EE0[];

/* For every packet of each shrub class listed in D_0032A3E0, replaces the low 14 bits of two GS
   register words with the override values for its texture, when nonzero; these are probably
   texture memory addresses. From rac3-decomp's func_003DEE20. */
void func_L00_00666DF0(void) {
    s32 *class_ids = D_0032A3E0;
    u8 *shrub_class;
    u8 *entry;
    u8 *header;
    u8 *packet; u8 *tab;
    s32 j, k, off;
    S_98T *override;
    while (*class_ids >= 0) {
        shrub_class = shrub_classes[*class_ids];
        j = 0;
        if (*(s16 *)(shrub_class + 0x28) > 0) {
            tab = shrub_class + 0x40;
            do {
                off = j * 8;
                entry = *(u8 **)(tab + off);
                header = entry + 0x10;
                packet = header + *(s32 *)(header + 4) * 16 + 0x10;
                for (k = 0; k < *(s32 *)header; k++, packet += 0x40) {
                    override = &D_00329EE0[packet[0x13]];
                    if (override->h0 != 0) *(u32 *)(packet + 0x30) = (*(u32 *)(packet + 0x30) & 0xFFFFC000) | override->h0;
                    if (override->h2 != 0) *(u32 *)(packet + 0x20) = (*(u32 *)(packet + 0x20) & 0xFFFFC000) | override->h2;
                }
                j++;
            } while (j < *(s16 *)(shrub_class + 0x28));
        }
        class_ids++;
    }
}
