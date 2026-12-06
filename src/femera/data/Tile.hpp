#ifndef FEMERA_DATA_TILE_HPP
#define FEMERA_DATA_TILE_HPP

#include "../Data.hpp"
//#include "../../fmr/form.hpp"

namespace femera { namespace data {
  class Tile;// Derive a CRTP concrete class from File.
  class Tile final: public Data <Tile> { friend class Data;
  public:
  private:
    Tile (femera::Work::Core_ptrs_t) noexcept;
    Tile () =delete;//NOTE Use the constructor above.
  private:
    void task_init (int* argc, char** argv);
    void task_exit ();
    bool does_file (const fmr::Data_name_t&){return false;}//TODO to .?pp
  };
} }//end femera::data:: namespace

#include "Tile.ipp"

//end FEMERA_DATA_TILE_HPP
#endif
