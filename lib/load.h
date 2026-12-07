#include <stdio.h>
#include <stdlib.h>

#ifndef INPUT_FILE
#define INPUT_FILE "input.txt"
#endif

static FILE *load(const char *path)
{
    FILE *fp = fopen(path, "r");
    if (!fp)
    {
        perror(path);
        exit(EXIT_FAILURE);
    }

    return fp;
}

static const int *load_nums(const char *path, size_t *len_out)
{
    FILE* fp = load(path);

    unsigned int len = 0;
    unsigned int cap = 64;
    int *nums = (int*) malloc(cap * sizeof(*nums));
    if (!nums)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    int n;
    while (fscanf(fp, "%d", &n) == 1)
    {
        if (len == cap)
        {
            cap *= 2;
            int *grown = realloc(nums, cap * sizeof *nums);
            if (!grown)
            {
                perror("realloc");
                exit(EXIT_FAILURE);
            }
            nums = grown;
        }
        nums[len++] = n;
    }

    fclose(fp);
    *len_out = len;
    return nums;
}

static void free_nums(const int* nums)
{
    free((void*)nums);
}
