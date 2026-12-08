#ifndef FMR_HAS_FMR_HPP
#define FMR_HAS_FMR_HPP

#include "macros.h"

#include <string>
#include <cstdint>
#include <array>
#include <vector>
#include <map>

namespace femera { namespace test {
  int early_main (int* argc, char** argv);//defined in femera/Test.cpp
} }// end femera::test:: namespace

namespace fmr {// inline functions defined in fmr.ipp
  template <typename E> constexpr typename
  std::underlying_type<E>::type enum2val (E e);
}//end fmr:: namespace

#include "fmr.ipp"

namespace fmr {// typdefs, constants, enums
/* prefer ints e.g. int_fast8_t, uint_least8_t, ...,  uintmax_t, uintptr_t
 *
 * This "using" syntax is preferred to "typedef" in the Google C++ Style Guide.
 * https://google.github.io/styleguide/cppguide.html#Aliases
 */
  using Bool       = bool          ;// native boolean type 
  // internal ints
  using   Exit_int = int           ;// system return code type
  using   Team_int = uintptr_t     ;// cast-compatible with MPI_comm from mpi.h
  using  Align_int = uint_fast16_t ;// in-memory data alignment (bytes)
  //
  // storable data types
  using   Char_int = char          ;// native char type in strings
  using   Bulk_int = Char_int      ;// generic serializing type can cast to std::string
  //
  // sizeof: Dim_int <= Enum_int <= Local_int <= Global_int
  using    Dim_int = uint_fast8_t  ;// space dim., hier. depth, poly. order,...
  using   Enum_int = int           ;// default enum native type
  using  Local_int = FMR_LOCAL_INT ;// local (within partition) indices
  using Global_int = FMR_GLOBAL_INT;// element ID, node ID
  //
  using   Hash_int = uint32_t      ;//TODO check CRC32, CRC64 perf (cpu,gpu)
  //
  using Perf_int   = uint_fast64_t ;// unit counters, time (ns) counters
  using Perf_float = float         ;// speed, arithmetic intensity, time (sec)
  //TODO *_float or *_fp, *_fpn?
  //NOTE fmr:: floating point types are defaults?
  using Geom_float = double        ;// includes non-inverted jac (& det? TODO)
  using Phys_float = double        ;// includes inverses of jac & det
  using Solv_float = double        ;
  using Cond_float = float         ;// preconditioning and scaling
  using Post_float = float         ;// post-processing
  using Plot_float = float         ;// visualization
  //
  using File_name_t = std::string;
  // A file name is interpreted as a series of vals or strings.
  using Vals_name_t = std::string;
  using Data_name_t = std::string;// variable (vals) or file name
  //
  enum class Vals_type : Enum_int { None=0, Error, Unknown,
    Bulk, String, Dim, Enum, Local, Global, Hash,
    Count, Perf,
    Geom, Phys, Solv, Cond, Post, Plot,//TODO Change to below
//    Grid, Phys, Calc, Cond, Post, Plot,//FIXME align with data-vals-type.inc
    end// The last item (end) is for indicating the number of enumerated values.
  };
  enum class Data_item : Enum_int { None=0, Error, Unknown,
#include "data-type-enum.inc"
    end
  };
  static const std::array <Vals_type, enum2val (Data_item::end)+1>
  vals_type = { Vals_type::None, Vals_type::Error, Vals_type::Unknown,
#include "data-vals-type.inc"
    Vals_type::None
  };
#if 1
  static const std::array <Vals_name_t, enum2val (Data_item::end)+1>
  vals_name = { "data_none", "data_err", "data_unk",
#include "data-type-name.inc"
    "END"
  };
  static const std::array <std::string, enum2val (Data_item::end)+1>
  vals_info = { "no data", "data error", "unknown data",
#include "data-type-info.inc"
    "Data_type enum end marker"
  };
#endif
  enum class Application : fmr::Enum_int { None=0, Error, Unknown,
    //#include "sims-application-enum.inc"// TODO generate from pymera
    Handler,
    Research,
    Engineering,
    Parameter_sweep,
    Sensitivity,
    UQ,
    ML,
    end
  };
  // Finite element types
  enum class Elem_form : fmr::Enum_int { None=0, Error, Unknown,
    //#include "elem-form-enum.inc"// TODO generate from pymera
    Pins, Bars, Tris, Quad, Tets, Cube,
    Ipin, IBar, ITri, IQud,
    end
  };
  static const std::array <Vals_name_t, enum2val (Elem_form::end)+1>
  elem_name = { "elem_none", "elem_err", "elem_unk",
    "Pins", "Bars", "Tris", "Quad", "Tets", "Cube",
    "Ipin", "IBar", "ITri", "IQud",
    "END"
  };
  static const std::array <Vals_name_t, enum2val (Elem_form::end)+1>
  elem_info = {
    "no finite elements", "finite element error", "unknown finite element",
    "0D point element", "1D bar element", "2D triangular element",
    "2D quadrilateral element",
    "3D tetrahedral element","3D hexahedral element",
    "1D interface pin element", "1D interface bar element",
    "2D interface triangular element", "2D interface quadrilateral element",
    "Elem_form end marker"
  };
  // Finite element structured mesh  types
  enum class Tile_form : fmr::Enum_int { None=0, Error, Unknown,
    //#include "tile-form-enum.inc"// TODO generate from pymera
    Bar1, Bar5,
    end
  };
  static const std::array <Vals_name_t, enum2val (Tile_form::end)+1>
  tile_name = { "tile_none", "tile_err", "tile_unk",
    "Bar1", "Bar5",
    "END"
  };
  static const std::array <Vals_name_t, enum2val (Tile_form::end)+1>
  tile_info = {
    "no finite element structured mesh", "finite element structured mesh error",
    "unknown finite element structured mesh",
    "1D structured bar mesh", "2D structured bar (truss) mesh",
    "Tile_form end marker"
  };
  //
}//end fmr:: namespace
//
namespace fmr {

  // Set a random seed, primarily for test reproducibility.
#ifdef FMR_RAND_SEED
  static const unsigned int rand_seed = FMR_RAND_SEED;
#else
  static const unsigned int rand_seed = 309;// default seed for reproducibility
#endif
 /*
  * Data_name_t: sim, part, file, directory, or other data collection path and
  * (base) name.
  * The base name, Vals_type (or vals name), and an integer index (e.g.
  * partition number or thread ID), together identify a data item (and a format
  * handler if appropriate) for its source, destination(s), and storage in
  * memory. Each identifier can map to an initial (input) source and final
  * (output) data destination.
  */
  // built-in data sources and destinations
  // These are patterned similar to C stdout, stderr, stdin and C++ std::out,...
  static const Data_name_t  log ="fmr:log" ;// default stdout main thread only
  static const Data_name_t  out ="fmr:out" ;// default stdout from all threads
  static const Data_name_t  err ="fmr:err" ;// default stderr from all threads
  static const Data_name_t   in ="fmr:in"  ;// default stdin to each MPI thread
  static const Data_name_t none ="fmr:none";
  static const Data_name_t null ="fmr:null";// convenient synonym of fmr::none
  //
  static const Data_name_t info ="fmr:info";
  static const Data_name_t plog ="fmr:perf";// performance log
  static const Data_name_t spam ="fmr:spam";
  static const Data_name_t dbug ="fmr:dbug";
  //
  //static const Data_name_t bank ="fmr:bank";// default bank for storing data in mem
#if 0
  static const Data_name_t perf="fmr:perf";//NOTE collides with namespace perf::
#endif
  // formats: fmr::Vals_type::Info_line, fmr::Vals_type::Text_line, ...
}//end fmr:: namespace
//end FMR_HAS_FMR_HPP
#endif
