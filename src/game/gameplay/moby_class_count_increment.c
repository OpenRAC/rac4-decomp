#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Increments the counter for a key in the sentinel-terminated table. */
typedef struct {
    s32 class_id, count;
} ClassCount;
extern ClassCount moby_class_counts[];
/* Adds one to the count of class key in the table that ends at key -1; a key that is not listed
   is ignored. */
void moby_class_count_increment(s32 class_id)
{
    s32 i = 0;
    while (moby_class_counts[i].class_id != -1 && moby_class_counts[i].class_id != class_id)
        i++;
    if (moby_class_counts[i].class_id != -1)
        moby_class_counts[i].count++;
}
