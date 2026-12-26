#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Resource Resource;
extern u32 gui_element_type;

u32 gui_element_get_type(Resource *resource) {
    return gui_element_type;
}
