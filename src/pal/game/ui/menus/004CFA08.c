#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 func_00506BB8(void);
extern void func_00502520(void *);
extern void func_004CFE50(void);
extern void func_004CFC10(void), func_004CFC50(void), func_004CFD10(void);
extern s32 ui_list_update(void *);
typedef struct Type1 {
    s32 f0, f4, f8;
    char pad[0x1030];
} Type1;
extern Type1 challenge_menu_screens[];
/* Process pending state changes and refresh the current slot's menu. */
void func_004CFA08(void *descriptor)
{
    Type1 *p = challenge_menu_screens + func_00506BB8();
    switch (p->f0) {
    case 1:
        p->f0 = 0;
        break;
    case 2:
        func_00502520(descriptor);
        break;
    case 0:
        func_004CFE50();
        break;
    }
    if (p->f8 & 1)
        func_004CFC10();
    if (p->f8 & 2)
        func_004CFC50();
    ui_list_update((char *)p + 0xF90);
    if (p->f8 & 4)
        func_004CFD10();
}
