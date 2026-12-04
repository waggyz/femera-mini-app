#ifndef FEMERA_HAS_GRID_TILE_HPP
#define FEMERA_HAS_GRID_TILE_HPP

#include "Elem.hpp"


namespace femera { namespace grid { namespace tile {//TODO grid -> geom
//namespace femera { namespace geom { }}//TODO change to here?
#if 0
// Forward-delare element shapes TODO is this needed?
//class Pins;//TODO point element for "soft" pins & arbitrary point forces?
class Bars;
//class Ipts;//TODO 1D interface element embedded in 1D, 2D, 3D space
class Ibar;// 1D interface element embedded in 2D or 3D space
class Itri; class Iqud;// 2D interface elements embedded in 3D space
class Tris; class Quad;
class Tets; class Prmd; class Wdge; class Cube;
//class User;//TODO user element
#endif
// Pattern offsets are measured in tiles, not nodes or physical coordinates.
struct TilePattern {
  fmr::Local_int variant;
  fmr::Local_int offset_x;
  fmr::Local_int offset_y;
};

template <class T, typename fmr::Dim_int P=1, typename F=fmr::Geom_float>
class Tile {
  /*
  All of the elements defined by Elem can tile a cartesian grid of the
  same dimension as the element dimesion, even interface elements.
  First-order (P1) element tiled grids are compatible with other regular
  cartesian grids, e.g., for finite difference (FD analysis).
  Some higher-order element tiled grids have "holes" that make them incompatible
  with regular cartesian grids.
  */
#if 0
   public:
  //
  template <typename F=fmr::Geom_float>
  struct MeshSize {
    fmr::Local_int node_n;
    fmr::Local_int elem_n;
  };
#endif

  public:
  // Simple constexpr accessors -----------------------------------------------
  // constexpr functions are implicitly inline
  //
  static constexpr fmr::Dim_int   get_elem_p () noexcept { return P; }
  static constexpr fmr::Dim_int   get_elem_d () noexcept { return T::elem_d; }
  static constexpr fmr::Dim_int   get_tile_d () noexcept { return T::tile_d; }
  //
  // Structured grid element tiling ===========================================
  //
  static constexpr fmr::Local_int get_elem_n () noexcept {
    return T::tile_elem_n; }
  static constexpr fmr::Local_int get_tile_vert_n () noexcept {
    return T::tile_vert_n; }
  static constexpr fmr::Local_int get_tile_edge_n () noexcept {
    return T::tile_edge_n; }
  static constexpr fmr::Local_int get_tile_face_n () noexcept {
    return T::tile_tris_n; }
  static constexpr fmr::Local_int get_tile_quad_n () noexcept {
    return T::tile_quad_n; }
  static constexpr fmr::Local_int get_tile_vols_n () noexcept {
    return T::tile_vols_n; }// 3D elements of this type (assumes all same)
  //
  static constexpr fmr::Local_int tile_alts_n () noexcept {
    return T::tile_alts_n; }
  //
  static constexpr fmr::Local_int get_elem_node_n () noexcept {
    return calc_elem_node_n<T> (0);
  }
  static constexpr fmr::Local_int get_part_elem_n (
    const fmr::Local_int* part_elem_dims)// size 3 for 1D,2D,3D elements
  noexcept {
    return calc_part_elem_n<T> (part_elem_dims, 0);
  }
  static constexpr fmr::Local_int get_part_node_n (
    const fmr::Local_int* part_elem_dims)
  noexcept {
    return T::calc_tile_part_node_n(P, part_elem_dims);
  }
  //
  static constexpr const fmr::Local_int* get_bars_vert_conn () noexcept {
    return T::bars_vert_conn; }
  static constexpr const fmr::Local_int* get_tris_vert_conn () noexcept {
    return T::tris_vert_conn; }
  static constexpr const fmr::Local_int* get_quad_vert_conn () noexcept {
    return T::quad_vert_conn; }
  // Halo and interior elements and nodes -------------------------------------
  //NOTE These are only candidates and do not account for partition boundaries
  //     at the edges of the domain.
  // However, there is little harm done in working the halo first, whether or
  // not the partition boundaries are at the edges of the domain. This can be
  // reviewed later when accounting for actual partition boundaries.
  //
  //TODO are bool is_node_halo and is_elem_halo needed?
  //
  static constexpr fmr::Local_int get_halo_node_n (
  const fmr::Local_int* part_elem_dims ) noexcept {
    return T::calc_halo_node_n(part_elem_dims, P);}
  static constexpr
  fmr::Local_int get_halo_elem_n (
  const fmr::Local_int* part_elem_dims ) noexcept {
 return T::calc_halo_elem_n(part_elem_dims, P);}
  static constexpr
  fmr::Local_int get_halo_node (
    const fmr::Local_int halo_node_i, const fmr::Local_int* part_elem_dims
  ) noexcept {return T::calc_halo_node(halo_node_i, part_elem_dims, P);}
  static constexpr
  fmr::Local_int get_halo_sort_elem (
    const fmr::Local_int halo_elem_i, const fmr::Local_int* part_elem_dims
  ) noexcept {// halo elems first, then interior, up to total number of elements
    return T::calc_sort_halo_elem(halo_elem_i, part_elem_dims);}

  // Connectivity & coordinates  coordinates ----------------------------------
  static constexpr bool get_part_node_coor (F* coor,
    const fmr::Local_int node_i,
    const fmr::Local_int* part_elem_dims,// partition dimensions nodes_x,node_y,node_z for 1D,2D,3D elems
    const F* tile_size,
    const F* part_orig = nullptr// default is {0.0,0.0,0.0}
  ) noexcept {
    return T::calc_tile_part_node_coor (
      coor, node_i, P, part_elem_dims, tile_size, part_orig);
  }
  static constexpr bool get_part_node_coor (F* coor,
    const fmr::Local_int node_i,
    const fmr::Local_int* part_elem_dims,
    const F* tile_size,
    const F* part_orig,
    const TilePattern pattern)
   noexcept {
    return T::calc_tile_part_node_coor (
      coor, node_i, P, part_elem_dims, tile_size, part_orig, pattern);
  }
  //NOTE node_coor, part_node_dims, tile_size, part_orig bounds checked by caller.
  // Orientation of the tile is specified by tile_dirs,
  // which changes where mesh "holes" are when tiling by, e.g., Wdge elements.
  //
  // P1 FE meshes are the same as FD grids, regardless of element type.
#if 0
  constexpr bool get_elem_coor_node (F* node_coor,
    const fmr::Local_int elem_i);
#endif
#if 0
  constexpr bool get_elem_node_coor(fmr::Geom_float* node_coor,
    const fmr::Local_int node_i,
    const fmr::Local_int node_n,
    const fmr::Geom_float* tile_size,
    const fmr::Geom_float* part_orig = {0.0,0.0,0.0})// origin should default to {0.0,0.0,0.0}
  //NOTE node_coor, part_orig bounds should be checked by the caller.
  //TODO consistent and periodically alternating orientations .
    noexcept;
#endif
  // Tile operations dispatch to T's corresponding static calc_* method.
  // Shapes without an implementation fail at compile time when called.
  // Connectivity implementations receive p (defaulting to P), allowing
  // shape-specific behavior for each order without templating the shape.
  //TODO how to handle when grid_size not evenly divisible by part_size?
  static constexpr bool get_tile_vert_conn (fmr::Local_int* conn,
    const fmr::Local_int tile_i,
    const fmr::Local_int* part_size,
    const fmr::Dim_int p=P)// {x}, {x,y}, {x,y,z} for 1D,2D,3D elems
    //NOTE conn, part_size bounds should be checked by the caller.
    noexcept {
      return T::calc_tile_vert_conn (conn, tile_i, part_size, p);
    }
  static constexpr bool get_tile_vert_conn (fmr::Local_int* conn,
    const fmr::Local_int tile_i, const fmr::Local_int* part_size,
    const TilePattern pattern, const fmr::Dim_int p=P) noexcept {
    return T::calc_tile_vert_conn (conn, tile_i, part_size, p, pattern);
  }
  static constexpr bool get_tile_vert_conn_prdc (fmr::Local_int* conn,// Periodic BCs
    //NOTE This is for a periodic partition, not an overall periodic grid.
    const fmr::Local_int tile_i,
    const fmr::Local_int* part_size,
    const fmr::Dim_int p=P)// {x}, {x,y}, {x,y,z} for 1D,2D,3D elems
    //NOTE conn, part_size bounds should be checked by the caller.
    noexcept {
      return T::calc_tile_vert_conn_prdc (conn, tile_i, part_size, p);
    }
  static constexpr bool get_tile_vert_conn_prdc (fmr::Local_int* conn,
    const fmr::Local_int tile_i, const fmr::Local_int* part_size,
    const TilePattern pattern, const fmr::Dim_int p=P) noexcept {
    return T::calc_tile_vert_conn_prdc (conn, tile_i, part_size, p, pattern);
  }
  //
  static constexpr bool get_tile_node_conn (fmr::Local_int* conn,
    const fmr::Local_int tile_i,
    const fmr::Local_int* part_size,
    const fmr::Dim_int p=P)// {x}, {x,y}, {x,y,z} for 1D,2D,3D elems
    //NOTE conn, part_size bounds should be checked by the caller.
    noexcept {
      return T::calc_tile_node_conn (conn, tile_i, part_size, p);
    }
  static constexpr bool get_tile_node_conn (fmr::Local_int* conn,
    const fmr::Local_int tile_i, const fmr::Local_int* part_size,
    const TilePattern pattern, const fmr::Dim_int p=P) noexcept {
    return T::calc_tile_node_conn (conn, tile_i, part_size, p, pattern);
  }
  //
  static constexpr bool get_tile_vert_coor(F* vert_coor,
    const fmr::Local_int vert_i, const fmr::Local_int vert_n,
    const F* tile_size, const F* part_orig)// origin should default to {0.0,0.0,0.0}
    //NOTE node_coor, elem_size, part_orig bounds should be checked by the caller.
    noexcept {
      return T::calc_tile_vert_coor (vert_coor, vert_i, vert_n, tile_size, part_orig);
    }
  static constexpr bool get_tile_vert_coor(F* vert_coor,
    const fmr::Local_int vert_i, const fmr::Local_int* part_size,
    const F* tile_size, const F* part_orig = nullptr) noexcept {
    return T::calc_tile_vert_coor (vert_coor, vert_i, part_size, tile_size, part_orig);
  }
  //
  static constexpr bool get_elem_vert_coor(//TODO need: 
    F* vert_coor,// size: vert_n * sims_d
    const fmr::Local_int elem_i, const fmr::Local_int elem_n,
    const F* tile_size, const F* part_orig)// origin should default to {0.0,0.0,0.0}
    //NOTE vert_coor, elem_size, part_orig bounds should be checked by the caller.
    noexcept {
      return T::calc_tile_elem_vert_coor (vert_coor, elem_i, elem_n, tile_size, part_orig);
    }
  static constexpr bool get_elem_coor_vert(
    F* vert_coor,// size: vert_n * sims_d
    const fmr::Local_int elem_i, const fmr::Local_int elem_n,
    const F* tile_size, const F* part_orig)// origin should default to {0.0,0.0,0.0}
    //NOTE vert_coor, tile_size, part_orig bounds should be checked by the caller.
    noexcept {
      return T::calc_tile_elem_coor_vert (vert_coor, elem_i, elem_n, tile_size, part_orig);
    }
  static constexpr bool get_elem_vert_coor(F* vert_coor,
    const fmr::Local_int elem_i, const fmr::Local_int* part_size,
    const F* tile_size, const F* part_orig = nullptr,
    const TilePattern pattern = {0, 0, 0}) noexcept {
    return T::calc_tile_elem_vert_coor (
      vert_coor, elem_i, part_size, tile_size, part_orig, pattern);
  }
  static constexpr bool get_elem_coor_vert(F* vert_coor,
    const fmr::Local_int elem_i, const fmr::Local_int* part_size,
    const F* tile_size, const F* part_orig = nullptr,
    const TilePattern pattern = {0, 0, 0}) noexcept {
    return T::calc_tile_elem_coor_vert (
      vert_coor, elem_i, part_size, tile_size, part_orig, pattern);
  }
  // Shape functions, Jacs and dets  ------------------------------------------
  //TODO retrive shape function gradients for the tile's underlying element.
  //
  // Results are [point][transposed inverse Jacobian, non-inverted determinant].
  // Bar1 needs 2*coor_n output scalars, [1/J, J], using tile_size[0] on [0,1].
  // Its affine Jacobian is independent of coor (which may be null) and order.
  //
  static constexpr fmr::Local_int get_elem_jacs_dets_size ()
  noexcept {// returns data size of the Jacobian and determinant at one point.
    return T::calc_tile_elem_jacs_dets_size ();
  }
  template<typename Y>
  static constexpr bool get_elem_jacs_invt_dets(Y* jacs_dets,
    const Y* coor, fmr::Local_int coor_n,
    const fmr::Local_int elem_i, const F* tile_size,
    const fmr::Dim_int p=P)
    noexcept {
      return T::calc_tile_elem_jacs_invt_dets
        (jacs_dets, coor, coor_n, elem_i, tile_size, p);
    }
  template<typename Y>
  static constexpr bool get_elem_jacs_invt_dets(Y* jacs_dets,
    const Y* coor, fmr::Local_int coor_n,
    const fmr::Local_int elem_i, const F* tile_size,
    const TilePattern pattern, const fmr::Dim_int p=P)
    noexcept {
      return T::calc_tile_elem_jacs_invt_dets
        (jacs_dets, coor, coor_n, elem_i, tile_size, p, pattern);
    }

  // Shape function and gradient sizes for a given number of integration points.
  // shpf_size is the size needed for shape function values.
  // shpg_size is the size needed for shape function gradients.
  static constexpr fmr::Local_int get_elem_shpf_size (
    const fmr::Local_int intp_n=1u) noexcept {
    return intp_n * get_elem_node_n();
  }

  static constexpr fmr::Local_int get_elem_shpg_size (
    const fmr::Local_int intp_n=1u) noexcept {
    return intp_n * get_elem_node_n() * get_elem_d();
  }

  // Copy a fixed-width record from caller-owned shape data. record_i can select
  // an element's full integration-point table or one point in a shared table.
  // The size is the number of scalars per record. Nonempty copies require valid,
  // non-overlapping ranges and a representable offset. Zero size permits null.
  template <typename Y>
  static constexpr void get_elem_shpf (
    Y* shpf, const Y* part_shpf, const fmr::Local_int shpf_size,
    const fmr::Local_int record_i) noexcept;

  template <typename Y>
  static constexpr void get_elem_shpg (
    Y* shpg, const Y* part_shpg, const fmr::Local_int shpg_size,
    const fmr::Local_int record_i) noexcept;

  // Mesh operations ----------------------------------------------------------
  // Whole partition mesh parts (for export and testing)
  static fmr::Local_int get_part_elem_conn (// halo sorted
    fmr::Local_int* node_conn, const fmr::Local_int* part_elem_dims
  ) noexcept {
    return T::calc_part_elem_conn(node_conn, part_elem_dims, P);
  }
  static fmr::Local_int get_part_node_coor (// returns halo_elem_n
    F* node_coor,//NOTE elems halo sorted, nodes not.
    const F* tile_size,
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int part_d,
    const F* part_orig = nullptr
  ) noexcept {
    return T::calc_part_node_coor(node_coor,
      tile_size, part_elem_dims, P, part_d, part_orig);
  }
  static fmr::Local_int get_part_vert_coor (// returns halo_elem_n
     F* vert_coor,//NOTE elems halo sorted, nodes not.
    const F* tile_size,
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int part_d,
    const F* part_orig = nullptr
  ) noexcept {
    return T::calc_part_vert_coor(vert_coor,
      tile_size, part_elem_dims, P, part_d, part_orig);
  }
  //// Get a whole mesh, conn & coor (for export and testing)
  static fmr::Local_int get_part_mesh (// returns halo_elem_n
    fmr::Local_int* node_conn, F* node_coor,//NOTE elems halo sorted, nodes not.
    const F* tile_size,
    const fmr::Local_int* part_elem_dims,
    const fmr::Dim_int part_d,
    const F* part_orig = nullptr
  ) noexcept {
    return T::calc_part_mesh(node_conn, node_coor,
      tile_size, part_elem_dims, P, part_d, part_orig);
  }
  private:// ==================================================================
  template <class S>
  static constexpr auto calc_part_elem_n (
    const fmr::Local_int* dims, int) noexcept
    -> decltype(S::calc_tile_part_elem_n (dims)) {
    return S::calc_tile_part_elem_n (dims);
  }
  template <class S>
  static constexpr fmr::Local_int calc_part_elem_n (
    const fmr::Local_int* dims, long) noexcept {
    return S::tile_elem_n
    * ((dims[0] > 0 && S::tile_d > 0) ? dims[0] : 0)
    * ((dims[1] > 0 && S::tile_d > 1) ? dims[1] : 1)
    * ((dims[2] > 0 && S::tile_d > 2) ? dims[2] : 1);
  }
  template <class S>
  static constexpr auto calc_elem_node_n (int) noexcept
    -> decltype(S::calc_tile_elem_node_n (P)) {
    return S::calc_tile_elem_node_n (P);
  }
  template <class S>
  static constexpr fmr::Local_int calc_elem_node_n (long) noexcept {
    return S::tile_vert_n + (P - 1) * S::tile_edge_n
      + (P == 3 ? S::tile_vols_n * (S::tile_tris_n + S::tile_quad_n) : 0);
  }
};//end Elem
//
} } }//end femera::grid::tile:: namespace

#include "Tile.ipp"

#endif
//end FEMERA_HAS_GRID_TILE_HPP
