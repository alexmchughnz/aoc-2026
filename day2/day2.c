#include "array.h"
#include "load.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

static const char waypoints[] = "roygbv";

int part_one()
{
    size_t len = 0;
    const char *program = load_string(INPUT_FILE, &len);

    size_t distance = 0;
    for (size_t p = 0; p < len; p++)
    {
        const char next_waypoint = program[p];

        char current_waypoint = '\0';
        do
        {
            distance++;
            const size_t current_index = distance % strlen(waypoints);
            current_waypoint = waypoints[current_index];
        } while (current_waypoint != next_waypoint);
    }

    return distance;
}

int part_two() { return 0; }