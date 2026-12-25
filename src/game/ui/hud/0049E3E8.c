#include "common.h"
typedef struct {
    char pad[0x14];
    s32 choice;
    void (*callback)(s32);
    char rest[0x1E4];
} MessageBox;
extern MessageBox D_00307220[], D_00307074[];
extern void func_0049EF30(s32);
extern s32 func_004E0858(void);
/* Closes the message box and passes the selected button index to its callback, if it has one. */
void func_0049E3E8(s32 context)
{
    MessageBox *box;
    if (context == 4)
        box = D_00307074;
    else
        box = D_00307220 + context;
    func_0049EF30(context);
    if (!box->choice) {
        func_004E0858();
        func_004E0858();
    } else {
        func_004E0858();
        func_004E0858();
    }
    if (box->callback)
        box->callback(box->choice);
}
