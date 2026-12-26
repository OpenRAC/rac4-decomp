/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
typedef struct WebInterfaces WebInterfaces;
struct WebManager {
    char _p0[0x90];
    s32 alt_renderer;
    s32 alt_input;
    s32 alt_heap;
    s32 alt_sound;
    s32 alt_host;
};
struct WebInterfaces {
    void *renderer;
    void *input;
    void *heap;
    void *sound;
    void *host;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Installs the second set of five interface pointers in the web manager, asserting that all are
   set. */
void web_set_alt_interfaces(s32 arg0, WebInterfaces *interfaces) {
    if (interfaces->renderer == NULL || interfaces->input == NULL || interfaces->heap == NULL || interfaces->sound == NULL || interfaces->host == NULL) {
        assert_fail(str_svbrowser_cpp, 0x1FF);
    }
    web_manager->alt_renderer = (s32)interfaces->renderer;
    web_manager->alt_sound = (s32)interfaces->sound;
    web_manager->alt_heap = (s32)interfaces->heap;
    web_manager->alt_input = (s32)interfaces->input;
    web_manager->alt_host = (s32)interfaces->host;
}
