#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

static size_t array_index_of(int target, const int *array, size_t len)
{
    size_t index = SIZE_MAX;
    for (size_t i = 0; i < len; i++)
    {
        if (target == array[i])
        {
            index = i;
            break;
        }
    }

    return index;
}

static size_t array_argmin(const int *array, size_t len)
{
    int current = INT_MAX;
    size_t current_index = SIZE_MAX;

    for (size_t i = 0; i < len; i++)
    {
        if (array[i] < current)
        {
            current = array[i];
            current_index = i;
        }
    }

    return current_index;
}

static size_t array_argmax(const int *array, size_t len)
{
    int current = INT_MIN;
    size_t current_index = SIZE_MAX;

    for (size_t i = 0; i < len; i++)
    {
        if (array[i] > current)
        {
            current = array[i];
            current_index = i;
        }
    }

    return current_index;
}

static size_t array_counts(const int *array, size_t len,
                           int **nums_out, int **counts_out)
{
    int *const nums = calloc(len, sizeof(*array));
    int *const counts = calloc(len, sizeof(*array));

    size_t free_nums_index = 0;

    for (size_t input_index = 0; input_index < len; input_index++)
    {
        const int num = array[input_index];
        size_t nums_index = array_index_of(num, nums, len);

        // If not yet in nums, assign to first free index.
        if (nums_index == SIZE_MAX)
        {
            nums_index = free_nums_index++;
            nums[nums_index] = num;
        }

        counts[nums_index]++;
    }

    *nums_out = nums;
    *counts_out = counts;
    return free_nums_index;
}