#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef void Type1;

extern void libc_memset(void *, s32, s32);
void func_005D39D8(void *, s32 *);
void func_005D3AA0(void *, s32 *);
void func_L00_005AD338(void);
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_005BCBF0(void *, void *, s32);
extern s32 align_up_end(s32 arg0, s32 arg1, s32 arg2);
void func_L00_005D2398(void);
void func_L00_005D2498(void *);
extern void func_L00_005D2828(s32 *arg0, s32 *arg1);
void func_L00_005D28F8(void *, s32 *);
void func_L00_005D2A10(void *, s32 *);
void moby_pool_init(void *, void *, s32 *);
void level_mobys_spawn(void *, s32 *, s32);
void func_L00_005D2F20(s32 *);
void func_L00_005D3068(void *, void *, s32 *);
void func_L00_005D3140(void *, void *, s32 *);
extern void moby_pvars_load(s32 *base, s32 arg1, s32 *position, Type1 *start, Type1 *end);
extern void func_L00_005D3318(s32 *arg0, u8 *arg1, s32 *arg2);
extern void pvar_relocate_pointers(s32 *arg0, u8 *arg1);
void func_L00_005D33D8(void *, s32 *, s32 *);
extern void func_L00_005D3540(s32 *p, s32 arg1, s32 *position);
void func_L00_005D3618(void *, s32 *);
void func_L00_005D36E0(void *, s32 *);
void func_L00_005D3830(void *, s32 *);
void func_L00_005D3910(void *, s32 *);
void func_L00_005D3B70(void *, s32 *);
void func_L00_005D3BD8(s32 *);
void func_L00_005D3C40(void *, s32 *);
extern u8 D_0023FF00[];
extern s32 moby_group_lists[];
extern u8 D_004C8F48[];
extern s32 D_0021EA80;
extern u8 D_00171DF5[];
s32 D_0021E948 = 0;
s32 D_0021E94C = 0;
s32 D_0021E950 = 0;
extern s32 D_0021E96C;
extern s32 D_0021E970;

/* Loads a level's gameplay data block: runs each section's loader, placing results at the
   allocation position (mobys, pvars, groups and tables), applies the fixups and returns the new
   end of the allocation. */
s32 level_gameplay_load(void *gameplay, s32 arg1, s32 arena_start) {
    u8 sp[0x80];
    s32 arena_pos;
    s32 index_map;
    s32 *p80;
    u8 *g1;
    u8 *g2;
    u8 *g3;
    u8 *pvar_data;
    u8 *pvar_table;
    u8 *header;
    s32 var_a1;
    s32 *var_a2;
    s32 t;
    s32 r;
    s32 v;

    header = (u8 *)gameplay;
    arena_pos = arena_start;
    pvar_table = header + *(s32 *)(header + 0x40);
    index_map = 0;
    pvar_data = header + *(s32 *)(header + 0x44);
    func_L00_005D2398();
    if (*(s32 *)header != 0) {
        func_L00_005D2498(header + *(s32 *)header);
    }
    g1 = D_0023FF00;
    *(s32 *)(g1 + 0x80) = arena_pos;
    p80 = &arena_pos;
    if (*(s32 *)(header + 0xC) != 0) {
        func_L00_005D2828((s32 *)(header + *(s32 *)(header + (D_00171DF5[0] << 2) + 0xC)), p80);
    }
    if (*(s32 *)(header + 0x4) != 0) {
        func_L00_005D28F8(header + *(s32 *)(header + 0x4), p80);
    }
    if (*(s32 *)(header + 0x8) != 0) {
        func_L00_005D2A10(header + *(s32 *)(header + 0x8), p80);
    }
    *(s32 *)(g1 + 0x8C) = arena_pos;
    if (*(s32 *)(header + 0x30) != 0) {
        libc_memset(sp, 0, 0x80);
        moby_pool_init(header + *(s32 *)(header + 0x30), sp, p80);
        *(s32 *)(g1 + 0x8C) = arena_pos;
        level_mobys_spawn(header + *(s32 *)(header + 0x30), &index_map, 0);
        func_L00_005D2F20(p80);
    }
    if (*(s32 *)(header + 0x40) != 0 && *(s32 *)(header + 0x44) != 0) {
        func_L00_005D3068(pvar_table, pvar_data, p80);
        func_L00_005D3140(pvar_table, pvar_data, p80);
        *(s32 *)(g1 + 0x94) = arena_pos;
        moby_pvars_load((s32 *)pvar_table, (s32)pvar_data, p80, 0, 0);
        t = arena_pos - *(s32 *)(g1 + 0x94);
        *(s32 *)(g1 + 0x98) = arena_pos;
        D_0021E970 = t;
        arena_pos = align_up_end(t, 1, arena_pos);
    }
    if (*(s32 *)(header + 0x3C) != 0) {
        func_L00_005D3318((s32 *)(header + *(s32 *)(header + 0x3C)), pvar_table, &index_map);
    }
    if (*(s32 *)(header + 0x48) != 0) {
        pvar_relocate_pointers((s32 *)(header + *(s32 *)(header + 0x48)), pvar_table);
    }
    g2 = D_0023FF00;
    *(s32 *)(g2 + 0x60) = arena_pos;
    arena_pos = align_up_end(D_0021E948, 0x10, arena_pos);
    *(s32 *)(g2 + 0x74) = arena_pos;
    arena_pos = align_up_end(D_0021E94C, 0x10, arena_pos);
    *(s32 *)(g2 + 0x78) = arena_pos;
    arena_pos = align_up_end(D_0021E950, 0x10, arena_pos);
    func_L00_005BCAE0(D_004C8F48, 0, 0x110);
    if (*(s32 *)(header + 0x34) != 0) {
        func_L00_005D33D8(header + *(s32 *)(header + 0x34), p80, &index_map);
    }
    var_a2 = moby_group_lists;
    var_a1 = 0;
    do {
        if (*var_a2 != 0) {
            D_004C8F48[var_a1] = 1;
        }
        var_a1 += 1;
        var_a2 += 1;
    } while (var_a1 < 0x110);
    if (*(s32 *)(header + 0x38) != 0) {
        func_L00_005D3540((s32 *)(header + *(s32 *)(header + 0x38)), (s32)pvar_table, p80);
    }
    g3 = D_0023FF00;
    *(s32 *)(g3 + 0x9C) = arena_pos;
    if (*(s32 *)(header + 0x5C) != 0) {
        func_L00_005D3618(header + *(s32 *)(header + 0x5C), p80);
    }
    if (*(s32 *)(header + 0x60) != 0) {
        func_L00_005D36E0(header + *(s32 *)(header + 0x60), p80);
    }
    if (*(s32 *)(header + 0x58) != 0) {
        func_L00_005D3830(header + *(s32 *)(header + 0x58), p80);
    }
    if (*(s32 *)(header + 0x4C) != 0) {
        func_L00_005D3910(header + *(s32 *)(header + 0x4C), p80);
    }
    if (*(s32 *)(header + 0x50) != 0) {
        func_005D39D8(header + *(s32 *)(header + 0x50), p80);
    }
    if (*(s32 *)(header + 0x54) != 0) {
        func_005D3AA0(header + *(s32 *)(header + 0x54), p80);
    }
    if (*(s32 *)(header + 0x6C) != 0) {
        func_L00_005D3B70(header + *(s32 *)(header + 0x6C), p80);
    }
    func_L00_005D3BD8(p80);
    v = *(s32 *)(header + 0x74);
    if ((header + (v << 7)) != NULL) {
        func_L00_005D3C40(header + v, p80);
    }
    func_L00_005AD338();
    func_L00_005BCBF0((void *)*(s32 *)(g3 + 0x90), (void *)D_0021EA80, D_0021E96C);
    func_L00_005BCBF0((void *)*(s32 *)(g3 + 0x98), (void *)*(s32 *)(g3 + 0x94), D_0021E970);
    return arena_pos;
}
