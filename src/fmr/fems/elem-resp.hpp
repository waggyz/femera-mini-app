#ifndef FMR_FEMS_ELEM_RESP_HPP
#define FMR_FEMS_ELEM_RESP_HPP

#include "../smat.hpp"

//#include <immintrin.h>// for optimzaiton later, if needed

#undef FMR_DEBUG
#ifdef FMR_DEBUG
#include <iostream>
#endif

namespace fmr { namespace fems { namespace elem {

// Kernel variants for testing ================================================
// These are declared here, and defined in elem-resp.ipp.
//
template<typename F>
inline static constexpr// G = Jinv * grad (elem_d * dofs_n * conn_n ) *2 FLOP
void part_FofU_kern_G_ref (F* G, const F* jval, const F* grad,
  const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
//
template<typename F>
inline static constexpr// // H = G * u (strain, potential field strength)
void part_FofU_kern_H_ref (F* S, const F* G, const F* uval,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n, const fmr::Dim_int elem_d);
//
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_ref (F* G, F* H,// sequential independent loops
  const F* jinv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
  //
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_1 (F* G, F* H,// merged loops
  const F* jinv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_2 (F* G, F* H,// merged loops, Jinv Transposed
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_3 (F* G, F* H,// merged loops, Jinv Transposed
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
template<typename F>// H = G * u, G = Jinv * grad, returns G & H
inline static constexpr// 2 * conn_n * elem_d * dofs_n * 2 FLOP
void part_FofU_kern_GH_4 (F* G, F* H,// merged loops, Jinv Transposed
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
  //
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_FofU_kern_F_ref (F* fval, const F* G, const F* HS,
  const fmr::Dim_int conn_n, const fmr::Dim_int dofs_n, const fmr::Dim_int elem_d);
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_FofU_kern_F_1 (F* fval, const F* G, const F* HS,
  const fmr::Dim_int conn_n, const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n);
  //
// General interface ==========================================================
// Calls the most performant implementation
// These are defined here.
//
template<typename F>
inline static constexpr// G = Jinv * grad (elem_d * dofs_n * conn_n ) *2 FLOP
void part_FofU_kern_G (F* G, const F* jval, const F* grad,
  const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n){
    part_FofU_kern_G_ref(G, jval, grad, elem_d, dofs_n, conn_n);
  }
template<typename F>
inline static constexpr// // H = G * u (strain, potential field strength)
void part_FofU_kern_H (F* S, const F* G, const F* uval,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n, const fmr::Dim_int elem_d){
    part_FofU_kern_H_ref(S, G, uval, dofs_n, conn_n, elem_d);
  }
template<typename F>
inline static constexpr// G = Jinv * grad (elem_d * dofs_n * conn_n ) *2 FLOP
void part_FofU_kern_GH (F* G, F* H,// sequential independent loops
  const F* jtnv, const F* grad, const F* uval, const fmr::Dim_int elem_d,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n){
    part_FofU_kern_GH_4(G, H, jtnv, grad, uval, elem_d, dofs_n, conn_n);
  }
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_FofU_kern_F (F* fval, const F* G, const F* HS,
  const fmr::Dim_int conn_n, const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n){
    part_FofU_kern_F_1(fval, G, HS, conn_n, elem_d, dofs_n);
  }
//
} } }//end fmr::fems::elem namespace

#include "elem-resp.ipp"

#undef FMR_DEBUG
#endif // FMR_FEMS_ELEM_RESP_HPP
