#include "../fmr.hpp"
#include "elem-resp.hpp"

#include <gtest/gtest.h>

TEST(FmrFemsElemResp, TrivialTest) {
  EXPECT_TRUE(true);
}

int main (int argc, char** argv) {
  return femera::test:: early_main (&argc, argv);
}