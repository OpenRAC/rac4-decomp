/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_0071EA40.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    u8 pad00[0x268];
    void *f268;
    u8 pad26C[0xD];
    u8 f279;
} Type1;

struct Context;
extern struct Context *D_00220D14;
extern void func_L00_00741750(void *, u8);

void func_L00_0071ABD8(Type1 *object, s32 value)
{
    object->f279 = (u8)value;
    object->f268 = *(void **)((u8 *)D_00220D14 + 0xB4);
    func_L00_00741750(object->f268, object->f279);
}
