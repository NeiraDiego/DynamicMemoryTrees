# Dynamic Memory Trees

Experimental C++23 implementation of compact dynamic bit storage. The current
milestone provides a CPU `DynamicBitVector` built from bounded bit segments,
packed size-class cells, 32-bit relative handles, and an AVL index.

Build and test:

```sh
cmake -S . -B build -DDMT_ENABLE_SANITIZERS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Or run `./compilar.sh` to configure and rebuild the library, tests, and the
`prueba` example. Execute it with `./build/prueba`.

Load a parentheses dataset, optionally limiting how many source parentheses are
read. Any still-open parentheses at that limit are closed. The initial display
shows only the root and its second level; enter a node number to expand it, or
`q` to exit. After selecting a node, its opening and closing bit positions are
shown:

```sh
./build/interactive_visualizer wiki 100
```

## PEMB (initial support)

`dmt::DynamicPemb` stores the balanced-parentheses spanning tree `B`, its dual
tree `B*`, and an explicitly supplied interleaving sequence `A`. In `A`, `1`
selects the next bit of `B` and `0` selects the next bit of `B*`; `bit_at(i)`
returns the selected tree bit at global position `i`. Construct it with
`DynamicPemb::from_parentheses(B, B_star, A)`. The implementation validates the
interleaving and exposes counts and opening/closing positions, but does not yet
construct `A` from a graph or provide edge navigation.

`PROJECT_MEMORY.md` records the agreed scope, architectural decisions, and
deferred work for future sessions or model changes.

For balanced-parentheses examples, include `dmt/tree_visualizer.hpp` and call
`dmt::visualize_small_tree(bits)`. It validates the sequence and emits an ASCII
view of the ordinal tree represented by the parentheses.
