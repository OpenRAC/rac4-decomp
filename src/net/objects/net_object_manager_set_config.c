/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ObjectManager ObjectManager;
typedef struct ObjectLimits ObjectLimits;
struct ObjectManager {
    char _p0[0xF8];
    s32 max_object_types;
    s32 max_fields;
    s32 max_objects;
    char _p104[0x4];
    s32 f108;
    s32 f10C;
};
struct ObjectLimits {
    s32 max_object_types;
    s32 max_fields;
    s32 max_objects;
    s32 fC;
    s32 f10;
};

void net_init_function_table();
extern ObjectManager *net_object_context;

/* Copies the five limits of the configuration into the manager and returns 0. */
s32 net_object_manager_set_config(ObjectLimits *config) {
    net_init_function_table();
    net_object_context->max_object_types = (s32) config->max_object_types;
    net_object_context->max_fields = (s32) config->max_fields;
    net_object_context->max_objects = (s32) config->max_objects;
    net_object_context->f108 = (s32) config->fC;
    net_object_context->f10C = (s32) config->f10;
    return 0;
}
