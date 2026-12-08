#include "array.h"
#include "load.h"

#include <stddef.h>
#include <stdint.h>

#define IDS_TO_FIND_QTY (3)

int part_one(void)
{
    size_t len = 0;
    const int *input = load_nums(INPUT_FILE, &len);

    int *ids = NULL;
    int *counts = NULL;
    array_counts(input, len, &ids, &counts);

    int product = 1;
    for (size_t _ = 0; _ < IDS_TO_FIND_QTY; _++)
    {
        const size_t mode_index = array_argmax(counts, len);
        product *= ids[mode_index];
        counts[mode_index] = INT_MIN;
    }

    free_nums(input);
    return product;
}

int part_two(void)
{
    size_t len = 0;
    const int *input = load_nums(INPUT_FILE, &len);

    int *ids = NULL;
    int *counts = NULL;
    size_t counts_len = array_counts(input, len, &ids, &counts);

    int product = 1;
    for (size_t _ = 0; _ < IDS_TO_FIND_QTY; _++)
    {
        const size_t mode_index = array_argmin(counts, counts_len);
        product *= ids[mode_index];
        counts[mode_index] = INT_MAX;
    }

    free_nums(input);
    return product;
}