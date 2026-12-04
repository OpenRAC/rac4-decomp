#include "common.h"

typedef struct MobyLink MobyLink;
struct MobyLink {
    u8 pad00[0x28];
    MobyLink *next;
    u8 pad2C[0x90];
    s16 oclass;
};

extern MobyLink *D_L01_00222E34;

MobyLink *func_L01_004B0868(void)
{
    MobyLink *moby;
    for (moby = D_L01_00222E34; moby != NULL; moby = moby->next) {
        if (moby->oclass == 0x20ED) {
            return moby;
        }
    }
    return NULL;
}
