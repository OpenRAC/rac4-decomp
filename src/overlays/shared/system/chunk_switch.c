#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} State247700;

typedef struct {
    s32 off;
    s32 len;
} Entry1C;

typedef struct {
    u8 pad0[0xCBB4];
    s32 fCBB4;
    u8 padCBB8[0x20];
    Entry1C fCBD8[8];
} Data1C2040;

typedef struct {
    u8 pad0[0x36];
    u16 f36;
    u8 pad38[0x8];
} Item2D90;

extern State247700 chunk_state;
extern f32 D_00222190;
extern s32 D_00222EEC;
extern s32 *D_00222ED8[];
extern s32 game_state;
extern s32 *dma_packet_ptr;
extern s32 D_002222D0;
extern s32 is_multiplayer;
extern Data1C2040 D_001C2040;
extern u8 *tfrags;
extern s32 tfrag_count;

extern void func_L00_0066D810(s32, s32, s32, s32, s32);
extern void func_004E4C50(s32);
extern void func_004494E8(s32, s32);
extern void func_004E7830(s32);
extern void func_L00_005CC4C0(void);
extern void func_00161CF0(void);
extern void func_0015ADA8(void);
extern void func_001634A8(s32);
extern void func_00163808(s32, s32 *, s32, s32, s32, s32, s32);
extern s32 func_00469C40(u8 *, s32);
extern void func_004632E0(s32, s32);
extern void func_L00_005CF0D0(s32);
extern void func_004FE4A0(void);
extern void func_004E4000(void *);
extern void func_004FE4D8(void);
extern void func_004E49D0(void);
extern void func_L00_005CF440(void);
extern void chunk_visibility_update(s32);
extern void music_restart_track(s32, s32, s32);
extern void func_L00_0066D758(s32);
extern s32 func_0047F550(s32);
extern void func_00489458(s32);

/* Switches to another chunk: loads its data from disc, installs both parts, resets the mobys'
   draw slots, updates instance visibility and restarts the music track. Does nothing when
   already there. */
void chunk_switch(s32 chunk, s32 music_track) {
    s32 *load_buffer;
    s32 i;
    s32 j;

    if (chunk_state.f0 == chunk) {
        return;
    }

    func_L00_0066D810(0, 0, 0, 0, 0);
    func_004E4C50(1);

    if (D_00222190 >= 0.75f) {
        func_004494E8(2, 0);
    } else {
        func_004E7830(1);
    }

    dma_packet_ptr = D_00222ED8[D_00222EEC];
    if (game_state == 0) {
        D_002222D0 = 1;
    }

    chunk_state.f0 = chunk;
    load_buffer = D_00222ED8[0];
    func_L00_005CC4C0();

    if (is_multiplayer == 1) {
        func_00161CF0();
        func_0015ADA8();
    }

    func_001634A8(1);
    func_00163808(0, load_buffer, D_001C2040.fCBD8[chunk].off + D_001C2040.fCBB4, D_001C2040.fCBD8[chunk].len, 0, 0, 0);

    { u8 *p0 = (u8 *)load_buffer + load_buffer[0]; u8 *p1 = (u8 *)load_buffer + load_buffer[1]; func_00469C40(p0, chunk_state.f8); func_00469C40(p1, chunk_state.f4); }

    if (is_multiplayer == 1) {
        func_00161CF0();
        func_0015ADA8();
    }

    func_004632E0(chunk_state.f8, chunk_state.f10);
    func_L00_005CF0D0(chunk_state.f4);

    for (j = 0; j < tfrag_count; j++) {
        *(u16 *)((j << 6) + (u32)tfrags + 0x36) = 0xFFFF;
    }

    i = 0;
    while (i < tfrag_count) {
        u16 *p = (u16 *)0x70003000u;
        s32 cnt = 0;
        while (cnt < 0x3FF && i < tfrag_count) {
            *p++ = i;
            cnt++;
            i++;
        }
        *p = 0xFFFF;
        func_004FE4A0();
        func_004E4000((void *)0x70003000u);
        func_004FE4D8();
    }

    func_004E49D0();
    func_L00_005CF440();
    chunk_visibility_update(chunk);
    music_restart_track(music_track, 1, 0x400);
    func_L00_0066D758(1);
    if (func_0047F550(2) != 0) {
        func_00489458(0);
    }
}
