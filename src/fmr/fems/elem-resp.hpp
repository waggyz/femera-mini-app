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
void part_fofu_kern_G_ref (F* G, const F* jval, const F* grad,
  const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n);
template<typename F>
//
inline static constexpr// // H = G * u (strain, potential field strength)
void part_fofu_kern_H_ref (F* S, const F* G, const F* uval,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n, const fmr::Dim_int elem_d);
//
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_fofu_kern_f_ref (F* fval, const F* G, const F* HS,
  const fmr::Dim_int conn_n, const fmr::Dim_int dofs_n, const fmr::Dim_int elem_d);
  //
// General interface ==========================================================
// Calls the most performant implementation
// These are defined here.
//
template<typename F>
inline static constexpr// G = Jinv * grad (elem_d * dofs_n * conn_n ) *2 FLOP
void part_fofu_kern_G (F* G, const F* jval, const F* grad,
  const fmr::Dim_int elem_d, const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n){
    part_fofu_kern_G_ref(G, jval, grad, elem_d, dofs_n, conn_n);
  }
template<typename F>
inline static constexpr// // H = G * u (strain, potential field strength)
void part_fofu_kern_H (F* S, const F* G, const F* uval,
  const fmr::Dim_int dofs_n, const fmr::Dim_int conn_n, const fmr::Dim_int elem_d){
    part_fofu_kern_H_ref(S, G, uval, dofs_n, conn_n, elem_d);
  }
template<typename F>
inline static constexpr// f = GT * S [* dV, optional possibility]
void part_fofu_kern_f (F* fval, const F* G, const F* HS,
  const fmr::Dim_int conn_n, const fmr::Dim_int dofs_n, const fmr::Dim_int elem_d){
    part_fofu_kern_f_ref(fval, G, HS, conn_n, dofs_n, elem_d);
  }
//
} } }//end fmr::fems::elem namespace

#include "elem-resp.ipp"

#undef FMR_DEBUG
#endif // FMR_FEMS_ELEM_RESP_HPP
