/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-G0 -Wa,-mips4 */
#include "common.h"

#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Item Item;
typedef struct {
    u8 pad00[0xC];
    void (*signal)(void *, s32, void *);
    u8 pad10[8];
    void (*focus)(Item *, s32);
    u8 pad1C[4];
    s32 (*busy)(Item *);
    u8 pad24[4];
    s32 (*enabled)(Item *);
    u8 pad2C[4];
    void (*bounds)(Item *, f32 *, f32 *, f32 *, f32 *);
    u8 pad34[4];
    s32 (*target)(Item *);
    u8 pad3C[0x3C];
    void (*change)(void *, s32, s32);
} Methods;

struct Item {
    u8 pad00[0xB0];
    Methods *ops;
};

typedef struct {
    u8 pad00[0x44];
    s32 (*wrap)(void *);
} InputOps;

typedef struct {
    u8 pad00[0xD8];
    InputOps *ops;
} Input;

typedef struct {
    u8 pad00[8];
    Item *items[257];
} Table;

typedef struct {
    u8 pad00[0x6358];
    Table *table;
} Page;

typedef struct { f32 x, y; } Point;
extern char str_navigation_cpp[];
extern s32 D_0019C8B0[];
extern char str_nav_zone[];
extern u32 web_input_get_action(s32, s32, s32);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern f32 ui_focus_distance(s32, s32, s32, s32, s32, s32, s32);
extern s32 ui_focus_distance_less(double, double);
extern void ui_focus_set_wrap_point(s32, f32 *, f32 *, s32, s32, void *);
extern s32 func_01EEE39C(void);

static inline void resetBounds(f32 *x, f32 *y, f32 *w, f32 *h)
{
    *x = 0.0f;
    *y = 0.0f;
    *w = 0.0f;
    *h = 0.0f;
}

/* Moves the focus to the nearest usable widget in the pressed direction, measured from points on
   the current widget's edges, wrapping to the opposite side when allowed. Returns 1 if the focus
   moved. */
s32 ui_focus_move_by_position(void *widget, u8 *input, void **listener, s32 element, s32 page)
{
    f32 source[2], dest[2];
    Point points[5], current[5];
    struct { f32 x, y, w, h; } bounds;
    s32 margin;
    Item *best = NULL;
    s32 originX, originY;
    f32 centerHeight, itemX, itemY;
    s32 passes, pass, direction, i, offset, step;
    Item **cursor, **head;
    Item *item;
    f32 score = 9999.0f;
    double distance;
    Methods **events;
    s32 from;

    source[0] = -1.0f;
    source[1] = -1.0f;
    bounds.x = 0.0f;
    bounds.y = 0.0f;
    bounds.w = 0.0f;
    bounds.h = 0.0f;
    ((Item *)widget)->ops->bounds(widget, &bounds.x, &bounds.y, &bounds.w, &bounds.h);
    passes = 1;
    pass = 0;
    if (((Input *)input)->ops->wrap(input))
        passes = 2;
    for (; pass < passes; pass++) {
        if (web_input_get_action((s32)input, 0x11, 0) || *input == 0x81)
            direction = 0;
        else if (web_input_get_action((s32)input, 0x11, 1) || *input == 0x82)
            direction = 1;
        else if (*input == 0x88)
            direction = 1;
        else if (web_input_get_action((s32)input, 0x11, 3) || *input == 0x84)
            direction = 3;
        else if (web_input_get_action((s32)input, 0x11, 2) || *input == 0x83)
            direction = 2;
        else
            return 0;
        originX = bounds.x;
        originY = bounds.y;
        step = (s32)bounds.w / 4;
        centerHeight = bounds.h;
        i = 0;
        for (offset = 0; i < 5; i++, offset += step) {
            current[i].x = (f32)originX + offset;
            current[i].y = (f32)originY + centerHeight * 0.5f;
        }
        margin = 10;
        ui_read_int_attribute(element, (s32)str_nav_zone, &margin);
        head = ((Page *)page)->table->items;
        if (!head)
            assert_fail(str_navigation_cpp, 0x180);
        i = 0;
        if (*head) {
            cursor = head;
            do {
                item = *cursor;
                if (!item->ops->busy(item) && item->ops->enabled(item)) {
                    f32 left, top, width, height;
                    s32 k, stride, delta, j, m;
                    f32 hh;

                    resetBounds(&left, &top, &width, &height);
                    item->ops->bounds(item, &left, &top, &width, &height);
                    stride = (s32)width / 4;
                    itemX = left;
                    hh = height;
                    itemY = top;
                    k = 0;
                    for (delta = 0; k < 5; k++, delta += stride) {
                        points[k].x = itemX + delta;
                        points[k].y = itemY + hh * 0.5f;
                    }
                    switch (direction) {
                    case 0:
                        if (!(points[2].y < current[2].y))
                            break;
                        dest[0] = points[2].x;
                        dest[1] = points[2].y;
                        for (j = 0; j < 5; j++) {
                            distance = ui_focus_distance(current[2].x, current[2].y, points[j].x, points[j].y, direction, margin, 2);
                            if (ui_focus_distance_less(distance, score)) {
                                best = item;
                                score = distance;
                                dest[0] = points[j].x;
                                dest[1] = points[j].y;
                            }
                        }
                        source[0] = current[2].x;
                        source[1] = current[2].y;
                        break;
                    case 1:
                        if (!(points[2].y > current[2].y))
                            break;
                        dest[0] = points[2].x;
                        dest[1] = points[2].y;
                        for (m = 0; m < 5; m++) {
                            distance = ui_focus_distance(current[2].x, current[2].y, points[m].x, points[m].y, direction, margin, 2);
                            if (ui_focus_distance_less(distance, score)) {
                                best = item;
                                score = distance;
                                dest[0] = points[m].x;
                                dest[1] = points[m].y;
                            }
                        }
                        source[0] = current[2].x;
                        source[1] = current[2].y;
                        break;
                    case 3:
                        if (!(points[0].x > current[4].x))
                            break;
                        dest[0] = points[0].x;
                        dest[1] = points[0].y;
                        distance = ui_focus_distance(current[4].x, current[4].y, points[0].x, points[0].y, direction, margin, 5);
                        if (ui_focus_distance_less(distance, score)) {
                            best = item;
                            score = distance;
                        }
                        source[0] = current[4].x;
                        source[1] = current[4].y;
                        break;
                    case 2:
                        if (!(points[4].x < current[0].x))
                            break;
                        dest[0] = points[4].x;
                        dest[1] = points[4].y;
                        distance = ui_focus_distance(current[0].x, current[0].y, points[4].x, points[4].y, direction, margin, 5);
                        if (ui_focus_distance_less(distance, score)) {
                            best = item;
                            score = distance;
                        }
                        source[0] = current[0].x;
                        source[1] = current[0].y;
                        break;
                    default:
                        assert_fail(str_navigation_cpp, 0x1E9);
                        break;
                    }
                }
                cursor++;
                i++;
                if (!*cursor)
                    break;
            } while (i < 256);
        }
        if (!best) {
            if (((Input *)input)->ops->wrap(input))
                ui_focus_set_wrap_point(direction, &bounds.x, &bounds.y, (s32)&bounds.w, (s32)&bounds.h, input);
            else
                return 0;
        } else {
            ((Item *)widget)->ops->focus(widget, 0);
            best->ops->focus(best, 1);
            if (widget != best) {
                events = (Methods **)func_01EEE39C();
                (*events)->signal(events, 0, D_0019C8B0);
            }
            from = ((Item *)widget)->ops->target(widget);
            ((Methods *)*listener)->change(listener, from, best->ops->target(best));
            return 1;
        }
    }
    return 0;
}
