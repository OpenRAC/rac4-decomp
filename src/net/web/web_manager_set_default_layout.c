/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebDefaultLayout WebDefaultLayout;
struct WebDefaultLayout {
    s32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s32 class_name;
};

extern s32 str_tag_class_not_set_view[];
#define D_0016E688 (D_0016E688_[0])

/* Sets the default values of a small layout record: 245 by 150 position values, sizes 20 and 25,
   a zero first word and a pointer to a fixed table. */
void web_manager_set_default_layout(WebDefaultLayout *layout) {
    layout->class_name = &str_tag_class_not_set;
    layout->fC = 150.0f;
    layout->f4 = 245.0f;
    layout->f8 = 20.0f;
    layout->f10 = 25.0f;
    layout->f0 = 0;
}
