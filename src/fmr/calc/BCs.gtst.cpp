#include "BCs.hpp"

#include <gtest/gtest.h>

int main (int argc, char** argv) {
  return femera::test::early_main (&argc, argv);
}

TEST(FmrCalcBCs, TrivialTest) {
  EXPECT_TRUE(true);
}

