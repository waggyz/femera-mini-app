#ifndef FMR_HAS_CALC_PCG_IPP
#define FMR_HAS_CALC_PCG_IPP


namespace fmr { namespace calc {

template <typename F=fmr::Phys_float> static constexpr
F pcgs_kern_iter_a_ref
  (const F* p, const F* f, const fmr::Local_int dofs_n) noexcept {
  // gamma = p dot f : reduce
  F gamma = F(0);
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    gamma += p[i] * f[i];
  }
  return gamma;
}

} }//end namespace fmr::calc

#undef FMR_DEBUG
//end FMR_HAS_CALC_PCG_IPP
#endif
