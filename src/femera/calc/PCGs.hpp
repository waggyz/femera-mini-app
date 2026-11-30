#ifndef FEMERA_HAS_CALC_SPCG_HPP
#define FEMERA_HAS_CALC_SPCG_HPP

#include "../Calc.hpp"

namespace femera { namespace calc {
  class PCGs;// Derive a CRTP concrete class from Calc.
  class PCGs final: public Calc<PCGs> { friend class Calc;
  private:
    void task_init (int* argc, char** argv);
    void task_exit ();
  private:
    PCGs (femera::Work::Core_ptrs_t) noexcept;
    PCGs () =delete;//NOTE Use the constructor above.
  };
} }//end femera::calc:: namespace

#include "PCGs.ipp"

//end FEMERA_HAS_CALC_SPCG_HPP
#endif
