# Repository notes

## Build and verify
- C++23/CMake project. From the repo root: `cmake -S . -B build -DDMT_ENABLE_SANITIZERS=ON && cmake --build build && ctest --test-dir build --output-on-failure`.
- `./compilar.sh` only configures and builds; it does **not** run tests. For a focused build/test: `cmake --build build --target dmt_tests && ctest --test-dir build -R '^dmt_tests$' --output-on-failure`.
- All tests live in `tests/dynamic_bitvector_test.cpp` as one `dmt_tests` executable (including a deterministic 20,000-step differential test). They use `assert`, so do not run verification with `NDEBUG` enabled; there is no per-case CTest filter.

## Where changes belong
- `include/dmt/` defines the public library API; `src/` implements it. `src/dynamic_bitvector.cpp` owns both the packed size-class cell lists and the AVL/range-min-max index; `src/pemb.cpp` builds on that bitvector, not a separate tree store.
- `DynamicPemb` requires an explicit interleaving sequence `A` in addition to spanning-tree `B` and dual-tree `B*`: `1` selects the next `B` bit, `0` the next `B*` bit. `A` cannot be inferred from the trees; edge navigation is not implemented. See `PROJECT_MEMORY.md` for detailed descriptions of the data structures, design background, and deferred work; verify current behavior in code.
- `interactive_visualizer.cpp` accepts a path or a dataset name resolved as `data/<name>.par` **relative to the working directory** (e.g. `./build/interactive_visualizer wiki 100` from the repo root). The count limits source parentheses, then the loader closes remaining opens.

## Invariants easy to break
- `DynamicBitVector` segment size `L` is 1–256; segments normally have `L..2L` bits, with a shorter segment allowed when the entire vector fits in one. Cell lists compact by moving their last entry into a freed slot and updating the moved AVL leaf's 32-bit relative handle. Keep CPU back-pointers out of persistent representations.
- AVL range-min-max summaries use `1 = +1`, `0 = -1`; minimum/maximum and minimum occurrence counts use prefixes **after** consuming a bit, excluding the initial zero. Deletion currently rebuilds the partition when a segment becomes underfull; do not assume local `O(log n)` rebalancing.
