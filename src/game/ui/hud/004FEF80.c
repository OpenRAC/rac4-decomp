#include "common.h"
#include "names/game.h"

typedef struct GuiAnim {
    s32 unk0;
    u8 pad4[0x8 - 0x4];
    void *unk8;
    s32 unkC;
    s32 unk10;
    struct GuiElement *unk14;
    u8 unk18[0x18];
    u8 unk30[0x18];
    u8 unk48[0x18];
    u8 pad60[0x64 - 0x60];
    s32 unk64;
} GuiAnim;

typedef struct GuiElement {
    u8 pad0[0x38];
    s32 anim_index;
} GuiElement;

extern u8 D_003D3548[];
extern void fill_words(void *, s32, s32);
extern u8 *func_004FEE70(GuiAnim *, u8 *);
extern s32 func_00501598(GuiAnim *);
extern s32 func_00502440(u8 *);
extern u8 *func_00502848(s32, s32);

/* Builds an animation object for an element: clears its six tracks and, when the element names a
   valid animation in the resource data, parses every track of it. */
GuiAnim *func_004FEF80(GuiAnim *anim, s32 resource, GuiElement *element) {
    s32 id;
    u8 *anim_data;
    u8 *p;
    s32 track_count;
    s32 i;

    func_00501598(anim);
    anim->unkC = 0;
    anim->unk10 = 0;
    anim->unk64 = 0;
    anim->unk14 = element;
    anim->unk8 = D_003D3548;
    fill_words(anim->unk18, 0, 0x18);
    fill_words(anim->unk30, 0xFF, 0x18);
    fill_words(anim->unk48, 0, 0x18);
    id = element->anim_index;
    if (element != NULL && id >= 0 && (anim_data = func_00502848(resource, id)) != NULL) {
        i = 0;
        p = anim_data;
        track_count = func_00502440(p);
        p += 4;
        for (; p != NULL && i < track_count; i++) {
            p = func_004FEE70(anim, p);
        }
        anim->unk0 = 1;
    } else {
        anim->unk14 = NULL;
        anim->unk0 = 0;
    }
    return anim;
}
