#ifndef FEMERA_HAS_FILE_HPP
#define FEMERA_HAS_FILE_HPP

#include "../Data.hpp"

// form.hpp and unistd.h needed by File.ipp variadic template methods
#include "../../fmr/form.hpp"
/*
 * Variadic read/save/send methods in File.ipp package heterogenous
 * data into a fmr::Vals structure (or std::string)
 * then call a non-variadic member function in File.cpp to pass it on to a
 * specialized handler (in, e.g., Text.cpp, Dlim.cpp, Logs.cpp, Cgns.cpp,...).
 */
namespace femera { namespace data {
  class File;// Derive as a CRTP concrete class from Data.
  class File final: public Data <File> { friend class Data;// interface to Data classes
  // handles Bank, Dlim, Logs, Text, Tile internal;
  // and CGNS, Gmsh, Moab, Pets external data handlers.
  // Bank : Vals : Bulk : hierarchy handles internal data (RRAM) organization.
  // - Vals are thread-local.
  // - Bulk are low-level allocators.
  private:
    using css = const std::string;// for convenience
  public:
    bool in_filesystem (const fmr::File_name_t& path);// Check if file/folder exists.
    //
    //TODO replace following with generics: bool did_init(fmr::Logs)
    bool did_logs_init () noexcept;// true if first Logs initialized ok
    fmr::Dim_int get_verb () noexcept;// gets logs verbosity
    fmr::Dim_int set_verb (fmr::Dim_int) noexcept;// sets logs verbosity
    // Replace above with:
    //e.g., Task_type::Logs, Data_item::Verbosity, ...
    fmr::Dim_int get (const femera::Task_type, const fmr::Data_item) noexcept;
    fmr::Dim_int set (const femera::Task_type,
      const fmr::Data_item, fmr::Dim_int) noexcept;
    //
    bool can_send (const fmr::Data_name_t&);
    // send (..) methods append data and return bytes sent
    // Task_type and Data_item are implied by Data_name_t:
    template <typename ...Args>
    fmr::Global_int send (const fmr::Data_name_t&,// fmr::Data_type::Logs_line
      const css& lab1, const css& lab2, const css& lab3, const css& form, Args...);
    //
    fmr::Global_int send (const fmr::Data_name_t&,// fmr::Data_type::Text_line
      const css& text) noexcept;
#if 0
    
    bool open (const fmr::File_name_t path) noexcept;
    //
    std::size_t make (const fmr::Data_name_t, ...);// new_data () <-- BETTER!
    std::size_t init (const fmr::Data_name_t, ...);// ini_data ()
    std::size_t read (const fmr::Data_name_t, ...);// get_data ()
    std::size_t save (const fmr::Data_name_t, ...);// set_data (), clr_data
    std::size_t send (const fmr::Data_name_t, ...);// add_data ()
    std::size_t toss (const fmr::Data_name_t, ...);// del_data ()
#endif
#if 0
    template <typename D>
    std::size_t fmr::Global_int send (const fmr::Data_type, const D data)
    noexcept;// Data_type provides typeof the data expected for send (for cast?).
    template <typename V>
    std::size_t fmr::Global_int send (const fmr::Data_name_t&,// fmr::Data_type::Text_line
      std::size_t size)// use for new array in, e.g.,  databank
    noexcept;
#endif
  public:
    void task_init (int* argc, char** argv);
    void task_exit ();
  public:
    File (femera::Work::Core_ptrs_t) noexcept;
    File () = delete;//NOTE Use the constructor above.
#if 0
  private:
    std::unordered_map <File_id, Page_dims> file_data = {};
#endif
#if 0
  private:
    Path_list_t inp_file_list ={};// initialize these from command line args
    Path_list_t out_file_list ={};//                   ""
    Path_list_t log_file_list ={};
    Path_list_t err_file_list ={};
#endif
#if 0
  private:
    using Dt  = fmr::Data_type;
    using Ft  = fmr::File_type;// fmr::File_type::Auto : by extension
    using Fnl = std::deque <std::string>;
  public:
    void set_default (Ft);
    //
    List_file_id  add_file (Fnl& name_list, Dt =Dt::All, Ft =Ft::Auto);
    List_file_id  inp_file (Fnl& name_list, Dt =Dt::All, Ft =Ft::Auto);
    List_file_id  out_file (Fnl& name_list, Dt =Dt::All, Ft =Ft::Auto);
#endif
#if 0
    List_file_id scan_file (Fnl& name_list={""}, Dt =Dt::All, Ft =Ft::Auto);
    List_file_id read_file (Fnl& name_list={""}, Dt =Dt::All, Ft =Ft::Auto);
    void         save_file (Fnl& name_list={""}, Dt =Dt::All, Ft =Ft::Auto);
    void         send_file (Fnl& name_list={""}, Dt =Dt::All, Ft =Ft::Auto);
    //List_file_id toss_file (Fnl& name_list={""}, Dt =Dt::All, Ft =Ft::Auto);
#endif
  };//
} }//end femera::data namespace
  //
#include "File.ipp"

//end FEMERA_HAS_FILE_HPP
#endif
