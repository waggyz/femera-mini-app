#!/usr/bin/env bats

setup() {
  load '../external/bats-support/load.bash'
  load '../external/bats-assert/load.bash'
  repo="$(cd "$BATS_TEST_DIRNAME/.." && pwd)"
  cd "$BATS_TEST_TMPDIR"
  ln -s "$repo/Makefile" Makefile
  ln -s "$repo/examples" examples
  ln -s "$repo/tools" tools
  ln -s "$repo/data" data
  ln -s "$repo/.md5" .md5
  : > config.local
  mkdir -p src/femera/task
  for name in Errs Test task/Jobs; do
    printf '#pragma once\n' > "src/femera/$name.hpp"
    printf '#include "%s.hpp"\n' "${name##*/}" > "src/femera/$name.cpp"
  done
  printf '#pragma once\nint thing();\n' > src/femera/Thing.hpp
  printf '#include "Thing.hpp"\n#include "detail.hpp"\nint thing() { return VALUE; }\n' > src/femera/Thing.cpp
  printf '#define VALUE 1\n' > src/femera/detail.hpp
  printf '#pragma once\nint other();\n' > src/femera/Other.hpp
  printf '#include "Other.hpp"\nint other() { return 2; }\n' > src/femera/Other.cpp
  printf '// test fixture\n' > src/femera/Thing.gtst.cpp
  printf '// test fixture\n' > src/femera/Other.gtst.cpp
  printf '#pragma once\n' > src/femera/femera.hpp
  printf '#include "Thing.hpp"\n#include "Other.hpp"\nint main() { return thing() + other() != 3; }\n' > src/femera/mini.cpp
  make_check=(make --no-print-directory CPUMODEL=incremental ENABLE_MPI=OFF
    'MAKE=make --no-print-directory -o intro -o build-done'
    CXX=g++ ENABLE_GCC_PROFILE=OFF ENABLE_LTO=OFF ENABLE_OMP=OFF
    "PREFIX=$BATS_TEST_TMPDIR/install"
    ENABLE_ZYCLOPS=OFF ENABLE_LIBNUMA=OFF ENABLE_GOOGLETEST=OFF
    ENABLE_VALGRIND=OFF ENABLE_INLINE_REPORT=OFF ENABLE_PYMERA=OFF
    'CXXFLAGS=-std=c++14 -MMD -MP' FMRFLAGS= LDLIBS= label_test=
    ADD_TO_PATH= ADD_TO_LDPATH= ADD_TO_LDRUN= JLIM=-j4 JPAR=-j1
    'FMROUTS=build/incremental/femera/Thing.gtst.out build/incremental/femera/Other.gtst.out')
}

@test "clean build retains objects and rebuilds only changed dependencies" {
  run "${make_check[@]}" clean
  assert_success
  mkdir -p build/incremental/femera/task build/stage/incremental/lib
  touch build/incremental/femera.flags

  run "${make_check[@]}" -o intro -o build-done mini
  assert_success
  [[ -f build/incremental/femera/Thing.o ]]
  [[ -f build/incremental/femera/Other.o ]]
  [[ -x build/incremental/mini ]]
  run build/incremental/mini
  assert_success
  thing_time=$(stat -c %y build/incremental/femera/Thing.o)
  other_time=$(stat -c %y build/incremental/femera/Other.o)
  mini_time=$(stat -c %y build/incremental/mini)

  run "${make_check[@]}" -o intro -o build-done mini
  assert_success
  [[ "$output" != *"g++ -c "* ]]
  [[ "$output" != *"gcc-ar rcs"* ]]
  [[ $(stat -c %y build/incremental/femera/Thing.o) == "$thing_time" ]]
  [[ $(stat -c %y build/incremental/femera/Other.o) == "$other_time" ]]
  [[ $(stat -c %y build/incremental/mini) == "$mini_time" ]]

  sleep 1
  touch src/femera/detail.hpp
  run "${make_check[@]}" -o intro -o build-done mini
  assert_success
  [[ $(stat -c %y build/incremental/femera/Thing.o) != "$thing_time" ]]
  [[ $(stat -c %y build/incremental/femera/Other.o) == "$other_time" ]]
  [[ $(stat -c %y build/incremental/mini) != "$mini_time" ]]
  thing_time=$(stat -c %y build/incremental/femera/Thing.o)
  mini_time=$(stat -c %y build/incremental/mini)

  sleep 1
  touch src/femera/Other.cpp
  run "${make_check[@]}" -o intro -o build-done mini
  assert_success
  [[ $(stat -c %y build/incremental/femera/Thing.o) == "$thing_time" ]]
  [[ $(stat -c %y build/incremental/femera/Other.o) != "$other_time" ]]
  [[ $(stat -c %y build/incremental/mini) != "$mini_time" ]]
  run build/incremental/mini
  assert_success
}
