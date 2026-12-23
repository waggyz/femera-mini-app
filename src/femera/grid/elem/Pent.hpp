#ifndef FEMERA_HAS_GRID_ELEM_PENT_HPP
#define FEMERA_HAS_GRID_ELEM_PENT_HPP

#include "Tets.hpp"

namespace femera { namespace grid { namespace elem {

struct Pent : public Elem<Pent> {//TODO Tet?
public://TODO make protected or private with friend class Elem?
  static constexpr fmr::Dim_int sims_d = 4;//TODO Remove from here?
  static constexpr fmr::Dim_int elem_d = 4;
  static constexpr fmr::Local_int vert_n = 5;
  static constexpr fmr::Local_int edge_n =10;
  static constexpr fmr::Local_int tris_n =10, tri3_face_node_n = 4;
  static constexpr fmr::Local_int quad_n = 0;
  static constexpr fmr::Local_int tets_n = 5;
  static constexpr fmr::Local_int vols_n = 1;
  //
#define sqrt2 1.4142135623731
#define sqrt1_5 1.22474487139159
  static constexpr fmr::Geom_float edge_l // total length of edges
  = 3.0 + 3.0 * sqrt2;
  static constexpr fmr::Geom_float face_a // total surface area
  = 1.5 + sqrt2 * sqrt1_5;
  static constexpr fmr::Geom_float elem_v // natural element volume
  = 1.0 / 6.0;
#undef sqrt2
#undef sqrt1_5
  //
  static constexpr
  fmr::Local_int bars_vert_conn [Elem<Bars>::get_vert_n () * edge_n]
  = {0,1, 1,2, 2,0, 3,0, 3,2, 3,1,
     0,0, 0,0, 0,0, 0,0};
  static constexpr
  fmr::Local_int tris_vert_conn [Tris::vert_n * tris_n]
  = {0,2,1, 0,1,3, 0,3,2, 1,2,3,
     0,0,0, 0,0,0, 0,0,0, 0,0,0, 0,0,0, 0,0,0};
  static constexpr
  fmr::Local_int* quad_vert_conn = nullptr;
  static constexpr
  fmr::Local_int tets_vert_conn [Tets::vert_n * tets_n]
  = {0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0};
  static constexpr
  double vert_coor [vert_n * sims_d ]// transposed coor_vert
  = {                   //            3               //
                        // vertex    /|\              //
    0.0, 0.0, 0.0, 0.0, // 0        / | \             //
    1.0, 0.0, 0.0, 0.0, // 1       2--|--1            //
    0.0, 1.0, 0.0, 0.0, // 2        \ | /     y z x   //
    0.0, 0.0, 1.0, 0.0, // 3         \|/       \|/    //
    0.0, 0.0, 0.0, 1.0  //            0         o     //
  };
  static constexpr
  double coor_vert [sims_d * vert_n]// transposed vert_coor
  = {
    0.0, 1.0, 0.0, 0.0, 0.0,
    0.0, 0.0, 1.0, 0.0, 0.0,
    0.0, 0.0, 0.0, 1.0, 0.0,
    0.0, 0.0, 0.0, 0.0, 1.0
  };
  //TODO Pent patch test mesh
  //
  //------------------------- tet shape functions ----------------------------
  //TODO Return poynomial shape function/gradient transposed?
  template <typename F> static inline// single or double
  F* calc_poly_func_4 (F f[4u], const F x[3u]);
  template <typename F> static inline
  F* calc_poly_grad_node_4 (F g[4u *3u], const F[]);// x[3u] not used; result is constant
  template <typename F> static inline
  F* calc_poly_func_10 (F f[10u], const F x[3u]);
  template <typename F> static inline
  F* calc_poly_grad_node_10 (F g[10u *3u], const F x[3u]);
  template <typename F> static inline
  F* calc_poly_func_20 (F f[20u], const F x[3u]);
  template <typename F> static inline
  F* calc_poly_grad_node_20 (F g[20u *3u], const F x[3u]);
  //TODO singularity tetrahedron element shape functions and integration rules
  //--------------------------- tet integration ------------------------------
  // Tetrahedral integration points and weights
  // for linear-shaped tetrahedra (edge nodes are interpolated),
  // the Jacobian is constant and independent of the int pt locations.
  // So, only ONE 3x3+1 (Jacobian+det) is needed for each element
  // regardless of tet element order, and it can be calculated from vert_coor
  // using the 1-point integration rule.
  // The volume of a natural tet is 1/6,
  // and is multiplied into the integration weights here.
  //
  static constexpr fmr::Local_int intg_1_n = 1;// Preferred P1
  static constexpr
  fmr::Phys_float intg_1_ptwt [4* intg_1_n] = {
#define a0 0.25
#define w0 1.0/6.0
    a0,a0,a0, w0
#undef a0
#undef w0
  };
  static constexpr fmr::Local_int intg_4_n = 4;// Preferred P2
  static constexpr
  fmr::Phys_float intg_4_ptwt [4* intg_4_n] = {
  // a0 = (5.0-    std::sqrt(5.0))/20.0 = 0.1381966011250105;
  // a1 = (5.0+3.0*std::sqrt(5.0))/20.0 = 0.5854101966249685;
#define sqrt5 2.23606797749979
#define a0 (5.0-sqrt5)/20.0
#define a1 (5.0+3.0*sqrt5)/20.0
#define w0 0.25/6.0
    a0,a0,a0, w0,
    a1,a0,a0, w0,
    a0,a1,a0, w0,
    a0,a0,a1, w0
#undef sqrt5
#undef a0
#undef a1
#undef w0
  };
  static constexpr fmr::Local_int intg_5_n = 5;// Alternate P2
  static constexpr
  fmr::Phys_float intg_5_ptwt [4* intg_5_n] = {
  //NOTE tet20s don't converge with 5-point rule
  //NOTE Triple-checked these 5-point rule values
#define a0 0.25
#define b0 0.5
#define b1 1.0/6.0
#define w0 -4.0/30.0
#define w1 9.0/120.0
    a0,a0,a0, w0,
    b0,b1,b1, w1,
    b1,b0,b1, w1,
    b1,b1,b0, w1,
    b1,b1,b1, w1
#undef a0
#undef b0
#undef b1
#undef w0
#undef w1
  };
  static constexpr fmr::Local_int intg_10_n = 10;//Preferred B3
  static constexpr
  fmr::Phys_float intg_10_ptwt [4* intg_10_n] = {
  // From Lee Shunn, Frank Ham, Symmetric quadrature rules for tetrahedra
  // based on a cubic close-packed lattice arrangement, 2012
#define a0 0.0738349017262234
#define a1 0.7784952948213300
#define b0 0.0937556561159491
#define b1 0.4062443438840510
#define w0 0.0476331348432089/6.0
#define w1 0.1349112434378610/6.0
    a0,a0,a0, w0,
    a1,a0,a0, w0,
    a0,a1,a0, w0,
    a0,a0,a1, w0,
    b1,b0,b0, w1,
    b0,b1,b0, w1,
    b0,b0,b1, w1,
    b0,b1,b1, w1,
    b1,b0,b1, w1,
    b1,b1,b0, w1
#undef a0
#undef a1
#undef b0
#undef b1
#undef w0
#undef w1
  };
  static constexpr fmr::Local_int intg_11_n = 11;//OLD B3
  static constexpr
  fmr::Phys_float intg_11_ptwt [4* intg_11_n] = {
  // This converges tet20 meshes
  // c0 = (1.0+std::sqrt(5.0/14.0))/4.0 = 0.3994035761667992
  // c1 = (1.0-std::sqrt(5.0/14.0))/4.0 = 0.1005964238332008
#define sqrt514 0.597614304667197
//std::sqrt(5.0/14.0)
#define a0 0.25
#define b0 1.0/14.0
#define b3 11.0/14.0
#define c0 (1.0+sqrt514)/4.0
#define c1 (1.0-sqrt514)/4.0
#define w0 -74.0/5625.0
#define w1 343.0/45000.0
#define w2 56.0/2250.0
    a0,a0,a0, w0,
    b0,b0,b0, w1,
    b3,b0,b0, w1,
    b0,b3,b0, w1,
    b0,b0,b3, w1,
    c1,c0,c0, w2,
    c0,c1,c0, w2,
    c0,c0,c1, w2,
    c0,c1,c1, w2,
    c1,c0,c1, w2,
    c1,c1,c0, w2
#undef sqrt514
#undef a0
#undef b0
#undef b3
#undef c0
#undef c1
#undef w0
#undef w1
#undef w2
  };
};

} } }//end femera::grid::elem:: namespace

#include "Pent.ipp"

//end FEMERA_HAS_GRID_ELEM_PENT_HPP
#endif
