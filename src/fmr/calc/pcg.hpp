#ifndef FMR_HAS_CALC_PCG_HPP
#define FMR_HAS_CALC_PCG_HPP

#include "../fmr.hpp"

#include <cmath>
#include <limits>
#include <immintrin.h>

namespace fmr { namespace calc {
//
// General kernels return the most performant implementation available.
// These are defined here.
//
template <typename F=fmr::Phys_float> inline static constexpr
F pcgs_kern_iter_a
  (const F* p, const F* f, const fmr::Local_int dofs_n) noexcept {
      return (pcgs_kern_iter_a_ref(p, f, dofs_n));
  }
  // Reference and variant implementations to test ============================
  // These are only declared here. They are defined in pcg.ipp.
  // *_ref            : reference implementation of the kernel.
  // *_1, *_avx, etc. : alternative implementations of the kernel.
  //
  // Sometimes kernels are merged, for example:
  // pcg_kern_iter_gh_ref merges kernels _g_ref and _h_ref into a single kernel.
  // This still requires pcg_kern_iter_gh defined above for dispatch.
  //
template <typename F=fmr::Phys_float> inline static constexpr
F pcgs_kern_iter_a_ref
  (const F* p, const F* f, const fmr::Local_int dofs_n) noexcept;
//
} }//end namespace fmr::calc

#include "pcg.ipp"

#endif
//end FMR_HAS_CALC_PCG_HPP
