

cdef extern from "rpackcore.h":

    enum:
        GRID_SEARCH_NO_MEMORY

    ctypedef struct Rectangle:
        long width
        long height
        long x
        long y
        size_t index
        long area
        bint wide
        bint rotated

    ctypedef struct BBoxRestrictions:
        long min_width
        long max_width
        long min_height
        long max_height
        long max_area

    ctypedef struct CGrid "Grid":
        size_t size
        long width
        long height

        int exact_events
        long min_area

    cdef:
        long skyline_pack(Rectangle *sizes, size_t count, long occupied,
                          long max_width, long max_height) nogil
        int join_tiles(Rectangle *sizes, size_t count, long width, long height) nogil
        CGrid *packing_grid_alloc(size_t size, long width, long height) nogil
        void grid_free(CGrid *grid) nogil
        size_t grid_pack_positions(CGrid *grid, Rectangle *sizes, size_t count) nogil
        long grid_search_bbox(CGrid *grid, const Rectangle *sizes,
                              const BBoxRestrictions *bbr) nogil
        long grid_search_sampled(CGrid *grid, const Rectangle *sizes,
                                 const BBoxRestrictions *bbr, int by_width,
                                 long slack) nogil
