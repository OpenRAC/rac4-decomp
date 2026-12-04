/* cflags: -fno-strength-reduce */
/* PAL SCES_532.85 near miss.
 * BYTES 178/308 (63 words differ). The pool base is hoisted across registration and the row and free-list
 * loops are scheduled differently.
 * The earlier archive builds at 336 bytes and uses high/low address sequences for queue state. All 14
 * candidate GP operations independently match the retail opcode and address. The 21 position-based relocation
 * discrepancies remain. The registration call uses canonical func_L00_00709318, mapped to PAL L00 0070D100.
 * The PAL registration result at 00220AB8 starts at -1.
 * The definitions below model GP access for this standalone probe. Existing queue storage is owned by
 * L00_0070D768.c, L00_0070D788.c and L00_0070D7B0.c. Integration needs shared declarations or a coordinated
 * move of those definitions and the remaining globals, preserving their initial values.
 * Run python3 tools/check_func.py --version pal func_L00_0070CF40
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0070CF40.c --diff.
 */
#include "common.h"
#include "pal/l00_menu_queue.h"
#include "pal/global_002234A4.h"

typedef struct {
    s32 id;
    u8 flags[2];
    u8 pad06[2];
    s32 first, second;
} MenuListEntry;

typedef struct {
    u8 pad00[0x20];
    void (*update)(void);
    void (*draw)(void);
} MenuCallbacks;

extern MenuListEntry D_003E4F00[57];
extern MenuQueueNode D_L00_003E5290[128];

extern u8 D_L00_003F2290[];
extern s32 func_L00_00709318(s32, s32, s32);
extern void func_L00_0070D3B0(void);
extern void func_L00_0070D1A8(void);
extern void func_L00_0070D2C0(void);

s8 D_00220AB2 = 0;
u8 D_L00_00220AB3 = 0;
s32 D_L00_00220AB4 = 0, D_L00_00220AB8 = -1;
MenuQueueNode *D_00220ABC = NULL;
s32 D_00220AC0 = 0, D_00220AC4 = 0;
MenuQueueNode *D_00220AC8 = NULL, *D_00220ACC = NULL;
s32 D_L00_00220AD4 = 0, D_L00_00220AD8 = 0, D_L00_00220ADC = 0, D_L00_00220AE4 = 0;
u8 D_L00_00220AE0 = 0;
void func_L00_0070CF40(void) {
    s32 i, k;

    D_00220AB2 = 1;
    for (i = 0; i < 57; i++) {
        D_003E4F00[i].id = i;
        for (k = 1; k >= 0; k--) {
            D_003E4F00[i].flags[k] = 0;
        }
    }
    D_L00_00220AB4 = 0;
    D_L00_00220AB8 = func_L00_00709318((s32)func_L00_0070D3B0, 0, 1);
    {
        MenuQueueNode *base = D_L00_003E5290;
        MenuQueueNode **link = &base[127].next;
        MenuQueueNode *next = base + 128;
        for (i = 127; i >= 0; i--) {
            *link = next;
            link = (MenuQueueNode **)((u8 *)link - sizeof(MenuQueueNode));
            next--;
        }
    }
    D_L00_003E5290[127].next = NULL;
    D_00220ABC = D_L00_003E5290;
    D_L00_003F2290[0] = 0;
    D_00220AC0 = 0;
    D_00220AC4 = 0;
    D_00220AC8 = NULL;
    D_00220ACC = NULL;
    D_L00_00220AD4 = 0;
    D_L00_00220AD8 = 0;
    D_L00_00220ADC = 0;
    D_L00_00220AE0 = 0;
    D_L00_00220AE4 = 0;
    D_L00_00220AB3 = 0;
    ((MenuCallbacks *)D_002234A4)->draw = func_L00_0070D1A8;
    ((MenuCallbacks *)D_002234A4)->update = func_L00_0070D2C0;
}
