/* cflags: -fno-opt-stack -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct PointTable {
    s32 unk0;
    f32 *f4;
    f32 *f8;
    s32 unkC;
    f32 *f10;
    f32 *f14;
    s32 f18;
    s32 *f1C;
} PointTable;

extern s32 voice_vu_mode[];
extern f32 *D_0016F828[];
extern f32 *D_0016F840[];
extern PointTable *D_0016F858[];
extern f32 D_001A0398[];
extern f32 D_001A03C8[];
extern PointTable D_001A0A08;
extern PointTable D_001A0E58;
extern PointTable D_001A11B0;
extern PointTable D_001A1488;
extern PointTable D_001A1718;

extern void func_00149C00(f32 *a, s32 n, f32 *tab, f32 *out, s32 rows);
extern void func_00149C70(s32 *codes, f32 *point, s32 candidates, s32 coarseCount, const f32 *coarse,
                          const f32 *rotation, s32 fineCount, const f32 *regular,
                          const f32 *special, s32 specialCount, const s32 *list);
extern s32 voice_nearest_pair(f32 *arg0, f32 *arg1, s32 arg2);
extern void voice_read_pair(u32 arg0, f32 *arg1, u32 arg2, f32 *arg3);

/* Encodes count values as index pairs in six stages, each stage removing a 2x(n) matrix product of
 * the values coded so far, then writes the decoded values plus a bias table back to values. */
void func_00149928(f32 *values, s32 *idx, s32 count, f32 sel)
{
    f32 vals[12];
    f32 acc[2];
    PointTable *tabs[4];
    PointTable *table;
    f32 *bias;
    f32 **mats;
    s32 candidates;
    s32 code;
    s32 i;
    s32 n;

    candidates = 2;
    switch (voice_vu_mode[0] > 0) {
    case 0:
        break;
    default:
        candidates = 1;
        break;
    }
    if (sel > 0.8f) {
        bias = D_001A0398;
        mats = D_0016F828;
        tabs[0] = &D_001A0A08;
    } else {
        bias = D_001A03C8;
        mats = D_0016F840;
        tabs[0] = &D_001A0E58;
    }
    tabs[1] = &D_001A11B0;
    tabs[2] = &D_001A1488;
    tabs[3] = &D_001A1718;
    for (i = 0; i < count; i++) {
        vals[i] = values[i] - bias[i];
    }
    n = 0;
    for (i = 0; i < 6; i++) {
        func_00149C00(vals, n, mats[i], acc, 2);
        vals[n] -= acc[0];
        vals[n + 1] -= acc[1];
        if (i < 4) {
            table = tabs[i];
            func_00149C70(&idx[n], &vals[n], candidates, table->unk0, table->f4, table->f8,
                          table->unkC, table->f10, table->f14, table->f18, table->f1C);
        } else {
            code = voice_nearest_pair(&vals[n], D_0016F858[i - 4]->f4, D_0016F858[i - 4]->unk0);
            idx[n] = code;
            idx[n + 1] = 0;
            voice_read_pair(code, D_0016F858[i - 4]->f4, D_0016F858[i - 4]->unk0, &vals[n]);
        }
        vals[n++] += acc[0];
        vals[n++] += acc[1];
    }
    for (i = 0; i < count; i++) {
        values[i] = vals[i] + bias[i];
    }
}
