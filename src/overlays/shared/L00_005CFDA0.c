/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    s32 offset;
    u16 width;
    u16 height;
    s32 f8;
    s32 fC;
} Texture;

typedef struct {
    s32 offset;
    s32 id;
    s32 f8;
    s32 fC;
    u8 f10[16];
} ClassEntry;

typedef struct {
    s32 offset;
    s32 id;
    s32 f8;
    s32 fC;
    u8 f10[16];
    s16 f20[8];
} ShrubEntry;

typedef struct {
    u8 pad0[0x1A];
    s16 f1A;
    s32 f1C;
} Sound;

typedef struct {
    s16 offset;
    s16 count;
} Span;

typedef struct {
    u8 pad0[0xD];
    u8 soundCount;
    u8 padE[0x28 - 0xE];
    Sound *sounds;
} MobyClass;

typedef struct {
    s32 size;
    s32 lists;
    s32 groups;
    s32 base;
    s32 listCount;
    s32 pad14[3];
    s32 counts[0x80];
} SoundRemap;

typedef struct {
    s32 f0[3];
    s32 *fC;
    s32 f10;
    s32 pad14[3];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 pad50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 pad60;
    s32 f64;
    s32 f68;
    s32 pad6C[4];
    s32 f7C;
    s32 pad80[4];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 pad9C[2];
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
} Slots;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 padC;
    s32 f10;
    s32 f14;
    s32 f18;
} Chunk;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 pad10[5];
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 pad30[6];
    u64 f48[3];
    u64 f60[3];
    u64 f78[3];
} ClassTextures;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x13 - 8];
    u8 f13;
    u8 f14;
    u8 f15;
    u8 pad16[3];
    u8 f19;
    u8 f1A;
    u8 pad1B;
    s32 f1C;
    s32 f20;
} LoadState;

typedef struct {
    s32 sector;
    s32 size;
} Extent;

typedef struct {
    u8 pad0[0xCBB4];
    s32 fCBB4;
    u8 padCBB8[8];
    s32 fCBC0;
    s32 fCBC4;
    u8 padCBC8[0x40];
    Extent fCC08;
    u8 padCC10[0x400];
    Extent fD010[(0xD810 - 0xD010) / 8];
    Extent fD810;
} Disc;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x57 - 0x28];
    u8 f57;
    s32 f58;
    u8 pad5C[0xA4 - 0x5C];
    u8 fA4;
    u8 fA5;
    u8 fA6;
    u8 fA7;
    u8 padA8[0x100 - 0xA8];
} Moby;

typedef struct {
    s32 pad0[4];
    s32 f10;
} State244200;

extern u8 D_001170D0[];
extern LoadState level_asset_load;
extern Disc D_001C2040;
extern ClassTextures D_001DFC60;
extern s32 D_001DFCF0[];
extern s32 *D_00206BC0[0x80];
extern s32 D_0021DA24;
extern s32 *D_0021DA28;
extern s32 *D_0021DA2C;
extern s32 *D_0021DA80[1];
extern s32 D_0021DD64;
extern s32 D_0021DD68;
extern s32 D_0021DD6C;
extern s32 current_level;
extern s32 is_multiplayer;
extern s32 D_0021E96C;
extern s32 D_0021E970;
u8 D_0021E980[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
extern s32 D_0021EA58;
extern Moby *D_0021EA80;
extern Moby *D_0021EA84;
extern s32 D_002221CC;
extern s32 D_002222E8[1];
extern Sound *sound_defs[1];
extern s32 occlusion_enabled;
extern s32 D_00222300;
extern s32 light_volumes;
extern s32 D_00222394;
extern s32 D_00222398;
extern Quad D_002223B0;
extern Quad D_002223C0;
extern Quad D_002223D0;
extern Quad D_002223E0;
extern s32 D_002223F0;
extern Moby *moby_array;
extern s32 D_00222458;
extern s32 D_00222460;
extern Moby *moby_pool_end;
extern s32 D_00222D64;
extern s32 D_00222D80;
extern s32 tfrag_count;
extern s32 D_00222D98;
extern s32 D_00222E1C;
extern s32 D_00222EF8;
extern Slots D_0023FF00;
extern State244200 D_00244200;
extern Chunk chunk_state;
extern u64 D_00247760[][3];
extern u64 D_002478E0[];
extern u64 D_002478F8[];
extern MobyClass *D_00248800[];
extern s16 D_00249070[];
extern u8 D_00249350[];
extern s32 D_0024BDF0[];
extern s32 D_0024C5F0[];
extern s32 D_0024CD70[][4];
extern s32 D_0026C560[];
extern s32 shrub_classes[];
extern s32 D_00329AE0[];
extern s32 D_0032B500[];
extern s32 tie_classes[];
extern s32 D_00330F00[];

extern void func_00126E20(s32);
extern void func_0015ADA8(void);
extern void func_00161CF0(void);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_004537D0(void *, const void *, s32);
extern s32 func_0045CB50(void);
extern void func_00461570(u8 *, s32, u8 *, s32);
extern void func_00461690(u8 *, s32);
extern void func_00461740(s32);
extern void func_00461CD8(s32, s32);
extern void func_00462320(void);
extern void func_00462A78(s32, s32, s32, u8 *);
extern void func_004631B8(s32, u8 *, u8 *, s32);
extern void func_004632E0(s32, u8 *);
extern s32 func_00469C40(s32, s32);
extern void moby_update_pose(Moby *);
extern s32 joint_pool_alloc(Moby *);
extern void moby_update_bounds(Moby *);
extern s32 nav_graph_load(s32, s32, s32);
extern void func_004E7450(u8 *);
extern void func_L00_00596838(s32);
extern void func_L00_005AB588(Moby *);
extern s32 func_L00_005CC578(void);
extern void func_L00_005CC580(s32);
extern void func_L00_005CE480(s32, u8 *, u8 *, s32);
extern void func_L00_005CE860(s32, u8 *, u8 *, s16 *, s32);
extern void func_L00_005CF0D0(s32);
extern void moby_class_size_report(u8 *, s32, u8 *);
extern void func_L00_005CF348(u8 *, s32);
extern void func_L00_005CF440(void);
extern void chunk_visibility_update(s32);
extern void chunk_switch(s32, s32);
extern s32 align_up_end(s32, s32, s32);
extern void func_L00_005D3E88(void);
extern void func_L00_005D3EB0(void);
extern s32 level_gameplay_load(s32, s32, s32);
extern s32 level_load_scenery(s32, s32, s32);
extern void moby_assign_occlusion_bits(void);
extern void func_L00_005DB640(void);
extern void func_L00_00664CB8(void);
extern void func_L00_00664CF8(void);
extern void func_L00_00670478(void);
extern void func_L00_00693238(Moby *);
extern s32 func_L00_00696490(s32, s32);
extern void func_L00_006965E0(s32);

/* Runs the two idle steps when the game asks for them. */
static __inline__ void keep_alive(void)
{
    if (is_multiplayer == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
}

/* Whether the current level is a menu or one of the high numbers. */
static __inline__ s64 is_online_level(void)
{
    s32 r = 0;

    if (current_level == 0 || current_level >= 0x28) {
        r = 1;
    }
    return r;
}

/* Address of a texture with its size class in the top four bits. */
static __inline__ s32 texture_address(s32 base, s32 offset, u32 width)
{
    return base + offset + ((30 - plzcw_asm(width)) << 28);
}

/* Sets up the level: with load set, unpacks its archive, registers its textures and classes, places its tables and its gameplay data; then starts the level, from the saved state when resume is set. Returns 0.
   The first copy stands in a do-while (0): written plainly, its size is loaded before the two addresses, which the disc does not do. */
s32 func_L00_005CFDA0(s32 load, s32 resume)
{
    s32 *header;
    u8 *bytes;
    s32 dest;
    s32 base;
    s32 *archive;
    s32 size;
    s32 used;

    if (load) {
        func_00462320();
        do {
            copy_aligned(D_0021DA28, (void *)D_0021DA24, 0x70);
        } while (0);
    }
    header = D_0023FF00.fC;
    bytes = (u8 *)header;
    base = (s32)D_0021DA24;
    archive = D_0021DA28;
    keep_alive();
    dest = D_0023FF00.f20;
    if (load) {
        func_L00_00670478();
        chunk_state.f0 = 0;
        func_004537D0(header, (void *)(archive[4] + base), archive[5]);
        func_00462A78(archive[6] + base, header[0], header[0x84 / 4], bytes + header[1]);
        if (!is_online_level()) {
            D_0023FF00.f24 = dest;
            copy_aligned((void *)dest, (void *)(base + archive[0x68 / 4]), archive[0x6C / 4]);
            dest = (dest + archive[0x6C / 4] + 0xF) & ~0xF;
        } else {
            D_0023FF00.f24 = 0;
        }
        keep_alive();
        size = func_00469C40(archive[0x50 / 4] + base, dest);
        D_0023FF00.f38 = dest + header[0x60 / 4];
        keep_alive();
        D_002478E0[0] = (s32)((D_001DFCF0[0x44 / 4] + header[0x90 / 4] * 4) >> 8) | 0x1DB08000 | ((s64)0xB800 << 19) |
            ((s64)((D_001DFCF0[0x2C / 4] + header[0x94 / 4]) >> 8) << 37) | ((s64)-1 << 63);
        D_002478E0[1] = 0xFFA0000000E0;
        D_002478E0[2] = 0x0040000400004000;
        D_002478F8[0] = (s32)((D_001DFCF0[0x44 / 4] + header[0x98 / 4] * 4) >> 8) | 0x19B04000 | ((s64)0xB000 << 19) |
            ((s64)((D_001DFCF0[0x2C / 4] + header[0x9C / 4]) >> 8) << 37) | ((s64)-1 << 63);
        D_002478F8[1] = 0xFFA0000000E0;
        D_002478F8[2] = 0x0040000400004000;
        {
            Texture *textures = (Texture *)(bytes + header[0x34 / 4]);
            s32 count = header[0x30 / 4];
            s32 i;

            D_00222D98 = count;
            for (i = 0; i < count; i++) {
                D_0032B500[i] = texture_address(D_0023FF00.f38, textures[i].offset, textures[i].width);
            }
        }
        {
            Texture *textures = (Texture *)(bytes + header[0x3C / 4]);
            s32 count = header[0x38 / 4];
            s32 i;

            D_00222460 = count;
            for (i = 0; i < count; i++) {
                D_0024BDF0[i] = texture_address(D_0023FF00.f38, textures[i].offset, textures[i].width);
            }
        }
        {
            Texture *textures = (Texture *)(bytes + header[0x44 / 4]);
            s32 count = header[0x40 / 4];
            s32 i;

            D_00222E1C = count;
            for (i = 0; i < count; i++) {
                D_00330F00[i] = texture_address(D_0023FF00.f38, textures[i].offset, textures[i].width);
            }
        }
        {
            Texture *textures = (Texture *)(bytes + header[0x4C / 4]);
            s32 count = header[0x48 / 4];
            s32 i;

            D_00222D64 = count;
            for (i = 0; i < count; i++) {
                D_00329AE0[i] = texture_address(D_0023FF00.f38, textures[i].offset, textures[i].width);
            }
        }
        keep_alive();
        D_0023FF00.f28 = dest + header[0x8 / 4];
        func_004632E0(D_0023FF00.f28, bytes + header[0x34 / 4]);
        chunk_state.f8 = D_0023FF00.f28;
        if (header[0xC / 4] != 0) {
            s32 data = dest + header[0xC / 4];

            D_0023FF00.f2C = data;
            occlusion_enabled = data;
        } else {
            D_0023FF00.f2C = 0;
            occlusion_enabled = 0;
        }
        if (header[0x10 / 4] != 0) {
            s32 data = dest + header[0x10 / 4];

            D_0023FF00.f30 = data;
            func_00461740(data);
        } else {
            D_00222D80 = 0;
            D_0023FF00.f30 = 0;
        }
        keep_alive();
        {
            s32 data = dest + header[0x14 / 4];

            D_0023FF00.f34 = data;
            func_L00_005CF0D0(data);
        }
        chunk_state.f4 = D_0023FF00.f34;
        keep_alive();
        {
            ClassEntry *entry;
            s32 i;

            for (i = 0, entry = (ClassEntry *)(bytes + header[0x1C / 4]); i < header[0x18 / 4]; i++, entry++) {
                s32 model = entry->offset ? dest + entry->offset : 0;

                if (entry->f8 != 0) {
                    if (entry->f8 == 1) {
                        s32 j;

                        for (j = 0; j < 2; j++) {
                            D_00247760[j][0] = D_001DFC60.f48[j];
                            D_00247760[j][1] = 0xFFA0000000E0;
                            D_00247760[j][2] = 0x0040000400004000;
                        }
                    } else if (entry->f8 == 2) {
                        s32 j;

                        for (j = 0; j < 2; j++) {
                            D_00247760[j][0] = D_001DFC60.f60[j];
                            D_00247760[j][1] = 0xFFA0000000E0;
                            D_00247760[j][2] = 0x0040000400004000;
                        }
                    } else if (entry->f8 == 3) {
                        s32 j;

                        for (j = 0; j < 3; j++) {
                            D_00247760[j][0] = D_001DFC60.f78[j];
                            D_00247760[j][1] = 0xFFA0000000E0;
                            D_00247760[j][2] = 0x0040000400004000;
                        }
                    } else {
                        D_00247760[0][0] = (D_001DFCF0[0x10 / 4] >> 8) | 0xC004000 | ((((s64)0x8000 << 29) | 0x9800) << 19);
                        D_00247760[0][1] = 0xFFA0000000E0;
                        D_00247760[0][2] = 0x0040000400004000;
                    }
                    func_004631B8(model, 0, D_0021E980, entry->id);
                    D_0024C5F0[D_00222458 - 1] = 0xFFFC0000;
                    fill_words(D_0024CD70[D_00222458 - 1], -1, 0x10);
                } else {
                    func_004631B8(model, bytes + header[0x3C / 4], entry->f10, entry->id);
                }
            }
        }
        D_0023FF00.f44 = (s32)D_00248800[0];
        moby_class_size_report(bytes + header[0x1C / 4], header[0x18 / 4], bytes + header[0x24 / 4]);
        D_0026C560[0] = 0;
        {
            u16 *ids = (u16 *)(bytes + header[0xAC / 4]);

            while ((s16)*ids >= 0) {
                s32 slot = D_00249350[(s16)*ids];

                if (slot != 0xFF) {
                    D_0024C5F0[slot] = 0xFFF00000;
                }
                ids++;
            }
        }
        if (D_0023FF00.fB0 != 0) {
            s32 slot = D_00249350[0x23F7];

            if (slot != 0xFF) {
                D_001DFC60.fC = (s32)D_00248800[slot];
                func_00461CD8(D_001DFC60.f4, D_001DFC60.fC);
                D_00248800[slot] = (MobyClass *)D_001DFC60.f4;
                D_0024C5F0[slot] = 0xFFFC0000;
                fill_words(D_0024CD70[slot], -1, 0x10);
                if (D_0023FF00.fB4 != 0) {
                    D_001DFC60.f2C = D_001DFC60.fC;
                    func_00461CD8(D_001DFC60.f24, D_001DFC60.f2C);
                }
            }
        }
        keep_alive();
        {
            ClassEntry *entry;
            s32 i;

            for (i = 0, entry = (ClassEntry *)(bytes + header[0x24 / 4]); i < header[0x20 / 4]; i++, entry++) {
                func_L00_005CE480(dest + entry->offset, bytes + header[0x44 / 4], entry->f10, entry->id);
            }
        }
        if (tie_classes[0] != 0) {
            D_0023FF00.f48 = tie_classes[0];
        }
        func_L00_005CF348(bytes + header[0x24 / 4], header[0x20 / 4]);
        keep_alive();
        {
            ShrubEntry *entry;
            s32 i;

            for (i = 0, entry = (ShrubEntry *)(bytes + header[0x2C / 4]); i < header[0x28 / 4]; i++, entry++) {
                func_L00_005CE860(dest + entry->offset, bytes + header[0x4C / 4], entry->f10, entry->f20, entry->id);
            }
        }
        if (shrub_classes[0] != 0) {
            D_0023FF00.f4C = shrub_classes[0];
        }
        keep_alive();
        {
            s32 data = dest + header[0x68 / 4];

            D_0023FF00.f40 = data;
            D_002221CC = data;
        }
        func_00461690(bytes + header[0x5C / 4], header[0x58 / 4]);
        keep_alive();
        if (header[0xA4 / 4] != 0) {
            func_L00_005CC580(dest + header[0xA4 / 4]);
        } else {
            D_002223F0 = 0;
            D_002223B0 = 0;
            D_002223C0 = 0;
            D_002223D0 = 0;
            D_002223E0 = 0;
        }
        if (header[0xA8 / 4] != 0) {
            D_00222300 = dest + header[0xA8 / 4];
        } else {
            D_00222300 = 0;
        }
        {
            s32 data = dest + header[0x64 / 4];
            u8 *list;

            D_0023FF00.f3C = data;
            list = bytes + header[0x54 / 4];
            func_00461570(bytes + header[0x6C / 4], data, list, header[0x50 / 4]);
        }
        if (header[0x78 / 4] != 0) {
            s16 *data = (s16 *)(dest + header[0x78 / 4]);
            s32 first = (s32)data + 0x10;

            light_volumes = first;
            D_00222394 = data[0];
            D_00222398 = first + *(s32 *)&data[4];
        } else {
            D_00222394 = 0;
            light_volumes = 0;
            D_00222398 = 0;
        }
        keep_alive();
        dest = (dest + size + 0x3F) & ~0x3Fu;
        if (tfrag_count != chunk_state.f18) {
            s32 length;

            chunk_state.f10 = dest;
            length = header[0x30 / 4] * 16;
            dest += length;
            func_004537D0((void *)chunk_state.f10, bytes + header[0x34 / 4], length);
            chunk_state.f14 = dest;
            dest = (dest + chunk_state.f18 * 2 + 0x7F) & ~0x3Fu;
            func_L00_005CF440();
        }
        {
            Span *span = (Span *)(bytes + header[0x70 / 4]);
            u8 *start = (u8 *)span;
            s32 count = span->count;
            u8 *sounds = start + span->offset;
            s32 length;
            u8 *map;
            s32 i;

            D_002222E8[0] = count;
            sound_defs[0] = (Sound *)dest;
            length = count * 32;
            copy_aligned((void *)dest, sounds, length);
            span++;
            dest += length;
            map = start + span->offset;
            for (i = 0; i < D_002222E8[0]; i++) {
                if (sound_defs[0][i].f1A >= span->count) {
                    sound_defs[0][i].f1A = -1;
                } else {
                    sound_defs[0][i].f1A = *(u16 *)(sound_defs[0][i].f1A * 4 + (s32)map);
                }
                sound_defs[0][i].f1C = 3;
            }
        }
        D_0023FF00.fA4 = (dest + 0xF) & ~0xFu;
        {
            SoundRemap *remap = (SoundRemap *)(bytes + header[0xB4 / 4]);
            s32 data;
            s32 *groups;
            ClassEntry *entry;
            s32 i;
            s32 group;

            copy_aligned((void *)D_0023FF00.fA4, remap, remap->size);
            data = D_0023FF00.fA4;
            D_0021DA80[0] = (s32 *)(data + remap->lists);
            for (i = 0; i < remap->listCount; i++) {
                if (D_0021DA80[0][i] == 0xFFFFFFFF) {
                    D_0021DA80[0][i] = 0;
                } else {
                    D_0021DA80[0][i] = D_0021DA80[0][i] + data + remap->base;
                }
            }
            groups = (s32 *)(data + remap->groups);
            for (group = 0; group < 0x80; group++) {
                if (groups[group] != -1) {
                    s32 j;

                    D_00206BC0[group] = (s32 *)(data + groups[group]);
                    for (j = 0; j < remap->counts[group]; j++) {
                        if (D_00206BC0[group][j] == 0xFFFFFFFF) {
                            D_00206BC0[group][j] = 0;
                        } else {
                            D_00206BC0[group][j] = D_00206BC0[group][j] + data + remap->base;
                        }
                    }
                } else {
                    D_00206BC0[group] = 0;
                }
            }
            dest = (dest + remap->size + 0xF) & ~0xFu;
            for (i = 0, entry = (ClassEntry *)(bytes + header[0x1C / 4]); i < remap->listCount; i++, entry++) {
                s32 slot = D_00249350[entry->id];

                if (D_00249070[slot] == entry->id) {
                    s32 j;

                    for (j = 0; j < D_00248800[slot]->soundCount; j++) {
                        D_00248800[slot]->sounds[j].f1A = ((s32 *)D_0021DA80[0][i])[j];
                        D_00248800[slot]->sounds[j].f1C = 3;
                    }
                }
            }
        }
        {
            s32 first = D_001C2040.fCBC0;
            s32 second = D_001C2040.fCBC4;

            dest = (dest + 0x3F) & ~0x3Fu;
            if (is_online_level()) {
                D_0023FF00.f64 = 0;
                D_0023FF00.f68 = 0;
                D_0023FF00.f5C = 0;
                D_0023FF00.f7C = dest;
            } else {
                s32 next;

                D_0023FF00.f5C = dest;
                next = align_up_end(first, 0x10, dest);
                D_0023FF00.f64 = next;
                if (level_asset_load.f15 != 0) {
                    s32 last = align_up_end(second, 0x10, next);

                    D_0023FF00.f68 = last;
                    D_0023FF00.f7C = align_up_end(second, 0x10, last);
                } else {
                    D_0023FF00.f68 = 0;
                    D_0023FF00.f7C = align_up_end(second, 0x10, next);
                }
            }
            level_asset_load.f1C = D_0023FF00.f64;
            if (level_asset_load.f15 != 0) {
                level_asset_load.f20 = D_0023FF00.f68;
            } else {
                level_asset_load.f20 = D_0023FF00.f64;
            }
        }
    }
    keep_alive();
    used = 0;
    if (level_asset_load.f14 != 0) {
        Moby *moby;

        level_asset_load.f14 = 0;
        func_L00_006965E0(1);
        copy_aligned(D_0021EA80, (void *)D_0023FF00.f90, D_0021E96C);
        copy_aligned((void *)D_0023FF00.f94, (void *)D_0023FF00.f98, D_0021E970);
        func_004E7450(D_001170D0);
        for (moby = D_0021EA80; moby < D_0021EA84; moby++) {
            moby->fA4 = 0xFF;
            moby->fA5 = 0xFF;
            moby->fA6 = 0xFF;
            moby->fA7 = 0xFF;
            if (moby->f57 != 0) {
                joint_pool_alloc(moby);
                if (moby->f58 != 0) {
                    moby_update_pose(moby);
                }
            }
            if (moby->f24 != 0) {
                moby_update_bounds(moby);
            }
        }
    } else {
        s32 low = (s32)D_0023FF00.fC;
        s32 high = D_0023FF00.f10 * 2 - low;
        s32 saved = D_0023FF00.f24;
        s32 data;
        s32 packed;
        s32 unpacked;

        if (load) {
            fill_words((void *)low, 0, high - low);
            packed = low;
            data = high - ((archive[0x64 / 4] + 0xFF) & ~0xFF);
            copy_aligned((void *)data, (void *)(base + archive[0x60 / 4]), archive[0x64 / 4]);
            unpacked = func_00469C40(base + archive[0x58 / 4], packed);
            if (!is_online_level() && D_0021DD64 >= 0 && !func_L00_005CC578()) {
                s32 *banks = D_0021DA2C;

                if (banks[0] > 0 && banks[1] > 0) {
                    level_asset_load.f19 = 1;
                    func_00469C40((s32)banks + banks[0] - (D_001C2040.fD010[D_0021DD64].sector << 11), D_0023FF00.f5C);
                } else {
                    level_asset_load.f19 = 0;
                }
                if (banks[2] > 0 && banks[3] > 0) {
                    level_asset_load.f1A = 1;
                    func_00469C40((s32)D_0021DA2C + banks[2] - (D_001C2040.fD010[D_0021DD64].sector << 11), level_asset_load.f20);
                } else {
                    level_asset_load.f1A = 0;
                }
            }
            D_0023FF00.f54 = level_load_scenery(low, unpacked, D_0023FF00.f7C);
            used = 1;
            if (current_level == 0x29 || current_level == 0x3D) {
                chunk_switch(1, 0);
            }
            unpacked = func_00469C40(data, low);
            D_0023FF00.fA8 = D_0023FF00.f58 = level_gameplay_load(low, unpacked, D_0023FF00.f54);
        } else {
            used = 1;
            packed = low + (D_001C2040.fD810.size << 11);
            func_001634A8(1);
            func_00163808(0, low, D_001C2040.fD810.sector + D_001C2040.fCBB4, D_001C2040.fD810.size, 0, 0, 0);
            func_00126E20(0);
            unpacked = func_00469C40(low, packed);
            func_00126E20(0);
            D_0023FF00.f54 = level_load_scenery(packed, unpacked, D_0023FF00.f7C);
            data = (s32)D_0023FF00.fC;
            packed = data + (D_001C2040.fCC08.size << 11);
            func_001634A8(1);
            func_00163808(0, data, D_001C2040.fCC08.sector + D_001C2040.fCBB4, D_001C2040.fCC08.size, 0, 0, 0);
            func_00126E20(0);
            unpacked = func_00469C40(data, packed);
            func_00126E20(0);
            D_0023FF00.fA8 = D_0023FF00.f58 = level_gameplay_load(packed, unpacked, D_0023FF00.f54);
            D_0021DD6C = D_0021EA58;
            func_L00_00696490(level_asset_load.f0, 0);
        }
        if (!func_L00_005CC578()) {
            if (saved != 0) {
                func_00469C40(saved, packed);
                D_0023FF00.fA8 = nav_graph_load(packed, D_0023FF00.f58, D_0023FF00.fAC);
            } else {
                D_0023FF00.fA8 = D_0023FF00.f58;
            }
        }
        func_L00_005D3E88();
        if (level_asset_load.f13 != 0) {
            level_asset_load.f13 = 0;
            if (!func_L00_005CC578()) {
                func_L00_006965E0(0);
            }
        } else if (is_multiplayer == 0 && !func_L00_005CC578()) {
            if (D_0021DD64 >= 0) {
                func_L00_005DB640();
                chunk_switch(D_0021DD68, 0);
                level_asset_load.f4 = D_0021DD64;
                D_0021EA58 = D_0021DD6C;
                func_L00_006965E0(0);
                level_asset_load.f4 = -1;
                D_0021DD64 = -1;
            } else {
                func_L00_006965E0(0);
            }
        }
    }
    if (current_level != 0) {
        func_L00_005D3EB0();
    }
    moby_assign_occlusion_bits();
    keep_alive();
    if (tfrag_count != chunk_state.f18) {
        chunk_visibility_update(chunk_state.f0);
    }
    keep_alive();
    if (resume) {
        func_L00_00664CF8();
    } else {
        func_L00_00664CB8();
    }
    D_00244200.f10 = 0;
    if (func_0045CB50()) {
        Moby *moby;

        for (moby = moby_array; moby != moby_pool_end; moby++) {
            func_L00_005AB588(moby);
        }
    }
    {
        Moby *moby;

        for (moby = moby_array; moby != moby_pool_end; moby++) {
            func_L00_00693238(moby);
        }
    }
    D_00222EF8 = 0;
    func_L00_00596838(used);
    return 0;
}
