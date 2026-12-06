# Tile dimension and simulation-space embedding

Date: 2026-12-06  
Status: Analysis and proposed implementation outline; no implementation is
implied.

Prototype constraint: backward compatibility is neither needed nor desired.
Change the contracts and migrate their in-tree users directly; do not retain
legacy overloads or compatibility adapters.

Scope clarification: Tile uses straight edges and faces, with higher-order
edge and face nodes at their natural, vertex-derived positions. Curved
element geometry, if needed, belongs in other classes. The user identifies
this as an important performance and accuracy feature supported by extensive
tests in earlier Femera versions and graduate work; that historical evidence
is not documented in this repository and is not independently verified here.
Higher-level partition and simulation layers do not exist yet; implementing or
explicitly testing higher-dimensional embedding, partition synchronization,
and global/local numbering maps is deferred.

Tile methods must remain generic across element and tile types and dimensions;
specialization belongs in the concrete tile type, such as Bar1. Coordinate
and geometry outputs are scaled, not dimensionless placeholders. Tile may
also provide higher-order shape functions and gradients for non-geometry
fields, such as displacement, independently of the simpler geometric mapping.

## Recommendation

Remove `part_d` from the structured tile interface, but do not merely delete
the parameter and substitute `get_tile_d()` in the existing code. Make Tile
produce coordinates in its own `tile_d`-dimensional coordinate system and
leave the mapping into simulation space to the mesh/partition construction
layer that knows the embedding. Keep simulation dimension and its geometry
available to the consumers that actually need them.

Likewise, migrate `Bars` first to strictly one-dimensional reference
topology and coordinate data. Migrate other element types individually as
they are brought into conformance with `Elem`; do not force a simultaneous
all-element conversion. This does not remove embedded bars: their physical
coordinates, geometry, and physics belong to the higher-level mesh and
simulation.

There are three different dimensions:

- `elem_d`: reference dimension of an individual element.
- `tile_d`: dimension of the structured layout. Bar1 has `(elem_d, tile_d)
  = (1, 1)`; Bar5 has `(1, 2)`. Ipn1 currently reports `(1, 1)` for its
  virtual tile, despite the underlying Pins having no edges.
- `sims_d` (the existing bulk API's `part_d`): number of physical coordinate
  components in the embedding space. For the proposed regular affine
  embedding, normally `elem_d <= tile_d <= sims_d`.

The distinction is not cosmetic: a two-dimensional Bar5 layout consists of
one-dimensional elements, and a Bar1 layout may lie on an oblique line in
three-dimensional space. See [Bar1.hpp](../../src/femera/grid/tile/Bar1.hpp),
[Bar5.hpp](../../src/femera/grid/tile/Bar5.hpp), and
[Ipn1.ipp](../../src/femera/grid/tile/Ipn1.ipp).

## What the code does today

`Tile` is a stateless CRTP facade; it does **not** have a `part_d` data member.
The explicit parameter appears on the three whole-partition coordinate/mesh
wrappers in [Tile.hpp](../../src/femera/grid/Tile.hpp). The corresponding
implementation exists in [Bar1.ipp](../../src/femera/grid/tile/Bar1.ipp):
it generates three-component temporary coordinates, then copies the first
`part_d` components into packed `[node][part_d]` or `[vertex][part_d]`
output. Connectivity is halo-sorted by element; coordinates retain node
order. These APIs return the halo-element count, including for coordinate-only
calls, and return zero on certain invalid pointers or `part_d > 3`.
The code currently does not reject `part_d == 0`. The return value also
does not independently distinguish all failures from a legitimate zero count.

The coupling extends beyond that explicit argument:

- Bar1's per-node, vertex, and element-coordinate functions always write
  three components per point, using `origin[d] + index * tile_size[d]`.
  Thus `tile_size` is effectively a **physical step vector**, not just a
  one-dimensional tile length. Nonzero y/z steps represent an oblique line.
  The bulk routines still read three-component `tile_size` and non-null
  origins even when `part_d` is one. See
  [Bar1.ipp](../../src/femera/grid/tile/Bar1.ipp) and
  [Bar1.gtst.cpp](../../src/femera/grid/tile/Bar1.gtst.cpp).
- Ipn1 delegates its point-coordinate operations to Bar1 and inherits those
  contracts. It does not currently implement the whole-partition methods.
- Bar5 generates x/y coordinates in the XY plane and a constant z from the
  origin; its coordinate APIs write three components, including their AoS and
  SoA element layouts. It does not implement the whole-partition methods or
  the Bar1 Jacobian shortcut. See
  [Bar5.ipp](../../src/femera/grid/tile/Bar5.ipp) and
  [Bar5.gtst.cpp](../../src/femera/grid/tile/Bar5.gtst.cpp).
- Facade methods forward to shape-specific static methods only when
  instantiated; availability of a wrapper does not mean every shape
  implements it. Preserve this distinction rather than assuming a generic
  whole-mesh implementation already exists.

The in-tree whole-mesh users outside the Bar1 tests are the Bars performance
paths in [Bars.perf.cpp](../../src/femera/grid/elem/Bars.perf.cpp) and
[Bars.perf.hpp](../../src/femera/grid/elem/Bars.perf.hpp). They set `part_d`
equal to `tile_d` and use an axis-aligned 1D Bar1. Coordinate-level Bar1,
Bar5, and Ipn1 tests also exercise the three-component contract. Other
in-tree callers must be inventoried at implementation time. The Bars.perf
code is a candidate proof-of-concept and baseline performance floor, not the
design of the eventual partition/simulation layers. Its current small-sim
mode targets independent single-partition simulations, one per thread, with
the concurrently running working sets fitting in CPU cache. In this mode
simulation-wide and local node numbering are implicitly identical; do not
infer that identity for future multi-partition execution.

## Halo ordering, mesh-free use, and the one-element case

Halo sorting belongs in Tile so that a structured computation can produce
element data on demand without stored mesh coordinates, connectivity, or
Jacobians. `get_halo_sort_elem` currently maps a **halo-sorted iteration
index to a canonical element index**; in Bar1 the sorted sequence for four
elements is `[0,3,1,2]`. `get_tile_node_conn` accepts a canonical index
directly, while `get_part_elem_conn` applies the mapping before producing
halo-first bulk connectivity. Node coordinates remain in node-ID order.
The single-element and element-coordinate operations also accept indices;
their interpretation must be documented and kept consistent with pattern
and geometry evaluation. Do not silently interpret a sorted index as a
canonical one, especially for alternating patterns.

These are **candidate** boundary/halo elements and nodes; the existing
[Tile.hpp](../../src/femera/grid/Tile.hpp) explicitly does not filter
domain boundaries. For now, keep domain-edge candidates unconditionally in
halo-sorted methods. A single-partition simulation does not thereby acquire
inter-partition communication requirements. Later partitioning will need
actual neighbor/boundary information and global/local node and element
maps; none are required for the present change.

In [Bar1.ipp](../../src/femera/grid/tile/Bar1.ipp), both halo count methods
unconditionally return 2. For `N=1` element and valid order `P>=1`, there is
only one distinct candidate halo element (index 0), but two distinct end
nodes (indices 0 and P). The current element count of 2 exceeds the element
count. If a caller iterates both advertised sorted indices, indices 0 and 1
both map to element 0; `get_part_elem_conn` itself only iterates N times but
still returns 2, so the count can cause over-iteration in a consumer.
`Ipn1` delegates these halo functions to Bar1 and inherits the count behavior;
existing halo tests cover N=4, not N=1.

Recommended candidate semantics for nonempty Bar1 partitions are
`halo_elem_n = min(N, 2)` and `halo_node_n = 2`, with a bijection from the
N sorted indices to the N canonical element IDs. For N=1 the sequence is
`[0]`; for N=2 it is `[0,1]`; for N=4 it stays `[0,3,1,2]`. Specify valid
index bounds and test counts and bulk-return values, P1-P3 end-node IDs,
permutation uniqueness, and consistency of Ipn1's delegated behavior.
For N=0, a Bar1 partition is valid and must report **zero elements and zero
nodes**, so higher-level partition management can skip or discard it.
Accordingly it has zero halo elements and halo nodes; there are no valid
element or node indices and no entries to generate. Today Bar1's node count
formula yields one and its halo counts return two. The sort mapping's second
branch subtracts one from a zero element count (`Local_int` defaults to an
unsigned type), so callers must not request such an out-of-range mapping.
Correct the zero counts and audit bulk coordinate/mesh loops so an empty
partition neither generates a phantom node nor writes an element. The caller
checks the counts and skips empty partitions before invoking data accessors;
zero halo count must not be treated as proof of failure.

Retain an explicit canonical/non-halo-sorted access route without requiring a
stored permutation or element arrays. Existing per-element accessors already
provide some canonical-index operations. For now modify existing accessors
only, removing any that become redundant after `part_d` is removed; do not
add new bulk-order or inverse-mapping APIs. If stored element records are
used, connectivity, geometry, and any element-associated data must use the
same order or an explicit mapping.

### Index audit

The current names cannot be assumed to mean a consistent tile index:

| Surface | Current meaning / concern |
| --- | --- |
| Bar1 `calc_tile_*_conn(tile_i, ...)` | `tile_i` indexes an element; one Bar1 element per tile makes the two notions coincide. |
| Bar5 `calc_tile_*_conn(edge_i, ...)` | Despite the facade parameter name `tile_i`, this is a partition-wide **unique bar/edge element index**, not a rectangular tile index; shared horizontal/vertical edges are counted once. |
| Bar1/Bar5 `calc_tile_elem_*_coor(elem_i/edge_i, ...)` | Indexes a canonical bar element. Bar5 derives endpoint coordinates from that edge's connectivity and pattern. |
| Bar1 Jacobian `elem_i` | Used for alternating-pattern parity; it must identify the same canonical element as the coordinates/connectivity. |
| `get_halo_sort_elem` input | A position in halo-first element iteration, not a canonical index or generally a tile index. |

The general index and pattern contract is deferred; preserve and document
these ambiguities rather than redesigning them now.
Bar1's current Jacobian supports reversed/alternating patterns, but its
shown connectivity and element-coordinate implementations do not take a
pattern. Avoid claiming these paths are already consistent or using reversed
Jacobians as evidence that generated connectivity is reversed. Continue
supporting negative tile sizes and reversed connectivity; keep consistency
work tied to concrete affected use cases, without deciding the general index
or pattern API now.

## Implications for `Bars` and `Elem`

`Bars` already declares `elem_d = 1`, but its natural vertex arrays are
stored as two three-component points, `[0,0,0]` and `[1,0,0]`, in
[Bars.hpp](../../src/femera/grid/elem/Bars.hpp). In the proposed strict
reference representation both vertex-major and coordinate-major arrays
contain only `[0,1]`. P1, P2, and P3 natural nodes would respectively be
`[0,1]`, `[0,1,1/2]`, and `[0,1,1/3,2/3]`, in the existing
vertex-first/edge-node order. Shape functions and their gradients already
use `elem_d` reference coordinates; the 1D basis remains valid for an
embedded bar.

Changing the two arrays alone is unsafe. In
[Elem.hpp](../../src/femera/grid/Elem.hpp), the natural-node overload uses
`coor_stride<T>` which falls back to 3 when a topology lacks `sims_d`;
`Bars` has no such member. The supplied-vertex overload explicitly assumes
three input components, and
[Elem.ipp](../../src/femera/grid/Elem.ipp) always writes three output
components. Simply shortening the Bars arrays therefore risks out-of-bounds
reads and leaves padded 3D natural-node output. `get_delt_qual` also uses
the caller's `dims` as its input stride; passing 3 with a two-scalar natural
Bars array would read past it.

Recommend separating these contracts instead of making `Bars` know a
simulation dimension:

- Natural reference coordinates and their node interpolation use exactly
  `elem_d` components, with an explicit reference-coordinate stride/extent.
  Update the shared `Elem` accessors and interpolation path together; account
  for other element descriptors that currently store padded coordinates or
  declare `sims_d`, rather than treating those values as the new reference
  stride. Migrate Bars first, using a clear per-topology reference-stride
  contract while other descriptors are migrated one by one. Keep shared
  `Elem` logic generic; do not accidentally reinterpret unconverted arrays.
- Physical vertex-to-node interpolation and quality calculations for
  arbitrary embedded coordinates are distinct geometry operations. If
  needed, move or expose them at the geometry/mesh layer with an explicit
  physical dimension and buffer layout, rather than losing the existing
  capability to interpolate a 3D bar. Do not equate physical dimension with
  the reference stride, nor apply a single raw-pointer interpretation to both.
- `Elem`'s dimension-aware Jacobian size helpers and the generic
  [elem-jacs.hpp](../../src/fmr/fems/elem-jacs.hpp) routines already accept
  `sims_d` separately from `elem_d`. Those operations remain useful for
  physical geometry; making the reference Bars 1D does not make their
  rectangular results 1D. Review the current `sims_d=3` defaults for a clear
  caller-owned dimension, rather than silently relying on them.

The shared change affects more than Bars tests: for example,
[elem-poly.gtst.cpp](../../src/fmr/fems/elem-poly.gtst.cpp) uses
`get_elem_node_coor` in generic element checks, and
[Elem.gtst.cpp](../../src/femera/grid/Elem.gtst.cpp) tests supplied-coordinate
interpolation for other topologies. Migrate their layouts or preserve their
explicit physical-geometry purpose at the appropriate layer; do not silently
change unrelated shapes' coordinate meaning.

## Proposed boundary and coordinate contract

Tile should own topology, node/vertex numbering, pattern-dependent placement,
tile-coordinate sizes and offsets, connectivity, and candidate halo ordering.
It generates scaled intrinsic coordinates `q` with exactly `tile_d`
components per point, using tile sizes and any intrinsic origin consistently
in every overload. Jacobians, inverse/pseudoinverse where applicable, and
determinant/measure data must likewise include the geometric scale and have
documented layouts suitable for direct element-response use; do not require a
later tile-size multiplication. Intrinsic origin, if retained,
must also have `tile_d` components and must not be confused with a physical
origin. The API should specify input/output extents, strides, units, origin
defaults, ordering, error behavior, and whether writes occur on failure.

In a future design, the higher-level geometry/partition builder would own
`sims_d`, ambient origin `b`, and a mapping from tile coordinates to physical
coordinates. For illustration, a regular affine mapping could be

```
X[a] = b[a] + sum_i A[a,i] * q[i]
           a = 0..sims_d-1, i = 0..tile_d-1
```

`A` is a `sims_d x tile_d` matrix, not necessarily a rotation. Since `q` is
already scaled, a future mapping must define any *additional* transform
without applying tile scale twice, and specify invalid/degenerate map and
orientation policy. This is a future illustrative boundary, not a
requirement to build a mapping object or test embedded coordinates now.

For example, reproduce current Bar1 `origin=(1,-2,4)`,
`tile_size=(6,3,-3)`, order P, with `L=sqrt(54)`, `q=n*L/P`,
`b=origin`, and the one-column `A=(6,3,-3)^T/L`. This works even if the
old x component is zero, provided the step vector is nonzero. For Bar5, use
`q=(x_index*size_x,y_index*size_y)`, `b=(origin_x,origin_y,origin_z)`, and
columns `(1,0,0)^T`, `(0,1,0)^T`; an affine basis can additionally place
that plane obliquely in 3D. These examples explain the separation of concerns;
they are not current implementation or test requirements. Tile must not
generate curved element edges or faces; other classes would be needed for
curved geometry.

For equal dimensions and axis-aligned layouts, a caller can use the identity
map (with scale/origin assigned consistently), avoiding extra storage or a
per-node matrix multiply. Prefer a specialized/fused generation path or
single setup-time transformation where profiling justifies it; do not make a
runtime embedding dispatch part of element hot loops by default.

## Consequences and risks

1. **API and buffer break.** Existing single-point calls write 3 scalars and
   element calls use `2 x 3` AoS/SoA layouts; an intrinsic replacement writes
   `tile_d` and `2 x tile_d`. Existing code that allocates, indexes, or reads
   three scalars will change behavior even though no `part_d` was passed.
   Bulk arrays change from `[point][part_d]` to `[point][tile_d]`. Treat this
   as an intentional source and behavioral migration, not a signature-only
   refactor. Replace the old interfaces directly; do not add compatibility
   overloads or adapters.
2. **Numbering is not embedding.** Keep Bar1 halo-sorted element connectivity
   and unsorted node coordinates; do not reorder the coordinates while
   transforming them. Preserve Bar5's unique-edge numbering, P2 refined-grid
   numbering, higher-order edge-node interpolation, and `TilePattern`
   offsets/variants. Periodic connectivity identifies nodes but does not
   itself define a periodic physical embedding or higher-order periodic IDs.
   Future partition origins and pattern offsets must be coordinated so
   adjacent partitions agree on shared physical coordinates; defer that
   coordination and its tests until partitioning exists.
3. **Geometry is not merely coordinate padding.** For element reference
   coordinate `xi`, the physical Jacobian is
   `J_X = (dX/dq) (dq/dxi)`, with shape `sims_d x elem_d`. Existing
   [elem-jacs.hpp](../../src/fmr/fems/elem-jacs.hpp) routines already accept
   those two dimensions and explicitly document AoS/SoA layouts.
   For rectangular full-rank `J_X`, a physical integration measure is
   `sqrt(det(J_X^T J_X))`; the pseudoinverse is
   `(J_X^T J_X)^-1 J_X^T`. For square mappings, retain the established
   signed determinant/orientation convention where required. A nonnegative
   metric measure is not a drop-in replacement for a signed determinant.
4. **Do not advertise the existing Bar1 shortcut as embedded geometry.**
   `get_elem_jacs_invt_dets` in
   [Tile.hpp](../../src/femera/grid/Tile.hpp) and
   [Bar1.ipp](../../src/femera/grid/tile/Bar1.ipp) returns `[1/J, J]`
   from `tile_size[0]`, including a sign for reversed patterns. It is an
   intrinsic 1D result, not a physical pseudoinverse and length for a bar
   with nonzero y/z components. Label and restrict it to scaled intrinsic or
   compatible 1D use; future composition belongs in a higher-level
   producer. Bar5 elements have different directions and lengths, so a
   single Bar1 scalar cannot describe them. Keep record layouts and measure
   semantics explicit to every consumer. Bar5 already has 1D elements in a
   2D **tile**: its eventual intrinsic element Jacobian is rectangular even
   before any higher-dimensional simulation embedding. Specify the
   tile-space inverse/pseudoinverse and measure contract when that existing
   capability is implemented; do not claim Bar5 implements it today.
5. **The Bars performance prototype is not an embedded solver.** The helper
   gathers coordinates using `part_d` and computes a rectangular
   Jacobian, but then calls a 1x1 inverse/determinant routine and has a TODO
   for the pseudoinverse. Its performance paths also derive physics DOFs and
   geometry allocation from 1D assumptions. Removing Tile's `part_d` alone
   does not enable embedded truss analysis or shared mixed-dimensional
   assembly. See [Bars.perf.hpp](../../src/femera/grid/elem/Bars.perf.hpp).
   This is not a request to expand or certify the prototype as a general
   solver. `Free` already takes simulation dimension explicitly for geometric
   record sizing, but copies opaque records rather than computing them; see
   [Free.hpp](../../src/femera/grid/Free.hpp).
6. **Straight-sided geometry is a Tile invariant.** Natural higher-order
   nodes are derived from vertices, rather than independently curved
   positions. For Bars, Tris, and Tets, natural-node geometry is affine and
   one geometric record per element can be reused across integration points;
   this does not remove higher-order solution nodes, basis data, or
   quadrature. Do not generalize constant Jacobians to all straight-sided
   non-simplex elements: e.g., a general non-parallelogram Quad can have a
   point-dependent mapping. Straight faces also need not mean that a single
   global affine embedding suffices for arbitrary geometry. Curved-edge or
   curved-face implementations belong outside these Tile classes. Built-in
   geometry calculations use vertex nodes; externally supplied edge/face
   node coordinates are ignored for geometry. Straight-sided validity and
   valid vertices are documented preconditions, not runtime enforcement.
   Vertex-only input does not itself prove a face is planar or nondegenerate;
   those invalid inputs are assumed not to occur, not checked by Tile.
7. **Caller preconditions and pointer contracts.** Callers sanity-check
   counts, indices, dimensions, integer sizes and buffer validity before
   calling; empty partitions are skipped. Existing raw-pointer APIs cannot
   infer capacity. The current bulk methods return a halo count, not a pointer
   or an unambiguous error status. Retain `constexpr`/`noexcept` properties
   where appropriate, but do not claim a forwarding wrapper is `noexcept`
   if it calls a potentially throwing `Elem` method.

   The user's pointer observation is mostly correct for Tile: its active
   public pointer-returning accessors are `get_bars_vert_conn`,
   `get_tris_vert_conn`, and `get_quad_vert_conn`, which return static
   topology connectivity (some may be null for absent entities). Other Tile
   accessors take caller-owned pointers and return `bool`, a count, or `void`.
   In `Elem`, however, `get_elem_vert_coor` and `get_elem_coor_vert` also
   return pointers to static natural vertex-coordinate arrays, in addition
   to its connectivity pointer accessors. See
   [Tile.hpp](../../src/femera/grid/Tile.hpp) and
   [Elem.hpp](../../src/femera/grid/Elem.hpp). Pointer *arguments* still need
   valid lifetimes and buffer extents even when a method does not return one.

## Generic facade, optimization, and field functions

The shared `Tile<T, P, F>` methods should use generic template metadata and
dispatch to `T` where behavior is tile-specific; do not introduce Bar1-only,
shape-only, or dimension-specific branches into the facade. Concrete tile
implementations own their appropriate formulas and layouts. Keep dimensions
and counts compile-time visible where feasible so optimized Bars.perf builds
can unroll fixed-size loops and simplify 1D operations. Treat unrolling as a
compiler expectation to verify with the actual build options, generated code
and/or representative measurements, not as a guaranteed outcome. Do not
duplicate generic methods or introduce runtime type dispatch solely for
unrolling.

`Tile` can expose geometry and higher-order basis operations without
confusing them. Currently [Tile.ipp](../../src/femera/grid/Tile.ipp)
`get_elem_shpf`/`get_elem_shpg` copy caller-supplied records; they do not
calculate basis values or gradients. Replace the Tile shape-accessor contract
with generic forwarding to [Elem.hpp](../../src/femera/grid/Elem.hpp) for
direct calculation. This is an implementation plan, not a claim that it
already works. Resolve the underlying element type via concrete tile metadata
or equivalent compile-time association, not facade branches: both Bar1 and
Bar5 describe Bars, while shapes with no implemented basis need their
existing unsupported behavior made explicit. Inspect precision/type parameters
and `Elem`'s error contract rather than assuming every template instantiation
has a matching basis. Migrate the Tile copy tests and any affected users;
`Free` has its own record-copy API and need not change solely because Tile
switches to computation.

Initial shape layout is AoS for both input and gradient output, with reference
dimension `elem_d` (not `tile_d` or `sims_d`):

- points: `[point][reference coordinate]`, index `ip*elem_d+d`;
- values: `[point][node]`, index `ip*node_n+n`;
- gradients: `[point][node][reference coordinate]`, index
  `(ip*node_n+n)*elem_d+d`.

Thus `x1,y1,z1,x2,y2,z2,...` is illustrative for three reference
coordinates; a 1D Bar input has only one scalar per point. These are
reference gradients; a response needing physical gradients must apply the
appropriate geometric transform. `Elem` currently documents AoS points and
both `[point][node][direction]` and `[point][direction][node]` gradient
outputs. Match forwarding to the actual documented/tested output layout,
not just a name; test it against an independent multidimensional example.
The user wants all four input/output AoS/SoA combinations for later
performance comparison, but **only AoS input and AoS gradient output now**.
Reserve a coherent future interface without implementing or silently
transposing the other three combinations in this phase. Bar's single
reference direction makes AoS and SoA gradients indistinguishable, so a
multidimensional `Elem` test is necessary to validate the forwarding/layout
contract when a suitable Tile topology is available.

## Implementation outline

1. Inventory in-tree users and tests of the bulk, single-point, element
   AoS/SoA, Jacobian, reference-coordinate, and supplied-vertex APIs. Note
   the current `tile_i` versus `elem_i` and canonical-versus-sorted
   ambiguities without resolving the general index/pattern contract. Identify
   existing accessors made redundant by removing `part_d`. Specify scaled
   intrinsic units, origin ownership and caller preconditions. The higher-level owner does not
   yet exist: keep the boundary clear without constructing it now. No
   backward-compatibility layer is needed.
2. Add focused tests for intrinsic layouts and straight-sided geometry
   before changing signatures. Cover Bar1 and Ipn1 in 1D and Bar5 in 2D,
   including nonzero intrinsic origins, P1-P3, patterns, point coordinates,
   and AoS/SoA element layouts. Add 1D Bars natural
   vertex/node tests for P1-P3, including exact-sized buffers with canaries
   for over-writes and memory instrumentation for out-of-bounds reads. Add
   N=0, N=1, N=2 and larger halo tests for counts, endpoint
   nodes and sorted-index bijection; verify zero counts lead the caller to
   skip data access for an empty partition. Check existing valid canonical and sorted access against
   the mapping, without expanding the deferred index/pattern redesign.
3. Convert the Tile facade and implemented Bar1/Bar5/Ipn1 coordinate routines
   together to scaled intrinsic `tile_d` output, including temporary arrays
   and both element layouts. Remove `part_d` from the Bar1 bulk interfaces
   and their declarations; modify existing accessors and remove those made
   redundant, without new order-selection APIs. Preserve negative sizes,
   reversed connectivity, mesh-free access and static compile-time behavior;
   note the existing index/pattern ambiguity for later. Correct empty-partition
   counts, the one-element halo count, and directly dependent
   returns. Keep the facade generic and specialization in concrete types.
   Do not claim bulk or halo support for shapes that have not implemented it.
4. Make Bars natural reference arrays strictly 1D and update generic `Elem`
   natural coordinate stride and node interpolation coherently, with an
   explicit representation for not-yet-migrated element types. Migrate
   other types separately later. Separate any needed
   physical-coordinate interpolation and quality operations from the
   reference contract. Update Bars and generic `Elem`/polynomial tests and
   call sites, without unintentionally changing other element topologies.
5. Update the two Bars performance call sites and their allocations/indexing
   to the new 1D interface; preserve their purpose as candidate single-partition
   proof-of-concept and baseline floor. Migrate additional in-tree callers
   and directly related documentation. Do not add a simulation/partition
   framework, global/local maps, synchronization, or embedding adapter.
6. Replace Tile shape-record copying with direct generic forwarding to `Elem`
   for AoS points, AoS reference gradients and point-major values. Cover
   Bar1 and Bar5 where the underlying Bars basis is available, P1-P3 and
   multiple input points; check actual values and ordering. Exercise a
   multidimensional reference basis/layout through an available appropriate
   Tile or test fixture as well as `Elem`, so 1D cannot mask a transpose.
   Leave the three other AoS/SoA combinations for later performance tests.
   Migrate Tile shape-copy tests; retain `Free` copy behavior independently.
   Keep quality tests in `Elem`, without exposing them via Tile.
7. Clearly label scaled intrinsic Tile Jacobian fast paths and record
   semantics; verify direct response use with no extra scale multiplication.
   Distinguish Bar5's intrinsic rectangular geometry from future embedding;
   do not present intrinsic geometry as embedded physical geometry. Defer
   embedded physical Jacobian, measure, pseudoinverse, DOF and assembly work
   to the future higher-level layer. Preserve the simplex constant-record
   opportunity and quadrature distinctions without assuming it for all
   topologies.
8. Run focused `GridTileBar1`, `GridTileBar5`, `GridTileIpn1`, `GridElemBars`,
   shared Elem and polynomial tests, relevant Jacobian/Free tests, and compile
   the affected Bars performance translation units using the existing project
   build. Verify intrinsic coordinates/connectivity, natural nodes, exact
   output extents, default-origin behavior, negative-size and reversed
   connectivity support, halo ordering and mesh-free operation without stored
   partition-wide coordinate, connectivity or Jacobian arrays. Check simplex
   geometric-record reuse independently of quadrature count and do not assume
   non-simplex Jacobians are constant. Compare representative 1D performance
   against the existing prototype baseline; record build, workload and
   working-set conditions, and inspect compiler optimization where useful.
   Higher-dimensional embedding, shared partition boundaries, physical
   rectangular Jacobians and mixed-dimensional assembly are future tests,
   not acceptance gates for this change.

## Deferred follow-up

- **Index and pattern contracts:** defer the general per-tile versus
  per-element and canonical versus halo-sorted contract; record the
  ambiguities above. Reversed connectivity remains supported; quality tests
  stay in `Elem`, not Tile.
- **Shape data:** add the other three combinations of AoS/SoA point input
  and gradient output when needed for performance testing, with explicit
  layout/stride contracts.
- **Future decisions, not blockers:** evaluate actual communicating-boundary
  selection versus unconditional candidates for implementation/user
  complexity and performance. Determine the future owner of embedding and
  validation, its transforms and layouts, step by step as those layers are
  implemented.
