#ifndef FMR_HAS_CALC_BCS_IPP
#define FMR_HAS_CALC_BCS_IPP

namespace fmr { namespace calc {
//
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int set_bcs (F* vals, const BCList<G>& bcs){
    const auto n = fmr::Local_int(bcs.dofs.size());
    if (n>0) {
      for (fmr::Local_int i = 0; i < n; ++i) {
        vals[bcs.dofs[i]] = F(bcs.vals[i]);// Set vals.
    } }
  return n;
}
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int set_bc0 (F* vals, const BCList<G>& bcs){// sets listed dof to 0
    const auto n = fmr::Local_int(bcs.dofs.size());
    if (n>0) {
      for (fmr::Local_int i = 0; i < n; ++i) {
        vals[bcs.dofs[i]] = F(0);// Set vals.
    } }
  return n;
}
  template <typename F=fmr::Phys_float, typename G=fmr::Phys_float> inline
  fmr::Local_int sum_bcs (F* vals, const BCList<G>& bcs){
  const auto n = fmr::Local_int(bcs.dofs.size());
    if (n>0) {
    for (fmr::Local_int i = 0; i < n; ++i) {
      vals[bcs.dofs[i]] += F(bcs.vals[i]);// Sum vals.
    } }
  return n;
}
//
} }//end namespace fmr::calc

#endif
//end FMR_HAS_CALC_BCS_IPP
