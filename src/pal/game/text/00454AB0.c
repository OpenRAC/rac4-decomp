/* cflags: -G16 */
#include "pal/font.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 f0;
    u32 f4;
} TableEntry;

typedef struct {
    s32 count;
    TableEntry entries[1];
} EntryTable;

extern u8 D_00174480[], D_0017CFC0[], D_003E5980[];
extern EntryTable D_00173C80[], D_0017C780[], D_003F0680[];
extern void font_register(s32, u8 *, EntryTable *);

/* Initialize the two common tables and use the third slot only when enabled. */
void func_00454AB0(void)
{
    font_register(0, D_00174480, D_00173C80);
    font_register(1, D_0017CFC0, D_0017C780);
    if (current_level < 0 || D_0021EE98 != 0) {
        font_register(2, D_003E5980, D_003F0680);
    } else {
        D_0021DF20[2] = NULL;
        D_0021DF30[2] = NULL;
        D_0021DF40[2] = NULL;
    }
    func_00454B68(0);
}
