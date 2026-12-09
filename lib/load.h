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

static const char *load_string(const char *path, size_t *len_out)
{
    FILE *fp = load(path);

    unsigned int len = 0;
    unsigned int cap = 64;
    char *string = (char *)malloc(cap * sizeof(*string));
    if (!string)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    char c;
    while (fscanf(fp, "%c", &c) == 1)
    {
        if (len == cap)
        {
            cap *= 2;
            char *grown = realloc(string, cap * sizeof *string);
            if (!grown)
            {
                perror("realloc");
                exit(EXIT_FAILURE);
            }
            string = grown;
        }
        string[len++] = c;
    }

    fclose(fp);

    while (len > 0 && (string[len - 1] == '\n'))
    {
        len--;
    }
    *len_out = len;
    return string;
}

static void free_string(const char *string)
{
    free((void *)string);
}

static const int *load_nums(const char *path, size_t *len_out)
{
    FILE *fp = load(path);

    unsigned int len = 0;
    unsigned int cap = 64;
    int *nums = (int *)malloc(cap * sizeof(*nums));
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

static void free_nums(const int *nums)
{
    free((void *)nums);
}
