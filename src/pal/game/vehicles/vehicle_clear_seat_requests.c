#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 count;
} Manager;
typedef struct {
    char pad[0x2EF8];
    s32 *requested_vehicle;
    char gap[0x1C];
    s32 seat_request;
} Object;
extern Manager *hero_count_ptr, *bot_count_ptr;
extern Object *local_hero_get_pal(s32), *func_00511CE8(s32);
/* For every local hero and every entry of the second list whose pending request of this kind
   points at the given vehicle id, clears the request. */
void vehicle_clear_seat_requests(s32 request_kind, s32 vehicle_id)
{
    s32 i;
    for (i = 0; i < hero_count_ptr->count; i++) {
        Object *p = local_hero_get_pal(i);
        if (p && p->seat_request == request_kind && p->requested_vehicle) {
            if (*p->requested_vehicle == vehicle_id)
                p->seat_request = 0;
        }
    }
    for (i = 0; i < bot_count_ptr->count; i++) {
        Object *p = func_00511CE8(i);
        if (p && p->seat_request == request_kind && p->requested_vehicle) {
            if (*p->requested_vehicle == vehicle_id)
                p->seat_request = 0;
        }
    }
}
