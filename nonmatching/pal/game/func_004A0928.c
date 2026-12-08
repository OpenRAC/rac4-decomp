/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 117/1104 (59 words differ).
 *
 * PAL resident panel configuration, main .text at 004A0928, 1104 bytes. Best p3.c, BYTES 117/1104 (59 words differ). Six variants compiled. The scoped layout offset and loop counter reuse recovered the index register, layout-offset register, and several floating-point temporaries. p3, p4 and p6 have identical .text (SHA-256 base64 TjzJ6IPKQ2MNiBFnVyoWInAbGriwChsFlFqZHINJusw=), including the CSE profile and a source form with indexed row handles rather than manual increments. Stop at the code generation tie.
 *
 * Remaining differences include the early packed handle in s0 rather than s2, the texture-release beql and color call schedule, the extent in f22 and current y in f21 (the reverse of retail), and the row-handle register pair swapped. Basis for further work is the independent live ranges of these quantities. The material region from the middle onward has the intended calls and arithmetic but still differs at register and scheduling fields.
 *
 * State layout follows the existing 0x200-byte records used by 004A0028 and 004A0490. Consolidate their declarations when integrating this function. The candidate uses the nine mapped call contracts and refers to the texture descriptor at 001CDB18 and the record table at 00307354. Descriptor identity, record validity, and bindings must be audited for main, frontbin 004A01E8, and all 14 catalogue level placements after a match. No placement audit was performed because there is no byte match.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_004A0928 nonmatching/pal/game/func_004A0928.c --diff
 */
#include "common.h"

typedef struct {
    u8 prefix[0x14];
    f32 x;
    f32 y;
    f32 width;
    f32 rowHeight;
    u8 enabled;
    u8 pad25[0xB];
    s32 rows;
    u8 pad34[0x10];
    u8 textured;
    u8 pad45[7];
    s32 extra;
    u32 texture;
    u8 pad54[0x1AC];
} State;

extern State D_00307354[];
extern u8 D_001CDB18[];
extern u32 func_00499650(s32 row, s32 column);
extern u32 func_0049A9D8(void *descriptor, s32 sectorBase);
extern void func_0049AA18(s32 handle);
extern s32 func_005052D0(s32 handle, f32 x, f32 y);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_005063C0(s32 handle, u32 color);
extern s32 func_00506590(s32 handle, u32 enabled);
extern s32 func_00506978(s32 handle, f32 width, f32 height);
extern s32 func_005071B8(u32 handle, u32 resource);

/* Configure the panel, optional texture, and per-row objects. */
void func_004A0928(s32 index)
{
    State *state = &D_00307354[index];
    u32 offset = (u32)index << 6;
    s32 panel;
    f32 spacing;
    f32 totalHeight;
    f32 y;
    u32 color;
    s32 i;

    func_00506000(offset + 0x140002, state->enabled);
    if (state->textured) {
        spacing = state->width * 0.48582998f;
        panel = offset + 0x140004;
        func_005063C0(panel, 0x80808080u);
        if (!state->texture) {
            state->texture = func_0049A9D8(D_001CDB18, -1);
            func_00506590(panel, 1);
            func_005071B8(panel, state->texture);
        }
    } else {
        spacing = 0.024038462f;
        if (state->texture) {
            func_0049AA18(state->texture);
            state->texture = 0;
            func_00506590(offset + 0x140004, 0);
        }
        panel = offset + 0x140004;
        func_005063C0(panel, func_00499650(1, 0));
    }

    {
    u32 layoutOffset = (u32)index << 6;
    panel = layoutOffset + 0x140004;
    func_00506978(panel, state->width, spacing);
    totalHeight = state->rowHeight * (f32)state->rows;
    totalHeight += (f32)(s32)((u32)state->rows + 1u) * 0.0072115385f;
    totalHeight += spacing + 0.024038462f;
    y = state->y - totalHeight * 0.5f;
    y += spacing * 0.5f;
    func_005052D0(panel, state->x, y);
    if (state->textured)
        color = 0x80808080u;
    else
        color = func_00499650(1, 0);
    func_005063C0(panel, color);

    y += spacing * 0.5f;
    if (state->extra && state->textured) {
        func_00506000(layoutOffset + 0x14000C, 1);
        func_005052D0(layoutOffset + 0x14000C, state->x, y + -0.03f);
    } else {
        func_00506000(layoutOffset + 0x14000C, 0);
    }

    y += 0.0072115385f;
    y += state->rowHeight * 0.5f;
    index = 0;
    if (state->rows > 0) {
        s32 bar = layoutOffset + 0x14000E;
        s32 row = layoutOffset + 0x14000D;
        do {
            f32 size;
            func_005052D0(bar, state->x, y);
            index++;
            size = state->rowHeight * 20.800001f;
            func_00506978(bar, size, size);
            bar += 2;
            func_005052D0(row, state->x, y);
            func_00506978(row, state->width, state->rowHeight);
            row += 2;
            y += state->rowHeight + 0.0072115385f;
        } while (index < state->rows);
    }

    y -= state->rowHeight * 0.5f;
    totalHeight *= 0.5f;
    func_005052D0(layoutOffset + 0x140005, state->x, y + 0.012019231f);
    func_00506978(layoutOffset + 0x140005, state->width, 0.024038462f);
    func_005052D0(layoutOffset + 0x140008, state->x - state->width * 0.5f, state->y - totalHeight);
    func_005052D0(layoutOffset + 0x140009, state->x + state->width * 0.5f, state->y - totalHeight);
    func_005052D0(layoutOffset + 0x14000A, state->x - state->width * 0.5f, state->y + totalHeight);
    func_005052D0(layoutOffset + 0x14000B, state->x + state->width * 0.5f, state->y + totalHeight);
    }
}
