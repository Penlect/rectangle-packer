PYTHON ?= python3
CC ?= gcc
CFLAGS ?= -Wall -Wextra -std=c99 -pedantic -Wmissing-prototypes -Wstrict-prototypes \
	-Wold-style-definition -O3
CPPFLAGS ?= -I include/
VERSION = $(shell sed -n -E 's/^__version__ = "([^"]+)"/\1/p' rpack/__init__.py)
ifndef BENCHMARK_RUN_DIR
BENCHMARK_RUN_DIR := artifacts/$(VERSION)/benchmark-$(shell date -u +%Y%m%dT%H%M%S%N)
endif
BENCHMARK_PLOT_DIR ?= $(BENCHMARK_RUN_DIR)/plots
BENCHMARK_DOC_DATA_DIR ?= doc/_static/benchmark-data/$(notdir $(BENCHMARK_RUN_DIR))
BENCHMARK_WORKERS ?= 1

all: build

# Both builds may generate rpack/_core.c. Keep them sequential under make -j.
.NOTPARALLEL: build
build: extension sdist

# Let setuptools check the current interpreter's extension and its sources.
extension:
	$(PYTHON) setup.py build_ext --inplace

sdist:
	$(PYTHON) -m build --sdist --no-isolation --outdir dist
	test -f dist/rectangle_packer-$(VERSION).tar.gz

# Generate cython annotations
rpack/_core.html: rpack/_core.pyx rpack/_core.pxd
	$(PYTHON) -m cython -a -3 rpack/_core.pyx

# Build program to run C-level test cases
test/c_tests: src/rpackcore.c src/skyline.c include/rpackcore.h
	$(CC) $(CFLAGS) $(CPPFLAGS) src/rpackcore.c src/skyline.c -o test/c_tests

# Run Python and C-level test cases
test-native: test/c_tests
	./test/c_tests

test: extension test-native
	$(PYTHON) -W default -u -m unittest discover -v -s test/

# Run benchmark and create plots
benchmark:
	$(PYTHON) -m benchmark run --profile full --workers $(BENCHMARK_WORKERS) --output-dir "$(BENCHMARK_RUN_DIR)"
	$(PYTHON) -m benchmark plot --input-dir "$(BENCHMARK_RUN_DIR)" --output-dir "$(BENCHMARK_PLOT_DIR)"

benchmark-smoke:
	$(PYTHON) -m benchmark run --profile smoke --workers $(BENCHMARK_WORKERS) --output-dir "$(BENCHMARK_RUN_DIR)"
	$(PYTHON) -m benchmark plot --input-dir "$(BENCHMARK_RUN_DIR)" --output-dir "$(BENCHMARK_PLOT_DIR)"

benchmark-publish-doc-assets:
	test -f "$(BENCHMARK_PLOT_DIR)/benchmark_summary.json"
	$(PYTHON) -m benchmark publish \
		--input-dir "$(BENCHMARK_RUN_DIR)" \
		--plot-dir "$(BENCHMARK_PLOT_DIR)" \
		--output-dir "$(BENCHMARK_DOC_DATA_DIR)"

# Build sphinx documentation: HTML
doc: extension
	$(MAKE) -C doc html

# Keep benchmark runs, which may contain the only copy of timing data.
clean:
	rm -rf doc/_build dist build *.egg-info .eggs
	rm -f rpack/*.so rpack/_core.c rpack/_core.html test/c_tests
	rm -rf __pycache__ */__pycache__

.PHONY: all build extension sdist test test-native benchmark benchmark-smoke benchmark-publish-doc-assets doc clean
