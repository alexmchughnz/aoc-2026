#ifndef GRID_H
#define GRID_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/*
 * A 2D character grid loaded from a text file.
 * Access as g.cells[row][col]. Each row is also NUL-terminated,
 * so g.cells[row] can be printed as a string.
 */
typedef struct
{
    char **cells;
    int rows;
    int cols;
} Grid;

/*
 * Load a file into a Grid. Each line becomes a row.
 * Handles \n and \r\n line endings and a missing final newline.
 * Short lines are padded with ' ' to the width of the longest line.
 * Returns 0 on success, -1 on failure.
 */
static int grid_load(const char *path, Grid *g)
{
    FILE *f = fopen(path, "rb");
    if (!f)
    {
        perror(path);
        return -1;
    }

    /* Read the entire file into memory. */
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);
    char *buf = malloc(size + 1);
    if (!buf || fread(buf, 1, size, f) != (size_t)size)
    {
        free(buf);
        fclose(f);
        return -1;
    }
    buf[size] = '\0';
    fclose(f);

    /* First pass: count rows and find the widest line. */
    int rows = 0, cols = 0, len = 0;
    for (long i = 0; i <= size; i++)
    {
        if (i == size || buf[i] == '\n')
        {
            if (len > 0 && buf[i - 1] == '\r')
                len--;
            if (i < size || len > 0)
            { /* skip empty trailing line */
                rows++;
                if (len > cols)
                    cols = len;
            }
            len = 0;
        }
        else
        {
            len++;
        }
    }

    /* One contiguous block for the data, plus an array of row pointers. */
    char *data = malloc((size_t)rows * (cols + 1));
    char **cells = malloc((size_t)rows * sizeof *cells);
    if (!data || !cells)
    {
        free(data);
        free(cells);
        free(buf);
        return -1;
    }
    memset(data, ' ', (size_t)rows * (cols + 1));

    /* Second pass: copy each line into its row. */
    int r = 0;
    long start = 0;
    for (long i = 0; i <= size && r < rows; i++)
    {
        if (i == size || buf[i] == '\n')
        {
            long n = i - start;
            if (n > 0 && buf[i - 1] == '\r')
                n--;
            cells[r] = data + (size_t)r * (cols + 1);
            memcpy(cells[r], buf + start, n);
            cells[r][cols] = '\0';
            r++;
            start = i + 1;
        }
    }

    free(buf);
    g->cells = cells;
    g->rows = rows;
    g->cols = cols;
    return 0;
}

static void grid_free(Grid *g)
{
    if (g->cells && g->rows > 0)
        free(g->cells[0]); /* the contiguous data block */
    free(g->cells);
    g->cells = NULL;
    g->rows = g->cols = 0;
}

static bool grid_in_bounds(const Grid *grid, int row, int col)
{
    if (row < 0 || row >= grid->rows || col < 0 || col >= grid->cols)
    {
        return false;
    }

    return true;
}

/*
 * Return the character at (row, col), or '\0' if it is outside the grid.
 * Safe for neighbour checks: grid_at(g, r - 1, c - 1) etc. never overflows.
 */
static char grid_at(const Grid *grid, int row, int col)
{
    if (!grid_in_bounds(grid, row, col))
    {
        return '\0';
    }
    return grid->cells[row][col];
}

#endif
