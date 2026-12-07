#include "grid.h"

#define TREE '#'

int main(void)
{
    Grid grid = {};
    grid_load("input.txt", &grid);

    int num_squares = 0;

    for (int r = 0; r < grid.rows; r++)
    {
        // Find a top left corner.
        for (int c = 0; c < grid.cols; c++)
        {
            if (grid_at(&grid, r, c) == TREE)
            {
                // Find a top right corner.
                for (int i = -r; i <= 0; i++)
                {
                    for (int j = 1; c + j < grid.cols; j++)
                    {
                        // Top Left: (r, c)
                        // Top Right: (r + i, c + j)
                        // Bottom Left: (r + j, c - i)
                        // Bottom Right (r + i + j, c - i + j)

                        const int r_topright = r + i;
                        const int c_topright = c + j;

                        const int r_bottomleft = r + j;
                        const int c_bottomleft = c - i;

                        const int r_bottomright = r + i + j;
                        const int c_bottomright = c - i + j;

                        if ((grid_at(&grid, r_topright, c_topright) == TREE) &&
                            (grid_at(&grid, r_bottomleft, c_bottomleft) == TREE) &&
                            (grid_at(&grid, r_bottomright, c_bottomright) == TREE))
                        {
                            num_squares++;
                        }
                    }
                }
            }
        }
    }

    printf("%d", num_squares);
    grid_free(&grid);
}