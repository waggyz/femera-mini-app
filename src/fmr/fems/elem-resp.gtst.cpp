#include "../fmr.hpp"
#include "elem-resp.hpp"

#include <gtest/gtest.h>

TEST(FmrFemsElemResp, TrivialTest) {
  EXPECT_TRUE(true);
}

TEST(FmrFemsElemResp, GRefAndInterfaceMatchConnectedNodeMajorGradients) {
  constexpr fmr::Dim_int elem_d = 2;
  constexpr fmr::Dim_int dofs_n = 2;
  constexpr fmr::Dim_int conn_n = 3;
  const double jtnv[elem_d * elem_d] = {1.0, 2.0, 3.0, 4.0};
  const double grad[conn_n * elem_d] = {-1.0, 2.0, 3.0, -4.0, 5.0, 6.0};
  double ref[conn_n * elem_d] = {};
  double iface[conn_n * elem_d] = {};

  fmr::fems::elem::part_FofU_kern_G_ref(
    ref, jtnv, grad, elem_d, conn_n);
  fmr::fems::elem::part_FofU_kern_G(
    iface, jtnv, grad, elem_d, conn_n);

  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int e = 0; e < elem_d; ++e) {
      double expected = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        expected += jtnv[e * elem_d + d] * grad[c * elem_d + d];
      }
      EXPECT_DOUBLE_EQ(ref[c * elem_d + e], expected);
      EXPECT_DOUBLE_EQ(iface[c * elem_d + e], expected);
    }
  }
}

TEST(FmrFemsElemResp, HRefAndInterfaceMatchConnectedNodeDisplacements) {
  constexpr fmr::Dim_int elem_d = 2;
  constexpr fmr::Dim_int dofs_n = 3;
  constexpr fmr::Dim_int conn_n = 4;
  const double G[conn_n * elem_d] = {
    1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
  const double u[conn_n * dofs_n] = {
    1.0, 0.0, -1.0,
    2.0, 3.0, 4.0,
    -2.0, 1.0, 5.0,
    6.0, -3.0, 2.0};
  double ref[elem_d * dofs_n] = {};
  double iface[elem_d * dofs_n] = {};

  fmr::fems::elem::part_FofU_kern_H_ref(
    ref, G, u, dofs_n, conn_n, elem_d);
  fmr::fems::elem::part_FofU_kern_H(
    iface, G, u, dofs_n, conn_n, elem_d);

  for (fmr::Dim_int d = 0; d < elem_d; ++d) {
    for (fmr::Dim_int f = 0; f < dofs_n; ++f) {
      double expected = 0.0;
      for (fmr::Dim_int c = 0; c < conn_n; ++c) {
        expected += G[c * elem_d + d] * u[c * dofs_n + f];
      }
      EXPECT_DOUBLE_EQ(ref[d * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(iface[d * dofs_n + f], expected);
    }
  }
}

TEST(FmrFemsElemResp, GHVariantsMatchReferenceCalculations) {
  constexpr fmr::Dim_int elem_d = 2;
  constexpr fmr::Dim_int dofs_n = 2;
  constexpr fmr::Dim_int conn_n = 3;
  const double jinv[elem_d * elem_d] = {2.0, -1.0, 0.5, 3.0};
  const double jtnv[elem_d * elem_d] = {
    jinv[0], jinv[2], jinv[1], jinv[3]};
  const double grad[elem_d * conn_n] = {
    -1.0, 3.0, 5.0, 2.0, -4.0, 6.0};
  const double grad_node_major[conn_n * elem_d] = {
    grad[0], grad[3], grad[1], grad[4], grad[2], grad[5]};
  const double u[conn_n * dofs_n] = {
    1.0, 2.0, 3.0, -1.0, 4.0, 5.0};

  double G_ref[elem_d * conn_n] = {};
  double H_ref[elem_d * dofs_n] = {};
  double G_1[elem_d * conn_n] = {};
  double H_1[elem_d * dofs_n] = {};
  double G_2[elem_d * conn_n] = {};
  double H_2[elem_d * dofs_n] = {};
  double G_3[elem_d * conn_n] = {};
  double H_3[elem_d * dofs_n] = {};
  double G_4[conn_n * elem_d] = {};
  double H_4[elem_d * dofs_n] = {};

  fmr::fems::elem::part_FofU_kern_GH_ref(
    G_ref, H_ref, jinv, grad, u, elem_d, dofs_n, conn_n);
  fmr::fems::elem::part_FofU_kern_GH_1(
    G_1, H_1, jinv, grad, u, elem_d, dofs_n, conn_n);
  fmr::fems::elem::part_FofU_kern_GH_2(
    G_2, H_2, jtnv, grad, u, elem_d, dofs_n, conn_n);
  fmr::fems::elem::part_FofU_kern_GH_3(
    G_3, H_3, jtnv, grad_node_major, u, elem_d, dofs_n, conn_n);
  fmr::fems::elem::part_FofU_kern_GH_4(
    G_4, H_4, jtnv, grad_node_major, u, elem_d, dofs_n, conn_n);

  for (fmr::Dim_int e = 0; e < elem_d; ++e) {
    for (fmr::Dim_int c = 0; c < conn_n; ++c) {
      double expected_ref = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        expected_ref += jinv[d * elem_d + e] * grad[d * conn_n + c];
      }
      EXPECT_DOUBLE_EQ(G_ref[e * conn_n + c], expected_ref);
      EXPECT_DOUBLE_EQ(G_1[e * conn_n + c], expected_ref);
      EXPECT_DOUBLE_EQ(G_2[e * conn_n + c], expected_ref);
      EXPECT_DOUBLE_EQ(G_3[e * conn_n + c], expected_ref);
      EXPECT_DOUBLE_EQ(G_4[c * elem_d + e], expected_ref);
    }
  }
  for (fmr::Dim_int d = 0; d < elem_d; ++d) {
    for (fmr::Dim_int f = 0; f < dofs_n; ++f) {
      double expected = 0.0;
      for (fmr::Dim_int c = 0; c < conn_n; ++c) {
        expected += G_ref[d * conn_n + c] * u[c * dofs_n + f];
      }
      EXPECT_DOUBLE_EQ(H_ref[d * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(H_1[d * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(H_2[d * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(H_3[d * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(H_4[d * dofs_n + f], expected);
    }
  }
}

TEST(FmrFemsElemResp, FRefAndVariantMatchGTNS) {
  constexpr fmr::Dim_int elem_d = 2;
  constexpr fmr::Dim_int dofs_n = 3;
  constexpr fmr::Dim_int conn_n = 4;
  const double G[conn_n * elem_d] = {
    1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
  const double S[elem_d * dofs_n] = {
    2.0, -1.0, 5.0, 3.0, 4.0, -2.0};
  double ref[conn_n * dofs_n] = {};
  double variant[conn_n * dofs_n] = {};
  double iface[conn_n * dofs_n] = {};

  fmr::fems::elem::part_FofU_kern_F_ref(
    ref, G, S, conn_n, dofs_n, elem_d);
  fmr::fems::elem::part_FofU_kern_F_1(
    variant, G, S, conn_n, elem_d, dofs_n);
  fmr::fems::elem::part_FofU_kern_F(
    iface, G, S, conn_n, elem_d, dofs_n);

  for (fmr::Dim_int c = 0; c < conn_n; ++c) {
    for (fmr::Dim_int f = 0; f < dofs_n; ++f) {
      double expected = 0.0;
      for (fmr::Dim_int d = 0; d < elem_d; ++d) {
        expected += G[c * elem_d + d] * S[d * dofs_n + f];
      }
      EXPECT_DOUBLE_EQ(ref[c * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(variant[c * dofs_n + f], expected);
      EXPECT_DOUBLE_EQ(iface[c * dofs_n + f], expected);
    }
  }
}

int main (int argc, char** argv) {
  return femera::test:: early_main (&argc, argv);
}