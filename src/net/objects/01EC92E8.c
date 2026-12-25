/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0xF8];
    s32 fF8;
    s32 fFC;
    s32 f100;
    char _p104[0x4];
    s32 f108;
    s32 f10C;
};
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
};

void net_init_function_table();
extern Type1 *net_object_context;

/* Copies the five limits of the configuration into the manager and returns 0. */
s32 func_01EC92E8(Type2 *config) {
    net_init_function_table();
    net_object_context->fF8 = (s32) config->f0;
    net_object_context->fFC = (s32) config->f4;
    net_object_context->f100 = (s32) config->f8;
    net_object_context->f108 = (s32) config->fC;
    net_object_context->f10C = (s32) config->f10;
    return 0;
}
