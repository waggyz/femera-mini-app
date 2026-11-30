#ifndef FMR_HAS_SMAT_HPP
#define FMR_HAS_SMAT_HPP
// Small matrix utilities: 1x1, 2x2, 3x3, 4x4

#include "math.hpp"

#include <immintrin.h>

namespace fmr { namespace math {
  /**
   * Small matrix inverse functions return:
   *  1 for singular,
   * -1 for negative determinant
   *  0 for nonnegative det.
   * 
   *_ref variants are the gold standard for correctness,
   * and baseline for performance comparisons.
   *
   *_a, *_b,... are scalar-coded variants that may be more performant.
   *_avx, _avx2, _256, are variants optimized for specific SIMD instruction sets.
   *
   * The function exposed without a suffix is the default variant for general use.
   * 
   * Actual performance is tested in smat.perf.gtst so the fastest variant
   * can be identified empirically.
   */

// Generalized functions call the most performant implementation. =============
template <fmr::Dim_int D, typename F> static inline
F smat_det (const F* mat) noexcept;

template <fmr::Dim_int D, typename F> static inline// matrix inverse transposed & determinant
int smat_invt_det (F* invt_det, const F* mat) noexcept;

// Pseudo-inverse of a D x 1 column, stored as a 1 x D row.
template <fmr::Dim_int D, typename F> static inline
int smat_pinv_col_ref (F* pinv, const F* col) noexcept;
#if 0
//TODO Remove to simplify the header, keep only the generalized functions and test variants
// Default variants call the most performant implementation. ==================
template <typename F> static inline
F m3x3_det (const F* mat);

template <typename F> static inline// matrix inverse transposed & determinant
int m3x3_invt_det (F* invt_det, const F* mat);
#endif
// Reference & test variants ==================================================
// These are exposed here so they can be tested in situ where used.
template <typename F> static inline
F m3x3_det_ref (const F* mat) noexcept;

template <typename F> static inline
F m4x4_det_ref (const F* mat) noexcept;


template <typename F> static inline
int m1x1_inv_ref (F* inv, const F* mat) noexcept;

template <typename F> static inline// matrix inverse & determinant
int m1x1_inv_det_ref (F* inv_det, const F* mat) noexcept;

template <typename F> static inline// matrix inverse transposed & determinant
int m1x1_invt_det_ref (F* invt_det, const F* mat) noexcept;

template <typename F> static inline
int m2x2_inv_ref (F* inv, const F* mat) noexcept;
template <typename F> static inline
int m2x2_inv_a (F* inv, const F* mat) noexcept;
template <typename F> static inline
int m2x2_inv_b (F* inv, const F* mat) noexcept;

template <typename F> static inline// matrix inverse & determinant
int m2x2_inv_det_ref (F* inv_det, const F* mat) noexcept;

template <typename F> static inline// matrix inverse transposed & determinant
int m2x2_invt_det_ref (F* invt_det, const F* mat) noexcept;

template <typename F> static inline
int m3x3_inv_ref (F* inv, const F* mat) noexcept;
template <typename F> static inline
int m3x3_inv_a (F* inv, const F* mat) noexcept;

template <typename F> static inline// matrix inverse & determinant
int m3x3_inv_det_ref (F* inv_det, const F* mat) noexcept;

template <typename F> static inline// matrix inverse transposed & determinant
int m3x3_invt_det_ref (F* invt_det, const F* mat) noexcept;
template <typename F> static inline
int m3x3_invt_det_a (F* invt_det, const F* mat) noexcept;

template <typename F> static inline
int m4x4_inv_ref (F* inv, const F* mat) noexcept;

template <typename F> static inline// matrix inverse & determinant
int m4x4_inv_det_ref (F* inv_det, const F* mat) noexcept;

template <typename F> static inline// matrix inverse transposed & determinant
int m4x4_invt_det_ref (F* invt_det, const F* mat) noexcept;

// Small matrix multiplication ------------------------------------------------
//NOTE Indices may be very small unsigned integers (8 bit).

// These do not need prod to be zeroed first.
template <typename F> static inline
int smat_mmul_ref (F* prod, const F* mat1, const F* mat2,
  fmr::Dim_int m, fmr::Dim_int n, fmr::Dim_int p) noexcept;// n is the common dimension.

template <typename F> static inline // mat1 is treated as transposed
int smat_tmul_ref (F* prod, const F* mat1, const F* mat2,
  fmr::Dim_int m, fmr::Dim_int n, fmr::Dim_int p) noexcept;

} } // namespace fmr::math

#include "smat.ipp"

//end FMR_HAS_SMAT_HPP
#endif
