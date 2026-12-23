#include "Pent.hpp"

namespace femera { namespace grid { namespace elem {
    /*
    C++11 requires redundant declaration/definition for constexpr arrays to 
    reference them later.
    */
    constexpr fmr::Local_int Pent::tris_vert_conn [];
    constexpr fmr::Local_int Pent::bars_vert_conn [];
    //constexpr fmr::Local_int Pent::vert_conn [];
    //
    constexpr fmr::Geom_float Pent::vert_coor [];
    constexpr fmr::Geom_float Pent::coor_vert [];
    #if 0
    //TODO these need to be declared as constexpr arrays as well
    constexpr fmr::Geom_float Pent::coor_tet10 [];
    constexpr fmr::Geom_float Pent::tet10_coor [];
    constexpr fmr::Geom_float Pent::coor_tet20 [];
    constexpr fmr::Geom_float Pent::tet20_coor [];
    #endif
    //
    constexpr fmr::Phys_float Pent::intg_1_ptwt [];
    constexpr fmr::Phys_float Pent::intg_4_ptwt [];
    constexpr fmr::Phys_float Pent::intg_5_ptwt [];
    constexpr fmr::Phys_float Pent::intg_10_ptwt [];
    constexpr fmr::Phys_float Pent::intg_11_ptwt [];
    //
} } }//end femera::grid::elem namespace
