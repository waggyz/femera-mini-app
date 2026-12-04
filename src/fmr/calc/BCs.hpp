#ifndef FMR_HAS_CALC_BCS_HPP
#define FMR_HAS_CALC_BCS_HPP

#include "../fmr.hpp"

#include <map>
#include <vector>

namespace fmr { namespace calc {
//
FMR_WARN_INLINE_OFF
template <typename F=fmr::Phys_float, typename I=fmr::Local_int>
using BCMap = std::map<I, F>;// DOF id, value
//
template <typename F=fmr::Phys_float, typename I=fmr::Local_int>
struct BCList {
public:
  std::vector<I> dofs;
  std::vector<F> vals;
  //
  BCList () : dofs(), vals() {}
  BCList (const BCMap<F, I>& bc_map)
  : dofs(bc_map.size()), vals(bc_map.size()) {
    // construct from BCMap
    std::size_t i = 0;
    for (const auto& bc : bc_map) {
      dofs[i] = bc.first;
      vals[i] = bc.second;
      ++i;
    }
  }
private:
};
template <typename F=fmr::Phys_float, typename I=fmr::Local_int>
class BCs {
public:
BCs() : dofs_n(1), bc_map() {}
BCs(I n) : dofs_n(n), bc_map() {}
//NOTE for structure of arrays (SoA): dofs are stored consecutively for each node, i.e., node * dofs_n + dof
I get_node_dofs() const { return dofs_n; }
I set_node_dofs(I n) { dofs_n = n; return dofs_n; }
//
F set_bc(I dof, F val) {
  bc_map[dof] = val;
  return bc_map[dof];
}
F set_bc(I node, I dof, F val) {
  bc_map[node * dofs_n + dof] = val;
  return bc_map[node * dofs_n + dof];
}
F sum_bc(I dof, F val) {
  if (bc_map.find(dof) == bc_map.end()) {
    bc_map[dof] = F(0);
  }
  bc_map[dof] += val;
  return bc_map[dof];
}
F sum_bc(I node, I dof, F val) {
  const I idx = node * dofs_n + dof;
  if (bc_map.find(idx) == bc_map.end()) {
    bc_map[idx] = F(0);
  }
  bc_map[idx] += val;
  return bc_map[idx];
}
BCList<F, I> get_bc_list() const {
  return BCList<F, I>(bc_map);
}
BCList<F, I> get_bc_list(const BCMap<F, I>& bcmap) const {
  return BCList<F, I>(bcmap);
}
private:
I dofs_n = 1;
BCMap<F, I> bc_map;
};
FMR_WARN_INLINE_ON
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int set_bcs (F* vals, const BCList<G>& bcs);
  //
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int set_bc0 (F* vals, const BCList<G>& bcs);
  //
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int sum_bcs (F* vals, const BCList<G>& bcs);
//
} }//end namespace fmr::calc

#include "BCs.ipp"

#endif
//end FMR_HAS_CALC_BCS_HPP
