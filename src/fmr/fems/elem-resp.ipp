#ifndef FMR_HAS_FEMS_ELEM_RESP_IPP
#define FMR_HAS_FEMS_ELEM_RESP_IPP

//#define FMR_DEBUG

namespace fmr { namespace fems { namespace elem {

template<typename F>
inline static constexpr// G = Jinv * grad (elem_d * dofs_n * conn_n ) *2 FLOP
void part_FofU_kern_G_ref (F* G, const F* jval, const F* grad,
  const fmr::Dim_int elem_d, const fmr::Dim_int conn_n)
{
  // G: conn_n x elem_d, grad: conn_n x elem_d
  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int e = 0; e < elem_d; ++e) {
      G[c * elem_d + e] = F(0);
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[c * elem_d + e] += jval[e * elem_d + d] * grad[c * elem_d + d];
      }
    }
  }
}
template<typename F>
inline static constexpr// // H = G * u (strain, potential field strength)
void part_FofU_kern_H_ref (F* H, const F* G, const F* uval,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n, const fmr::Dim_int elem_d)
{
  // G: conn_n x elem_d, u: conn_n x dofs_n, H: elem_d x dofs_n
  for (fmr::Dim_int d = 0; d < elem_d; ++d) {
    for (fmr::Dim_int f = 0; f < dofs_n; ++f) {
      H[d * dofs_n + f] = F(0);
      for (fmr::Dim_int c = 0; c < conn_n; ++c) {
        H[d * dofs_n + f] += G[c * elem_d + d] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_ref (F* G, F* H,// sequential independent loops
  const F* jinv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n) {
  //          row x col
  //    G: elem_d * conn_n,
  //    H: elem_d * dofs_n,
  // Jinv: elem_d * elem_d,
  // grad: elem_d * conn_n,
  // uval: conn_n * dofs_n
  for (fmr::Dim_int f = 0; f < elem_d; ++f) {// G = Jinv * grad
    for (fmr::Dim_int c = 0; c < conn_n; ++c) {
      G[f * conn_n + c] = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[f * conn_n + c] += jinv[d * elem_d + f] * grad[d * conn_n + c];
      }
    }
  }
  for (fmr::Dim_int d = 0; d < elem_d; ++d) {// H = G * u
    for (fmr::Dim_int f = 0; f < dofs_n; ++f) {
      H[d * dofs_n + f] = 0.0;
      for (fmr::Dim_int c = 0; c < conn_n; ++c) {
        H[d * dofs_n + f] += G[d * conn_n + c] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_1 (F* G, F* H,// merged loops
  const F* jinv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n) {
  //    G: elem_d * conn_n,
  //    H: elem_d * dofs_n,
  // Jinv: elem_d * elem_d,
  // grad: elem_d * conn_n,
  // uval: conn_n * dofs_n
  for (fmr::Dim_int i = 0; i < dofs_n * elem_d; ++i) { H[i] = 0.0;}//zero H
  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int e = 0; e < elem_d; ++e) {// G = Jinv * grad
      G[e * conn_n + c] = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[e * conn_n + c] += jinv[d * elem_d + e] * grad[d * conn_n + c];
      }
      for (fmr::Dim_int f = 0; f < dofs_n; ++f) {// H = G * u
        H[e * dofs_n + f] += G[e * conn_n + c] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_2 (F* G, F* H,// merged loops
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n) {
  //    G: elem_d * conn_n,
  //    H: elem_d * dofs_n,
  // Jinv: elem_d * elem_d transposed,
  // grad: elem_d * conn_n,
  // uval: conn_n * dofs_n
  for (fmr::Dim_int i = 0; i < dofs_n * elem_d; ++i) { H[i] = 0.0;}//zero H
  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int e = 0; e < elem_d; ++e) {// G = Jinv * grad
      G[e * conn_n + c] = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[e * conn_n + c] += jtnv[e * elem_d + d] * grad[d * conn_n + c];
      }
      for (fmr::Dim_int f = 0; f < dofs_n; ++f) {// H = G * u
        H[e * dofs_n + f] += G[e * conn_n + c] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_3 (F* G, F* H,// merged loops
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n) {
  //    G: elem_d * conn_n,
  //    H: elem_d * dofs_n,
  // Jinv: elem_d * elem_d transposed,
  // grad: conn_n * elem_d,
  // uval: conn_n * dofs_n
  for (fmr::Dim_int i = 0; i < dofs_n * elem_d; ++i) { H[i] = 0.0;}//zero H
  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int e = 0; e < elem_d; ++e) {// G = Jinv * grad
      G[e * conn_n + c] = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[e * conn_n + c] += jtnv[e * elem_d + d] * grad[c * elem_d + d];
      }
      for (fmr::Dim_int f = 0; f < dofs_n; ++f) {// H = G * u
        H[e * dofs_n + f] += G[e * conn_n + c] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_4 (F* G, F* H,// merged loops
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n) {
  //    G: conn_n * elem_d,
  //    H: elem_d * dofs_n,
  // Jinv: elem_d * elem_d transposed,
  // grad: conn_n * elem_d,
  // uval: conn_n * dofs_n
  for (fmr::Dim_int i = 0; i < dofs_n * elem_d; ++i) { H[i] = 0.0;}//zero H
  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int e = 0; e < elem_d; ++e) {// G = Jinv * grad
      G[c * elem_d + e] = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        G[c * elem_d + e] += jtnv[e * elem_d + d] * grad[c * elem_d + d];
      }
      for (fmr::Dim_int f = 0; f < dofs_n; ++f) {// H = G * u
        H[e * dofs_n + f] += G[c * elem_d + e] * uval[c * dofs_n + f];
      }
    }
  }
}
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_FofU_kern_F_ref (F* fval, const F* G, const F* S,
  const fmr::Dim_int conn_n, const fmr::Dim_int dofs_n, const fmr::Dim_int elem_d)
{
  // G: conn_n x elem_d, S: elem_d x dofs_n
  fmr::math::smat_mmul_ref(&fval[0], &G[0], &S[0], conn_n, elem_d, dofs_n);
}
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_FofU_kern_F_1 (F* fval, const F* G, const F* S,
  const fmr::Dim_int conn_n, const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n)
{
  // fval: conn_n * dofs_n, column-major
  // G: conn_n * elem_d, column-major
  // S: elem_d * dofs_n, column-major
  fmr::math::smat_mmul_ref(&fval[0], &G[0], &S[0], conn_n, elem_d, dofs_n);
}
//
} } }//end fmr::fems::elem namespace
#undef FMR_DEBUG
//end FMR_HAS_FEMS_ELEM_RESP_IPP
#endif
