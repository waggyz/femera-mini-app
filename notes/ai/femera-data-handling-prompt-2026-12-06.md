# Femera data handling initial implementation

There is a prototype for data handling from a previous version of Femera that has been tested and found to work reasonably well.

- #research-notes/femera-v0.2/src/Data.hpp : virtual base class interface
- #research-notes/femera-v0.2/src/Data/* : specialized implementations

The current Femera version has only a prototype sketch, a minimal placeholder implementation, with notes about possible ways forward.

- #src/femera/Data.hpp : CRTP base data handling class
- #src/femera/data/File.hpp : data handling prototype interface with some placeholder methods
- #src/femera/data/* : other files are for specialized implementations

Although Gmsh, CGNS, and other external intefaces are currently disabled in the Makefile (because of dependency issues), an internal structured mesh Data generator (Tile) can be implemented (using #src/femera/grid/Tile.*) for testing.

Please consider carefully and craft a plan to begin implementing data handling for the current version of Femera (i.e., #src/femera/Data.* and files in #src/femera/data/). This is a very early prototype, and backward compatibility is neither needed nor desired. Write the plan to a file in the #research-notes/ai-assistant/ folder.

