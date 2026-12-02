#include "common.h"

typedef struct ProfileList ProfileList;

typedef struct {
    u8 pad00[0x80];
    void (*setItems)(ProfileList *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(ProfileList *);
    u8 pad98[0xC];
    void (*setSelection)(ProfileList *, s32);
    s32 (*getSelection)(ProfileList *);
} ProfileListMethods;

struct ProfileList {
    u8 pad00[0x58];
    ProfileListMethods *methods;
};

typedef struct {
    u8 pad00[0xC8];
    ProfileList *nameList;
    ProfileList *idList;
    u8 padD0[0x170];
    u32 category;
    u8 pad244[0x2FC];
    void *ids[64];
    char *names[64];
} ProfileMenu;

typedef struct {
    u8 pad00[0x1C];
    f32 scale;
} ProfileFont;

extern s32 func_L00_007098C0(void);
extern s32 func_L00_007098D8(s32 index, s32 *first, s32 *second, void **entry, void **name);
extern s32 func_L00_0069D9B8(u32 id);
extern void func_L00_00769F98(char *out, const char *text, s32 preserve, f32 scale, f32 width, f32 fraction);
extern char D_L00_003D3C30[64][16];

f32 D_L00_0022140C = 0.15f;

/* Rebuild the 64 profile entries and preserve selection when the list count is unchanged. */
void func_L00_00753758(ProfileMenu *menu)
{
    s32 i = 0;
    s32 count;
    s32 selection;
    s32 currentCount;
    void *entry;
    void *source;
    char (*name)[16];
    u8 *slot = (u8 *)menu + 0x640;
    void **ids;
    char **labels;

    count = func_L00_007098C0();
    name = D_L00_003D3C30;
    for (; i < 64; ++i, slot += 4, ++name) {
        if (func_L00_007098D8(i, NULL, NULL, &entry, &source)) {
            ProfileFont *font;
            f32 scale = 1.0f;
            font = (ProfileFont *)func_L00_0069D9B8(menu->category | 0x72);
            if (font != NULL) {
                scale = font->scale;
            }
            func_L00_00769F98(*name, source, 0, scale, D_L00_0022140C, 1.0f);
            ids = menu->ids;
            labels = menu->names;
            *(char **)slot = *name;
            *(void **)(slot - 0x100) = entry;
        } else {
            *(void **)(slot - 0x100) = NULL;
            ids = menu->ids;
            *(char **)slot = NULL;
            labels = menu->names;
        }
    }

    currentCount = menu->idList->methods->getCount(menu->idList);
    if (count == currentCount) {
        selection = menu->idList->methods->getSelection(menu->idList);
    } else {
        selection = count;
    }
    menu->idList->methods->setItems(menu->idList, count, ids);
    menu->idList->methods->setSelection(menu->idList, selection);
    menu->nameList->methods->setItems(menu->nameList, count, labels);
    menu->nameList->methods->setSelection(menu->nameList, selection);
}
