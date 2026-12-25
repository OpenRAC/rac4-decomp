#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u64 first;
    u64 second;
} Type1;

typedef struct {
    u32 f0;
    u16 f4;
    u16 f6;
} Type2;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x1C];
    s32 f44;
} Type3;

typedef struct {
    u8 pad0[0xC];
    Type3 *header;
    u8 pad10[8];
    Type2 *f18;
    Type2 *f1C;
} Type4;

extern u8 *display_list_cursor;
extern u8 *D_002211FC;
extern s32 vram_alloc_base, vram_alloc_ptr, D_00221208;
extern s32 D_00221204;
u64 D_0021EB60 = 0, D_0021EB68 = 0;
s32 D_0021EB70 = 0;
extern Type1 D_00237D40[];
extern Type4 D_0023F430;
extern s32 D_001DFCF0[];
extern void func_00454338(void);

/* Starts a frame of texture uploads: reserves a tag slot in the display list, returns the video
   memory pointer to its base and clears the upload bookkeeping. With mode 0 it also resets the
   per-texture entries. */
void func_00448C68(s32 mode)
{
    s32 i;
    s32 count;
    u8 *cursor = display_list_cursor;
    s32 vram_base = vram_alloc_base;

    D_002211FC = cursor;
    cursor += 16;
    count = D_00221208;
    display_list_cursor = cursor;
    vram_alloc_ptr = vram_base;
    D_00221204 = 0;

    if (count > 0) {
        Type1 *p = D_00237D40;
        s32 n = count;
        do {
            p++->first = 0;
        } while (--n != 0);
    }

    D_0021EB60 = 0;
    D_0021EB68 = 0;
    D_0021EB70 = 0;
    if (mode == 0) {
        for (i = 0; i < D_0023F430.header->f44; i++) {
            if (D_0023F430.f18[i].f4 >= D_001DFCF0[1] >> 8)
                D_0023F430.f18[i].f4 = 0;
        }
        {
            s32 j;
            for (j = 0; j < D_0023F430.header->f24; j++)
                D_0023F430.f1C[j].f4 = 0;
        }
    }
    func_00454338();
}
