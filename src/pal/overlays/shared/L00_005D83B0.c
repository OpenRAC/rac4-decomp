/* cflags: -fmove-all-movables */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 unknown0[0x1A];
    u16 f1A;
    s32 f1C;
} Entry;

typedef struct {
    u8 unknown0[0xD];
    u8 fD;
    u8 unknownE[0x1A];
    Entry *f28;
} Root;

typedef struct {
    s32 key;
    s32 offsetA;
    s32 offsetB;
    s32 fC;
} Record;

s32 D_0021EA80__pal = 0;
extern Root *D_00248900[];
extern u8 D_00249450[];
extern u32 *D_00206C40[];
extern s32 level_asset_load[];
extern void func_004648E0(s32, void *, void *, s32, s32);

void func_L00_005D83B0(u8 *arg0)
{
    Record *record = (Record *)arg0;
    s32 count = record->key;
    s32 index;

    record++;

    D_0021EA80__pal = count;
    for (index = 0; index < count; index++) {
        s32 key = record->key;
        Root *root;
        s32 j;

        func_004648E0(key, record->offsetA == 0 ? 0 : arg0 + record->offsetA,
                      record->offsetB == 0 ? 0 : arg0 + record->offsetB, record->fC, 1);
        root = D_00248900[D_00249450[key]];
        if (D_00206C40[level_asset_load[1]] != 0 && D_00206C40[level_asset_load[1]][index] != 0) {
            for (j = 0; j < root->fD; j++) {
                root->f28[j].f1C = 3;
                root->f28[j].f1A = *(u16 *)(D_00206C40[level_asset_load[1]][index] + j * 4);
            }
        }
        record++;
    }
}
