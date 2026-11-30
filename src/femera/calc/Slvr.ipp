#ifndef FEMERA_HAS_CALC_SLVR_IPP
#define FEMERA_HAS_CALC_SLVR_IPP

namespace femera {
  inline
  calc::Slvr::Slvr (const femera::Work::Core_ptrs_t W)
  noexcept : Calc (W) {
    this->name      ="Femera solvers";
    this->abrv      ="slvr";
    this->task_type = task_cast (Task_type::Slvr);
  }
  inline
  void calc::Slvr::task_exit () {
  }
}//end femera namespace

//end FEMERA_HAS_CALC_SLVR_IPP
#endif
