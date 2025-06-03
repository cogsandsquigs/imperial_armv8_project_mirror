
#include "assemble/location.h"

location_t join_location(location_t const* loc_1, location_t const* loc_2) {
    if (loc_1 == nullptr || loc_2 == nullptr) {
        // If either location is NULL, return an empty location.
        return (location_t){0, 0, 0, 0};
    }

    if (loc_1->end < loc_2->start) {
        // If loc_1 ends before loc_2 starts, they are disjoint.
        return (location_t){
            loc_1->start,
            loc_2->end,
            loc_1->column,
            loc_1->line,
        };
    }

    // If they overlap, we take the start of loc_1 and the end of loc_2.
    return (location_t){
        loc_1->start,
        loc_2->end,
        loc_1->column,
        loc_1->line,
    };
}
