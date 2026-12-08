#ifndef FEMERA_HAS_GRID_ELEM_BARS_HPP
#define FEMERA_HAS_GRID_ELEM_BARS_HPP

#include "../Elem.hpp"
namespace femera { namespace grid { namespace elem {

//class Bars final: public Elem<Bars> { friend class Elem;
class Bars final : public Elem<Bars> {
  template <class T, fmr::Dim_int P, typename F>
  friend class Elem;
private:// Everything is private, accessible through the Elem interface.
  Bars() = default;// Constrctor is private, too. Use: Elem<Bars, 1> bars;
  //NOTE Higher-order Bars do not work unless edge nodes are tied to a
  //     higher-dimensional element.
  // Scalars ==================================================================
  static constexpr fmr::Elem_form elem_form  = fmr::Elem_form::Bars;
  static constexpr fmr::math::Poly poly_type = fmr::math::Poly::Full;
  //NOTE same as fmr::math::Poly::Serendipity for this element.
  //
  static constexpr fmr::Dim_int   elem_d = 1;
  static constexpr fmr::Dim_int   reference_coor_d = 1;
  //
  //
  static constexpr fmr::Local_int vert_n = 2;
  static constexpr fmr::Local_int edge_n = 1;
  static constexpr fmr::Local_int tris_n = 0, tri3_face_node_n = 0;
  static constexpr fmr::Local_int quad_n = 0;
  static constexpr fmr::Local_int vols_n = 0;
  //
  static constexpr fmr::Geom_float edge_l = 1.0;// total length of edges
  static constexpr fmr::Geom_float face_a = 0.0;// total surface area
  static constexpr fmr::Geom_float elem_v = 0.0;// natural element volume
  //
  // Arrays & pointers ========================================================
  // vert_conn is trivial: {0,...,get_vert_n-1}
  // elem_conn is trivial: {0,...,get_elem_n()-1}.
  //
  //NOTE the following are vertex connectivity arrays only.
  static constexpr fmr::Local_int  bars_vert_conn [Bars::vert_n] = {0,1};
  static constexpr fmr::Local_int* tris_vert_conn = nullptr;
  static constexpr fmr::Local_int* quad_vert_conn = nullptr;
  //
  template <typename F> static constexpr
  F vert_coor [vert_n] = {F(0.0), F(1.0)};
  template <typename F> static constexpr
  F coor_vert [vert_n] = {F(0.0), F(1.0)};
  // Methods ==================================================================
  //
};//end struct Bars

} } }//end femera::grid::elem:: namespace

#include "Bars.ipp"

//end FEMERA_HAS_GRID_ELEM_BARS_HPP
#endif
