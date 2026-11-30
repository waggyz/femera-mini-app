#ifndef FEMERA_HAS_CALC_SPCG_IPP
#define FEMERA_HAS_CALC_SPCG_IPP

namespace femera {
  inline
  calc::PCGs::PCGs (const femera::Work::Core_ptrs_t core)
  noexcept : Calc (core) {
    this->name      ="Femera preconditioned conjugate gradient (PCG) solver";
    this->abrv      ="pcg";
    this->task_type = task_cast (Task_type::PCGs);
  }
  inline
  void calc::PCGs::task_init (int*, char**) {
    this->set_init (true);
  }
  inline
  void calc::PCGs::task_exit () {
  }
}//end femera namespace

//end FEMERA_HAS_CALC_SPCG_IPP
#endif
