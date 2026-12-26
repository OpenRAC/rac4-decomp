#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct WidgetListDesc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} WidgetListDesc;

typedef struct MpKeyboard {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x238 - 0x5C];
    u32 x238;
    s32 x23C;
    s32 element_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x264 - 0x250];
    u8 x264;
} MpKeyboard;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(Item *, u32, s32, char *);
extern void mp_screen_create_widgets(MpKeyboard *, WidgetListDesc *);
extern u8 mp_keyboard_vtable[];
extern char mp_keyboard_blank_key_label[];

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
MpKeyboard *mp_keyboard_init(MpKeyboard *menu)
{
    Item keys[53];
    WidgetListDesc desc;
    WidgetListDesc *desc_ptr;

    mp_screen_new(menu);
    menu->vtable = mp_keyboard_vtable;
    menu->x264 = 1;
    menu->x238 = 0xFFFFFFFF;
    menu->x23C = 0x15;
    menu->element_id_base = 0x45000000;
    menu->x24C = (u8 *)menu + 0x360;

    plain_init(&keys[0], 0xA2, menu->element_id_base | 0xDA, mp_keyboard_blank_key_label);
    plain_init(&keys[1], 0xA1, menu->element_id_base | 0xD9, mp_keyboard_blank_key_label);
    plain_init(&keys[2], 0xA0, menu->element_id_base | 0xD8, mp_keyboard_blank_key_label);
    plain_init(&keys[3], 0x9F, menu->element_id_base | 0xD7, mp_keyboard_blank_key_label);
    plain_init(&keys[4], 0x9E, menu->element_id_base | 0xD5, mp_keyboard_blank_key_label);
    plain_init(&keys[5], 0x9D, menu->element_id_base | 0xD6, mp_keyboard_blank_key_label);
    plain_init(&keys[6], 0x9C, menu->element_id_base | 0xD4, mp_keyboard_blank_key_label);
    plain_init(&keys[7], 0x9B, menu->element_id_base | 0xD3, mp_keyboard_blank_key_label);
    plain_init(&keys[8], 0x9A, menu->element_id_base | 0xD2, mp_keyboard_blank_key_label);
    plain_init(&keys[9], 0x99, menu->element_id_base | 0xD1, mp_keyboard_blank_key_label);
    plain_init(&keys[10], 0x98, menu->element_id_base | 0xD0, mp_keyboard_blank_key_label);
    plain_init(&keys[11], 0x97, menu->element_id_base | 0xCF, mp_keyboard_blank_key_label);
    plain_init(&keys[12], 0x96, menu->element_id_base | 0xCE, mp_keyboard_blank_key_label);
    plain_init(&keys[13], 0x95, menu->element_id_base | 0xCC, mp_keyboard_blank_key_label);
    plain_init(&keys[14], 0x94, menu->element_id_base | 0xCB, mp_keyboard_blank_key_label);
    plain_init(&keys[15], 0x93, menu->element_id_base | 0xCA, mp_keyboard_blank_key_label);
    plain_init(&keys[16], 0x92, menu->element_id_base | 0xC9, mp_keyboard_blank_key_label);
    plain_init(&keys[17], 0x91, menu->element_id_base | 0xC8, mp_keyboard_blank_key_label);
    plain_init(&keys[18], 0x90, menu->element_id_base | 0xC7, mp_keyboard_blank_key_label);
    plain_init(&keys[19], 0x8F, menu->element_id_base | 0xC6, mp_keyboard_blank_key_label);
    plain_init(&keys[20], 0x8E, menu->element_id_base | 0xC5, mp_keyboard_blank_key_label);
    plain_init(&keys[21], 0x8D, menu->element_id_base | 0xC4, mp_keyboard_blank_key_label);
    plain_init(&keys[22], 0x8C, menu->element_id_base | 0xC3, mp_keyboard_blank_key_label);
    plain_init(&keys[23], 0x8B, menu->element_id_base | 0xC2, mp_keyboard_blank_key_label);
    plain_init(&keys[24], 0x8A, menu->element_id_base | 0xC1, mp_keyboard_blank_key_label);
    plain_init(&keys[25], 0x89, menu->element_id_base | 0xC0, mp_keyboard_blank_key_label);
    plain_init(&keys[26], 0x88, menu->element_id_base | 0xBF, mp_keyboard_blank_key_label);
    plain_init(&keys[27], 0x87, menu->element_id_base | 0xBE, mp_keyboard_blank_key_label);
    plain_init(&keys[28], 0x86, menu->element_id_base | 0xBD, mp_keyboard_blank_key_label);
    plain_init(&keys[29], 0x85, menu->element_id_base | 0xBC, mp_keyboard_blank_key_label);
    plain_init(&keys[30], 0x84, menu->element_id_base | 0xBB, mp_keyboard_blank_key_label);
    plain_init(&keys[31], 0x83, menu->element_id_base | 0xBA, mp_keyboard_blank_key_label);
    plain_init(&keys[32], 0x82, menu->element_id_base | 0xB9, mp_keyboard_blank_key_label);
    plain_init(&keys[33], 0x81, menu->element_id_base | 0xB8, mp_keyboard_blank_key_label);
    plain_init(&keys[34], 0x80, menu->element_id_base | 0xB7, mp_keyboard_blank_key_label);
    plain_init(&keys[35], 0x7F, menu->element_id_base | 0xB6, mp_keyboard_blank_key_label);
    plain_init(&keys[36], 0x7E, menu->element_id_base | 0xB5, mp_keyboard_blank_key_label);
    plain_init(&keys[37], 0x7D, menu->element_id_base | 0xB4, mp_keyboard_blank_key_label);
    plain_init(&keys[38], 0x7C, menu->element_id_base | 0xB3, mp_keyboard_blank_key_label);
    plain_init(&keys[39], 0x7A, menu->element_id_base | 0xB2, mp_keyboard_blank_key_label);
    plain_init(&keys[40], 0x79, menu->element_id_base | 0xB1, mp_keyboard_blank_key_label);
    plain_init(&keys[41], 0x78, menu->element_id_base | 0xB0, mp_keyboard_blank_key_label);
    plain_init(&keys[42], 0x77, menu->element_id_base | 0xAF, mp_keyboard_blank_key_label);
    plain_init(&keys[43], 0x76, menu->element_id_base | 0xAE, mp_keyboard_blank_key_label);
    plain_init(&keys[44], 0x75, menu->element_id_base | 0xAD, mp_keyboard_blank_key_label);
    plain_init(&keys[45], 0x74, menu->element_id_base | 0xAC, mp_keyboard_blank_key_label);
    plain_init(&keys[46], 0x73, menu->element_id_base | 0xAB, mp_keyboard_blank_key_label);
    plain_init(&keys[47], 0x72, menu->element_id_base | 0xAA, mp_keyboard_blank_key_label);
    plain_init(&keys[48], 0x71, menu->element_id_base | 0xA9, mp_keyboard_blank_key_label);
    plain_init(&keys[49], 0x70, menu->element_id_base | 0xA8, mp_keyboard_blank_key_label);
    plain_init(&keys[50], 0x6F, menu->element_id_base | 0xA7, mp_keyboard_blank_key_label);
    plain_init(&keys[51], 0x6E, menu->element_id_base | 0xA6, mp_keyboard_blank_key_label);
    plain_init(&keys[52], 0x6D, menu->element_id_base | 0xA5, mp_keyboard_blank_key_label);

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
    mp_screen_create_widgets(menu, desc_ptr);
    return menu;
}
