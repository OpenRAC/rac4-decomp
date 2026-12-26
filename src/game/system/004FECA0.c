#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"
extern int func_004FEC80(void);
extern void disc_read_cancel(void);
extern void level_asset_load_update(void);
typedef struct AssetLoad {
    char p[8];
    int f8;
    char q[0x18];
    int state;
} AssetLoad;
extern AssetLoad level_asset_load[];
/* Complete the active operation and move to its finished state. */
void func_004FECA0(void)
{
    if (func_004FEC80()) {
        disc_read_cancel();
        level_asset_load[0].f8 = 2;
        level_asset_load[0].state = 7;
        level_asset_load_update();
    }
}
