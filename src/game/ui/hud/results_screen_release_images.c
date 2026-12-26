#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[0x168];
    void *images[3];
    void *icon_image;
    void *mission_image;
} ResultsScreen;
extern ResultsScreen results_screen_state[];
void asset_cache_release_handle(s32 arg0);

/* Releases two objects and three array slots, clearing each pointer. */
void results_screen_release_images(void)
{
    ResultsScreen *p = results_screen_state;
    void **q;
    s32 i;
    if (p->mission_image) {
        asset_cache_release_handle(p->mission_image);
        p->mission_image = 0;
    }
    if (p->icon_image) {
        asset_cache_release_handle(p->icon_image);
        p->icon_image = 0;
    }
    q = p->images;
    i = 2;
    do {
        if (*q) {
            asset_cache_release_handle(*q);
            *q = 0;
        }
        q++;
        i--;
    } while (i >= 0);
}
