#include "pcg.hpp"

#include <gtest/gtest.h>

int main (int argc, char** argv) {
  return femera::test::early_main (&argc, argv);
}

TEST(FmrCalcPCG, TrivialTest) {
  EXPECT_TRUE(true);
}

constexpr bool close (double a, double b) {
  return a - b < 1e-12 && b - a < 1e-12;
}

constexpr bool check_pcg_kernels () {
  double r[] = {2.0, -4.0};
  double p[] = {0.0, 0.0};
  double z[] = {0.0, 0.0};
  double u[] = {0.0, 0.0};
  const double f[] = {1.0, 2.0};
  const float minv[] = {0.5f, 0.25f};
  fmr::calc::pcg_kern_init_b(p, minv, r, 2);
  if (!close(fmr::calc::pcg_kern_init_c(r, p, 2), 6.0) ||
      !close(fmr::calc::pcg_kern_iter_a(p, f, 2), -1.0) ||
      !close(fmr::calc::pcg_kern_iter_b(6.0, 3.0), 2.0)) return false;
  fmr::calc::pcg_kern_iter_c(r, f, 0.5, 2);
  fmr::calc::pcg_kern_iter_d(z, minv, r, 2);
  if (!close(fmr::calc::pcg_kern_iter_e(r, z, 2), 7.375)) return false;
  const auto beta = fmr::calc::pcg_kern_iter_f(3.0, 6.0);
  fmr::calc::pcg_kern_iter_g(u, p, 2.0, 2);
  fmr::calc::pcg_kern_iter_h(p, z, beta, 2);
  if (!close(u[0], 2.0) || !close(u[1], -2.0) ||
      !close(p[0], 1.25) || !close(p[1], -1.75) ||
      !close(fmr::calc::pcg_kern_i(3.0), 3.0)) return false;
  double r2[] = {2.0, -4.0};
  double z2[] = {0.0, 0.0};
  double p2[] = {1.0, -1.0};
  double u2[] = {0.0, 0.0};
  if (!close(fmr::calc::pcg_kern_iter_cde(r2, z2, f, minv, 0.5, 2), 7.375))
    return false;
  fmr::calc::pcg_kern_iter_gh(u2, p2, z2, 2.0, beta, 2);
  double r3[] = {0.0, 0.0};
  fmr::calc::pcg_kern_init_a_1(r3, f, static_cast<const fmr::calc::BCList<double, fmr::Local_int>*>(nullptr), 0, 2);
  return close(r2[0], r[0]) && close(r2[1], r[1]) &&
    close(z2[0], z[0]) && close(z2[1], z[1]) &&
    close(u2[0], u[0]) && close(u2[1], u[1]) &&
    close(p2[0], p[0]) && close(p2[1], p[1]) &&
    close(r3[0], -1.0) && close(r3[1], -2.0) &&
    close(fmr::calc::pcg_kern_iter_a(p, f, 0), 0.0);
}
static_assert(check_pcg_kernels(), "PCG kernels must work in constant expressions");

TEST(FmrCalcPCG, InitialResidualLoads) {
  const double f[] = {1.0, 2.0, 3.0};
  const fmr::calc::BCList<double, fmr::Local_int> loads{fmr::calc::BCMap<double, fmr::Local_int>{{0, 4.0}, {2, -1.0}}};
  const fmr::calc::BCList<double, fmr::Local_int> empty;
  double ref[3] = {};
  double variant[3] = {};
  fmr::calc::pcg_kern_init_a(ref, f, &loads, static_cast<fmr::Local_int>(3));
  fmr::calc::pcg_kern_init_a_1(variant, f, &loads, static_cast<fmr::Local_int>(2), static_cast<fmr::Local_int>(3));
  EXPECT_DOUBLE_EQ(ref[0], 3.0);
  EXPECT_DOUBLE_EQ(ref[1], -2.0);
  EXPECT_DOUBLE_EQ(ref[2], -4.0);
  for (int i = 0; i < 3; ++i) EXPECT_DOUBLE_EQ(variant[i], ref[i]);
  fmr::calc::pcg_kern_init_a_ref(ref, f, &empty, static_cast<fmr::Local_int>(3));
  fmr::calc::pcg_kern_init_a_1(variant, f, &empty, static_cast<fmr::Local_int>(0), static_cast<fmr::Local_int>(3));
  for (int i = 0; i < 3; ++i) {
    EXPECT_DOUBLE_EQ(ref[i], -f[i]);
    EXPECT_DOUBLE_EQ(variant[i], ref[i]);
  }
}
