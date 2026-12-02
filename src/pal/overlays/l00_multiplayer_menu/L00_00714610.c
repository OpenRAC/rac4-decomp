#include "common.h"

typedef struct MenuTextItem {
    s32 id;
    s32 mode;
    s32 transition;
    s32 pending;
    s32 field_10;
    s32 field_14;
    char text[0x34];
    s32 field_4c;
    s32 field_50;
    u8 pad54[8];
    u32 field_5c;
    u32 field_60;
    s32 field_64;
    s32 field_68;
    u8 field_6c;
    u8 pad6d[3];
    s32 field_70;
    s32 field_74;
    u8 field_78;
    u8 pad79[3];
    u32 field_7c;
} MenuTextItem;

typedef struct MenuTextSource {
    s32 id;
    s32 field_10;
    s32 field_14;
    char text[0x33];
    u8 pad3f;
    u32 field_40;
    u32 field_44;
    u8 field_48;
} MenuTextSource;

extern char *func_0011AFC8(char *destination, const char *source, u32 length);

void func_L00_00714610__pal(MenuTextItem *item, const MenuTextSource *source)
{
    s32 id = source->id;
    item->pending = 0;
    item->id = id;
    item->field_10 = source->field_10;
    item->field_14 = source->field_14;
    func_0011AFC8(item->text, source->text, sizeof(item->text) - 1);
    item->text[sizeof(item->text) - 1] = '\0';
    item->field_50 = 0;
    item->field_4c = 0;
}

void func_L00_00715F50(MenuTextItem *item, const MenuTextSource *source)
{
    func_L00_00714610__pal(item, source);
    item->field_5c = source->field_40;
    item->field_60 = source->field_44;
    item->field_6c = source->field_48;
    item->field_64 = -1;
    item->field_68 = -1;
    item->field_70 = -1;
    item->field_74 = 0;
    item->field_78 = 0;
    item->field_7c = 0x80808080U;
}
