#ifndef FEMERA_HAS_GRID_TILE_BAR1_IPP
#define FEMERA_HAS_GRID_TILE_BAR1_IPP

namespace femera { namespace grid { namespace tile {

constexpr bool Bar1::calc_tile_vert_conn (
  fmr::Local_int conn[2],
    const fmr::Local_int tile_i,// local element index
    const fmr::Local_int* part_size,
    const fmr::Dim_int elem_p)
    noexcept {
    conn[0] = elem_p * tile_i;
    conn[1] = elem_p * (tile_i + 1);
    return tile_i < part_size[0];// false if tile_i out of range
  }
constexpr bool Bar1::calc_tile_vert_conn_prdc (
  fmr::Local_int conn[2],
    const fmr::Local_int tile_i,// local element index
    const fmr::Local_int* part_size,
    const fmr::Dim_int elem_p)
    noexcept{
    if (part_size[0] == 0) return false;//TODO remove this check?
    // part_size counts elements; each element spans p node indices.
    conn[0] = elem_p * (tile_i % part_size[0]);
    conn[1] = elem_p * ((tile_i + 1) % part_size[0]);
    return tile_i < part_size[0];// false if tile_i out of range
  }
constexpr bool Bar1::calc_tile_node_conn (
  fmr::Local_int* conn,
    const fmr::Local_int tile_i,// local element index
    const fmr::Local_int* part_size,
    const fmr::Dim_int elem_p)
    noexcept {
    conn[0] = elem_p * tile_i;
    conn[1] = elem_p * (tile_i + 1);
    if (elem_p > 1) {
      for (fmr::Local_int j = 1; j < elem_p; ++j) {
        conn[j + 1] = elem_p * tile_i + j;
      }
    }
    return tile_i < part_size[0];// false if tile_i out of range
  }
template <typename F>
constexpr bool Bar1::calc_tile_part_node_coor(F* coor,
    const fmr::Local_int node_i,
    const fmr::Dim_int elem_p,
    const fmr::Local_int* part_elem_dims,
    const F* tile_size,
    const F* part_orig
  ) noexcept{
    const F node_delt = F(1.0) / F(elem_p);
    // Guard against null part_orig pointer.
    coor[0] = (part_orig ? part_orig[0] : F(0.0))
      + F(node_i) * tile_size[0] * node_delt;
    return node_i < calc_tile_part_node_n(elem_p, part_elem_dims);
  }
  template <typename F>
  constexpr bool Bar1::calc_tile_vert_coor(F* coor,
    const fmr::Local_int vert_i, const fmr::Local_int vert_n,
    const F* tile_size, const F* part_orig)
    noexcept{
    coor[0] = (part_orig ? part_orig[0] : F(0.0)) + vert_i * tile_size[0];
    return vert_i < vert_n;
  }
  template <typename F>
constexpr bool Bar1::calc_tile_elem_vert_coor(
    F* vert_coor,
    const fmr::Local_int elem_i, const fmr::Local_int elem_n,
    const F* tile_size, const F* part_orig)
    noexcept{
      for (fmr::Local_int v = 0; v < 2; ++v) {// 2 vertices for 1D bar element
        vert_coor[v] = (part_orig ? part_orig[0] : F(0.0))
          + (elem_i + v) * tile_size[0];
      }
      return elem_i < elem_n;
    }
  template <typename F>
  constexpr bool Bar1::calc_tile_elem_coor_vert(
    F* vert_coor,
    const fmr::Local_int elem_i, const fmr::Local_int elem_n,
    const F* tile_size, const F* part_orig)
    noexcept{
      return calc_tile_elem_vert_coor(
        vert_coor, elem_i, elem_n, tile_size, part_orig);
    }

template <typename Y, typename F>
constexpr bool Bar1::calc_tile_elem_jacs_invt_dets (Y* jacs_dets,
  const Y*, const fmr::Local_int coor_n,
  const fmr::Local_int elem_i, const F* tile_size,
  const fmr::Dim_int elem_p, const TilePattern pattern) noexcept {
  if (!jacs_dets || !tile_size || coor_n == 0 || elem_p == 0
      || pattern.variant > 3) return false;
  const bool reversed = pattern.variant == 1
    || (pattern.variant >= 2
      && ((elem_i ^ pattern.offset_x ^ (pattern.variant - 2)) & 1u));
  const Y jac = reversed ? -Y(tile_size[0]) : Y(tile_size[0]);
  if (!(jac > Y(0) || jac < Y(0))) return false;
  const Y inv = Y(1) / jac;
  for (fmr::Local_int ip = 0; ip < coor_n; ++ip) {
    jacs_dets[2u * ip] = inv;
    jacs_dets[2u * ip + 1u] = jac;
  }
  return true;
}

#if 0
  inline
  bool Elem::get_tile_vert_conn (fmr::Local_int* conn,
    const fmr::Local_int tile_i,// local element index
    const fmr::Local_int grid_x = 1,// handles grid_x not multiple of part_x
    const fmr::Local_int part_x = 1) noexcept{
    conn[0] = tile_i % grid_x % part_x;
    conn[1] = (tile_i + 1) % grid_x % part_x;// periodic BC
    return tile_i < grid_x;// false if tile_i out of range
  }
    // free surface BCs
  constexpr fmr::Local_int* Bar1::get_tile_vert_conn (fmr::Local_int tile_i,
    // local element index
    const fmr::Local_int grid_x = 1,
    const fmr::Local_int part_x = 1) noexcept{
    return new fmr::Local_int[2]{
      tile_i % grid_x % part_x,
      tile_i % grid_x % part_x + 1};// periodic BC
    }
#endif
  //
  // Halo operations ----------------------------------------------------------
  // Easy for this tile: only two nodes and elements might be at partition edges.
  constexpr
  fmr::Local_int Bar1::calc_halo_node_n (
    const fmr::Local_int* dims, const fmr::Local_int) noexcept { return dims[0] ? 2 : 0;
    }
  constexpr
  fmr::Local_int Bar1::calc_halo_elem_n (
    const fmr::Local_int* dims, const fmr::Local_int) noexcept {
      return dims[0] < 2 ? dims[0] : 2;
    }
  constexpr
    fmr::Local_int Bar1::calc_halo_node (fmr::Local_int halo_node_i,
    const fmr::Local_int* part_elem_dims, const fmr::Dim_int elem_p) noexcept
    {return halo_node_i <= 0
      ? 0 : Bar1::calc_tile_part_node_n(elem_p, part_elem_dims) - 1;
    }
  constexpr
  fmr::Local_int Bar1::calc_sort_halo_elem (const fmr::Local_int halo_elem_i,
    const fmr::Local_int* part_elem_dims) noexcept {
      return  (halo_elem_i <= 0) ? 0
      : ((halo_elem_i == 1) ? Bar1::get_part_elem_n(part_elem_dims) - 1
        : halo_elem_i - 1);
    }
  inline fmr::Local_int Bar1::calc_part_elem_conn (
    fmr::Local_int* node_conn,
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int elem_p
  ) noexcept {
    if (!node_conn || !part_elem_dims) return 0;
    const auto part_elem_n = get_part_elem_n (part_elem_dims);
    const fmr::Local_int elem_node_n = elem_p + 1;
    for (fmr::Local_int el = 0; el < part_elem_n; ++el) {
      const auto h = calc_sort_halo_elem (el, part_elem_dims);
      calc_tile_node_conn (&node_conn[el * elem_node_n], h, part_elem_dims, elem_p);
    }
    return calc_halo_elem_n (part_elem_dims, elem_p);
  }

  template <typename F>
  fmr::Local_int Bar1::calc_part_node_coor (
    F* node_coor, const F* tile_size,
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int elem_p,
    const F* part_orig
  ) noexcept {
    if (!node_coor || !tile_size || !part_elem_dims) return 0;
    const auto part_node_n = calc_tile_part_node_n (elem_p, part_elem_dims);
    for (fmr::Local_int n = 0; n < part_node_n; ++n) {
      calc_tile_part_node_coor (&node_coor[n], n, elem_p, part_elem_dims, tile_size, part_orig);
    }
    return calc_halo_elem_n (part_elem_dims, elem_p);
  }

  template <typename F>
  fmr::Local_int Bar1::calc_part_vert_coor (
    F* vert_coor, const F* tile_size,
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int elem_p,
    const F* part_orig
  ) noexcept {
    if (!vert_coor || !tile_size || !part_elem_dims) return 0;
    const fmr::Local_int vert_n = part_elem_dims[0] ? part_elem_dims[0] + 1 : 0;
    for (fmr::Local_int v = 0; v < vert_n; ++v) {
      calc_tile_vert_coor (&vert_coor[v], v, vert_n, tile_size, part_orig);
    }
    return calc_halo_elem_n (part_elem_dims, elem_p);
  }

  template <typename F>
  fmr::Local_int Bar1::calc_part_mesh (// returns halo_elem_n
    fmr::Local_int* node_conn, F* node_coor,//NOTE elems halo sorted, nodes not.
    const F tile_size[1],
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int elem_p,
    const F* orig_coor
  ) noexcept {
    if (!node_conn || !node_coor || !tile_size || !part_elem_dims) return 0;
    calc_part_elem_conn (node_conn, part_elem_dims, elem_p);
    return calc_part_node_coor (
      node_coor, tile_size, part_elem_dims, elem_p, orig_coor);
  }


//
} } }//end femera::grid::tile namespace


//end FEMERA_HAS_GRID_TILE_BAR1_IPP
#endif
