#include "common.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x264 - 0x250];
    u8 x264;
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(Item *, u32, s32, char *);
extern void func_L00_0071EE50(Menu *, Desc *);
extern u8 D_004BD798[];
extern char D_00221288__pal[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void plain_init(Item *it, u32 id, s32 msg, char *text)
{
    item_init(it, id, msg, text);
    it->type = 0;
}

/* Menu init: base init, vtable and header fields, 53 plain items (type 0) listed in a descriptor passed to func_L00_0071EE50; returns self. */
Menu *func_L00_00744540(Menu *self)
{
    Item it[53];
    Desc d;
    Desc *dp;

    func_L00_0071AEF0(self);
    self->x58 = D_004BD798;
    self->x264 = 1;
    self->x238 = 0xFFFFFFFF;
    self->x23C = 0x15;
    self->x240 = 0x45000000;
    self->x24C = (u8 *)self + 0x360;

    plain_init(&it[0], 0xA2, self->x240 | 0xDA, D_00221288__pal);
    plain_init(&it[1], 0xA1, self->x240 | 0xD9, D_00221288__pal);
    plain_init(&it[2], 0xA0, self->x240 | 0xD8, D_00221288__pal);
    plain_init(&it[3], 0x9F, self->x240 | 0xD7, D_00221288__pal);
    plain_init(&it[4], 0x9E, self->x240 | 0xD5, D_00221288__pal);
    plain_init(&it[5], 0x9D, self->x240 | 0xD6, D_00221288__pal);
    plain_init(&it[6], 0x9C, self->x240 | 0xD4, D_00221288__pal);
    plain_init(&it[7], 0x9B, self->x240 | 0xD3, D_00221288__pal);
    plain_init(&it[8], 0x9A, self->x240 | 0xD2, D_00221288__pal);
    plain_init(&it[9], 0x99, self->x240 | 0xD1, D_00221288__pal);
    plain_init(&it[10], 0x98, self->x240 | 0xD0, D_00221288__pal);
    plain_init(&it[11], 0x97, self->x240 | 0xCF, D_00221288__pal);
    plain_init(&it[12], 0x96, self->x240 | 0xCE, D_00221288__pal);
    plain_init(&it[13], 0x95, self->x240 | 0xCC, D_00221288__pal);
    plain_init(&it[14], 0x94, self->x240 | 0xCB, D_00221288__pal);
    plain_init(&it[15], 0x93, self->x240 | 0xCA, D_00221288__pal);
    plain_init(&it[16], 0x92, self->x240 | 0xC9, D_00221288__pal);
    plain_init(&it[17], 0x91, self->x240 | 0xC8, D_00221288__pal);
    plain_init(&it[18], 0x90, self->x240 | 0xC7, D_00221288__pal);
    plain_init(&it[19], 0x8F, self->x240 | 0xC6, D_00221288__pal);
    plain_init(&it[20], 0x8E, self->x240 | 0xC5, D_00221288__pal);
    plain_init(&it[21], 0x8D, self->x240 | 0xC4, D_00221288__pal);
    plain_init(&it[22], 0x8C, self->x240 | 0xC3, D_00221288__pal);
    plain_init(&it[23], 0x8B, self->x240 | 0xC2, D_00221288__pal);
    plain_init(&it[24], 0x8A, self->x240 | 0xC1, D_00221288__pal);
    plain_init(&it[25], 0x89, self->x240 | 0xC0, D_00221288__pal);
    plain_init(&it[26], 0x88, self->x240 | 0xBF, D_00221288__pal);
    plain_init(&it[27], 0x87, self->x240 | 0xBE, D_00221288__pal);
    plain_init(&it[28], 0x86, self->x240 | 0xBD, D_00221288__pal);
    plain_init(&it[29], 0x85, self->x240 | 0xBC, D_00221288__pal);
    plain_init(&it[30], 0x84, self->x240 | 0xBB, D_00221288__pal);
    plain_init(&it[31], 0x83, self->x240 | 0xBA, D_00221288__pal);
    plain_init(&it[32], 0x82, self->x240 | 0xB9, D_00221288__pal);
    plain_init(&it[33], 0x81, self->x240 | 0xB8, D_00221288__pal);
    plain_init(&it[34], 0x80, self->x240 | 0xB7, D_00221288__pal);
    plain_init(&it[35], 0x7F, self->x240 | 0xB6, D_00221288__pal);
    plain_init(&it[36], 0x7E, self->x240 | 0xB5, D_00221288__pal);
    plain_init(&it[37], 0x7D, self->x240 | 0xB4, D_00221288__pal);
    plain_init(&it[38], 0x7C, self->x240 | 0xB3, D_00221288__pal);
    plain_init(&it[39], 0x7A, self->x240 | 0xB2, D_00221288__pal);
    plain_init(&it[40], 0x79, self->x240 | 0xB1, D_00221288__pal);
    plain_init(&it[41], 0x78, self->x240 | 0xB0, D_00221288__pal);
    plain_init(&it[42], 0x77, self->x240 | 0xAF, D_00221288__pal);
    plain_init(&it[43], 0x76, self->x240 | 0xAE, D_00221288__pal);
    plain_init(&it[44], 0x75, self->x240 | 0xAD, D_00221288__pal);
    plain_init(&it[45], 0x74, self->x240 | 0xAC, D_00221288__pal);
    plain_init(&it[46], 0x73, self->x240 | 0xAB, D_00221288__pal);
    plain_init(&it[47], 0x72, self->x240 | 0xAA, D_00221288__pal);
    plain_init(&it[48], 0x71, self->x240 | 0xA9, D_00221288__pal);
    plain_init(&it[49], 0x70, self->x240 | 0xA8, D_00221288__pal);
    plain_init(&it[50], 0x6F, self->x240 | 0xA7, D_00221288__pal);
    plain_init(&it[51], 0x6E, self->x240 | 0xA6, D_00221288__pal);
    plain_init(&it[52], 0x6D, self->x240 | 0xA5, D_00221288__pal);

    dp = &d;
    item_init(&dp->b, 0xFFFFFFFF, 0, 0);
    dp->x40 = -1;
    d.count = 0x35;
    d.items[0] = &it[29];
    d.items[1] = &it[46];
    d.items[2] = &it[44];
    d.items[3] = &it[31];
    d.items[4] = &it[17];
    d.items[5] = &it[32];
    d.items[6] = &it[33];
    d.items[7] = &it[34];
    d.items[8] = &it[22];
    d.items[9] = &it[35];
    d.items[10] = &it[36];
    d.items[11] = &it[37];
    d.items[12] = &it[48];
    d.items[13] = &it[47];
    d.items[14] = &it[23];
    d.items[15] = &it[24];
    d.items[16] = &it[15];
    d.items[17] = &it[18];
    d.items[18] = &it[30];
    d.items[19] = &it[19];
    d.items[20] = &it[21];
    d.items[21] = &it[45];
    d.items[22] = &it[16];
    d.items[23] = &it[43];
    d.items[24] = &it[20];
    d.items[25] = &it[42];
    d.items[26] = &it[1];
    d.items[27] = &it[2];
    d.items[28] = &it[3];
    d.items[29] = &it[4];
    d.items[30] = &it[5];
    d.items[31] = &it[6];
    d.items[32] = &it[7];
    d.items[33] = &it[8];
    d.items[34] = &it[9];
    d.items[35] = &it[10];
    d.items[36] = &it[49];
    d.items[37] = &it[50];
    d.items[38] = &it[51];
    d.items[39] = &it[38];
    d.items[40] = &it[39];
    d.items[41] = &it[25];
    d.items[42] = &it[26];
    d.items[43] = &it[27];
    d.items[44] = &it[0];
    d.items[45] = &it[11];
    d.items[46] = &it[12];
    d.items[47] = &it[41];
    d.items[48] = &it[28];
    d.items[49] = &it[14];
    d.items[50] = &it[52];
    d.items[51] = &it[40];
    d.items[52] = &it[13];
    func_L00_0071EE50(self, dp);
    return self;
}
