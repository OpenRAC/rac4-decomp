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
} MenuTextItem;

typedef struct MenuTextSource {
    s32 id;
    s32 field_10;
    s32 field_14;
    char text[0x33];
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
