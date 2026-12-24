/* cflags: -O2 -G8 -fopt-stack -fno-rerun-loop-opt */
#include "common.h"

typedef struct {
    s32 offset;
    s32 size;
} Chunk;

typedef struct {
    u8 pad0[0x20];
    s32 hudOffset;
    s32 hudSize;
    Chunk banks[5];
} Archive;

typedef struct {
    s32 pad0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x54 - 0x14];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[0x94 - 0x68];
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
} Header;

typedef struct {
    u8 pad0[0xC];
    Header *header;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} HudState;

extern Archive *D_0021DA24;
extern s32 D_0023F458[];
extern HudState D_0023F430;
extern s32 D_0023AB00[];
extern char D_0021F0D8[];
extern char D_0021F0E8[];
extern char D_0021F0F8[];
extern char D_0021F108[];
extern char D_0021F118[];
extern Header *func_0045E790(s32, s32, char *, s32);
extern void func_004537D0(void *, void *, s32);
extern void func_004625A0(s32, s32);
extern s32 func_004E2990(void *, s32, s32, char *);
extern void func_0045E9C8(s32, s32, s32);
extern void func_00126E20(s32);
extern void func_0045E860(s32, Header *);
extern void func_0045E830(void);

/* Loads the HUD header from the level archive and its five texture banks. */
void func_00462320(void) {
    Archive *archive;
    Header *hud;
    s32 bank;
    s32 header_size;
    s32 scratch;
    s32 *slots;

    archive = D_0021DA24;
    for (bank = 0; bank < 5; bank++) {
        D_0023F458[bank] = (archive->banks[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->hudSize + 0x3F) & 0xFFFFFFC0;
    slots = D_0023AB00;
    hud = func_0045E790(header_size, 0, D_0021F0D8, 0x411);
    func_004537D0(hud, (void *)(archive->hudOffset + (s32)archive), header_size);
    scratch = slots[4] + 0x30000;
    D_0023F430.header = hud;
    D_0023F430.f10 = (s32)hud + hud->f4;
    D_0023F430.f14 = (s32)hud + hud->f8;
    D_0023F430.f1C = (s32)hud + hud->fC;
    D_0023F430.f18 = (s32)hud + hud->f10;
    if (hud->f54) {
        u32 quadwords = (u32)((archive->banks[0].size + 0x3F) & 0xFFFFFFC0) >> 4;
        func_004625A0(0, scratch);
        D_0023F430.header->f94 = func_004E2990((void *)(archive->banks[0].offset + (s32)archive), quadwords, quadwords, D_0021F0E8);
        func_0045E9C8(0, scratch, 1);
    }
    if (D_0023F430.header->f58) {
        Header *buffer = func_0045E790(D_0023F430.header->f58, 0, D_0021F0D8, 0x43E);
        func_004625A0(1, (s32)buffer);
        func_00126E20(0);
        func_0045E860(1, buffer);
    }
    if (D_0023F430.header->f5C) {
        s32 quadwords = (archive->banks[2].size + 0x3F) & 0xFFFFFFC0;
        quadwords = (u32)quadwords >> 4;
        D_0023F430.header->f9C = func_004E2990((void *)(archive->banks[2].offset + (s32)archive), quadwords, quadwords, D_0021F0F8);
    }
    if (D_0023F430.header->f60) {
        s32 quadwords = (archive->banks[3].size + 0x3F) & 0xFFFFFFC0;
        quadwords = (u32)quadwords >> 4;
        D_0023F430.header->fA0 = func_004E2990((void *)(archive->banks[3].offset + (s32)archive), quadwords, quadwords, D_0021F108);
    }
    if (D_0023F430.header->f64) {
        s32 quadwords = (archive->banks[4].size + 0x3F) & 0xFFFFFFC0;
        quadwords = (u32)quadwords >> 4;
        D_0023F430.header->fA4 = func_004E2990((void *)(archive->banks[4].offset + (s32)archive), quadwords, quadwords, D_0021F118);
    }
    func_0045E830();
}
