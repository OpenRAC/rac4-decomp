#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Float4PairCurve Float4PairCurve;
struct Float4PairCurve {
    char _p0[0x4];
    s32 vtable;
    char _p8[0x20];
    s32 pool_cell;
    s32 cell_pool;
};

s32 func_004EE6E8(void *, s32);
s32 pool_return_cell(s32, s32);
extern s32 curve_float4_pairs_vtable_view[];
#define D_003D2FC8 (D_003D2FC8_[0])

/* Destructor: installs this class's method table, returns its pool cell and runs the base
   destructor. */
void curve_float4_pairs_destructor(Float4PairCurve *self, s32 flags) {
    self->vtable = &curve_float4_pairs_vtable;
    pool_return_cell(self->cell_pool, self->pool_cell);
    func_004EE6E8(self, flags);
}
