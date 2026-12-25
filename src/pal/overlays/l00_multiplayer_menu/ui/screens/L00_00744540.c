#include "common.h"
#include "names/pal/levels.h"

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

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(Item *, u32, s32, char *);
extern void func_L00_0071EE50(Menu *, Desc *);
extern u8 D_004BD798[];
extern char D_00221288__pal[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
}

static inline void plain_init(Item *it, u32 id, s32 msg, char *text)
{
    item_init(it, id, msg, text);
    it->type = 0;
}

/* Initializes the on-screen keyboard screen: sets up the base menu, creates 53 key buttons and
   hands the list of them to the menu builder. Returns the screen. */
Menu *func_L00_00744540(Menu *menu)
{
    Item keys[53];
    Desc desc;
    Desc *desc_ptr;

    mp_screen_new(menu);
    menu->x58 = D_004BD798;
    menu->x264 = 1;
    menu->x238 = 0xFFFFFFFF;
    menu->x23C = 0x15;
    menu->x240 = 0x45000000;
    menu->x24C = (u8 *)menu + 0x360;

    plain_init(&keys[0], 0xA2, menu->x240 | 0xDA, D_00221288__pal);
    plain_init(&keys[1], 0xA1, menu->x240 | 0xD9, D_00221288__pal);
    plain_init(&keys[2], 0xA0, menu->x240 | 0xD8, D_00221288__pal);
    plain_init(&keys[3], 0x9F, menu->x240 | 0xD7, D_00221288__pal);
    plain_init(&keys[4], 0x9E, menu->x240 | 0xD5, D_00221288__pal);
    plain_init(&keys[5], 0x9D, menu->x240 | 0xD6, D_00221288__pal);
    plain_init(&keys[6], 0x9C, menu->x240 | 0xD4, D_00221288__pal);
    plain_init(&keys[7], 0x9B, menu->x240 | 0xD3, D_00221288__pal);
    plain_init(&keys[8], 0x9A, menu->x240 | 0xD2, D_00221288__pal);
    plain_init(&keys[9], 0x99, menu->x240 | 0xD1, D_00221288__pal);
    plain_init(&keys[10], 0x98, menu->x240 | 0xD0, D_00221288__pal);
    plain_init(&keys[11], 0x97, menu->x240 | 0xCF, D_00221288__pal);
    plain_init(&keys[12], 0x96, menu->x240 | 0xCE, D_00221288__pal);
    plain_init(&keys[13], 0x95, menu->x240 | 0xCC, D_00221288__pal);
    plain_init(&keys[14], 0x94, menu->x240 | 0xCB, D_00221288__pal);
    plain_init(&keys[15], 0x93, menu->x240 | 0xCA, D_00221288__pal);
    plain_init(&keys[16], 0x92, menu->x240 | 0xC9, D_00221288__pal);
    plain_init(&keys[17], 0x91, menu->x240 | 0xC8, D_00221288__pal);
    plain_init(&keys[18], 0x90, menu->x240 | 0xC7, D_00221288__pal);
    plain_init(&keys[19], 0x8F, menu->x240 | 0xC6, D_00221288__pal);
    plain_init(&keys[20], 0x8E, menu->x240 | 0xC5, D_00221288__pal);
    plain_init(&keys[21], 0x8D, menu->x240 | 0xC4, D_00221288__pal);
    plain_init(&keys[22], 0x8C, menu->x240 | 0xC3, D_00221288__pal);
    plain_init(&keys[23], 0x8B, menu->x240 | 0xC2, D_00221288__pal);
    plain_init(&keys[24], 0x8A, menu->x240 | 0xC1, D_00221288__pal);
    plain_init(&keys[25], 0x89, menu->x240 | 0xC0, D_00221288__pal);
    plain_init(&keys[26], 0x88, menu->x240 | 0xBF, D_00221288__pal);
    plain_init(&keys[27], 0x87, menu->x240 | 0xBE, D_00221288__pal);
    plain_init(&keys[28], 0x86, menu->x240 | 0xBD, D_00221288__pal);
    plain_init(&keys[29], 0x85, menu->x240 | 0xBC, D_00221288__pal);
    plain_init(&keys[30], 0x84, menu->x240 | 0xBB, D_00221288__pal);
    plain_init(&keys[31], 0x83, menu->x240 | 0xBA, D_00221288__pal);
    plain_init(&keys[32], 0x82, menu->x240 | 0xB9, D_00221288__pal);
    plain_init(&keys[33], 0x81, menu->x240 | 0xB8, D_00221288__pal);
    plain_init(&keys[34], 0x80, menu->x240 | 0xB7, D_00221288__pal);
    plain_init(&keys[35], 0x7F, menu->x240 | 0xB6, D_00221288__pal);
    plain_init(&keys[36], 0x7E, menu->x240 | 0xB5, D_00221288__pal);
    plain_init(&keys[37], 0x7D, menu->x240 | 0xB4, D_00221288__pal);
    plain_init(&keys[38], 0x7C, menu->x240 | 0xB3, D_00221288__pal);
    plain_init(&keys[39], 0x7A, menu->x240 | 0xB2, D_00221288__pal);
    plain_init(&keys[40], 0x79, menu->x240 | 0xB1, D_00221288__pal);
    plain_init(&keys[41], 0x78, menu->x240 | 0xB0, D_00221288__pal);
    plain_init(&keys[42], 0x77, menu->x240 | 0xAF, D_00221288__pal);
    plain_init(&keys[43], 0x76, menu->x240 | 0xAE, D_00221288__pal);
    plain_init(&keys[44], 0x75, menu->x240 | 0xAD, D_00221288__pal);
    plain_init(&keys[45], 0x74, menu->x240 | 0xAC, D_00221288__pal);
    plain_init(&keys[46], 0x73, menu->x240 | 0xAB, D_00221288__pal);
    plain_init(&keys[47], 0x72, menu->x240 | 0xAA, D_00221288__pal);
    plain_init(&keys[48], 0x71, menu->x240 | 0xA9, D_00221288__pal);
    plain_init(&keys[49], 0x70, menu->x240 | 0xA8, D_00221288__pal);
    plain_init(&keys[50], 0x6F, menu->x240 | 0xA7, D_00221288__pal);
    plain_init(&keys[51], 0x6E, menu->x240 | 0xA6, D_00221288__pal);
    plain_init(&keys[52], 0x6D, menu->x240 | 0xA5, D_00221288__pal);

    desc_ptr = &desc;
    item_init(&desc_ptr->b, 0xFFFFFFFF, 0, 0);
    desc_ptr->x40 = -1;
    desc.count = 0x35;
    desc.items[0] = &keys[29];
    desc.items[1] = &keys[46];
    desc.items[2] = &keys[44];
    desc.items[3] = &keys[31];
    desc.items[4] = &keys[17];
    desc.items[5] = &keys[32];
    desc.items[6] = &keys[33];
    desc.items[7] = &keys[34];
    desc.items[8] = &keys[22];
    desc.items[9] = &keys[35];
    desc.items[10] = &keys[36];
    desc.items[11] = &keys[37];
    desc.items[12] = &keys[48];
    desc.items[13] = &keys[47];
    desc.items[14] = &keys[23];
    desc.items[15] = &keys[24];
    desc.items[16] = &keys[15];
    desc.items[17] = &keys[18];
    desc.items[18] = &keys[30];
    desc.items[19] = &keys[19];
    desc.items[20] = &keys[21];
    desc.items[21] = &keys[45];
    desc.items[22] = &keys[16];
    desc.items[23] = &keys[43];
    desc.items[24] = &keys[20];
    desc.items[25] = &keys[42];
    desc.items[26] = &keys[1];
    desc.items[27] = &keys[2];
    desc.items[28] = &keys[3];
    desc.items[29] = &keys[4];
    desc.items[30] = &keys[5];
    desc.items[31] = &keys[6];
    desc.items[32] = &keys[7];
    desc.items[33] = &keys[8];
    desc.items[34] = &keys[9];
    desc.items[35] = &keys[10];
    desc.items[36] = &keys[49];
    desc.items[37] = &keys[50];
    desc.items[38] = &keys[51];
    desc.items[39] = &keys[38];
    desc.items[40] = &keys[39];
    desc.items[41] = &keys[25];
    desc.items[42] = &keys[26];
    desc.items[43] = &keys[27];
    desc.items[44] = &keys[0];
    desc.items[45] = &keys[11];
    desc.items[46] = &keys[12];
    desc.items[47] = &keys[41];
    desc.items[48] = &keys[28];
    desc.items[49] = &keys[14];
    desc.items[50] = &keys[52];
    desc.items[51] = &keys[40];
    desc.items[52] = &keys[13];
    func_L00_0071EE50(menu, desc_ptr);
    return menu;
}
