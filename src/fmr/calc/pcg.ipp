#ifndef FMR_HAS_CALC_PCG_IPP
#define FMR_HAS_CALC_PCG_IPP

namespace fmr { namespace calc {
//
template <typename F> inline static constexpr
void pcg_kern_init_a_ref (F* r, const F* f, const fmr::calc::BCList<F>* load_bc,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    r[i] = -f[i];
  }
  const auto bc_n = fmr::Local_int(load_bc->dofs.size());
  for (fmr::Local_int i = 0; i < bc_n; ++i) {
    r[load_bc->dofs[i]] += F(load_bc->vals[i]);
  }
}
template <typename F> inline static constexpr
void pcg_kern_init_a_1 (F* r, const F* f, const fmr::calc::BCList<F>* load_bc,
  const fmr::Local_int bc_n, const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    r[i] = -f[i];
  }
  for (fmr::Local_int i = 0; i < bc_n; ++i) {
    r[load_bc->dofs[i]] += F(load_bc->vals[i]);
  }
}
template <typename F, typename G> inline static constexpr
void pcg_kern_init_b_ref (F* p, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    p[i] = F(Minv[i]) * r[i];
  }
}
template <typename F> inline static constexpr
F pcg_kern_init_c_ref (F* r, const F* p, const fmr::Local_int dofs_n) noexcept {
  F zet2 = F(0);
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    zet2 += r[i] * p[i];
  }
  return zet2;
}
template <typename F> inline static constexpr
F pcg_kern_iter_a_ref (const F* p, const F* f, const fmr::Local_int dofs_n) noexcept {
  F gamma = F(0);
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    gamma += p[i] * f[i];
  }
  return gamma;
}
template <typename F> inline static constexpr
F pcg_kern_iter_b_ref (const F zet2, const F gamma) noexcept {
  return zet2 / gamma;
}
template <typename F> inline static constexpr
void pcg_kern_iter_c_ref (F* r, const F* f, const F alpha,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    r[i] -= alpha * f[i];
  }
}
template <typename F, typename G> inline static constexpr
void pcg_kern_iter_d_ref (F* z, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    z[i] = F(Minv[i]) * r[i];
  }
}
template <typename F> inline static constexpr
F pcg_kern_iter_e_ref (const F* r, const F* z, const fmr::Local_int dofs_n) noexcept {
  F zeta = F(0);
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    zeta += r[i] * z[i];
  }
  return zeta;
}
template <typename F, typename G> inline static constexpr
F pcg_kern_iter_cde_ref (F* r, F* z, const F* f, const G* Minv, const F alpha,
  const fmr::Local_int dofs_n) noexcept {
  F zeta = F(0);
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    r[i] -= alpha * f[i];
    z[i] = F(Minv[i]) * r[i];
    zeta += r[i] * z[i];
  }
  return zeta;
}
template <typename F> inline static constexpr
F pcg_kern_iter_f_ref (const F zeta, const F zet2) noexcept {
  return zeta / zet2;
}
template <typename F> inline static constexpr
void pcg_kern_iter_g_ref (F* u, const F* p, const F alpha,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    u[i] += alpha * p[i];
  }
}
template <typename F> inline static constexpr
void pcg_kern_iter_h_ref (F* p, const F* z, const F beta,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    p[i] = z[i] + beta * p[i];
  }
}
template <typename F> inline static constexpr
void pcg_kern_iter_gh_ref (F* u, F* p, const F* z, const F alpha, const F beta,
  const fmr::Local_int dofs_n) noexcept {
  for (fmr::Local_int i = 0; i < dofs_n; ++i) {
    u[i] += alpha * p[i];
    p[i] = z[i] + beta * p[i];
  }
}
template <typename F> inline static constexpr
F pcg_kern_i_ref (const F zeta) noexcept {
  return zeta;
}
//
} }//end namespace fmr::calc

#endif
//end FMR_HAS_CALC_PCG_IPP
