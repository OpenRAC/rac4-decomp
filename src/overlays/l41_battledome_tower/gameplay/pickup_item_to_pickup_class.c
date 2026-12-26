#include "common.h"
#include "names/levels.h"

/* Map selectors 3 through 7 to their retail constants. */
int pickup_item_to_pickup_class(int a1)
{
    switch (a1) {
    case 5: return 6844;
    case 3: return 6845;
    case 4: return 6843;
    case 7: return 6842;
    case 6: return 6849;
    default: return -1;
    }
}
