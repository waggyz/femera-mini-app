# GitHub Copilot prompts for Tile refactoring


These Tile routines are all intended for non-curved element edges and faces, with edge and face nodes always located at their natural positions, i.e., computable from vertex coordinates. If curved element geometry ever becomes a need, those will be implemented in other classes. This is an important performance and accuracy feature, supported by extensive testing in previous Femera versions and during my graduate studies (neither documented explicitly in this repo).

The higher level partition and full simulation layers have not yet been implemented, so higher-diemnsional space embedding is not something to be tested explicitly yet (Bars.perf.cpp sets part_d to tile_d). Bars.perf.* code is only a candidate prototype proof-of-concept to guide implementation and provide baseline performance floors.

Femera will operate in several different modes, depending on the overall size of each simulation and total number of sims to run. Currently, Bars.perf* is set up to demonstrate small simulations having only one partition. I.e., all concurrently-running independent simulations will fit into CPU cache, one per thread. In this mode, global (simulation-wide) and local (partition) node numbering are implicitly the same. Partitioning and synchronization (which require global <=> local node and element numbering maps) are deferred for now.

Though halo element sorting belongs in the Tile class (to preserve the option for mesh-free analysis, i.e., no stored coordinates, connectivity, or Jacobians, it is likely that methods to compute non-halo-sorted element data will be needed at some time. Also, there might be a bug: in a single-element Bar1 Tile, that one element is a halo element and its end nodes are halo nodes.

Please continue to refine the analyis and implementation plan, including pointing out where more clarification is needed.

---

NOTE Tile methods should be generic, not specialized to any specific element or tile type or dimension; specialization is done by the specific tile type (e.g., Bar1). In the prototype Bars.perf.* the compiler should be able to unroll any loops (and further simplify trivial 1D loops) with the optimization options in use.

Decisions to resolve:

- Coordinates and Jacobians should already be scaled, especially the jac & det for direct use within eleemnt response calculations. If (in the alternate Bar1 tiling pattern) negative tile sizes and orientations even make sense for 1D elements, it is for producing poor-quality elements to test element quality calculations.
- Bars should be migrated first. Strictly intrinsic natural coordinates will be adopted for other element types one by one, as they are migrated to conform with the Elem interface.
- Although empty Bar1 partitions are valid, they will be detected (by their zero element and node counts) and discarded or skipped at a higher (partition management) layer.
- For now, include domain edge halo candidates unconditionally (in methods that use halo sorting). Alternatives will need to be tested for user & implementation complexity vs. performance: Should current candidate halos include domain-edge elements unconditionally even for single-partition runs, or can the future owner select actual communicating boundaries separately? Candidate halos do not imply sync.
- For now, just modify existing accessors, removing any that become redundant after part_d is removed. Also, check the use of indices tile_i and elem_i because there may be some ambiguity if these are intended to be used per-tile or per-element in each routine.
- Straight-face/vertex-derived geometry constraints do not need to be enforced, only documented. Degenerate or nonplanar face input should not be encountered, as only vertex nodes are actually used for built-in geometry calculations. I.e., any edge and face node coordinates provided by some external source will be ignored.
- The following will be resolved step by step as implementation proceeds: For a future simulation layer, which owner supplies embedding and validates it, and which transforms and coordinate layouts should it support? This is intentionally not a blocker for the current intrinsic refactor.

In all of this, the Tile class focuses on geometric calculations, which, due to edge/face node constraints, is simplified to constant element Jacobians for simplex elemnts (including Bars). In addition, it can provide higher-order shape function and gradient calculations for operations on non-geometry data (e.g., node displacemnt input).

---

- Negative size and reversed orientation: Quality tests are defined or stubbed out in Elem. They do not need to be exposed through Tile at this time. Continue supporting negative size and reversed connectivity.
- Index and pattern contracts: defer for now, noting any ambiguities
- Empty and invalid requests: the caller needs to sanity check before calling. I don't think anything except the static constexpr tile and element connectivity even return pointers. Perhaps I missed something?
- Shape data: I think Tile shape accessors should forward to Elem for direct computation. All four combinations of input and output row-major & column major (i.e., conventional vs. transposed, or AoS vs. SoA) for inputs and (gradient) outputs will need to be supported for performance testing. For now, implement AoS, i.e., x1,y1,z1,x2,y2,z2,... for both input and output.
- Future decisions, not blockers: ok

---

I think the earlier design decision to support oblique Bar1 and Bar5 in higher dimesional blocks (e.g., origin=(1,-2,4), tile_size=(6,3,-3),) confuses dimensional handling more than it might help. This support can also be removed.



