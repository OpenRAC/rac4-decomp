#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} MobyPatch;
typedef struct {
    s32 count;
    MobyPatch entries[1];
} MobyPatchTable;
extern u8 *moby_find_by_uid(s32 a, s32 b);
extern void func_005BCBF0(void *dst, void *src, s32 size);

/* from rac3-decomp's func_L01_004A3AD0, constants adapted */
void moby_patches_apply(MobyPatchTable *table) {
    s32 i;
    for (i = 0; i < table->count; i++) {
        MobyPatch *e = &table->entries[i];
        u8 *obj = moby_find_by_uid(e->arg0, e->arg1);
        if (obj != 0) {
            u8 *dst;
            if (e->kind == 1) {
                dst = (u8 *)e->offset + (s32)obj;
            } else {
                dst = (u8 *)e->offset + *(s32 *)(obj + 172);
            }
            func_005BCBF0(dst, &e->data, e->size);
        }
    }
}
