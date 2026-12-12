#ifndef RPACKCORE_H
#define RPACKCORE_H

#include <stdlib.h>

// Cell
struct cell {
    long end_pos;
    size_t jump_index;
  
    struct cell *prev;
    struct cell *next;
};
typedef struct cell Cell;

long start_pos(const Cell *cell);

// CellLink
struct cell_link {
    size_t size;
    long end_pos;
    size_t jump_index;
    Cell *cells;
    Cell *head;
};
typedef struct cell_link CellLink;

// JumpMatrix
typedef Cell ***JumpMatrix;

// Region
struct region {
    Cell *row_cell_start;
    Cell *row_cell;
    long row_end_pos;
    Cell *col_cell_start;
    Cell *col_cell;
    long col_end_pos;
};
typedef struct region Region;

// Rectangle
struct rectangle {
    long width;
    long height;
    long x;
    long y;
    size_t index;
    long area;
    int wide;
    int rotated;
};
typedef struct rectangle Rectangle;

/* The skyline and tile joins operate on validated positive sides
   whose sums and total occupied area fit in long. */
/* Best skyline area, zero on a miss, or -1 on allocation failure.
   On success, write original-axis positions without reordering sizes. */
long skyline_pack(Rectangle *sizes, size_t count, long occupied,
                  long max_width, long max_height);

/* Join along equal edges. Only write positions on complete success. */
int join_tiles(Rectangle *sizes, size_t count, long width, long height);

// BBoxRestrictions
struct bbox_restrictions {
    long min_width;
    long max_width;
    long min_height;
    long max_height;
    long max_area;
};
typedef struct bbox_restrictions BBoxRestrictions;

// Grid
struct grid {
    size_t size;
    long width;
    long height;

    CellLink *cols;
    CellLink *rows;

    JumpMatrix jump_matrix;
    struct strip *strips;
    int exact_events;
    long min_area;
};
typedef struct grid Grid;

Grid *grid_alloc(size_t size, long width, long height);
/* For grid_search_bbox and grid_pack_positions. */
Grid *packing_grid_alloc(size_t size, long width, long height);
void grid_free(Grid *grid);
/* Number placed, or SIZE_MAX on allocation failure. */
size_t grid_pack_positions(Grid *grid, Rectangle *sizes, size_t count);
void grid_clear(Grid *self);
long grid_find_region(Grid *grid, const Rectangle *rectangle, Region *reg);
int grid_split(Grid *self, Region *reg);
/* Return the best height, -1 if infeasible, or GRID_SEARCH_NO_MEMORY. */
enum { GRID_SEARCH_NO_MEMORY = -2 };
long grid_search_bbox(Grid *grid, const Rectangle *sizes,
                      const BBoxRestrictions *bbr);
/* Large-input variant. Requires a positive grid->min_area. Stop within
   slack square units of that lower bound. */
long grid_search_sampled(Grid *grid, const Rectangle *sizes,
                         const BBoxRestrictions *bbr, int by_width, long slack);

#endif
