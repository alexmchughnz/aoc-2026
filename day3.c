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
                for (int i = 1; c + i < grid.cols; i++)
                {
                    if (grid_at(&grid, r, c + i) == TREE)
                    {
                        if (r + i >= grid.rows)
                        {
                            // Bottom of square would be out of bounds.
                            continue;
                        }

                        // Check bottom corners.
                        if ((grid_at(&grid, r + i, c) == TREE) &&
                            (grid_at(&grid, r + i, c + i) == TREE))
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