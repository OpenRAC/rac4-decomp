/* Not matching yet: SIZE ours 792 / disc 816 (tools/try_func.py func_004E8A00 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct {
    u8 p0[0x10];
    Vec4_004C4AD8 x10;
} O_004C4AD8;
typedef struct {
    Vec4_004C4AD8 x0;
    f32 x10;
    f32 x14;
    f32 x18;
    O_004C4AD8 *x1C;
} T_004C4AD8;
typedef struct {
    f32 x,y;
    u8 pad8[0x1E - 8];
    u16 mask;
    u8 pad20[0x1190-0x20];
} Sector_004C6620;
extern Sector_004C6620 *D_00221E60;
extern f32 D_003DB378[] __attribute__((section(".sdata")));
extern s32 func_004E82D8(f32 x,f32 y,f32 z);
extern s32 D_003DB358 __attribute__((section(".sdata")));
typedef struct {
    f32 grid[16][16];
    u8 pad400[0x80];
    f32 edgeY[16];
    f32 edgeX[16];
    u8 pad500[0x8C];
    f32 corner;
    u8 pad590[0x30];
} Layer_004C6D40;
typedef struct {
    f32 x, y, z;
    u8 padC[0x50 - 0xC];
    Layer_004C6D40 cells[3];
    u8 pad[0x1190 - 0x50 - 3 * 0x5C0];
} Tile_004C6D40;
extern s32 func_004E82D8(f32, f32, f32);
extern void func_0038CE90(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);

s32 func_004E8A00(f32 *height, Vec4_004C4AD8 *normal, f32 x, f32 y, f32 z) {
    Vec4_004C4AD8 slope_x, slope_y;
    Tile_004C6D40 *tile;
    f32 *grid;
    s32 layer_offset;
    s32 tile_index, ix, iy, layer;
    f32 local_x, local_y, u, v, height_00, height_10, height_01, height_11, bottom, top;

    tile_index = func_004E82D8(x, y, z);
    if (tile_index < 0) return 0;
    tile = (Tile_004C6D40 *)&D_00221E60[tile_index];
    local_x = x - (tile->x + D_003DB378[0]);
    local_y = y - (tile->y + D_003DB378[1]);
    ix = (s32)(local_x / D_003DB378[2]);
    iy = (s32)(local_y / D_003DB378[3]);
    u = (local_x - (f32)ix * D_003DB378[2]) / D_003DB378[2];
    v = (local_y - (f32)iy * D_003DB378[3]) / D_003DB378[3];
    grid = tile->cells[0].grid[0];
    layer_offset = D_003DB358 * 0x5C0;
    layer = D_003DB358;
    height_00 = *(f32 *)((u8 *)grid + ((ix << 2) + (iy << 6) + layer_offset));
    if (ix == 15) height_10 = *(f32 *)((u8 *)tile + ((iy << 2) + layer_offset) + 0x510);
    else height_10 = *(f32 *)((u8 *)grid + (((ix + 1) << 2) + (iy << 6) + layer_offset));
    if (iy == 15) height_01 = tile->cells[layer].edgeY[ix];
    else height_01 = tile->cells[layer].grid[iy + 1][ix];
    if (ix == 15) {
        if (iy == 15) height_11 = tile->cells[layer].corner;
        else height_11 = tile->cells[layer].edgeX[iy + 1];
    } else {
        if (iy == 15) height_11 = tile->cells[layer].edgeY[ix + 1];
        else height_11 = tile->cells[layer].grid[iy + 1][ix + 1];
    }
    if (height) {
        bottom = height_00 + (height_10 - height_00) * u;
        top = height_01 + (height_11 - height_01) * u;
        *height = bottom + (top - bottom) * v + tile->z;
    }
    if (normal) {
        slope_x.x = D_003DB378[2]; slope_x.y = 0.0f; slope_x.z = height_10 - height_00; slope_x.w = 1.0f;
        slope_y.x = 0.0f; slope_y.y = D_003DB378[3]; slope_y.z = height_01 - height_00; slope_y.w = 1.0f;
        func_0038CE90(normal, &slope_x, (T_004C4AD8 *)&slope_y);
        func_0038CF68(normal, normal, 1.0f);
    }
    return 1;
}
