# Initial Femera data-handling implementation plan

## Goal and scope

Implement a small, usable data path in the current code, starting with an
internal structured mesh source and a consumer-visible mesh result. This is a
prototype: change existing APIs and call sites as needed; do not carry forward
v0.2 APIs, file formats, or compatibility layers. Keep existing logging
functional during the transition.

The first milestone is **one generated, homogeneous, non-periodic Bar1
partition**, requested explicitly through `data::File`, with no Gmsh, CGNS,
MPI partition exchange, input file, material, boundary condition, or solver
required. Support P1, P2, and P3 and embedding dimensions 1-3. The result
must be usable without relying on the unfinished `task::Part` or `grid::FEms`
implementations. A real solver integration is a later milestone, not a
prerequisite or an implied outcome.

## Evidence and lessons

- The old [Data interface](../femera-v0.2/src/Data.hpp) combines file
  discovery, scan, hierarchical IDs, typed caches, and dispatch. Its
  [implementation](../femera-v0.2/src/Data.cpp) scans to associate data IDs
  with providers and consults a cache before reading. The
  [Gmsh driver](../femera-v0.2/src/Data/Dmsh.cpp) illustrates source-specific
  metadata and registration, while [CGNS](../femera-v0.2/src/Data/Dcgn.hpp)
  illustrates file state, concurrency, and source-specific hierarchy.
  Keep the separation between discovery, source-specific conversion, and
  data access; do not copy the shared mutable maps, ambiguous multiple-provider
  behavior, string-ID encoding, or virtual hierarchy without a demonstrated
  need. [Fake](../femera-v0.2/src/Data/Fake.cpp) primarily supplies defaults,
  not a working analogue of the proposed mesh generator.
- Current [Data](../../src/femera/Data.hpp) supplies CRTP lifecycle and task
  lookup, not a functioning typed data API. [File](../../src/femera/data/File.cpp)
  creates child handlers and currently routes text output only to Logs.
  [data::Tile](../../src/femera/data/Tile.ipp) sets its init flag false and
  is therefore removed by `Work::init_list`; it generates nothing.
  [Jobs](../../src/femera/task/Jobs.cpp) establishes the core pointers before
  initializing child tasks. Preserve that initialization ordering.
- [grid::tile::Tile](../../src/femera/grid/Tile.hpp) is a compile-time
  numerical helper, not a data provider. Its Bar1 implementation can produce
  whole-partition connectivity and coordinates. Existing
  [Bar1 tests](../../src/femera/grid/tile/Bar1.gtst.cpp) show halo-first
  element ordering, node-major coordinates, and P1-P3 connectivity.
  `get_part_mesh` returns a *candidate halo-element count*, not success or a
  byte count. The current [Bar1 implementation](../../src/femera/grid/tile/Bar1.ipp)
  returns two candidates even for a one-element partition; its zero return can
  also mean invalid pointers/dimensions. Validate before invoking it; do not
  interpret the count as a boolean or as actual inter-partition sharing.
- [Bank](../../src/femera/data/Bank.hpp), [Vals](../../src/femera/data/Vals.hpp),
  and [Bulk](../../src/femera/data/Bulk.hpp) are storage prototypes, not yet
  an appropriate public mesh contract. `Vals::get` can convert and replace
  backing storage, invalidating pointers; its interface does not expose a
  checked mesh-sized view. Its maps are not a concurrency protocol. Avoid
  making the first mesh path depend on this storage or inventing a cache now.
- [Free](../../src/femera/grid/Free.hpp) describes access to caller-owned
  arrays for a homogeneous partition; current support is Bars P1-P3.
  Existing [Bars performance code](../../src/femera/grid/elem/Bars.perf.hpp)
  uses a single tile type and integration-point count per partition. Keep
  element type/order and eventual quadrature count uniform per partition; do
  not add per-element dispatch. Natural-node simplex geometry is affine;
  when geometry records are introduced, keep one per simplex element rather
  than one per quadrature point.

## Proposed first contract

Define small, strongly typed C++14 request and result structures in the
existing data module, with names finalized during implementation. For example,
`TileRequest` specifies Bar1, polynomial order, element count, embedding
dimension, three-component origin and tile displacement; `PartitionMesh` owns
its metadata and `std::vector<fmr::Local_int>` connectivity and
`std::vector<fmr::Geom_float>` coordinates. `File` exposes a typed operation
such as `generate_tile(request, output)` and forwards it to its initialized
`data::Tile` child. Do not route a generated source through a filename or the
log `send` method. Keep the concrete generator separate from the facade, so a
future file-backed source can return the same representation.

For this milestone define the following, rather than leaving layouts implicit:

1. One partition, one Bars element type, one order P in {1,2,3}, element
   topological dimension 1, and embedding dimension `d` in {1,2,3}. The
   request uses `N >= 2` elements: reject zero and one initially because the
   existing two-candidate halo contract is not valid for a single element.
   Revisit `N=1` only with a corrected and separately tested grid helper.
2. `node_count = N * P + 1`, `element_count = N`, and
   `nodes_per_element = P + 1`. Connectivity is zero-based
   `[halo-sorted element][element-local node]`; local vertices precede
   edge-interior nodes. Coordinate storage is `[node][embedding dimension]`
   and nodes remain in natural unsorted order. Origin and displacement have
   three entries; only the first `d` entries define the output geometry.
3. Use default/canonical, non-periodic Bar1 generation only. Reject unsupported
   types, orders, patterns, and periodic options instead of silently choosing a
   different mesh. Require finite active coordinates and a finite nonzero
   displacement vector in the active dimensions. Check all counts, products,
   index conversions, and vector maximum sizes before allocation or calls into
   the grid helpers; never rely on wrapped `Local_int` arithmetic.
4. Report the returned halo count explicitly as **candidate boundary
   elements**, currently 2 for the admitted Bar1 sizes. It is not a count of
   MPI neighbors, ghost nodes, or confirmed shared elements. Do not invent
   global node IDs, ownership, or communication maps for a single partition.
5. The caller owns the returned vectors, independent of provider lifetime and
   of other requests. Generate into a temporary result and publish only after
   validation and generation succeed; a failed request leaves the previous
   output unchanged. Report unsupported input, unavailable provider, overflow,
   and allocation/generation failures explicitly using the project's error
   conventions. Do not mark an allocating API `noexcept` unless it actually
   catches and translates allocation failures. State error behavior in the
   public declaration.

An API shaped like the above is a design target, not a claim that the types
already exist. The first implementation need not add a generic registry,
hierarchical IDs, data-item maps, cache, source autodetection, or runtime
plugin ABI.

## Implementation sequence

### 1. Establish lifecycle and safe access

- Add focused tests for the existing File/Logs behavior before changing
  dispatch. Review how `Work::init_list` initializes/removes children and
  `Data::exit` tears them down. In particular,
  [Work::init_list](../../src/femera/Work.cpp) currently removes a child on a
  positive error but does not propagate that positive status in `err`; do not
  assume parent success proves Tile initialized. Ensure the new public
  operation reports a missing/uninitialized provider. If lifecycle error
  propagation is changed, constrain it to the necessary path and test the
  resulting Jobs/Logs startup and teardown.
- Make `data::Tile::task_init` mark an actually available provider initialized;
  keep its initialization independent of external formats. Use `Task_type::Tile`
  and a type-safe lookup/cast from `Work*`, checking both identity and
  initialization. Current `Data<File>::get_task` casts children to `File*`
  even though they can be different concrete classes: do not dereference or
  build new dispatch on that invalid downcast. Adjust lookup and directly
  dependent call sites as necessary; do not conflate CRTP with runtime
  polymorphism. Keep existing logging routing usable.

### 2. Implement the internal Bar1 provider and facade

- Add the request/result types and explicit contract above. Implement
  `data::Tile` as a stateless per-call generator and make `File` forward to it.
  Dispatch once on P to `grid::tile::Tile<grid::tile::Bar1, P>`; get element
  and node counts and use `get_part_mesh` to fill pre-sized buffers. Pass
  dimension arrays with the required three entries. Check the returned
  candidate count against the expected range, but do not use it as an error
  flag. The whole-mesh overload has no pattern argument: do not claim support
  for alternate orientation based on per-tile overloads.
- Validate the checked count formulas *before* invoking the helpers, which
  themselves use `Local_int` arithmetic and assume caller-provided buffers.
  Translate grid failures or inconsistent results to explicit errors; do not
  publish a partial mesh. Keep allocation/ownership outside `Vals` initially.
- Keep calls reentrant by giving each request its own output and scratch data,
  with no shared mutable generator state. Concurrent callers may use distinct
  outputs only after `File` initialization has completed and before teardown;
  concurrent mutation of the task tree or the same output is not supported.
  No new thread-local Bank policy or MPI communication is implied.

### 3. Verify the vertical slice

Extend [data::Tile tests](../../src/femera/data/Tile.gtst.cpp) beyond the
trivial test and add facade tests in
[File tests](../../src/femera/data/File.gtst.cpp):

- Through initialized `Jobs -> File -> Tile`, assert Tile remains registered
  and an actual mesh can be requested; separately verify missing or
  uninitialized provider is an explicit failure, and normal teardown succeeds.
  Retain the existing log and verbosity tests.
- For N=4, P=2, d=1, origin 1 and displacement 2, assert counts 4 and 9,
  candidate count 2, coordinates `[1,2,3,4,5,6,7,8,9]`, and exact connectivity
  `[0,2,1, 6,8,7, 2,4,3, 4,6,5]` (element order 0,3,1,2).
  Check all indices are in range and every node coordinate follows
  `origin + node_index * displacement / P`.
- Cover P1 and P3, nonzero 3D origin/displacement, and N=2. Check exact
  vector sizes and node-major packing; compare results to independent expected
  values as well as existing grid helper tests. Request twice with different
  inputs and verify the first owned result remains unchanged.
- Reject N=0 and N=1, unsupported order/dimension/type, zero or non-finite
  active displacement, and representational overflow before allocation. Verify
  failure is observable and leaves an existing output unchanged. Include the
  absent-provider case rather than only testing the happy path.
- Exercise independent outputs concurrently if OpenMP is enabled, after
  lifecycle setup, with no shared result mutation. This tests the promised
  reentrancy, not MPI partitioning or concurrent shutdown.

Use the existing Makefile and GoogleTest infrastructure. With GoogleTest
enabled and external formats disabled, build and run the focused
`build/<CPUMODEL>/femera/data/{Tile,File}.gtst.out` and
`build/<CPUMODEL>/femera/grid/tile/Bar1.gtst.out` targets individually,
substituting the configured `CPUMODEL` and explicit filenames. The
[Makefile](../../Makefile) generates these targets from `*.gtst.cpp`;
when GoogleTest is disabled it creates a not-tested output, which is **not**
a passing test. Check actual test output and exit status. Use
[examples/config.mindeps](../../examples/config.mindeps) as a starting point,
but inspect effective local overrides and existing dependencies; do not rely
on the potentially stale `build/femera.flags`. Escalate to the relevant
Jobs/Logs tests or broader `mini` target if lifecycle/dispatch changes demand
it. Do not enable Gmsh/CGNS just to test the generator.

**Milestone exit:** the focused tests execute and pass without external mesh
libraries, the typed API produces the documented result through File, errors
are observable, and existing logging startup/send/exit still works.

## Subsequent milestones

1. **Consumer integration:** decide which task owns each partition and its
   arrays; make `Part`/`FEms` consume the result, with a small end-to-end
   numerical or mesh-consistency test. Decide whether callers move the result
   or request a checked non-owning view. Define invalidation and ownership
   explicitly before adding Bank/Vals integration. Add BCs/material data only
   with an actual consuming use case.
2. **More tiles and partitions:** inventory which grid tile/order combinations
   really implement whole-mesh operations; introduce only tested ones.
   Specify local/global numbering, distinct candidate versus actual halos,
   ownership, offsets across partitions, orientation, and uneven partition
   sizes before distributed support. Preserve homogeneous partitions and
   consistent quadrature per partition.
3. **File-backed providers:** once dependencies are available, introduce
   explicit source selection, source lifetime/open-close and metadata
   discovery, then translate one format into the same validated partition
   contract. Map external node IDs and element-local ordering explicitly;
   reject unsupported or mixed types rather than silently misinterpreting
   them. Test disabled-provider errors and small real fixtures separately.
   Import only v0.2 concepts proven useful, not its API or on-disk conventions.
4. **Storage and output:** add indexed retrieval, caching, mutation, and
   serialization only for demonstrated consumers. Define key uniqueness,
   provider conflicts, type/shape checks, ownership, cache invalidation,
   thread/MPI synchronization, and error semantics first. If using Vals/Bulk,
   address conversion, bounds, allocation, and pointer lifetime explicitly.

## Decisions to revisit at those milestones

Whether to use explicit source handles and a discovery hierarchy, whether a
single API should serve mesh metadata and field arrays, and how to select
between multiple sources should be decided with a concrete file-backed
consumer. Parallel file access, material/BC semantics, full plugin dispatch,
and serialization formats remain deliberately unspecified. This avoids
locking a prototype to untested requirements while leaving the first mesh
contract concrete enough to implement and test.
