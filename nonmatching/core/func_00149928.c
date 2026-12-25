/* Not matching yet: BYTES 315/724 (120 words differ) (tools/try_func.py func_00149928 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -G0 */
#include "common.h"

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

extern s32 D_0016F750[];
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
extern s32 func_0014A0B8(f32 *arg0, f32 *arg1, s32 arg2);
extern void func_0014A128(u32 arg0, f32 *arg1, u32 arg2, f32 *arg3);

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
    f32 *point;
    s32 candidates;
    s32 code;
    s32 i;
    s32 n;

    candidates = 2;
    if (D_0016F750[0] > 0) {
        candidates = 1;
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
        point = &vals[n];
        *point -= acc[0];
        n++;
        vals[n] -= acc[1];
        if (i < 4) {
            table = tabs[i];
            func_00149C70(&idx[n - 1], point, candidates, table->unk0, table->f4, table->f8,
                          table->unkC, table->f10, table->f14, table->f18, table->f1C);
        } else {
            code = func_0014A0B8(point, D_0016F858[i - 4]->f4, D_0016F858[i - 4]->unk0);
            idx[n - 1] = code;
            idx[n] = 0;
            func_0014A128(code, D_0016F858[i - 4]->f4, D_0016F858[i - 4]->unk0, point);
        }
        vals[n - 1] += acc[0];
        vals[n] += acc[1];
        n++;
    }
    for (i = 0; i < count; i++) {
        values[i] = vals[i] + bias[i];
    }
}
