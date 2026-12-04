#ifndef FMR_HAS_CALC_BCS_HPP
#define FMR_HAS_CALC_BCS_HPP

#include "../fmr.hpp"

#include <map>
#include <vector>
#include <unordered_map>

namespace fmr { namespace calc {
//
  template <typename F=fmr::Phys_float, typename I=fmr::Local_int>
  using BCMap = std::map<I, F>;// DOF id, value
  //
  template <typename F=fmr::Phys_float, typename I=fmr::Local_int>
  struct BCList {
    std::vector<I> dofs;
    std::vector<F> vals;
    BCList () : dofs(), vals() {}
    BCList (const BCMap<F, I>& bc_map)
    : dofs(bc_map.size()), vals(bc_map.size()) {// construct from BCMap
      std::size_t i = 0;
      for (const auto& bc : bc_map) {
        dofs[i] = bc.first;
        vals[i] = bc.second;
        ++i;
      }
    }
  };
//
template <typename I, typename F>
class BCs {
public:
BCs() = default;
BCs(I n) : dofs_n(n) {}
//
I get_node_dofs() const { return dofs_n; }
I set_node_dofs(I n) { dofs_n = n; return dofs_n; }
//
private:
I dofs_n = 1;
//
};
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int set_bcs (F* vals, const fmr::calc::BCList<G>& bcs){
    const auto n = fmr::Local_int(bcs.dofs.size());
    if (n>0) {
      for (fmr::Local_int i = 0; i < n; ++i) {
        vals[bcs.dofs[i]] = F(bcs.vals[i]);// Set vals.
    } }
  return n;
}
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int set_bc0 (F* vals, const fmr::calc::BCList<G>& bcs){// sets listed dof to 0
    const auto n = fmr::Local_int(bcs.dofs.size());
    if (n>0) {
      for (fmr::Local_int i = 0; i < n; ++i) {
        vals[bcs.dofs[i]] = F(0);// Set vals.
    } }
  return n;
}
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int sum_bcs (F* vals, const fmr::calc::BCList<G>& bcs){
  const auto n = fmr::Local_int(bcs.dofs.size());
    if (n>0) {
    for (fmr::Local_int i = 0; i < n; ++i) {
      vals[bcs.dofs[i]] += F(bcs.vals[i]);// Sum vals.
    } }
  return n;
}
//
} }//end namespace fmr::calc

#include "BCs.ipp"

#endif
//end FMR_HAS_CALC_BCS_HPP
