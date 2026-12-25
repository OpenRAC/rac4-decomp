/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Texture {
    s32 offset;
    u16 width;
    u16 height;
    s32 f8;
    s32 fC;
} Texture;
typedef struct ClassEntry {
    s32 offset;
    s32 id;
    s32 f8;
    s32 fC;
    s32 f10[4];
} ClassEntry;
typedef struct Spawn {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    f32 angle[3];
    f32 scale;
    s32 f20;
    s32 f24;
} Spawn;
typedef struct MobyClass {
    char _p0[0x24];
    f32 scale;
} MobyClass;
typedef struct Moby {
    vu0_q f0;
    vu0_q position;
    u8 state;
    char _p21[3];
    MobyClass *cls;
    char _p28[4];
    f32 f2C;
    u8 f30;
    char _p31;
    s16 f32;
    char _p34[4];
    s32 f38;
    char _p3C[0x34];
    f32 scale;
    char _p74[0x4C];
    vu0_q basis[3];
    f32 angle[4];
} Moby;
typedef struct Hero {
    char _p0[0x270];
    vu0_q f270;
    char _p280[0x2C70];
    s32 f2EF0;
} Hero;
typedef struct Extent {
    s32 start;
    s32 size;
} Extent;
typedef struct Table {
    char _p0[0x944];
    s32 base;
    Extent entries[1];
} Table;
typedef struct Regions {
    char _p0[0x20];
    u8 *f20;
    char _p24[4];
    u8 *f28;
    char _p2C[0x28];
    u8 *f54;
    char _p58[0x50];
    u8 *fA8;
} Regions;
typedef struct Vram {
    char _p0[0x2C];
    s32 f2C;
    char _p30[0x14];
    s32 f44;
} Vram;
typedef struct State {
    char _p0[0xE];
    s16 chunk;
} State;
typedef union Colour {
    s32 word;
    u8 first;
} Colour;
typedef struct Fog {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Fog;
typedef struct View {
    char _p0[0x228];
    f32 f228;
    f32 f22C;
    char _p230[8];
    f32 f238;
    f32 f23C;
    char _p240[0x10];
    Colour f250;
    Colour f254;
    Colour f258;
    s32 f25C;
    s32 f260;
    s32 f264;
} View;

extern Hero *hero_list[10];
extern f32 D_002211D0[1];
extern s32 D_002211E0[1];
extern s32 D_00221E28;
extern s32 is_online_game;
extern Vram D_001DFCF0;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern s32 moby_class_slot[];
extern s32 extra_class_ids[];
extern s32 D_00247170[];
extern s32 D_002469F0[];
extern State D_001DFC40;
extern Table D_001C2040;
extern Regions D_0023AB00;
extern f32 D_0021DE04;
s32 scene_chunk_flags = 0;
extern s32 D_00221D08;
extern s32 D_00323A80[];
extern s32 D_00221400;
extern s32 D_002461F0[];
extern u64 D_00241CE0[3];
extern s32 extra_class_count;
extern u8 *D_0022120C;
extern u8 point_lights[];
extern u8 point_light_slots[];
extern u8 D_0023F480[];
extern u8 D_00328850[];
extern Moby *moby_array;
extern Moby *moby_list_start;
extern Moby *moby_list_end;
extern s32 D_0022141C;
extern u8 *D_00221418;
extern f32 D_00220984[];
s32 D_00220958 = 0;
extern u8 *D_002214E0;
extern s32 D_002214E8;
extern s32 D_002214E4;
extern s32 D_002214EC;
extern u8 D_002700C0[];
s32 D_00220960 = 0;
extern View view_render_params;
extern u8 D_0022122C;
extern u8 D_0022122D;
extern u8 D_0022122E;
extern f32 D_00221230;
extern f32 D_00221234;
extern f32 D_00221238;
extern f32 D_0022123C;
extern s32 D_002213B4;
extern s32 D_002213B0;
extern s32 D_002213B8;
extern f32 D_00221D30;
extern s32 D_00221434;
extern s32 D_002214F0;

extern s32 sce_gs_sync_v(s32);
extern void func_0015ADA8(void);
extern void func_00161CF0(void);
extern void func_001634A8(s32);
extern void func_001634F0(f32);
extern s32 func_00163840(s32, u8 *, s32, s32, s32, s32, s32);
extern s32 disc_read_is_busy(void);
extern void func_004472E0(s32);
extern void func_00447A10(void);
extern void func_00447BA8(void);
extern void func_00448720(void);
extern void func_004494E8(s32, s32);
extern void fill_words(void *, s32, s32);
extern void func_00453630(void *, s32);
extern void func_004537D0(void *, const void *, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void func_0045F700(void);
extern void func_00461570(u8 *, u8 *, u8 *, s32);
extern void func_00461690(u8 *, s32);
extern void func_00461740(u8 *);
extern void func_00462A78(u8 *, s32, s32, u8 *);
extern void func_004631B8(u8 *, u8 *, s32 *, s32);
extern void func_004632E0(u8 *, u8 *);
extern void func_00464980(void);
extern s32 func_00469C40(u8 *, u8 *);
extern void moby_init(Moby *, s32, s32);
extern u8 *func_0046BEC8(s32, u8 *);
extern void moby_pack_render_fields(Moby *, u32, s32, s32, s32);
extern void func_004E7638(void);
extern void func_004FECA0(void);

static __inline__ void keep_alive(void) {
    if (is_online_game == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
}

static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Loads the data chunk of the current menu scene: unpacks it, uploads its textures, registers its object classes,
 * creates its objects and applies its fog. */
void func_004F2728(void) {
    const f32 *last_word;
    s32 i;
    s32 j;
    s32 k;
    Hero *hero;
    s32 size;
    s32 n;
    s32 addr;
    long tex0lo, tex0hi;
    s32 *chunk;
    Regions *regions;
    u8 *data;
    u8 *base;
    u8 *textures;
    u8 *list;
    u8 *heap_end;

    for (j = 0, hero = hero_list[0]; j < 10; hero = hero_list[++j]) {
        if (hero != 0) {
            vu0_q xy = vu0_pair_const_q(0, 0);
            vu0_q zw = vu0_pair_const_q(0xBF800000, 0);

            hero->f270 = vu0_set_xyz(hero->f270, vu0_join(xy, zw));
            hero->f2EF0 = 0;
        }
    }
    for (k = 0; k < 1; k++) {
        D_002211D0[k] = 1.0f;
        D_002211E0[k] = 0;
    }
    D_00221E28 = 0xE0000;
    func_0045F700();
    keep_alive();
    func_00464980();
    vram_alloc_base = vram_alloc_ptr = D_001DFCF0.f2C;
    fill_words(moby_class_slot, -1, 0x2800);
    fill_words(extra_class_ids, -1, 0x1E0);
    fill_words(D_00247170, -1, 0xF00);
    fill_words(D_002469F0, 0, 0xF0);
    func_00447A10();
    func_00447BA8();
    func_004E7638();
    keep_alive();
    func_004FECA0();
    func_001634A8(1);
    func_00163840(0, D_0023AB00.f20 + 0x400000, D_001C2040.entries[D_001DFC40.chunk].start + D_001C2040.base,
                  D_001C2040.entries[D_001DFC40.chunk].size, 0, 0, 0);
    keep_alive();
    func_004494E8(6, 0);
    keep_alive();
    while (disc_read_is_busy()) {
        sce_gs_sync_v(0);
        func_001634F0(D_0021DE04);
        keep_alive();
    }
    size = func_00469C40(D_0023AB00.f20 + 0x400000, D_0023AB00.f20);
    keep_alive();
    last_word = D_00220984;
    chunk = (s32 *)D_0023AB00.f20;
    heap_end = (u8 *)chunk + size;
    data = (u8 *)chunk + chunk[2];
    textures = (u8 *)chunk + chunk[1];
    base = data + chunk[23];
    D_0023AB00.f54 = heap_end;
    scene_chunk_flags = chunk[0];
    func_00462A78(textures, chunk[4], 0, (u8 *)chunk + chunk[5]);
    if (scene_chunk_flags & 2) {
        Texture *t = (Texture *)((u8 *)chunk + chunk[8]);
        s32 count = chunk[7];

        D_00221D08 = count;
        for (i = 0; i < count; i++) {
            addr = (s32)base + t[i].offset;
            D_00323A80[i] = addr + ((30 - plzcw_asm(t[i].width)) << 28);
        }
    }
    if (scene_chunk_flags & 4) {
        Texture *t = (Texture *)((u8 *)chunk + chunk[15]);
        s32 count = chunk[14];

        D_00221400 = count;
        for (i = 0; i < count; i++) {
            addr = (s32)base + t[i].offset;
            D_002461F0[i] = addr + ((30 - plzcw_asm(t[i].width)) << 28);
        }
    }
    if (scene_chunk_flags & 1) {
        func_00461740(data + chunk[9]);
    }
    keep_alive();
    addr = (u32)(D_001DFCF0.f44 + chunk[21] * 4) >> 8;
    tex0lo = (long)addr | 0x1DB08000;
    tex0hi = ((long)(s32)((u32)(D_001DFCF0.f2C + chunk[22]) >> 8) << 37) | ((long)0xB800 << 19);
    D_00241CE0[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
    D_00241CE0[1] = 0xFFA0000000E0;
    D_00241CE0[2] = 0x0040000400004000;
    if (scene_chunk_flags & 4) {
        ClassEntry *entry;

        extra_class_count = 0;
        for (i = 0, entry = (ClassEntry *)((u8 *)chunk + chunk[12]); i < chunk[10]; i++, entry++) {
            u8 *model = entry->offset ? data + entry->offset : 0;

            if (entry->f8 == 0) {
                func_004631B8(model, (u8 *)chunk + chunk[15], entry->f10, entry->id);
            }
        }
    }
    keep_alive();
    if (scene_chunk_flags & 2) {
        func_004632E0(D_0023AB00.f28 = data + chunk[6], (u8 *)chunk + chunk[8]);
    }
    keep_alive();
    if (scene_chunk_flags & 0x10) {
        func_00461570((u8 *)chunk + chunk[16], data + chunk[24], (u8 *)chunk + chunk[18], chunk[17]);
    }
    list = (u8 *)chunk + chunk[20];
    D_0022120C = data + chunk[25];
    func_00461690(list, chunk[19]);
    func_00453630(point_lights, 0x100);
    func_00453630(point_light_slots, 0x180);
    func_00453630(D_0023F480, 0x400);
    func_004537D0(D_0023F480, D_00328850, 0x40);
    keep_alive();
    if (scene_chunk_flags & 0xC) {
        s32 count = 0x40;
        Moby *moby;
        Spawn *spawn;
        s32 bytes;
        Moby *spare;
        vu0_q xy, zw;

        n = chunk[11];
        moby_array = (Moby *)heap_end;
        bytes = (n + 0x40) << 8;
        fill_words(heap_end, 0, bytes);
        heap_end += bytes;
        spawn = (Spawn *)((u8 *)chunk + chunk[13]);
        moby = moby_array;
        for (i = 0; i < n; i++) {
            moby_init(moby, spawn->id, 1);
            moby->f32 = 0xFF;
            moby->f30 = 0xFF;
            xy = vu0_load_pair(spawn->x, spawn->y);
            zw = vu0_load_pair(spawn->z, *last_word);
            moby->position = vu0_set_xyz(moby->position, vu0_join(xy, zw));
            moby->angle[0] = spawn->angle[0];
            moby->angle[1] = spawn->angle[1];
            moby->angle[2] = spawn->angle[2];
            if (moby->cls != 0) {
                moby->scale = spawn->scale * moby->cls->scale;
            } else {
                moby->scale = spawn->scale;
            }
            euler_basis(moby, moby->angle);
            moby_pack_render_fields(moby, spawn->f20, 0, 0, 0);
            moby->f38 = spawn->f24;
            moby_pack_render_fields(moby, 0x303030, 0, 0, 0);
            keep_alive();
            spawn++;
            moby++;
        }
        moby_list_start = moby_array + n;
        moby_list_end = moby_list_start + count;
        moby_list_start->state = 0xFF;
        D_0022141C = count * 2;
        D_00221418 = heap_end;
        heap_end = func_0046BEC8(0x40, heap_end + count * 128);
        spare = moby_list_start + 1;
        for (i = 0; i < count; i++) {
            spare->state = 0xFE;
            spare++;
        }
    }
    if (scene_chunk_flags & 8) {
        D_00221E28 = D_00221E28 - 0x60000;
        D_00220958 = chunk[26];
    }
    heap_end += 0x400;
    D_002214E0 = heap_end;
    heap_end += 0x20000;
    D_002214E8 = -1;
    D_002214E4 = 0;
    D_002214EC = 0;
    func_00453630(D_002700C0, 0x200);
    D_00220960 = chunk[44];
    regions = &D_0023AB00;
    if (chunk[43] != 0) {
        Fog *fog = (Fog *)((u8 *)chunk + chunk[43]);

        view_render_params.f25C = fog->f0;
        view_render_params.f260 = fog->f4;
        view_render_params.f264 = fog->f8;
        view_render_params.f250.word = fog->fC;
        view_render_params.f254.word = fog->f10;
        view_render_params.f258.word = fog->f14;
        view_render_params.f228 = fog->f18;
        view_render_params.f22C = fog->f1C;
        view_render_params.f238 = fog->f20;
        view_render_params.f23C = fog->f24;
        D_0022122C = view_render_params.f250.first;
        D_0022122D = view_render_params.f254.first;
        D_0022122E = view_render_params.f258.first;
        D_00221230 = view_render_params.f228;
        D_00221234 = view_render_params.f22C;
        D_00221238 = view_render_params.f238;
        D_0022123C = view_render_params.f23C;
        gfx_set_fill_color(view_render_params.f25C, view_render_params.f260, view_render_params.f264);
        func_004472E0(0);
    }
    D_002213B4 = 0;
    D_002213B0 = 0;
    D_002213B8 = 0;
    keep_alive();
    func_00448720();
    regions->fA8 = heap_end;
    D_00221D30 = 983040.0f;
    D_00221434 = 0x3C0;
    D_002214F0 = 0x7D0000;
}
