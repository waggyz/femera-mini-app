# Femera data handling

**Data handling types and enums defined in `src/fmr/fmr.hpp`**

Note that the `Data_item` enum is used only for internal Femera and Pymera data identification. The underlying integer is not meant for external use, and may change without notice or Femera/Pymera version number increment. Both Femera and Pymera populate their enums and associated metadata from `data/src/data-type.csv`.

- `fmr::File_name_t` (`std::string`):
- `fmr::Data_name_t` (`std::string`):
- `fmr::Vals_name_t` (`std::string`):
- `fmr::Vals_type` (`Enum`):
- `fmr::Data_item` (`Enum`): has corresponding lookup tables indexed on the underlying type of this Enum.
  - `fmr::vals_type` (`fmr::Vals_type`):
  - `fmr::vals_name` (`fmr::Vals_name_t`):
  - `fmr::vals_info` (`std::string`):
  - There is an END marker for extension, such that acessors can check if an index is greater than the index of the Enum END marker, and, if so, move on to check additional dynamic `Data_item` structures.

**CRTP `Data` classes**

- `Data<File>`: generic interface to the stored, procedurally-generated, and in-memory data clases below.

**`Data` file format specializations**

- `Data<Logs>`, Femera parallel logging interface to `stout`, `stderr`, and log file redirects
- `Data<Dlim>`, delimited (e.g., CSV) data file handler
- `Data<Text>`, text file handler
- `Data<Cgns>`, `Data<Gmsh>`, `Data<Moab>`, `Data<Pets>`: interfaces to external data providers
- `Data<Wsvg>`, `Data<Wpov>`, `Data<Winp>`,: proposed write-only data format interfaces for SVG, POV-Ray, and Abaqus INP files, respectively.

**`Data` generators**

- `Data<Tile>`, finite element structured mesh data generator

**`Data` DRAM managers**

Typically, a scalar `Data_item` will be stored in a member variable of another Femera class, while a `Data_item` array will be accessed through the `Data` DRAM management classes below. These aligned and padded DRAM data structures often act as thread-local DRAM buffers of stored file data.

- `Data<Bank>`: 
- `Data<Vals>`: 
- `Data<Bulk>`: 