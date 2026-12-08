#include <stdio.h>

#ifndef DAY_N
#define DAY_N ?
#endif

#define STR_(x) #x
#define STR(x) STR_(x)

extern int part_one(void);
extern int part_two(void);

int main(void)
{
    printf("***Day " STR(DAY_N) "***\n");
    printf("Part One: %d\n", part_one());
    printf("Part Two: %d\n", part_two());
    printf("\n");
}