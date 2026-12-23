# Femera data handling

This is a working requirements document for Femera's early data-handling
prototype. It describes current code separately from intended roles and open
decisions; it is not an implementation plan. Existing and older prototype APIs
are not compatibility requirements.

Data handling is intended to connect Femera's consumers to data from stored
files, procedural generators, and memory, as well as to output destinations.
These sources and destinations include simulation data and logging, not just
meshes. File readers and procedural generators normally populate `Bank`/`Vals`
arrays for consumers to access. Scalars currently may live in other Femera
objects; their eventual management is deferred.

Initial development should focus on array handling and defer a general scalar
data-handling interface. This does not decide the eventual representation of
scalars or require moving existing scalars into managed storage now.

## Data identification and metadata

The current definitions in [`fmr.hpp`](../../src/fmr/fmr.hpp) include:

- `File_name_t`, `Data_name_t`, and `Vals_name_t`: string aliases for file
  names, data names, and value names. `Data_name_t` can refer to a file or
  another data collection, not necessarily a filesystem path.
- `Vals_type`: categories of value representation, including integer and
  floating-point categories and strings.
- `Data_item`: identifiers for built-in data items. The corresponding
  `vals_type`, `vals_name`, and `vals_info` arrays are indexed by the
  underlying enum value. Definitions are generated from
  [`data-type.csv`](../../data/src/data-type.csv).

`Data_item` integer values are internal Femera/Pymera identifiers, not a
stable external representation. The `end` enumerator marks the end of built-in
items. The intended extension model has two consecutive ranges after the
built-ins: one for contributed modules compiled with Femera, followed by an
open-ended range for plugins and other runtime-defined items. Range boundaries
are established at compile time. Registration and lookup for these extensions
are not yet specified or implemented. Extended items should provide the same
basic value type, name, and descriptive information as built-in items; this is
sufficient for now. Runtime identifier assignment and duplicate handling can
be deferred until performance testing helps establish the need. An accessor
must not index the built-in arrays with an arbitrary extended identifier.

The comment in `fmr.hpp` describes identifying an item using a collection
name, a value type or name, and an index such as a partition or thread ID.
Array identity must be unique at the level where the array is used:

- The global registry supplies a base name, a default numeric storage
  category, and interpretation or meaning. A data ID contains the base name
  to retain that association, typically with context prepended; the concrete
  encoding is open. The caller is responsible for managing deviations from
  the default category.
- The same base name can have different meanings, although this should be
  avoided where possible to reduce confusion. Context or another
  disambiguation mechanism must allow the intended registry metadata to be
  identified; the mechanism remains open.
- Providers can supply global element and node data, whose names need to
  identify them at the global level.
- Femera can renumber those elements and nodes into one or more local
  partitions. Local arrays need distinct identities, potentially by including
  a partition number alongside the global naming information.
- Arrays associated with partitions always have a partition index, including
  when the simulation has only one partition. This supports a generic
  partition loop without a special case for one partition.
- The scope and mapping of local versus global partition identifiers are
  deferred. In the initial example, corresponding local and global node,
  element, and partition IDs are identical within each simulation. Support
  this special case without global/local mapping overhead; that overhead can
  matter when running thousands of small simulations.
- Global and local forms of an item can share a base name when the underlying
  type is the same, with context distinguishing their identities. Different
  underlying types can require distinct base items: for example, global node
  and element numbers are typically wider integers than corresponding local
  IDs.
- Simulations are always considered partitioned by domain decomposition,
  even when there is only one partition. Global and partition-local operations
  have different scopes: global operations typically need scatter/gather and
  cross-NUMA or cross-MPI-rank support, although those steps may be trivial
  and skipped in smaller cases.
- Thread-local storage typically follows the run's data decomposition. Mesh
  or grid partitioning is the primary decomposition: a simulation in a
  single-partition model, or otherwise a partition, can be assigned to a thread
  using its number modulo the thread count. Additional decomposition and
  modulo operations may be needed, particularly for MPI plus OpenMP.

The exact identity representation, global-to-local association, relationships
between names and `Data_item`, and handling of multiple sources and
destinations remain to be specified. Thread assignment should not be confused
with an array's global or partition identity.

### Initial scenarios for array identity

[`Bars.perf.cpp`](../../src/femera/grid/elem/Bars.perf.cpp) and
[`Bars.perf.hpp`](../../src/femera/grid/elem/Bars.perf.hpp) prototype two
starting scenarios:

1. Generate `Tile<Bar1>` connectivity and coordinates in an unstructured mesh
   representation, then use them as mesh data.
2. Use `Tile<Bar1>` methods in a mesh-free manner without the backing arrays
   needed for an unstructured mesh.

Stored and directly computed mesh data have different identities. Computed
mesh data must nevertheless have a discoverable identity: data not needed as
an array during a solve may still be requested for output, such as
visualization. The identity model must not assume that every mesh item has a
stored array. Other arrays used by a simulation, such as solver data, can still
be needed in the mesh-free case. The prototype illustrates these paths but is
not yet a fully mesh-free implementation: its current initialization also
materializes connectivity and coordinates. The representation and lookup of
computed identities remain open.

Both direct consumption of computed data and materialization into a separate
managed array must be supported. Besides visualization, users may want
mesh-free mesh data through the Python API as a NumPy array; the Python
interface details can be deferred until the internal architecture is
prototyped. The caller is responsible for naming or identifying the data it
needs. Avoiding collisions and ambiguity needs care; `data-type.csv` is only
an unfinished start toward a global registry, not a complete naming scheme.

The initial workload scenarios are independent simulations assigned to
separate threads, so they do not require synchronization within a simulation.
The following size classes are relative to the hardware, element type, and
physics, based on Femera v0.1 testing; `NCPU` denotes the available CPU
concurrency:

- **XS**: `NCPU` simulations fit simultaneously in CPU cache.
- **SM to MD**: several times `NCPU` simulations fit concurrently in main
  memory, but must be partitioned into pieces small enough that `NCPU` parts
  fit simultaneously in cache.
- **LG**: a simulation fits in one node's main memory and is best run one at a
  time on that node.
- **XL**: a simulation exceeds one node's DRAM and must be distributed across
  multiple nodes.

GPU-accelerated size classifications remain to be determined. These workload
classes guide later tests and design, not fixed array sizes or an assumption
that the prototype already implements all execution modes.

### Solver array identity candidates

The Bar1 performance prototype supplies a concrete partition-local example.
These are candidates for discussion, not a finalized registry or naming
scheme:

| Prototype array | Current use | Possible registry association |
| --- | --- | --- |
| `data_u` | Displacement/solution degrees of freedom. | `Displacement_x` is a possible physical-field match for the 1D example; `Displacement_xy` and `Displacement_xyz` also exist. |
| `data_f` | Response/work vector, used for both initial displacement response and the response to the PCG search direction. | `Force_x` and other force entries are candidates; a shared force identity is preferred even when the array's computational role changes. |
| `data_Minv_diag` | Inverse diagonal preconditioner, stored as `float` in the prototype. | `Condition_method` describes a method, and `Scale_dof` describes DOF scaling; neither is explicitly an inverse diagonal preconditioner array. |
| `PCGsProto::p`, `r`, `z` | Search direction, residual, and preconditioned residual work arrays. | No explicit corresponding entries were found in `data-type.csv`. |

`Part_ints` and `Part_vals` describe contiguous blocks of partition integers
and floats, respectively; they are possible block-level candidates, not
identities for individual solver arrays or a complete shared-storage design.
The CSV's `Vals_type` is a value category; actual numeric representation still
needs to be available independently.

Solver work arrays such as search direction and residual should have globally
registered base names rather than PCG-specific global names, since nonlinear
conjugate gradient and other solvers may reuse them. A shared physical force
identity is preferred for `data_f` despite its changing meaning during the
routine; those changes should be documented where they occur. Synonyms are
planned at a higher level and should not be assumed to resolve low-level
identity ambiguity. All partition-associated arrays have a partition index,
even for one partition. A global and local displacement can share a base item,
distinguished by context. For the initial prototype, a simulation ID or index
distinguishes independent simulations, and the partition index distinguishes
their local arrays. Simulation IDs will eventually need global/local mapping.
Previous versions used simulation FIFO queues, so a simulation's local ID and
execution location may not be known until it is pulled from a queue at runtime.
Do not assume local IDs are job-wide unique. Multiple simultaneous solves
within one simulation are envisioned for complex multiphysics but deferred.
Exact names and how contexts are encoded remain to be specified.

For discussion, `Search_direction`, `Residual`, `Preconditioned_residual`, and
`Inverse_diagonal_preconditioner` are unambiguous placeholder base names, not
existing CSV entries or finalized names.

When storage is reused sequentially for different simulations, each
simulation retains its own logical ID while the underlying allocation is
reassigned. The old ID and data become invalid for that allocation on
reassignment, as described below; the old ID must no longer resolve to that
buffer unless it is populated again. In general, a queued simulation's
internal representation is destroyed after its needed data has been collected
at a higher level or sent to external destinations, such as a file, Python
API, or visualization.

The prototype has different load cases and initial displacement choices,
currently selected before compilation. The current development setup runs
two concurrent MPI-rank solves; moving into Femera modules is expected to
extend this to four independent solves across the fixed two-rank,
two-OpenMP-thread configuration. The identity design must avoid collisions
between concurrent simulations without assuming a particular context encoding.
Time or load stepping and Newton-iteration identity can be deferred until
needed; initial solver work focuses on implicit solvers and then nonlinear
conjugate gradient.

### Value metadata

The consumer normally cannot know what a provider will supply until it
requests metadata; determining type and allocation size therefore generally
requires coordination. Some consumer-controlled quantities, such as test
repeat counts or Monte Carlo draws, are exceptions.

Not all metadata needs separate runtime storage. For example, alignment can
be a compile-time constant, capacity can be obtained from the underlying STL
container, and source or destination information might be encoded in the data
ID. General array dimensions and layout could be useful later, but might
instead be implied or encoded by the ID.

Floating-point scalars and arrays with hypercomplex values must be handled
properly. [`zyclops::Zomplex`](../../src/zyclops/Zomplex.hpp) represents algebraic
family and order, and array layout; data handling must preserve the information
needed to interpret such values.

- Start with the multidual family, while keeping extension to other families
  straightforward. An initial maximum order of 5 is acceptable if simpler;
  it is not required if the implementation can naturally support more.
- Support the different Zyclops array layouts from the start for performance
  testing. Component access belongs in Zyclops, not Femera; add it there if
  needed.
- Zyclops is optional at compile time. Use `FMR_HAS_ZYCLOPS` to guard the
  relevant integration.
- Changes in algebra, order, or layout are explicit conversions. Their
  semantics require care: for example, higher-order terms of a lower-order
  value are zero when read, so a read-only conversion to higher order should
  not be needed. Verify the Zyclops behavior before relying on it.

The supported operations and the details of how metadata is supplied or stored
remain to be specified.

## Data handlers

[`Data<T>`](../../src/femera/Data.hpp) is the CRTP base used by task-based handlers.
[`data::File`](../../src/femera/data/File.hpp) is intended as the common interface to handlers; its
name does not imply that every source or destination is a file. The current
base provides task lifecycle and lookup facilities, not a complete generic
data-access interface. The proposed get/set and file operations in the headers
are disabled sketches, not an implemented contract.

The intended handler roles are:

| Handler | Role | Current status |
| --- | --- | --- |
| `Logs` | Parallel logging to standard streams and, eventually, redirected log destinations. | `File` routes text sends to `Logs`; stream routing and verbosity are partially implemented. |
| `Text`, `Dlim` | Text and delimited data, such as CSV. | Prototypes; `Dlim` can format CSV lines, but general file data handling is not implemented. |
| `Cgns`, `Gmsh`, `Moab`, `Pets` | Interfaces to external data providers. | Handler prototypes, optionally created when their dependencies are enabled; not a complete data path. |
| `Wsvg`, `Wpov`, `Winp` | Proposed write-only SVG, POV-Ray, and Abaqus INP output. | Proposed, not a supported output interface. |
| `Tile` | Procedurally generated structured finite-element mesh data. | The `data::Tile` handler is a placeholder and does not initialize as an available provider. The separate [`grid::tile::Tile`](../../src/femera/grid/Tile.hpp) supplies numerical grid operations. |
| `Bank`, `Vals`, `Bulk` | In-memory organization and storage of values. | Storage prototypes described below; their eventual public contracts are not settled. |

`File` creates handlers during initialization, including optional external
handlers when configured. Their presence in source or in the task tree does
not by itself mean that they can read, write, or generate data.

### Discovery and routing

- Scan and metadata retrieval are separate operations. Scanning can be
  deferred until an appropriate time, including a time specified by the user.
  Their design should avoid repeated full reads where possible, especially for
  large serial files whose metadata is scattered throughout the file.
- Providers are ordered by preference. The default source for a request is the
  first matching provider. `Bank` is intended to be at the top of the data
  task list, which is particularly useful when its array buffers read-only
  file data.
- If an array is not in `Bank`/`Vals` but has a backing file or generator, a
  data read request should read or generate it into managed storage. This is
  separate from raw pointer access, which does not populate the array. A scan
  can check whether and where data is located without requesting its values.
  Scans should support reporting stored types and comparing a stored type with
  a requested type to identify a needed conversion.
- An item can have multiple output destinations. For example, redirected
  logging may also send a subset of messages to standard output.
- Users and application modules typically both participate in output
  configuration. A common pattern is for a caller to provide a base name and
  the data interface to append to it. Parallel output needs particular care to
  avoid unintended interlacing, while allowing it when desired.
- Numerical output destinations normally write the current contents of
  `Bank`/`Vals`. Logs have distinct streaming needs, some potentially shared
  with `Text`; other streaming interfaces, such as visualization, may also be
  needed.

The details of scan scope and results, matching and ordering, buffer
availability, and output configuration remain to be specified.

### Operations and granularity

The interface needs basic operations such as create, remove, read, save, and
append, in addition to scan and metadata queries. The names and synonyms
sketched in [`Data.hpp`](../../src/femera/Data.hpp) and
[`File.hpp`](../../src/femera/data/File.hpp) are
candidates, not settled signatures.

Populating data and obtaining a raw pointer are separate calls. The caller must
populate the array or check that it is already populated before obtaining the
pointer. Pointer access should compile to very simple, low-overhead code.
Consumers generally resolve IDs and obtain pointers during setup, then use
them in solver loops; local copies can also be worthwhile in inner loops.
Performance testing should guide these choices.

A file-level read should populate all usable data Femera can obtain from the
file, optionally limited by the caller. A data-item read must not populate
other items. Reading individual items from a large serial file may be
inefficient, but can also be appropriate for a particular use case.

### Missing data and failures

Missing or unavailable data and read/generation failures generally produce a
notice or warning appropriate to their severity and are skipped, rather than
automatically terminating a long-running job containing many independent
simulations. Some legitimately requested data can legitimately be absent;
the caller is responsible for handling those cases. The interface must let the
caller recognize what happened; the exact reporting, skip scope, and recovery
policies remain to be specified.

## In-memory data

The goal is systematic organization of numerical-analysis data with direct raw
pointer access for high-performance kernels and little overhead, from many
concurrent small problems to a single large simulation. This is not intended
as a general replacement for `std::vector` or `std::valarray`.

- [`Bank`](../../src/femera/data/Bank.hpp) is a task-based wrapper around `Vals`. Depending on the
  build configuration, the prototype organizes storage as thread-local banks
  or thread-local `Vals` within a bank.
- [`Vals`](../../src/femera/data/Vals.hpp) groups named integer and floating-point arrays in
  separate maps of `Bulk` objects. Its current interface sets, retrieves, and
  deletes arrays. A retrieval requesting a different numeric representation
  can replace backing storage, invalidating previously returned pointers.
- [`Bulk`](../../src/femera/data/Bulk.hpp) manages an array's underlying byte storage, alignment,
  padding, and numeric metadata. It also has prototype support for
  hypercomplex layout and hashing.

### Shared blocks and GPU transfers

The design should work toward keeping simulation data in a few large managed
blocks rather than many independent arrays and scalars scattered across
modules. Logical arrays still need individual identities and efficient raw
pointer access, but should be able to occupy regions of larger blocks. This
should allow the relevant data to be copied to a GPU in bulk without first
marshalling it into separate host-side staging arrays. It does not imply
eliminating the host-to-device transfer itself.

How arrays are grouped will depend on the number, sizes, and complexity of
the simulations being run. The goal is to reduce the number of transfers and
increase their size, mitigating the CPU-GPU bandwidth bottleneck. A
performance and hardware-tuning test suite should evaluate grouping strategies
on the hardware in use rather than assume one fixed grouping is always best.

The older `gpu-omp` prototype assembled separate integer and floating-point
buffers and index tables from partition data, then copied results back to
module arrays. It is useful evidence of the packing cost and data-access
needs, not a required layout or API for the new design.

The current `Vals` maps associate each array name with its own `Bulk`, and each
`Bulk` owns its own underlying vector. They do not yet provide multiple named
arrays backed by one shared allocation. The existing classes are a prototype
to develop toward that capability, not evidence that it already works.
Initial array handling need not implement shared allocations: prototyping
different full simulation scenarios will help establish what collective sizing
information must be available before data is populated.

Block grouping, allocation and reservation, representation of array regions,
alignment and padding between regions, GPU address/offset handling, and
host/device synchronization and lifetime remain open. The design must preserve
the documented low-overhead pointer access, valid non-aliasing guarantees,
fixed-capacity behavior, and reuse rules. GPU transfer and synchronization
responsibilities must also fit the higher-level process management boundary
described below.

The intended normal ownership and access model is:

- `Bank`/`Vals` own arrays and manage their low-level thread-local creation
  and destruction. An array may be used by several independent modules; for
  example, it can marshal requested post-processed output.
- File readers and generated-data providers normally populate those arrays.
  High-performance consumers typically obtain raw `const` pointers to their
  starts, using non-aliasing access where the necessary guarantees hold.
  Solver and other writable arrays use direct mutable pointers under the same
  caller and higher-level coordination responsibilities.
- External library interfaces and relatively small consumer stack arrays may
  need exceptions. Small arrays can often be copied into managed storage when
  they will be reused multiple times.
- Alignment and padding support efficient calculation. The required alignment,
  padding, and access guarantees still need to be specified.
- A populated array is normally reused until explicitly deleted or its owning
  data object is destroyed; STL-backed storage should be released
  automatically with its owner.
- Storage must also support allocating an array once at the maximum needed
  size and reusing it for different, related data IDs in non-overlapping
  analysis phases. For example, independent simulations of similar size in a
  simulation set can reuse an allocation. Once reassigned, the old ID and
  contents are invalid; callers must not use a pointer to the old data, even if
  it still addresses the allocation. Reuse must avoid ambiguous aliasing.
- Dynamic resizing is not intended as an exposed capability. A request
  exceeding an allocation's capacity should emit a warning; allocating for
  the maximum expected size is one way to avoid this situation. The precise
  failure reporting and recovery behavior remains to be specified.
- Numeric conversion is explicit. Callers will normally obtain the stored
  precision or integer type and convert individual values themselves, either
  on use or in a temporary local copy. When a managed conversion is requested,
  the default is to provide a separate converted array and emit a warning, with
  an optional policy override. Raw pointer access does not implicitly convert.
- Consumer use should not invalidate a raw pointer; its values can still
  become stale or invalid. Removing the underlying data invalidates the
  pointer, and callers must not use it after removal. Responsibility for
  ending use and removing data can vary; often the module requesting creation
  will also remove it.

The current classes are prototypes, not yet a full implementation of this
model. In particular, conversion policy overrides and how non-aliasing
guarantees are established remain open.

The primary role of `Bank`/`Vals`/`Bulk` is to organize and locate data with
the required alignment, padding, and eventually bulk CPU-GPU transfer
properties. They are not intended to act as first-class numerical containers
like `std::valarray` or `std::vector`.

### Thread and process access

Thread-local placement does not imply exclusive thread access. Other threads
in the same shared-memory process may read or write an array, for example when
serializing output or reading serial input. An array in a separate MPI rank is
not directly accessible in this way.

Higher-level management coordinates synchronization through the core process
task stack. [`Work`](../../src/femera/Work.hpp) provides access to the processing hierarchy
through `proc::Main`. Data handling maps and routes data IDs; it is not
responsible for managing multiprocessing or threads. The higher-level
coordination must ensure safe access and lifetime, including when threads
share arrays.

## Earlier prototype

The previous [`Data.hpp`](../femera-v0.2/src/Data.hpp)
and its specialized handlers provide examples of file discovery, metadata
scanning, hierarchical identification, typed caches, and dispatch. They are
guidance for requirements, not a prescription for the current design or a
compatibility target. In particular, their APIs, identifier encodings, caching
and concurrency choices need independent evaluation.

## Open requirements

The following details remain open. Some can be deferred until use cases and
performance tests provide evidence; a replacement implementation plan should
identify which decisions its selected milestone actually needs.

1. The concrete naming and lookup rules for global and partition-local data,
   including registration and metadata for extended data items.
2. How sources and destinations are registered and associated with items,
   how scans and provider matching work, and how multiple outputs are
   configured.
3. How file-backed and generated providers expose metadata and populate
   managed values, coordinate allocation, and relate the common interface to
   direct access, including hypercomplex values.
4. When managed buffers are copied or shared, how exceptions to normal
   ownership work, and the details of reassignment and capacity failures.
5. The responsibilities of `Bank`, `Vals`, and `Bulk`, including alignment,
   padding, conversion, caching, and memory reuse.
6. Detailed thread and process mapping and file-access behavior within the
   higher-level synchronization model.
7. Reporting and recovery details for absent, unsupported, invalid, and
   successfully retrieved data, including caller handling and skip scope.
8. How logical arrays share managed blocks for bulk GPU transfer without
   host-side repacking, and how block grouping, alignment, lifetimes, and
   host/device coordination interact with the array-only initial scope.

These are open questions, not commitments to the implementation choices in
the earlier plan. The first implementation milestone can be selected once the
data-management requirements are sufficiently clear.
