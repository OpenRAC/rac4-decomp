#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
typedef struct MultiLauncherVars MultiLauncherVars;
struct MultiLauncherVars {
    char _p0[0x88];
    s32 owner;
};
struct Type1 {
    char _p0[0xAC];
    MultiLauncherVars *fAC;
};

/* Returns the owner hero stored in the launcher's variables (+0x88). */
s32 multi_launcher_get_owner(Type1 *moby) {
    return moby->fAC->owner;
}
