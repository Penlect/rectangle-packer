/* Core functions and data structures

This file was formmatted with:

$ indent -kr --no-tabs rpackcore.c

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <limits.h>
#include <stdint.h>

#include "rpackcore.h"

/* Cell
   ====
*/

static Cell col_full_sentinel;
static Cell *const COL_FULL = &col_full_sentinel;
/* Coarse-search defaults tuned from thin-rectangle pathology benchmarks.
   The small-delta triggers cut long height scans; local refinement keeps
   the final bbox close to the best dense region. */
#define COARSE_TRIGGER 16ULL
#define COARSE_STEP_MAX 2048L
#define REFINE_RADIUS_MAX 512L
#define COARSE_LOW_DELTA_CEILING 3L
#define COARSE_LOW_DELTA_MIN_HEIGHT 4096L
#define COARSE_MEDIUM_DELTA_CEILING 64L
#define COARSE_HIGH_DELTA_CEILING 256L
#define COARSE_MEDIUM_TRIGGER_MULTIPLIER 8ULL
#define COARSE_HIGH_TRIGGER_MULTIPLIER 32ULL

static unsigned long long
coarse_trigger_for_delta(unsigned long long base_trigger, long delta)
{
    unsigned long long multiplier = 0;

    if (delta <= 0) {
        return 0;
    }
    if (delta <= COARSE_LOW_DELTA_CEILING) {
        return base_trigger;
    }
    if (delta <= COARSE_MEDIUM_DELTA_CEILING) {
        multiplier = COARSE_MEDIUM_TRIGGER_MULTIPLIER;
    } else if (delta <= COARSE_HIGH_DELTA_CEILING) {
        multiplier = COARSE_HIGH_TRIGGER_MULTIPLIER;
    } else {
        return 0;
    }

    if (base_trigger > ULLONG_MAX / multiplier) {
        return ULLONG_MAX;
    }
    return base_trigger * multiplier;
}

static int
long_add_overflows(long a, long b)
{
    if (b > 0 && a > LONG_MAX - b) {
        return 1;
    }
    if (b < 0 && a < LONG_MIN - b) {
        return 1;
    }
    return 0;
}

/* start_pos computes the starting position of a Cell by returning the
   end position of the previous cell. */
long start_pos(const Cell * self)
{
    if (self == NULL) {
        return 0;
    } else if (self->prev == NULL) {
        return 0;
    } else {
        return self->prev->end_pos;
    }
}

/* CellLink
   ========

   The CellLink is used to handle the Grid's rows and columns. The
   CellLink is a doubly linked list and each cell corresponds to a row
   or column in the grid. Each cell has an end position which all
   together define the row and column widths. Each cell has a
   `jump_index`. These indecies are used when checking if a region,
   defined by a row-cell and column-cell, is occupied or not.

*/

/* clear_cell_link restores the CellLink to the "starting state".
   I.e. the CellLink will only have one cell which has the full
   size. */
static void clear_cell_link(CellLink * self)
{
    self->jump_index = 0;
    self->head = &self->cells[0];
    self->head->prev = NULL;
    self->head->next = NULL;
    self->head->end_pos = self->end_pos;
    self->head->jump_index = self->jump_index;
    self->jump_index++;
    return;
}

/* free_cell_link frees the memory allocated by CellLink */
static void free_cell_link(CellLink * cell_link)
{
    if (cell_link == NULL) {
        return;
    }
    if (cell_link->cells != NULL) {
        free(cell_link->cells);
    }
    free(cell_link);
    return;
}

/* alloc_cell_link allocates memory for a new CellLink. `size` refers
   to the maximum number of Cells the CellLink will contain. They are
   all allocated at this step, but only added to the linked-list when
   `cut` is called. */
static CellLink *alloc_cell_link(size_t size, long end_pos)
{
    CellLink *cl = NULL;
    Cell *cells = NULL;

    if (size == 0) {
        size = 1;
    }
    if (end_pos == 0) {
        end_pos = 1;
    }
    if (size > SIZE_MAX / sizeof(*cells)) {
        return NULL;
    }

    if ((cl = malloc(sizeof(*cl))) == NULL) {
        return NULL;
    }
    if ((cells = calloc(size, sizeof(*cells))) == NULL) {
        free(cl);
        return NULL;
    }
    cl->size = size;
    cl->end_pos = end_pos;
    cl->cells = cells;
    clear_cell_link(cl);
    return cl;
}

/* cut will 'split' an existing Cell and add another cell from the
   preallocated list of Cells after it. The end positions will be
   adjusted accordingly.

   Return 0 on success and -1 on failure. */
static int
cut(CellLink * self, Cell * victim, long end_pos, size_t *src_i,
    size_t *dest_i)
{
    Cell *new_cell = NULL;
    if (self->jump_index >= self->size) {
        return -1;
    }
    new_cell = &self->cells[self->jump_index];
    new_cell->end_pos = victim->end_pos;
    new_cell->jump_index = *dest_i = self->jump_index;
    self->jump_index++;

    new_cell->prev = victim;
    new_cell->next = victim->next;
    victim->next = new_cell;
    victim->end_pos = end_pos;
    if (new_cell->next != NULL) {
        new_cell->next->prev = new_cell;
    }

    *src_i = victim->jump_index;
    return 0;
}

// =================================

/* JumpMatrix
   ==========

   The JumpMatrix works like a look-up table to check if a region
   defined by a row-cell and column-cell is free or not. If an element
   is NULL that region is free, else occupied.
*/

/* alloc_jump_matrix allocates memory for a new JumpMatrix */
static JumpMatrix alloc_jump_matrix(size_t size)
{
    size_t i, len = 0;
    size_t row_ptr_bytes = 0;
    size_t matrix_size = 0;
    size_t matrix_bytes = 0;
    Cell **ptr, ***arr;

    if (size == 0) {
        size = 1;
    }

    if (size > SIZE_MAX / sizeof(Cell **)) {
        return NULL;
    }
    row_ptr_bytes = sizeof(Cell **) * size;

    if (size > SIZE_MAX / size) {
        return NULL;
    }
    matrix_size = size * size;

    if (matrix_size > SIZE_MAX / sizeof(Cell *)) {
        return NULL;
    }
    matrix_bytes = sizeof(Cell *) * matrix_size;

    if (row_ptr_bytes > SIZE_MAX - matrix_bytes) {
        return NULL;
    }
    len = row_ptr_bytes + matrix_bytes;
    if ((arr = (Cell ***) malloc(len)) == NULL) {
        return NULL;
    }

    /* Ptr is now pointing to the first element in of 2D array  */
    ptr = (Cell **) (arr + size);

    /* For loop to point rows pointer to appropriate location in 2D array  */
    for (i = 0; i < size; i++) {
        arr[i] = (ptr + size * i);
    }
    arr[0][0] = NULL;
    return arr;
}

/* copy_row copies a range of elements decided by `jump_index_col`
   from src-row to dest-row. */
static void
copy_row(JumpMatrix self, size_t src_i, size_t dest_i,
         size_t jump_index_col)
{
    size_t index = 0;
    for (index = 0; index < jump_index_col; index++) {
        self[dest_i][index] = self[src_i][index];
    }
}

/* copy_col copies a range of elements decided by `jump_index_row`
   from src-col to dest-col. */
static void
copy_col(JumpMatrix self, size_t src_i, size_t dest_i,
         size_t jump_index_row)
{
    size_t index = 0;
    for (index = 0; index < jump_index_row; index++) {
        self[index][dest_i] = self[index][src_i];
    }
}

/* Grid
   ====

   The Grid contains two CellLinks - one for rows and one for
   columns. It also contains a JumpMatrix to keep track of which
   regions are free or not.
*/

/* Within each vertical strip, keep the highest occupied edge (the skyline)
   and the free intervals below it, sorted by increasing y. This makes the
   common case, a placement on top of the skyline, a single comparison. */
typedef struct {
    long bottom, top;
} Gap;

/* Keep the coarse height search for larger sets, where enumerating all
   placement events can be costly. Grid size includes one extra slot. */
#define EXACT_EVENT_GRID_LIMIT 100

/* The count excludes the extra grid slot. Keep the single allocation
   for small inputs. With the shorter sampled searches most large grids
   use very few holes per strip. Buffers grow geometrically as needed. */
#define PREALLOCATE_THROUGH 99
#define STARTER_GAPS 3

typedef struct strip {
    long left, skyline;
    Gap *holes;
    size_t count;
    long largest_hole;
    size_t capacity;
} Strip;

/* Every enclosed hole ends at the bottom of a rectangle in the strip. Each
   such nonzero y also comes from the top of an earlier rectangle outside
   the strip (it cannot occupy the hole). The distinct hole tops therefore
   need two distinct rectangles each. */
static size_t strip_hole_capacity(size_t grid_size)
{
    return grid_size / 2;
}

/* Buffers survive across trials. On a split, the spare's previous
   contents are irrelevant (keep == 0). On insertion, preserve all gaps.
   Only a previously grown buffer may be passed to realloc or free. */
static int reserve_holes(const Grid *grid, Strip *strip, size_t needed, size_t keep)
{
    size_t capacity = strip->capacity;
    int pooled = capacity == STARTER_GAPS;
    if (grid->size - 1 <= PREALLOCATE_THROUGH)
        return 0;  /* Fixed buffers are interior pointers even at capacity. */
    assert(capacity >= STARTER_GAPS && needed > capacity && keep <= capacity);
    while (capacity < needed) {
        if (capacity > SIZE_MAX / sizeof(Gap) / 2)
            return 0;
        capacity *= 2;
    }
    Gap *holes = realloc(pooled ? NULL : strip->holes, capacity * sizeof(Gap));
    if (!holes)
        return 0;
    if (pooled && keep)
        memcpy(holes, strip->holes, keep * sizeof(Gap));
    strip->holes = holes;
    strip->capacity = capacity;
    return 1;
}

/* Can the rectangle span this strip at the y chosen for its left edge? */
static int strip_covers_height(const Strip *strip, long bottom, long top)
{
    size_t i;
    if (bottom >= strip->skyline)
        return 1;
    for (i = 0; i < strip->count; ++i) {
        const Gap *gap = &strip->holes[i];
        if (gap->top > bottom)
            return gap->bottom <= bottom && top <= gap->top;
    }
    return 0;
}

/* Subtract [bottom, top) from a free interval identified during search. */
static int fill_strip(const Grid *grid, Strip *strip, long bottom, long top)
{
    size_t n = strip->count;
    Gap *holes = strip->holes;
    if (bottom >= strip->skyline) {
        if (bottom > strip->skyline) {
            if (n == strip->capacity && !reserve_holes(grid, strip, n + 1, n))
                return 0;
            strip->holes[strip->count++] = (Gap){strip->skyline, bottom};
            if (bottom - strip->skyline > strip->largest_hole)
                strip->largest_hole = bottom - strip->skyline;
        }
        strip->skyline = top;
        return 1;
    }
    size_t k = 0;
    while (holes[k].top <= bottom)
        ++k;
    Gap *gap = &holes[k];
    long old_size = gap->top - gap->bottom;
    assert(gap->bottom <= bottom && top <= gap->top);
    if (bottom == gap->bottom) {
        if (top < gap->top) {
            gap->bottom = top;
        } else {
            --strip->count;
            memmove(gap, gap + 1, (n - k - 1) * sizeof(*gap));
        }
    } else if (top == gap->top) {
        gap->top = bottom;
    } else {
        if (n == strip->capacity) {
            if (!reserve_holes(grid, strip, n + 1, n))
                return 0;
            gap = &strip->holes[k];
            holes = strip->holes;
        }
        memmove(gap + 1, gap, (n - k) * sizeof(*gap));
        ++strip->count;
        gap->top = bottom;
        gap[1].bottom = top;
    }
    if (old_size == strip->largest_hole) {
        long largest = 0;
        for (size_t j = 0; j < strip->count; ++j) {
            long height = holes[j].top - holes[j].bottom;
            if (height > largest)
                largest = height;
        }
        strip->largest_hole = largest;
    }
    return 1;
}

static size_t pack_strips(Grid *grid, const Rectangle *sizes, size_t count,
                          Rectangle *positions, long *delta_out, long *width_out)
{
    Strip *cols = grid->strips;
    Strip *sentinel = cols + 1;
    Strip *first = cols;
    size_t i;
    long delta = *delta_out, width_used = 0, shortest = LONG_MAX;
    cols[0].left = cols[0].skyline = cols[0].largest_hole = 0;
    cols[0].count = 0;
    sentinel->left = grid->width;

    for (i = 0; i < count; ++i) {
        long w = sizes[i].width, h = sizes[i].height;
        long max_left = grid->width - w, max_bottom = grid->height - h;
        /* The covered strips form [first, past). Splitting shifts only
           the suffix starting at past, so this range stays valid. */
        Strip *past = NULL;
        long bottom = 0, right = 0;

        if (h < shortest)
            shortest = h;
        /* An identical copy cannot start farther left. Those strips
           still propose the same bottoms, their neighbors only gained
           obstacles, and we already recorded their height events.
           A split shifts only strips strictly to the right of first. */
        if (i && (w != sizes[i - 1].width || h != sizes[i - 1].height))
            first = cols;
        for (; first->left <= max_left; ++first) {
            size_t k;
            /* Try only the lowest vertically fitting interval in this
               strip, as in the jump-grid placement rule. */
            if (first->largest_hole >= h) {
                k = 0;
                while (first->holes[k].top - first->holes[k].bottom < h)
                    ++k;
                bottom = first->holes[k].bottom;
            } else {
                bottom = first->skyline;
                if (bottom > max_bottom) {
                    /* The skyline never exceeds grid->height, so the
                       shortfall is at most h even if bottom+h overflows.
                       Check the event height only if it can lower delta. */
                    long shortfall = bottom - max_bottom;
                    if (shortfall < delta && bottom <= LONG_MAX - h) {
                        /* A higher neighbor can still block this piece
                           after the proposed rise. */
                        const Strip *neighbor = first + 1;
                        long candidate_right = first->left + w;
                        if (grid->exact_events) {
                            while (neighbor->left < candidate_right &&
                                   neighbor->skyline <= bottom)
                                ++neighbor;
                        }
                        if (!grid->exact_events ||
                            neighbor->left >= candidate_right)
                            delta = shortfall;
                    }
                    continue;
                }
            }

            right = first->left + w;
            for (past = first + 1; past->left < right; ++past)
                if (!strip_covers_height(past, bottom, bottom + h))
                    break;
            if (past->left >= right)
                break;
        }
        /* No strip offered a starting height, or no candidate
           could extend across the full width of the rectangle. */
        if (!past || first->left > max_left)
            break;

        if (positions != NULL) {
            positions[i].x = first->left;
            positions[i].y = bottom;
        }
        if (right < past->left) {
            /* Split the last covered strip. The new strip inherits its
               skyline and holes before the occupied portion is removed. */
            Strip prev = past[-1];
            /* Take an unused buffer from beyond the sentinel. After
               the move, each buffer still has exactly one owner. */
            Strip *spare = sentinel + 1;
            if (prev.count > spare->capacity &&
                !reserve_holes(grid, spare, prev.count, 0))
                return SIZE_MAX;
            prev.holes = spare->holes;
            prev.capacity = spare->capacity;
            if (prev.count)
                memcpy(prev.holes, past[-1].holes, prev.count * sizeof(Gap));
            memmove(past + 1, past, (size_t)(spare - past) * sizeof(*past));
            prev.left = right;
            *past = prev;
            ++sentinel;
        }
        for (Strip *strip = first; strip < past; ++strip) {
            if (!fill_strip(grid, strip, bottom, bottom + h))
                return SIZE_MAX;
            assert(strip->count <= strip_hole_capacity(grid->size));
        }
        if (right > width_used)
            width_used = right;
    }
    /* Retain the conservative height increment near placement changes.
       When the next event is farther away than even the largest coarse
       step, jumping to it is safe. A single short rectangle would
       otherwise force repeated scans across arbitrarily large spans. */
    if (!grid->exact_events && delta <= COARSE_STEP_MAX && shortest < delta)
        delta = shortest;
    *delta_out = delta;
    *width_out = width_used;
    return i;
}

/* grid_alloc allocates memory for a new Grid */
static Grid *alloc_grid(size_t size, long width, long height, int use_strips)
{
    Grid *grid = NULL;
    if ((grid = malloc(sizeof(*grid))) == NULL) {
        return NULL;
    }
    if (size == 0) {
        size = 1;
    }
    grid->size = size;
    grid->width = width;
    grid->height = height;
    grid->cols = NULL;
    grid->rows = NULL;
    grid->jump_matrix = NULL;

    grid->strips = NULL;
    grid->min_area = 0;
    grid->exact_events = use_strips && size <= EXACT_EVENT_GRID_LIMIT;
    if (use_strips) {
        /* Include the sentinel so its buffer can move just like any
           other. Strip and Gap both contain long, preserving alignment. */
        size_t initial = size - 1 <= PREALLOCATE_THROUGH
                         ? strip_hole_capacity(size) : STARTER_GAPS;
        if (size < SIZE_MAX / sizeof(Strip)) {
            size_t bytes = (size + 1) * sizeof(Strip);
            if (initial <= (SIZE_MAX - bytes) / (size + 1) / sizeof(Gap))
                grid->strips = malloc(bytes + (size + 1) * initial * sizeof(Gap));
        }
        if (grid->strips == NULL) {
            grid_free(grid);
            return NULL;
        }
        Gap *storage = (Gap *)(grid->strips + size + 1);
        for (size_t i = 0; i <= size; ++i) {
            grid->strips[i].holes = initial ? storage + i * initial : NULL;
            grid->strips[i].capacity = initial;
        }
        return grid;
    }

    if ((grid->cols = alloc_cell_link(size, width)) == NULL) {
        grid_free(grid);
        return NULL;
    }
    if ((grid->rows = alloc_cell_link(size, height)) == NULL) {
        grid_free(grid);
        return NULL;
    }
    if ((grid->jump_matrix = alloc_jump_matrix(size)) == NULL) {
        grid_free(grid);
        return NULL;
    }

    return grid;
}

/* The cell-level C API exposes rows and columns. Packing trials use
   strips and allocate only the workspace for that representation. */
Grid *grid_alloc(size_t size, long width, long height)
{
    return alloc_grid(size, width, height, 0);
}

Grid *packing_grid_alloc(size_t size, long width, long height)
{
    return alloc_grid(size, width, height, 1);
}

/* grid_free frees the memory allocated by Grid  */
void grid_free(Grid * grid)
{
    if (grid == NULL) {
        return;
    }
    if (grid->cols != NULL) {
        free_cell_link(grid->cols);
    }
    if (grid->rows != NULL) {
        free_cell_link(grid->rows);
    }
    if (grid->jump_matrix != NULL) {
        free(grid->jump_matrix);
    }
    if (grid->strips && grid->size - 1 > PREALLOCATE_THROUGH) {
        for (size_t i = 0; i <= grid->size; ++i) {
            if (grid->strips[i].capacity > STARTER_GAPS)
                free(grid->strips[i].holes);
        }
    }
    free(grid->strips);
    free(grid);
}

/* grid_clear clears the CellLinks and JumpMatrix to "start state" */
void grid_clear(Grid * self)
{
    if (self == NULL) {
        return;
    }
    self->cols->end_pos = self->width;
    clear_cell_link(self->cols);
    self->rows->end_pos = self->height;
    clear_cell_link(self->rows);
    self->jump_matrix[0][0] = NULL;
}

/* grid_split will split the grid by cutting a column and a row in two
   in such a way that the region `reg` will fit the grid.

   Return 0 on success and -1 on failure. */
int grid_split(Grid * self, Region * reg)
{
    size_t src_i, dest_i;
    Cell *r_cell = NULL;
    Cell *c_cell = NULL;
    Cell *jump_target = NULL;
    assert(reg->row_end_pos <= reg->row_cell->end_pos);
    assert(reg->col_end_pos <= reg->col_cell->end_pos);

    if (reg->row_end_pos < reg->row_cell->end_pos) {
        if (cut(self->rows, reg->row_cell, reg->row_end_pos, &src_i, &dest_i)
            != 0) {
            return -1;
        }
        copy_row(self->jump_matrix, src_i, dest_i, self->cols->jump_index);
    }

    if (reg->col_end_pos < reg->col_cell->end_pos) {
        if (cut(self->cols, reg->col_cell, reg->col_end_pos, &src_i, &dest_i)
            != 0) {
            return -1;
        }
        copy_col(self->jump_matrix, src_i, dest_i, self->rows->jump_index);
    }

    /* Compute jump_target */
    if (reg->row_cell->next == NULL) {
        assert(reg->row_cell->end_pos == self->height);
        jump_target = COL_FULL;
    } else {
        jump_target = reg->row_cell->next;
    }

    for (r_cell = reg->row_cell_start; r_cell != NULL;
         r_cell = r_cell->next) {
        assert(self->jump_matrix[r_cell->jump_index]
               [reg->col_cell_start->jump_index] == NULL);
        self->jump_matrix[r_cell->jump_index][reg->
                                              col_cell_start->jump_index] =
            jump_target;
        if (r_cell == reg->row_cell) {
            break;
        }
    }

    if (reg->col_cell_start == reg->col_cell) {
        return 0;
    }

    for (c_cell = reg->col_cell_start->next; c_cell != NULL;
         c_cell = c_cell->next) {
        assert(self->jump_matrix[reg->row_cell_start->jump_index]
               [c_cell->jump_index] == NULL);
        self->jump_matrix[reg->row_cell_start->
                          jump_index][c_cell->jump_index] = jump_target;
        if (c_cell == reg->col_cell) {
            break;
        }
    }
    return 0;
}

/* grid_find_region searches the grid for a free space that can
   contain the region `reg`. */
long grid_find_region(Grid * grid, const Rectangle * rectangle, Region * reg)
{
    long rec_col_end_pos, rec_row_end_pos;
    long delta = rectangle->height;
    long tmp;
    Cell *col_cell_start = NULL;
    Cell *col_cell = NULL;
    Cell *row_cell_start = NULL;
    Cell *row_cell = NULL;

    Cell *jump_first = NULL;
    Cell *jump_target = NULL;

    /* Loop over columns */
    rec_col_end_pos = rectangle->width;
    col_cell_start = grid->cols->head;
    while (col_cell_start != NULL) {

        /* Loop over rows */
        rec_row_end_pos = rectangle->height;
        row_cell_start = row_cell = grid->rows->head;
        jump_first = NULL;
        while (row_cell_start != NULL) {

            /* Check if cell is free. The cell is free if the
               jump_matrix element is NULL. If not NULL, it is a
               pointer to the next row cell to test. This is an
               optimization to prevent checking cells we already know
               are not free.  */
            jump_target =
                grid->jump_matrix[row_cell->
                                  jump_index][col_cell_start->jump_index];

            if (jump_target != NULL) {
                if (jump_first == NULL) {
                    jump_first = row_cell;
                } else {
                    /* This is an optimization to make bigger jumps */
                    grid->jump_matrix[jump_first->jump_index]
                        [col_cell_start->jump_index] = jump_target;
                }
            }

            /* Column full. Abort this column. */
            if (jump_target == COL_FULL) {
                break;
            }

            /* Normal jump */
            if (jump_target != NULL) {
                row_cell = row_cell_start = jump_target;
                if (long_add_overflows(row_cell->prev->end_pos,
                                       rectangle->height)) {
                    /* Later rows in this column only start higher, so an
                       overflow here means this column cannot fit the
                       rectangle in C-long coordinates. */
                    break;
                }
                rec_row_end_pos =
                    row_cell->prev->end_pos + rectangle->height;
                continue;
            }

            /* Free slot. Reset jump_first. */
            jump_first = NULL;

            /* Rectangle hight still doesn't fit; continue search */
            if (row_cell->end_pos < rec_row_end_pos) {
                row_cell = row_cell->next;
                if (row_cell == NULL) {
                    /* No more rows. Abort. */
                    if ((tmp = rec_row_end_pos - grid->height) < delta) {
                        delta = tmp;
                    }
                    break;
                }
                continue;
            }

            /* Free row-range found. Now we need to search column-wise
               to check if free space is available in that direction
               as well. */
            col_cell = col_cell_start;
            while (col_cell != NULL) {
                jump_target =
                    grid->
                    jump_matrix[row_cell_start->jump_index][col_cell->
                                                            jump_index];
                if (jump_target != NULL) {
                    break;
                }
                if (rec_col_end_pos <= col_cell->end_pos) {
                    /* Free region found */
                    reg->row_cell_start = row_cell_start;
                    reg->row_cell = row_cell;
                    reg->row_end_pos = rec_row_end_pos;
                    reg->col_cell_start = col_cell_start;
                    reg->col_cell = col_cell;
                    reg->col_end_pos = rec_col_end_pos;
                    return delta;
                }
                col_cell = col_cell->next;
            }
            /* Todo: Consider removing this break to continue the
               search further down the row. */
            break;
        }

        /* Prepare new iteration */
        if (long_add_overflows(col_cell_start->end_pos, rectangle->width)) {
            break;
        }
        rec_col_end_pos = col_cell_start->end_pos + rectangle->width;
        col_cell_start = col_cell_start->next;

        /* Too wide to fit in any remaining columns. Abort. */
        if (rec_col_end_pos > grid->width) {
            break;
        }
    }
    /* Failure! Couldn't find a free region. */
    reg->col_cell = NULL;       /* Used as fail signal */
    return delta;
}

/* Return 1 for a fit, 0 for no fit or -1 on allocation failure. */
static int
grid_try_pack(Grid * grid, const Rectangle * sizes, long delta_init,
              long *delta_out, long *grid_w_out)
{
    size_t i = 0;
    long delta = delta_init;
    long d = 0;
    long grid_w = 0;
    Region reg;

    if (grid->strips != NULL) {
        size_t count = grid->size - 1;
        size_t placed = pack_strips(grid, sizes, count, NULL, &delta, &grid_w);
        if (placed == SIZE_MAX)
            return -1;
        if (delta_out != NULL)
            *delta_out = delta;
        if (grid_w_out != NULL)
            *grid_w_out = grid_w;
        return count != 0 && placed == count;
    }

    grid_clear(grid);
    reg.col_cell = NULL;
    for (i = 0; i < grid->size - 1; i++) {
        d = grid_find_region(grid, &sizes[i], &reg);
        if (d < delta) {
            delta = d;
        }
        /* Break if failure */
        if (reg.col_cell == NULL) {
            break;
        }
        /* Keep track of current grid width */
        if (grid_w < reg.col_end_pos) {
            grid_w = reg.col_end_pos;
        }
        assert(grid_w <= grid->width);
        if (grid_split(grid, &reg) != 0) {
            reg.col_cell = NULL;
            break;
        }
    }

    if (delta_out != NULL) {
        *delta_out = delta;
    }
    if (grid_w_out != NULL) {
        *grid_w_out = grid_w;
    }
    return reg.col_cell != NULL;
}

/* Replay the winning box and return the number placed in packing order. */
size_t grid_pack_positions(Grid *grid, Rectangle *sizes, size_t count)
{
    size_t i;
    if (count >= grid->size)
        return 0;
    if (grid->strips != NULL) {
        long delta = LONG_MAX, used_width;
        i = pack_strips(grid, sizes, count, sizes, &delta, &used_width);
    } else {
        Region reg;
        grid_clear(grid);
        for (i = 0; i < count; ++i) {
            grid_find_region(grid, &sizes[i], &reg);
            if (reg.col_cell == NULL)
                break;
            sizes[i].x = start_pos(reg.col_cell_start);
            sizes[i].y = start_pos(reg.row_cell_start);
            if (grid_split(grid, &reg) != 0)
                break;
        }
    }
    return i;
}

typedef struct {
    long width, height, area;
} Box;

/* Test one height against an exclusive area bound. The width limit
   guarantees that even the largest successful product fits in long. */
static int try_height(Grid *grid, const Rectangle *sizes,
                      const BBoxRestrictions *bbr, long h, Box *best, long *delta)
{
    long width = (best->area - 1) / h;
    if (width > bbr->max_width)
        width = bbr->max_width;
    if (width <= 0 || width < bbr->min_width)
        return 0;
    /* Integer rounding can leave no box between the lower bound and
       the incumbent at this height. The width limit never increases,
       so jump to the earliest height that could hold the area. */
    if (width * h < grid->min_area) {
        if (delta)
            *delta = 1 + (grid->min_area - 1) / width - h;
        return 0;
    }
    grid->width = width;
    grid->height = h;
    long used;
    int success = grid_try_pack(grid, sizes, bbr->max_height, delta, &used);
    if (success > 0)
        *best = (Box){used, h, used * h};
    return success;
}

static int
grid_refine_neighborhood(Grid * grid, const Rectangle * sizes,
                         const BBoxRestrictions * bbr, long *best_area,
                         long *best_h, long *best_w,
                         long radius)
{
    long h_start, h_stop, h;
    Box best = {*best_w, *best_h, *best_area};

    if (radius <= 0) {
        return 0;
    }
    h_start = *best_h - radius;
    if (h_start < bbr->min_height) {
        h_start = bbr->min_height;
    }
    /* Use subtraction-based clamping to avoid signed overflow when
       `best_h` is very large. */
    if (*best_h >= bbr->max_height) {
        h_stop = bbr->max_height;
    } else if (radius > bbr->max_height - *best_h) {
        h_stop = bbr->max_height;
    } else {
        h_stop = *best_h + radius;
    }

    /* Test the bound before advancing so a final height of LONG_MAX is safe,
       including when a candidate is skipped. */
    for (h = h_start - 1; h < h_stop;) {
        h++;
        if (h <= 0) {
            continue;
        }
        if (try_height(grid, sizes, bbr, h, &best, NULL) < 0)
            return -1;
    }
    *best_w = best.width;
    *best_h = best.height;
    *best_area = best.area;
    return 0;
}

/* grid_search_bbox will search for a bbox with smallest area that can
   contain all the rectangles, `sizes`, in the `grid`. The bounding
   box must also satisfy the bounding box restrictions `bbr`, with area
   strictly less than `bbr->max_area`. */
long
grid_search_bbox(Grid * grid, const Rectangle * sizes,
                 const BBoxRestrictions * bbr)
{
    long start_width, area, best_h, best_w, delta, grid_w;
    long effective_delta, max_effective_delta;
    unsigned long long stall_streak;
    unsigned long long stall_trigger = 0;
    long coarse_step;
    int success, improved, used_coarse_steps;
    int found = 0;
    long refine_radius = 0;

    area = bbr->max_area;
    grid->height = bbr->min_height;
    if ((grid->exact_events || bbr->max_height <= COARSE_LOW_DELTA_MIN_HEIGHT) &&
        grid->min_area > 0 && bbr->max_width > 0) {
        /* No smaller height can reach the lower bound. Starting here
           is safe when coarse stepping cannot affect the sweep. */
        long lower = 1 + (grid->min_area - 1) / bbr->max_width;
        if (lower > grid->height)
            grid->height = lower;
    }
    /* Treat area as an exclusive bound, including the first candidate. */
    grid->width = (area - 1) / grid->height;
    if (bbr->max_width < grid->width) {
        grid->width = bbr->max_width;
    }
    start_width = grid->width;

    best_w = grid->width;
    best_h = grid->height;
    stall_streak = 0;
    coarse_step = 1;
    max_effective_delta = 1;
    used_coarse_steps = 0;

    while (grid->height <= bbr->max_height
           && bbr->min_width <= grid->width) {
        delta = bbr->max_height;
        success = grid_try_pack(grid, sizes, delta, &delta, &grid_w);
        if (success < 0)
            return GRID_SEARCH_NO_MEMORY;
        improved = 0;
        /* All rectangles successfully packed? Update area. */
        if (success) {
            best_h = grid->height;
            best_w = grid_w;
            /* grid_w <= (area - 1) / best_h, so this product cannot
               overflow and every success strictly improves the bound. */
            assert(best_h * best_w < area);
            area = best_h * best_w;
            found = 1;
            improved = 1;
            assert(area < bbr->max_area);
            if (area <= grid->min_area) {
                /* The geometric lower bound has been reached. */
                goto done;
            }
        }

        effective_delta = delta;
        if (effective_delta < 1) {
            effective_delta = 1;
        }

        stall_trigger = 0;
        if (!grid->exact_events && !improved &&
            grid->height >= COARSE_LOW_DELTA_MIN_HEIGHT) {
            stall_trigger = coarse_trigger_for_delta(COARSE_TRIGGER, delta);
        }

        if (stall_trigger > 0) {
            stall_streak++;
            if (stall_streak >= stall_trigger) {
                if (coarse_step < COARSE_STEP_MAX) {
                    coarse_step *= 2;
                    if (coarse_step > COARSE_STEP_MAX) {
                        coarse_step = COARSE_STEP_MAX;
                    }
                }
                if (effective_delta < coarse_step) {
                    effective_delta = coarse_step;
                    used_coarse_steps = 1;
                }
            }
        } else {
            stall_streak = 0;
            coarse_step = 1;
        }

        if (effective_delta > max_effective_delta) {
            max_effective_delta = effective_delta;
        }
        if (grid->height >= bbr->max_height) {
            break;
        }
        if (effective_delta > bbr->max_height - grid->height) {
            effective_delta = bbr->max_height - grid->height;
            if (effective_delta <= 0) {
                break;
            }
        }

        /* Inc height */
        grid->height += effective_delta;

        /* Dec width limit */
        grid->width = (area - 1) / grid->height;
        if (grid->width > bbr->max_width) {
            grid->width = bbr->max_width;
        }
        assert(grid->width * grid->height < area);
    }

    /* Success must not depend on the size of the area improvement. */
    if (!found) {
        grid->width = start_width;
        grid->height = bbr->min_height;
        return -1;
    }
    if (used_coarse_steps) {
        refine_radius = max_effective_delta;
        if (refine_radius > REFINE_RADIUS_MAX) {
            refine_radius = REFINE_RADIUS_MAX;
        }
        if (grid_refine_neighborhood(grid, sizes, bbr, &area, &best_h, &best_w,
                                     refine_radius) != 0)
            return GRID_SEARCH_NO_MEMORY;
    }
    /* Success */
  done:grid->width = best_w;
    grid->height = best_h;
    return best_h;
}

/* Consecutive duplicates share a strip cursor. A catalog with at least
   four copies per shape on average can afford a finer, deeper sweep. */
static int many_repeats(const Rectangle *sizes, size_t count)
{
    size_t runs = 1;
    for (size_t i = 1; i < count && runs <= count / 4; ++i) {
        if (sizes[i].width != sizes[i - 1].width ||
            sizes[i].height != sizes[i - 1].height)
            ++runs;
    }
    return runs <= count / 4;
}

/* Keep roughly the same number of probes per doubling of the height,
   with fewer probes as the input grows. */
static long sample_divisions(size_t count, int by_width, int repeated,
                             long low, long high)
{
    /* A small catalog can have isolated good heights at multiples
       of a common side. Sample it more finely, then taper the number
       of probes as the catalog grows. */
    size_t scale = repeated ? 512 : 256;
    long divisions = repeated ? 768 : 192;
    if (!by_width)
        divisions /= 2;
    if (count > scale)
        divisions = (long)((size_t)divisions * scale / count);
    if (divisions < 4)
        divisions = 4;
    /* Spend the probes inside the feasible range for tight caps. */
    if (high - low < low / 2) {
        long ratio = low / (high - low + 1);
        divisions = ratio > 1024 / divisions ? 1024 : divisions * ratio;
    }
    return divisions;
}

long grid_search_sampled(Grid *grid, const Rectangle *sizes,
                         const BBoxRestrictions *bbr, int by_width, long slack)
{
    size_t count = grid->size - 1;
    Box best = {0, 0, bbr->max_area};
    long low = 1 + (grid->min_area - 1) / bbr->max_width;
    long high = bbr->max_height;
    if (low < bbr->min_height)
        low = bbr->min_height;
    if (!count || low > high)
        return -1;

    /* Deep stacks of holes make tall boxes expensive, especially in
       height order. Limit these trials only after finding a complete
       packing. Width order for repeated shapes can still benefit from
       the full range. */
    int repeated = many_repeats(sizes, count);
    long target = grid->min_area;
    long divisions = sample_divisions(count, by_width, repeated, low, high);
    if (best.area < LONG_MAX) {
        if (!by_width && (low / bbr->min_height >= 4 || count > 4096))
            return -1;
        long factor = by_width ? 32 : (repeated ? 16 : 8);
        /* With at most half a percentage point to gain, a short
           sweep usually suffices. Keep the finer search for tight
           bounds and for repeated pieces, which are cheap to place. */
        if (slack && count >= 1024 && !repeated && high / low >= 2 &&
            best.area - target <= target / 199) {
            factor = 4;
            if (divisions > 8)
                divisions = 8;
        }
        if ((!by_width || !repeated) && high / low >= factor)
            high = factor * low;
    }

    int skipped = 0;
    int checked_high = by_width && high > low && high / low < 2;
    /* A narrow range may have very few good heights. If a full scan
       would visit at most 128K rectangles, follow placement changes
       once we have a fit. Divide first to avoid overflowing the product. */
    int scan_events = checked_high && high - low <= (long)(131072 / count);
    /* With tight bounds the full height often works immediately. */
    if (checked_high) {
        if (try_height(grid, sizes, bbr, high, &best, NULL) < 0)
            return GRID_SEARCH_NO_MEMORY;
        if (best.height && best.area - target <= slack)
            goto done;
    }
    for (long h = low; bbr->min_width <= (best.area - 1) / h;) {
        if (checked_high && h == high)
            break;
        long delta = 1;
        if (try_height(grid, sizes, bbr, h, &best, &delta) < 0)
            return GRID_SEARCH_NO_MEMORY;
        if (best.height && best.area - target <= slack)
            goto done;
        if (h == high)
            break;
        long step = scan_events && best.area < LONG_MAX ? 1 : h / divisions;
        if (step < delta)
            step = delta;
        if (step > high - h)
            step = high - h;
        if (step > delta)
            skipped = 1;
        h += step;
    }
    if (!best.height) {
        /* Only a step larger than delta can miss a placement change.
           If that happened and there is no complete packing, retry
           this order using the established height sequence. */
        if (skipped && bbr->max_area == LONG_MAX)
            return grid_search_bbox(grid, sizes, bbr);
        return -1;
    }

    if (!skipped)
        goto done;

    /* Refine around each new winner, down to individual units.
       divisions >= 4, so eight steps fit even near LONG_MAX. */
    for (long radius = best.height / divisions; radius > 1;) {
        long center = best.height;
        long step = 1 + (radius - 1) / 8;
        for (long i = -8; i <= 8; ++i) {
            long offset = i * step;
            if (!i || offset < low - center || offset > high - center)
                continue;
            if (try_height(grid, sizes, bbr, center + offset, &best, NULL) < 0)
                return GRID_SEARCH_NO_MEMORY;
            if (best.area - target <= slack)
                goto done;
        }
        radius = step;
    }
  done:
    grid->width = best.width;
    grid->height = best.height;
    return best.height;
}

/* Try to reconstruct a rectangle made of guillotine cuts. Each join
   removes one block by attaching it to another along a common edge.
   Limit the pair search to small inputs and keep all scratch on the
   stack. No partial reconstruction may replace the ordinary prefix. */
#define JOIN_LIMIT 128
typedef struct {
    long side[2], offset[2];
    int parent;
} Block;

typedef struct {
    long length;
    int count, head;
} Edge;

/* Each table maps a side length to a list of blocks with that side.
   Linear probing always finds an empty entry at this load factor. */
static Edge *edge_for(Edge *edges, long length)
{
    size_t i = (size_t)(length % (2 * JOIN_LIMIT));
    while (edges[i].count && edges[i].length != length)
        i = (i + 1) % (2 * JOIN_LIMIT);
    return edges + i;
}

int join_tiles(Rectangle *sizes, size_t count, long width, long height)
{
    Block blocks[JOIN_LIMIT];
    const long limit[] = {width, height};
    if (count < 2 || count > JOIN_LIMIT)
        return 0;
    int n = (int)count;
    for (int i = 0; i < n; ++i)
        blocks[i] = (Block){{sizes[i].width, sizes[i].height}, {0, 0}, i};

    for (int remaining = n; remaining > 1; --remaining) {
        int first = -1, second = -1, axis = 0, best = INT_MAX;
        long best_area = 0;
        /* Rebuild after each join to reflect the new lengths. */
        Edge sides[2][2 * JOIN_LIMIT] = {0};
        int next[JOIN_LIMIT][2];
        for (int i = n - 1; i >= 0; --i) {
            Block *b = &blocks[i];
            if (b->parent != i)
                continue;
            for (int d = 0; d < 2; ++d) {
                Edge *e = edge_for(sides[d], b->side[d]);
                e->length = b->side[d];
                next[i][d] = e->count ? e->head : -1;
                e->head = i;
                ++e->count;
            }
        }

        for (int i = 0; i < n; ++i) {
            Block *a = &blocks[i];
            if (a->parent != i)
                continue;
            for (int d = 0; d < 2; ++d) {
                int shared = 1 - d;
                if (next[i][shared] < 0)
                    continue;
                int partners = edge_for(sides[shared], a->side[shared])->count;
                int p = edge_for(sides[d], a->side[d])->count;
                for (int j = next[i][shared]; j >= 0; j = next[j][shared]) {
                    Block *b = &blocks[j];
                    /* Both length and area are sums over disjoint
                       pieces, bounded by the validated input totals. */
                    long length = a->side[d] + b->side[d];
                    if (length > limit[d])
                        continue;
                    /* Prefer pairs with few alternatives. Favor using
                       isolated sides and making a new side that matches
                       a boundary or the next possible partner. */
                    int q = edge_for(sides[d], b->side[d])->count;
                    int isolated = (p == 1) + (q == 1);
                    int matches = (length == limit[d]) +
                                  (edge_for(sides[d], length)->count != 0);
                    int cost = partners + (p + q) / 2 - 2 * (isolated + matches);
                    long area = length * a->side[shared];
                    if (cost < best || (cost == best && area > best_area)) {
                        first = i;
                        second = j;
                        axis = d;
                        best = cost;
                        best_area = area;
                    }
                }
            }
        }
        if (first < 0)
            return 0;
        Block *a = &blocks[first], *b = &blocks[second];
        b->parent = first;
        b->offset[axis] = a->side[axis];
        a->side[axis] += b->side[axis];
    }

    /* Higher indices always attach to lower ones. Each parent has
       its final coordinates before we visit its children. */
    sizes[0].x = sizes[0].y = 0;
    for (int i = 1; i < n; ++i) {
        const Block *b = &blocks[i];
        sizes[i].x = sizes[b->parent].x + b->offset[0];
        sizes[i].y = sizes[b->parent].y + b->offset[1];
    }
    return 1;
}

/* ==========
 * TEST CASES
 * ==========
 */
#ifndef NDEBUG

static void test_cell_link(void)
{
    CellLink *cl = NULL;
    cl = alloc_cell_link(100, 1234);
    assert(cl != NULL);

    assert(cl->size == 100);
    assert(cl->end_pos == 1234);
    assert(cl->jump_index == 1);
    assert(cl->head == &cl->cells[0]);
    assert(cl->head->prev == NULL);
    assert(cl->head->next == NULL);
    assert(cl->head->end_pos == cl->end_pos);

    free_cell_link(cl);
}

static void test_cell_link_cut(void)
{
    CellLink *cl = NULL;
    cl = alloc_cell_link(100, 1000);
    assert(cl != NULL);

    size_t src_i, dest_i;
    assert(cut(cl, cl->head, 111, &src_i, &dest_i) == 0);

    assert(cl->size == 100);
    assert(cl->end_pos == 1000);
    assert(cl->jump_index == 2);
    assert(cl->head == &cl->cells[0]);
    assert(cl->head->prev == NULL);
    assert(cl->head->next == &cl->cells[1]);
    assert(cl->head->end_pos == 111);

    assert(src_i == 0);
    assert(dest_i == 1);

    assert(cl->cells[1].prev == cl->head);
    assert(cl->cells[1].end_pos == 1000);

    assert(cut(cl, cl->head, 11, &src_i, &dest_i) == 0);

    assert(src_i == 0);
    assert(dest_i == 2);
    assert(cl->head->end_pos == 11);
    assert(cl->head->next->jump_index == 2);
    assert(start_pos(cl->head->next) == 11);

    clear_cell_link(cl);
    assert(cl->jump_index == 1);

    free_cell_link(cl);
}

static void test_cell_link_cut_overflow(void)
{
    CellLink *cl = NULL;
    size_t src_i = 0;
    size_t dest_i = 0;
    cl = alloc_cell_link(1, 1000);
    assert(cl != NULL);
    assert(cl->jump_index == 1);
    assert(cut(cl, cl->head, 111, &src_i, &dest_i) == -1);
    assert(cl->jump_index == 1);
    free_cell_link(cl);
}

static void test_jump_matrix(void)
{
    Cell *cell = NULL;
    JumpMatrix jm = NULL;
    size_t i, j, size;

    size = 100;
    jm = alloc_jump_matrix(size);
    assert(jm != NULL);
    assert(jm[0][0] == NULL);

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            jm[i][j] = cell;
        }
    }

    free(jm);
}

static void test_jump_matrix_copy(void)
{
    JumpMatrix jm = NULL;
    size_t i, j, size;

    size = 2;
    jm = alloc_jump_matrix(size);
    assert(jm != NULL);
    assert(jm[0][0] == NULL);

    copy_row(jm, 0, 1, 1);
    copy_col(jm, 0, 1, 2);

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            assert(jm[i][j] == NULL);
        }
    }

    free(jm);
}

static void test_jump_matrix_size_overflow(void)
{
    JumpMatrix jm = NULL;
    jm = alloc_jump_matrix(SIZE_MAX);
    assert(jm == NULL);
}

static void test_grid(void)
{
    Grid *grid = NULL;
    grid = grid_alloc(100, 120, 50);
    assert(grid != NULL);
    assert(grid->size == 100);
    assert(grid->width == 120);
    assert(grid->height == 50);
    assert(grid->cols != NULL);
    assert(grid->rows != NULL);
    assert(grid->jump_matrix != NULL);
    grid_free(grid);
}

static void test_grid_split(void)
{
    Grid *grid = NULL;
    Region reg;
    grid = grid_alloc(100, 120, 50);
    assert(grid != NULL);

    reg.row_cell_start = reg.row_cell = grid->rows->head;
    reg.row_end_pos = 30;
    reg.col_cell_start = reg.col_cell = grid->cols->head;
    reg.col_end_pos = 30;
    assert(grid_split(grid, &reg) == 0);

    assert(grid->rows->head->end_pos == 30);
    assert(grid->cols->head->end_pos == 30);
    assert(grid->rows->head->next->end_pos == 50);
    assert(grid->cols->head->next->end_pos == 120);

    Cell _cell;
    Cell *test_cell = &_cell;
    grid->jump_matrix[0][0] = test_cell;

    reg.row_cell_start = reg.row_cell = grid->rows->head->next;
    reg.row_end_pos = 40;
    reg.col_cell_start = reg.col_cell = grid->cols->head;
    reg.col_end_pos = 10;
    assert(grid_split(grid, &reg) == 0);

    assert(grid->jump_matrix[0][0] == test_cell);
    assert(grid->jump_matrix[0][1] == NULL);
    assert(grid->jump_matrix[0][2] == test_cell);

    assert(grid->jump_matrix[1][0] == grid->rows->head->next->next);
    assert(grid->jump_matrix[1][1] == NULL);
    assert(grid->jump_matrix[1][2] == NULL);

    assert(grid->jump_matrix[2][0] == NULL);
    assert(grid->jump_matrix[2][1] == NULL);
    assert(grid->jump_matrix[2][2] == NULL);

    grid_free(grid);
}

static void test_grid_split_overflow(void)
{
    Grid *grid = NULL;
    Region reg;
    grid = grid_alloc(1, 120, 50);
    assert(grid != NULL);

    reg.row_cell_start = reg.row_cell = grid->rows->head;
    reg.row_end_pos = 30;
    reg.col_cell_start = reg.col_cell = grid->cols->head;
    reg.col_end_pos = 30;
    assert(grid_split(grid, &reg) == -1);

    grid_free(grid);
}

static void test_strip_allocation_overflow(void)
{
    assert(packing_grid_alloc(SIZE_MAX, 0, 0) == NULL);
    assert(packing_grid_alloc(SIZE_MAX / sizeof(Strip) - 1, 0, 0) == NULL);
}

static void test_strip_storage(void)
{
    /* A narrow pillar followed by a full-width bridge leaves a gap in
       the rest of the box. Split that strip repeatedly while filling its
       gaps, forcing copies larger than the initial pooled buffer. */
    enum { layers = 10, width = 9, count = (width + 1) * layers };
    Rectangle rects[count] = {{0}};
    assert(count == PREALLOCATE_THROUGH + 1);
    for (int i = 0; i < layers; ++i) {
        rects[2 * i] = (Rectangle){.width = 1, .height = 3};
        rects[2 * i + 1] = (Rectangle){.width = width, .height = 1};
    }
    for (int i = 2 * layers; i < count; ++i)
        rects[i] = (Rectangle){.width = 1, .height = 3};

    for (size_t n = count - 2; n <= count; ++n) {
        Grid *grid = packing_grid_alloc(n + 1, width, 4 * layers);
        assert(grid);
        Strip *cols = grid->strips;
        if (n <= PREALLOCATE_THROUGH) {
            assert(cols[0].capacity == (n + 1) / 2);
            /* Even a bad request must never realloc an interior pointer. */
            assert(!reserve_holes(grid, cols, cols[0].capacity + 1, 0));
        } else {
            assert(cols[0].capacity == STARTER_GAPS);
            assert(!reserve_holes(grid, cols, SIZE_MAX, 0));
        }
        for (int pass = 0; pass < 3; ++pass) {
            assert(grid_pack_positions(grid, rects, n) == n);
            for (int i = 0; i < (int)n - 2 * layers; ++i) {
                assert(rects[2 * layers + i].x == 1 + i / layers);
                assert(rects[2 * layers + i].y == 4 * (i % layers));
            }
            assert(cols[width].left == width);
            for (size_t i = 0; i <= grid->size; ++i) {
                for (size_t j = 0; j < i; ++j)
                    assert(cols[i].holes != cols[j].holes);
            }
            for (int i = 1; i < width; ++i)
                assert(cols[i].capacity >= layers);
        }
        grid_free(grid);
    }
}

static void test_grow_inside_gap(void)
{
    Grid *grid = packing_grid_alloc(PREALLOCATE_THROUGH + 2, 1, 1000);
    assert(grid);
    Strip *strip = grid->strips;
    strip->count = 0;
    strip->skyline = strip->largest_hole = 0;
    for (int i = 0; i < 2 * STARTER_GAPS; ++i)
        assert(fill_strip(grid, strip, 4 * i + 3, 4 * i + 4));
    assert(strip->count == strip->capacity);
    assert(fill_strip(grid, strip, 1, 2));
    assert(strip->count == 2 * STARTER_GAPS + 1);
    assert(strip->holes[0].top == 1 && strip->holes[1].bottom == 2);
    assert(strip->largest_hole == 3);
    grid_free(grid);
}

static void test_strip_hole_updates(void)
{
    Grid grid = {.size = 8};
    Gap holes[4];
    Strip strip = {0, 0, holes, 0, 0, 4};
    assert(fill_strip(&grid, &strip, 5, 8));
    assert(fill_strip(&grid, &strip, 1, 3));
    assert(strip.count == 2);
    assert(strip.skyline == 8);
    assert(strip_covers_height(&strip, 0, 1));
    assert(strip_covers_height(&strip, 3, 5));
    assert(!strip_covers_height(&strip, 3, 6));
    assert(fill_strip(&grid, &strip, 4, 5));
    assert(fill_strip(&grid, &strip, 0, 1));
    assert(strip.count == 1);
    assert(strip.holes[0].bottom == 3 && strip.holes[0].top == 4);
    assert(fill_strip(&grid, &strip, 3, 4));
    assert(strip.count == 0);
    assert(strip_covers_height(&strip, 8, 9));
}

/* Compare the strip search to the cell grid at *every* integer height.
   A missed skyline event or an incorrect cavity update can lose the best
   area even when the final replay is a valid, nonoverlapping packing. */
static void test_height_events(void)
{
    enum { count = 9 };
    Rectangle rects[count] = {{0}};
    Grid *strips = packing_grid_alloc(count + 1, 0, 0);
    Grid *cells = grid_alloc(count + 1, 0, 0);
    uint32_t seed = 0x31c809;
    int trial;
    assert(strips && cells);
    assert(grid_pack_positions(strips, rects, count + 1) == 0);
    for (trial = 0; trial < 512; ++trial) {
        BBoxRestrictions bbr = {1, 15 + trial % 29, 1, 11 + trial % 31, LONG_MAX};
        long h, occupied = 0, best = LONG_MAX;
        size_t i;
        for (i = 0; i < count; ++i) {
            seed = 1664525u * seed + 1013904223u;
            rects[i].width = 1 + (seed >> 16) % 13;
            seed = 1664525u * seed + 1013904223u;
            rects[i].height = 1 + (seed >> 16) % 11;
            /* Exercise repeated runs as well as a fresh scan after a
               change of width or height. */
            if (trial >= 256 && i % 3)
                rects[i] = rects[i - 1];
            occupied += rects[i].width * rects[i].height;
            if (rects[i].width > bbr.min_width)
                bbr.min_width = rects[i].width;
            if (rects[i].height > bbr.min_height)
                bbr.min_height = rects[i].height;
        }
        for (h = bbr.min_height; h <= bbr.max_height; ++h) {
            long width;
            cells->width = bbr.max_width;
            cells->height = h;
            if (grid_try_pack(cells, rects, LONG_MAX, NULL, &width) == 1 &&
                width * h < best)
                best = width * h;
        }
        /* The small height range puts every potential change within
           the sampling budget. Both schedules should match a sweep of
           all integer heights, even with conservative strip events. */
        strips->min_area = occupied;
        for (int mode = 0; mode < 4; ++mode) {
            strips->exact_events = mode == 0;
            long result = mode < 2 ? grid_search_bbox(strips, rects, &bbr)
                                   : grid_search_sampled(strips, rects, &bbr, mode == 3, 0);
            if (result < 0)
                assert(best == LONG_MAX);
            else
                assert(strips->width * strips->height == best);
        }
    }
    grid_free(cells);
    grid_free(strips);
}

static void test_grid_search_one_unit_improvement(int use_strips)
{
    const long widths[] = {1, 7, LONG_MAX - 1};
    size_t i;
    Grid *grid = alloc_grid(2, 0, 0, use_strips);
    assert(grid != NULL);

    for (i = 0; i < sizeof(widths) / sizeof(widths[0]); i++) {
        const Rectangle sizes[] = {{.width = widths[i], .height = 1}};
        BBoxRestrictions bbr = {
            .min_width = widths[i], .max_width = widths[i],
            .min_height = 1, .max_height = 1, .max_area = widths[i] + 1
        };
        assert(grid_search_bbox(grid, sizes, &bbr) == 1);
        assert(grid->width == widths[i]);
        assert(grid->height == 1);
        bbr.max_area = widths[i];
        assert(grid_search_bbox(grid, sizes, &bbr) == -1);
        assert(grid->width == widths[i] - 1);
        assert(grid->height == 1);
    }
    grid_free(grid);
}

static void test_grid_search_one_unit_improvement_after_failure(int use_strips)
{
    const Rectangle sizes[] = {
        {.width = 7, .height = 1}, {.width = 2, .height = 4},
        {.width = 1, .height = 3}, {.width = 1, .height = 2}
    };
    const BBoxRestrictions bbr = {
        .min_width = 7, .max_width = 11,
        .min_height = 4, .max_height = 10, .max_area = 36
    };
    Grid *grid = alloc_grid(5, 0, 0, use_strips);
    assert(grid != NULL);

    /* The first strict-area candidate (8 x 4) fails; 7 x 5 succeeds. */
    assert(grid_search_bbox(grid, sizes, &bbr) == 5);
    assert(grid->width == 7);
    assert(grid->height == 5);
    grid_free(grid);
}

static void test_grid_search_excludes_equal_area(int use_strips)
{
    const Rectangle sizes[] = {
        {.width = 2, .height = 2}, {.width = 2, .height = 2}
    };
    BBoxRestrictions bbr = {
        .min_width = 2, .max_width = 4,
        .min_height = 2, .max_height = 4, .max_area = 8
    };
    Grid *grid = alloc_grid(3, 0, 0, use_strips);
    assert(grid != NULL);

    /* Both 4 x 2 and 2 x 4 pack perfectly, but neither improves area 8. */
    assert(grid_search_bbox(grid, sizes, &bbr) == -1);
    assert(grid->width == 3);
    assert(grid->height == 2);
    bbr.max_area = 9;
    assert(grid_search_bbox(grid, sizes, &bbr) == 2);
    assert(grid->width == 4);
    assert(grid->height == 2);
    grid_free(grid);
}

static void test_grid_search_keeps_success_after_failure(int use_strips)
{
    const Rectangle sizes[] = {
        {.width = 2, .height = 3}, {.width = 2, .height = 3},
        {.width = 2, .height = 1}
    };
    const BBoxRestrictions bbr = {
        .min_width = 2, .max_width = 6,
        .min_height = 3, .max_height = 6, .max_area = 19
    };
    Grid *grid = alloc_grid(4, 0, 0, use_strips);
    assert(grid != NULL);

    /* 6 x 3 and 4 x 4 succeed; later 3 x 5 and 2 x 6 candidates fail. */
    assert(grid_search_bbox(grid, sizes, &bbr) == 4);
    assert(grid->width == 4);
    assert(grid->height == 4);
    grid_free(grid);
}

static void test_grid_search_failure(int use_strips)
{
    const Rectangle sizes[] = {
        {.width = 2, .height = 2}, {.width = 2, .height = 2}
    };
    const BBoxRestrictions bbr = {
        .min_width = 2, .max_width = 3,
        .min_height = 2, .max_height = 3, .max_area = LONG_MAX
    };
    Grid *grid = alloc_grid(3, 0, 0, use_strips);
    assert(grid != NULL);

    assert(grid_search_bbox(grid, sizes, &bbr) == -1);
    assert(grid->width == 3);
    assert(grid->height == 2);
    grid_free(grid);
}

static void test_distant_height_event(void)
{
    const long tall = LONG_MAX / 8;
    Rectangle sizes[] = {
        {.width = 3, .height = 1}, {.width = 2, .height = tall},
        {.width = 2, .height = tall}
    };
    Grid *grid = packing_grid_alloc(4, 3, tall + 1);
    assert(grid);
    grid->exact_events = 0;
    /* A unit-high first piece must not force tiny steps. The other
       two cannot share a row, so nothing changes until 2*tall + 1. */
    long delta;
    assert(grid_try_pack(grid, sizes, LONG_MAX, &delta, NULL) == 0);
    assert(delta == tall);
    grid_free(grid);
}

static void test_height_event_at_long_max(void)
{
    Rectangle sizes[] = {
        {.width = 1, .height = LONG_MAX - 4}, {.width = 1, .height = 4}
    };
    Grid *grid = packing_grid_alloc(3, 1, LONG_MAX - 3);
    long delta;
    assert(grid);
    assert(grid_try_pack(grid, sizes, LONG_MAX, &delta, NULL) == 0);
    assert(delta == 3);
    /* A rise to LONG_MAX + 1 is outside the search range. */
    sizes[1].height = 5;
    assert(grid_try_pack(grid, sizes, LONG_MAX, &delta, NULL) == 0);
    assert(delta == LONG_MAX);
    grid_free(grid);
}

static void test_sampled_height_jump(void)
{
    Rectangle sizes[] = {
        {.width = 2, .height = 3}, {.width = 2, .height = 2},
        {.width = 2, .height = 2}
    };
    const BBoxRestrictions bbr = {
        .min_width = 2, .max_width = 3,
        .min_height = 3, .max_height = 10, .max_area = 15
    };
    Grid *grid = packing_grid_alloc(4, 0, 0);
    assert(grid);
    grid->min_area = 14;
    /* A 3 x 5 box would tie. At width 2, skip heights 5 and 6. */
    Box best = {0, 0, 15};
    long delta = 0;
    assert(try_height(grid, sizes, &bbr, 5, &best, &delta) == 0);
    assert(delta == 2);
    assert(grid_search_sampled(grid, sizes, &bbr, 1, 0) == 7);
    assert(grid->width == 2 && grid->height == 7);
    assert(grid_pack_positions(grid, sizes, 3) == 3);
    grid_free(grid);
}

static void test_skyline(void)
{
    enum { count = 53 };
    Rectangle sizes[count] = {{0}};
    uint32_t seed = 0x15277;
    assert(skyline_pack(NULL, SIZE_MAX, 1, 1, 1) == -1);
    for (int test = 0; test < 128; ++test) {
        long occupied = 0, right = 0, top = 0;
        long width = test % 3 == 0 ? LONG_MAX : 23 + test % 79;
        long height = test % 4 == 0 ? LONG_MAX : 29 + test % 113;
        for (size_t i = 0; i < count; ++i) {
            seed = 1664525u * seed + 1013904223u;
            sizes[i].width = 1 + (seed >> 16) % 17;
            seed = 1664525u * seed + 1013904223u;
            sizes[i].height = 1 + (seed >> 16) % 23;
            sizes[i].index = i;
            sizes[i].x = sizes[i].y = -1;
            occupied += sizes[i].width * sizes[i].height;
        }
        long area = skyline_pack(sizes, count, occupied, width, height);
        assert(area >= occupied || (!area && width != LONG_MAX && height != LONG_MAX));
        for (size_t i = 0; i < count; ++i) {
            Rectangle a = sizes[i];
            assert(a.index == i);
            if (!area) {
                assert(a.x == -1 && a.y == -1);
                continue;
            }
            assert(a.x >= 0 && a.x <= width - a.width);
            assert(a.y >= 0 && a.y <= height - a.height);
            if (right < a.x + a.width)
                right = a.x + a.width;
            if (top < a.y + a.height)
                top = a.y + a.height;
            for (size_t j = 0; j < i; ++j) {
                Rectangle b = sizes[j];
                assert(a.x + a.width <= b.x || b.x + b.width <= a.x ||
                       a.y + a.height <= b.y || b.y + b.height <= a.y);
            }
        }
        assert(right * top == area);
    }

    /* A three-wide strip splits and merges on every row. The same
       step storage has to serve all the rows in both trial and replay. */
    enum { rows = count / 2 };
    for (size_t i = 0; i < 2 * rows; ++i) {
        sizes[i].width = i % 2 ? 1 : 2;
        sizes[i].height = 1;
    }
    assert(skyline_pack(sizes, 2 * rows, 3 * rows, 3, rows) == 3 * rows);
    for (size_t i = 0; i < 2 * rows; ++i) {
        assert(sizes[i].x == (i % 2 ? 2 : 0));
        assert(sizes[i].y == (long)i / 2);
    }

    /* Each piece and the sum fit, but the enclosing area does not. */
    sizes[0].width = LONG_MAX - 2;
    sizes[0].height = sizes[1].width = 1;
    sizes[1].height = 2;
    assert(skyline_pack(sizes, 2, LONG_MAX, LONG_MAX, LONG_MAX) == 0);
}

int main(void)
{
    test_cell_link();
    test_cell_link_cut();
    test_cell_link_cut_overflow();
    printf("CELL LINK: PASSED\n");
    test_jump_matrix();
    test_jump_matrix_copy();
    test_jump_matrix_size_overflow();
    printf("JUMP MATRIX: PASSED\n");
    test_grid();
    test_strip_hole_updates();
    test_strip_allocation_overflow();
    test_strip_storage();
    test_grow_inside_gap();
    test_grid_split();
    test_grid_split_overflow();
    printf("GRID: PASSED\n");
    test_height_events();
    for (int use_strips = 0; use_strips <= 1; ++use_strips) {
        test_grid_search_one_unit_improvement(use_strips);
        test_grid_search_one_unit_improvement_after_failure(use_strips);
        test_grid_search_excludes_equal_area(use_strips);
        test_grid_search_keeps_success_after_failure(use_strips);
        test_grid_search_failure(use_strips);
    }
    test_distant_height_event();
    test_height_event_at_long_max();
    test_sampled_height_jump();
    printf("GRID SEARCH: PASSED\n");
    test_skyline();
    printf("SKYLINE: PASSED\n");
    return 0;
}
#endif
