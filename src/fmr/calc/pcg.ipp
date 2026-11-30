#ifndef FMR_HAS_CALC_PCG_IPP
#define FMR_HAS_CALC_PCG_IPP


namespace fmr { namespace calc {

template <typename F, typename G> static constexpr
void pcg_kern_init_b_ref (F* p, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept {
  // p = Minv * r : initial gradient descent direction (p)
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    p[i] = F(Minv[i]) * r[i];
  }
}

} }//end namespace fmr::calc

#undef FMR_DEBUG
//end FMR_HAS_CALC_PCG_IPP
#endif
