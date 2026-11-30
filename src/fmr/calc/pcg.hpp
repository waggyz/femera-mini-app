#ifndef FMR_HAS_CALC_PCG_HPP
#define FMR_HAS_CALC_PCG_HPP

#include "../fmr.hpp"

#include <cmath>
#include <limits>
#include <immintrin.h>

namespace fmr { namespace calc {

template <typename F, typename G>
void pcg_kern_init_b_ref (F* p, const G* Minv, const F* r,
  const fmr::Local_int dofs_n) noexcept;

} }//end namespace fmr::calc

#include "pcg.ipp"

#endif
//end FMR_HAS_CALC_PCG_HPP
