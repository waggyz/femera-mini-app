#ifndef FEMERA_HAS_GRID_TILE_IPP
#define FEMERA_HAS_GRID_TILE_IPP

namespace femera { namespace grid {

namespace tile {

template <class T, typename fmr::Dim_int P, typename F>
template <typename Y>
constexpr bool Tile<T, P, F>::get_elem_shpf (
  Y* shpf, const Y* intp, const fmr::Local_int intp_n) {
  using Element = elem::Elem<typename T::element_type, P, Y>;
  return Element::get_poly_func_vals(shpf, intp, Element::get_node_n(), intp_n);
}

template <class T, typename fmr::Dim_int P, typename F>
template <typename Y>
constexpr bool Tile<T, P, F>::get_elem_shpg (
  Y* shpg, const Y* intp, const fmr::Local_int intp_n) {
  using Element = elem::Elem<typename T::element_type, P, Y>;
  return Element::get_poly_node_grad(shpg, intp, Element::get_node_n(), intp_n);
}

} } }//end femera::grid::tile namespace

//end FEMERA_HAS_GRID_TILE_IPP
#endif
