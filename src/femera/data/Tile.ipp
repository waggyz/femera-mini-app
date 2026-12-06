#ifndef FEMERA_DATA_TILE_IPP
#define FEMERA_DATA_TILE_IPP

namespace femera {
  inline
  data::Tile::Tile (const femera::Work::Core_ptrs_t core)
  noexcept : Data (core) {
    this->name      ="Femera structured mesh generator";
    this->abrv      ="tile";
    this->task_type = task_cast (Task_type::Tile);
  }
  inline
  void data::Tile::task_init (int*, char**) {
    this->set_init (false);//TODO Tile not yet implemented
  }
  inline
  void data::Tile::task_exit () {}
}//end femera namespace

//end FEMERA_DATA_TILE_IPP
#endif
