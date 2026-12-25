/* cflags: */
/* C from the PAL source src/pal/game/00447920.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x460];
    s32 f460;
    u8 pad464[0xC];
} Type1;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[0x8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} Fog;

extern Type1 cameras[];
extern Fog view_render_params;
extern u8 D_00220704;
extern u8 D_00220705;
extern u8 D_00220706;
extern f32 D_00220708;
extern f32 D_0022070C;
extern f32 D_00220710;
extern f32 D_00220714;
extern u8 D_0022122C;
extern u8 D_0022122D;
extern u8 D_0022122E;
extern f32 D_00221230;
extern f32 D_00221234;
extern f32 D_00221238;
extern f32 D_0022123C;
extern s32 D_002214F0;
extern s32 D_00221240;
extern void func_00447BA8(void);

/* Loads the fog colour and ranges from one of two saved sets, picked by the camera's flag at +0x460. */
void func_004472E0(s32 idx)
{
    Type1 *c = &cameras[idx];

    if (c->f460 != 0) {
        view_render_params.f250 = D_00220704;
        view_render_params.f254 = D_00220705;
        view_render_params.f258 = D_00220706;
        view_render_params.f228 = D_00220708;
        view_render_params.f22C = D_0022070C;
        view_render_params.f238 = D_00220710;
        view_render_params.f23C = D_00220714;
        D_002214F0 = 0x40000;
    } else {
        view_render_params.f250 = D_0022122C;
        view_render_params.f254 = D_0022122D;
        view_render_params.f258 = D_0022122E;
        view_render_params.f228 = D_00221230;
        view_render_params.f22C = D_00221234;
        view_render_params.f238 = D_00221238;
        view_render_params.f23C = D_0022123C;
        D_002214F0 = 0x7D0000;
    }
    func_00447BA8();
    D_00221240 = 0;
}
