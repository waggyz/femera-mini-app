#ifndef FMR_HAS_FEMS_ELEM_RESP_IPP
#define FMR_HAS_FEMS_ELEM_RESP_IPP

//#define FMR_DEBUG

namespace fmr { namespace fems { namespace elem {

template<typename F>
inline static constexpr// G = Jinv * grad (elem_d * dofs_n * conn_n ) *2 FLOP
void part_fofu_kern_G_ref (F* G, const F* jval, const F* grad,
  const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n)
{
  fmr::math::smat_mmul_ref(&G[0], &jval[0], &grad[0], elem_d, dofs_n, conn_n);
}
template<typename F>
inline static constexpr// // H = G * u (strain, potential field strength)
void part_fofu_kern_H_ref (F* S, const F* G, const F* uval,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n, const fmr::Dim_int elem_d)
{
  fmr::math::smat_mmul_ref(&S[0], &G[0], &uval[0], dofs_n, conn_n, elem_d);
}
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr
// 2 * conn_n * elem_d * dofs_n * 2 FLOP
// Jinv: elem_d * elem_d,
// grad: elem_d * conn_n,
// uval: conn_n * dofs_n
void part_fofu_kern_GH_ref (F* G, F* H, const F* jinv, const F* grad, const F* uval,
  const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n)
{
  for (fmr::Dim_int f = 0; f < dofs_n; ++f) {// G = Jinv * grad
    for (fmr::Dim_int c = 0; c < conn_n; ++c) {
      G[f * conn_n + c] = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[f * conn_n + c] += jinv[d * elem_d + c] * grad[d * conn_n + c];
      }
    }
  }
  for (fmr::Dim_int d = 0; d < elem_d; ++d) {// H = G * u
    for (fmr::Dim_int f = 0; f < dofs_n; ++f) {
      H[d * dofs_n + f] = 0.0;
      for (fmr::Dim_int c = 0; c < conn_n; ++c) {
        H[d * dofs_n + f] += G[f * conn_n + c] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_fofu_kern_f_ref (F* fval, const F* G, const F* HS,
  const fmr::Dim_int conn_n, const fmr::Dim_int dofs_n, const fmr::Dim_int elem_d)
{
  fmr::math::smat_tmul_ref(&fval[0], &G[0], &HS[0], conn_n, dofs_n, elem_d);
}
//
} } }//end fmr::fems::elem namespace
#undef FMR_DEBUG
//end FMR_HAS_FEMS_ELEM_RESP_IPP
#endif
