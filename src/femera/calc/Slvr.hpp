#ifndef FEMERA_HAS_CALC_SLVR_HPP
#define FEMERA_HAS_CALC_SLVR_HPP

#include "../Calc.hpp"

namespace femera { namespace calc {
  class Slvr;// Derive a CRTP concrete class from Test.
  class Slvr final: public Calc<Slvr> { friend class Calc;// Interface to Slvr class
  private:
//    void scan      (int* argc, char** argv);
    void task_init (int* argc, char** argv);
    void task_exit ();
  private:
    Slvr (femera::Work::Core_ptrs_t) noexcept;
    Slvr () =delete;//NOTE Use the constructor above.
  };
} }//end femera::calc:: namespace

#include "Slvr.ipp"

//end FEMERA_HAS_CALC_SLVR_HPP
#endif
