#ifndef FMR_HAS_CALC_PCG_HPP
#define FMR_HAS_CALC_PCG_HPP

#include "../fmr.hpp"
#include "BCs.hpp"

namespace fmr { namespace calc {
// General kernels return the most performant implementation available.
// These are defined below.
//
// Initialization: r = b - f, p = Minv * r, zet2 = r dot p.
// Iteration: gamma = p dot f, alpha = zet2 / gamma, r -= alpha * f,
// z = Minv * r, zeta = r dot z, beta = zeta / zet2,
// u += alpha * p, p = z + beta * p, zet2 = zeta.
// The cde and gh kernels combine their respective iteration steps.
//
// Reference and variant implementations to test ============================
// These are only declared here. They are defined in pcg.ipp.
// *_ref            : reference implementation of the kernel.
// *_1, *_avx, etc. : alternative implementations of the kernel.
//
// Reference and variant implementations are defined in pcg.ipp.
//
// Sometimes kernels are merged, for example:
// pcg_kern_iter_gh_ref merges kernels _g_ref and _h_ref into a single kernel.
// This still requires pcg_kern_iter_gh defined above for dispatch.
//
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_init_a_ref (F* r, const F* f, const fmr::calc::BCList<F>* load_bc,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_init_a_1 (F* r, const F* f, const fmr::calc::BCList<F>* load_bc,
  const fmr::Local_int bc_n, const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float, typename G> inline static constexpr
void pcg_kern_init_b_ref (F* p, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_init_c_ref (F* r, const F* p, const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_a_ref (const F* p, const F* f, const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_b_ref (const F zet2, const F gamma) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_c_ref (F* r, const F* f, const F alpha,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float, typename G> inline static constexpr
void pcg_kern_iter_d_ref (F* z, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_e_ref (const F* r, const F* z, const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float, typename G> inline static constexpr
F pcg_kern_iter_cde_ref (F* r, F* z, const F* f, const G* Minv, const F alpha,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_f_ref (const F zeta, const F zet2) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_g_ref (F* u, const F* p, const F alpha,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_h_ref (F* p, const F* z, const F beta,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_gh_ref (F* u, F* p, const F* z, const F alpha, const F beta,
  const fmr::Local_int dofs_n) noexcept;
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_i_ref (const F zeta) noexcept;
//
// General kernels select an implementation. ==================================
// General kernels return the most performant implementation available.
// These are defined here.
//
// Initialization: r = b - f, p = Minv * r, zet2 = r dot p.
// Iteration: gamma = p dot f, alpha = zet2 / gamma, r -= alpha * f,
// z = Minv * r, zeta = r dot z, beta = zeta / zet2,
// u += alpha * p, p = z + beta * p, zet2 = zeta.
// The cde and gh kernels combine their respective iteration steps.
//
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_init_a (F* r, const F* f, const fmr::calc::BCList<F>* load_bc,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_init_a_ref(r, f, load_bc, dofs_n);
}
template <typename F=fmr::Phys_float, typename G> inline static constexpr
void pcg_kern_init_b (F* p, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_init_b_ref(p, Minv, r, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_init_c (F* r, const F* p, const fmr::Local_int dofs_n) noexcept {
  return pcg_kern_init_c_ref(r, p, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_a (const F* p, const F* f, const fmr::Local_int dofs_n) noexcept {
  return pcg_kern_iter_a_ref(p, f, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_b (const F zet2, const F gamma) noexcept {
  return pcg_kern_iter_b_ref(zet2, gamma);
}
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_c (F* r, const F* f, const F alpha,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_iter_c_ref(r, f, alpha, dofs_n);
}
template <typename F=fmr::Phys_float, typename G> inline static constexpr
void pcg_kern_iter_d (F* z, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_iter_d_ref(z, Minv, r, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_e (const F* r, const F* z, const fmr::Local_int dofs_n) noexcept {
  return pcg_kern_iter_e_ref(r, z, dofs_n);
}
template <typename F=fmr::Phys_float, typename G> inline static constexpr
F pcg_kern_iter_cde (F* r, F* z, const F* f, const G* Minv, const F alpha,
  const fmr::Local_int dofs_n) noexcept {
  return pcg_kern_iter_cde_ref(r, z, f, Minv, alpha, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_iter_f (const F zeta, const F zet2) noexcept {
  return pcg_kern_iter_f_ref(zeta, zet2);
}
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_g (F* u, const F* p, const F alpha,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_iter_g_ref(u, p, alpha, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_h (F* p, const F* z, const F beta,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_iter_h_ref(p, z, beta, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
void pcg_kern_iter_gh (F* u, F* p, const F* z, const F alpha, const F beta,
  const fmr::Local_int dofs_n) noexcept {
  pcg_kern_iter_gh_ref(u, p, z, alpha, beta, dofs_n);
}
template <typename F=fmr::Phys_float> inline static constexpr
F pcg_kern_i (const F zeta) noexcept {
  return pcg_kern_i_ref(zeta);
}
//
} }//end namespace fmr::calc

#include "pcg.ipp"

#endif
//end FMR_HAS_CALC_PCG_HPP
