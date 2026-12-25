#include "common.h"
#include "names/resident_data.h"

extern s32 func_00540020(s32);
extern void func_005C1A90(s32, u32);
extern s32 func_L00_005C9F50(s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 D_002212B4;
extern s32 D_002212B8;
extern s32 D_003814C0[];
extern s32 D_00381550[];
extern u8 *match_rules;
extern s32 current_level;

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 f4;
    s32 label;
    s32 icon;
    u8 pad10[8];
} CommandMenuSlot;

extern CommandMenuSlot D_375B50[][4];

/* Fills the player's command menu slots with labels and icons for page 1, 2 or 3, and disables
   and dims the entries that the current mission or settings do not allow. */
void func_L41_0040E680(s32 player, s32 page) {
    s32 previous_context;
    s32 screen_index;

    previous_context = func_L00_0069DC90();
    func_L00_0069DC48(player);
    screen_index = func_00540020(player);
    switch (page) {
    case 1:
        D_375B50[player][1].enabled = page;
        D_375B50[player][1].f4 = page;
        D_375B50[player][1].label = func_L00_005C9F50(D_003814C0[0]);
        D_375B50[player][1].icon = 0x759C;
        D_375B50[player][3].enabled = page;
        D_375B50[player][3].f4 = 2;
        D_375B50[player][3].label = func_L00_005C9F50(D_003814C0[1]);
        D_375B50[player][3].icon = 0x7599;
        break;
    case 2:
        D_375B50[player][1].enabled = 1;
        D_375B50[player][1].f4 = 1;
        D_375B50[player][1].label = func_L00_005C9F50(D_003814C0[2]);
        D_375B50[player][1].icon = 0x759A;
        D_375B50[player][2].enabled = 1;
        D_375B50[player][2].f4 = page;
        D_375B50[player][2].label = func_L00_005C9F50(D_003814C0[3]);
        D_375B50[player][2].icon = 0x759B;
        D_375B50[player][3].enabled = 1;
        D_375B50[player][3].f4 = 3;
        D_375B50[player][3].label = func_L00_005C9F50(D_003814C0[4]);
        if (match_rules[0x2A] == 1) {
            D_375B50[player][3].icon = 0x758D;
        } else {
            D_375B50[player][3].icon = 0x758C;
        }
        D_375B50[player][0].enabled = 1;
        D_375B50[player][0].f4 = 4;
        D_375B50[player][0].label = func_L00_005C9F50(D_003814C0[5]);
        D_375B50[player][0].icon = 0x758E;
        if (match_rules[0xD] == 0 || *(s8 *)(match_rules + 0x23) != 0 || current_level == 0x29 ||
            current_level == 0x3D || current_level == 0x30 || current_level == 0x44) {
            D_375B50[player][1].enabled = 0;
            func_005C1A90(D_00381550[screen_index] + D_002212B4, 0x80505050);
        }
        if (match_rules[0x11] == 0) {
            D_375B50[player][2].enabled = 0;
            func_005C1A90(D_00381550[screen_index] + D_002212B8, 0x80505050);
        }
        break;
    case 3:
        D_375B50[player][1].enabled = 1;
        D_375B50[player][1].f4 = 1;
        D_375B50[player][1].label = func_L00_005C9F50(D_003814C0[6]);
        D_375B50[player][1].icon = 0x7591;
        D_375B50[player][2].enabled = 1;
        D_375B50[player][2].f4 = 2;
        D_375B50[player][2].label = func_L00_005C9F50(D_003814C0[7]);
        D_375B50[player][2].icon = 0x758B;
        D_375B50[player][3].enabled = 1;
        D_375B50[player][3].f4 = page;
        D_375B50[player][3].label = func_L00_005C9F50(D_003814C0[8]);
        D_375B50[player][3].icon = 0x7590;
        D_375B50[player][0].enabled = 1;
        D_375B50[player][0].f4 = 4;
        D_375B50[player][0].label = func_L00_005C9F50(D_003814C0[9]);
        ((s32 *)D_375B50[player])[3] = 0x758F;
        if (*(s8 *)(match_rules + 0x20) != 0) {
            D_375B50[player][2].enabled = 0;
            func_005C1A90(D_00381550[screen_index] + D_002212B8, 0x80505050);
        }
        break;
    }
    func_L00_0069DC48(previous_context);
}
