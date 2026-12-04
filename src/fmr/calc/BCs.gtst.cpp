#include "BCs.hpp"

#include <gtest/gtest.h>

int main (int argc, char** argv) {
  return femera::test::early_main (&argc, argv);
}

TEST(FmrCalcBCs, BCListFromMapIsSortedByDof) {
  const fmr::calc::BCMap<double, fmr::Local_int> map{{4, 2.5}, {1, -3.0}, {3, 0.0}};
  const fmr::calc::BCList<double, fmr::Local_int> list(map);

  ASSERT_EQ(list.dofs.size(), 3u);
  ASSERT_EQ(list.vals.size(), 3u);
  EXPECT_EQ(list.dofs[0], 1);
  EXPECT_EQ(list.dofs[1], 3);
  EXPECT_EQ(list.dofs[2], 4);
  EXPECT_DOUBLE_EQ(list.vals[0], -3.0);
  EXPECT_DOUBLE_EQ(list.vals[1], 0.0);
  EXPECT_DOUBLE_EQ(list.vals[2], 2.5);
}

TEST(FmrCalcBCs, BCMapStoresAndSumsValues) {
  fmr::calc::BCs<double, fmr::Local_int> bcs(3);

  EXPECT_EQ(bcs.get_node_dofs(), 3);
  EXPECT_EQ(bcs.set_node_dofs(2), 2);
  EXPECT_DOUBLE_EQ(bcs.set_bc(4, 1.5), 1.5);
  EXPECT_DOUBLE_EQ(bcs.set_bc(2, 1, -4.0), -4.0);
  EXPECT_DOUBLE_EQ(bcs.set_bc(2, 1, 7.0), 7.0);
  EXPECT_DOUBLE_EQ(bcs.sum_bc(5, 0.5), 7.5);
  EXPECT_DOUBLE_EQ(bcs.sum_bc(3, 1, 2.5), 2.5);
  EXPECT_DOUBLE_EQ(bcs.sum_bc(3, 1, -1.0), 1.5);

  const auto list = bcs.get_bc_list();
  ASSERT_EQ(list.dofs.size(), 3u);
  EXPECT_EQ(list.dofs[0], 4);
  EXPECT_EQ(list.dofs[1], 5);
  EXPECT_EQ(list.dofs[2], 7);
  EXPECT_DOUBLE_EQ(list.vals[0], 1.5);
  EXPECT_DOUBLE_EQ(list.vals[1], 7.5);
  EXPECT_DOUBLE_EQ(list.vals[2], 1.5);
}

TEST(FmrCalcBCs, GetBCListAcceptsMap) {
  fmr::calc::BCs<double, fmr::Local_int> bcs;
  const fmr::calc::BCMap<double, fmr::Local_int> map{{2, 4.0}, {0, -1.0}};

  const auto list = bcs.get_bc_list(map);
  ASSERT_EQ(list.dofs.size(), 2u);
  EXPECT_EQ(list.dofs[0], 0);
  EXPECT_EQ(list.dofs[1], 2);
  EXPECT_DOUBLE_EQ(list.vals[0], -1.0);
  EXPECT_DOUBLE_EQ(list.vals[1], 4.0);
}

TEST(FmrCalcBCs, ArrayOperationsApplyBoundaryConditions) {
  const fmr::calc::BCList<double, fmr::Local_int> bcs{
    fmr::calc::BCMap<double, fmr::Local_int>{{1, 2.5}, {3, -4.0}}
  };
  double vals[] = {10.0, 20.0, 30.0, 40.0, 50.0};

  EXPECT_EQ(fmr::calc::set_bcs(vals, bcs), 2);
  EXPECT_DOUBLE_EQ(vals[0], 10.0);
  EXPECT_DOUBLE_EQ(vals[1], 2.5);
  EXPECT_DOUBLE_EQ(vals[2], 30.0);
  EXPECT_DOUBLE_EQ(vals[3], -4.0);
  EXPECT_DOUBLE_EQ(vals[4], 50.0);

  EXPECT_EQ(fmr::calc::sum_bcs(vals, bcs), 2);
  EXPECT_DOUBLE_EQ(vals[1], 5.0);
  EXPECT_DOUBLE_EQ(vals[3], -8.0);

  EXPECT_EQ(fmr::calc::set_bc0(vals, bcs), 2);
  EXPECT_DOUBLE_EQ(vals[0], 10.0);
  EXPECT_DOUBLE_EQ(vals[1], 0.0);
  EXPECT_DOUBLE_EQ(vals[2], 30.0);
  EXPECT_DOUBLE_EQ(vals[3], 0.0);
  EXPECT_DOUBLE_EQ(vals[4], 50.0);
}

TEST(FmrCalcBCs, EmptyListLeavesArrayUnchanged) {
  const fmr::calc::BCList<double, fmr::Local_int> empty;
  double vals[] = {1.0, -2.0};

  EXPECT_EQ(fmr::calc::set_bcs(vals, empty), 0);
  EXPECT_EQ(fmr::calc::sum_bcs(vals, empty), 0);
  EXPECT_EQ(fmr::calc::set_bc0(vals, empty), 0);
  EXPECT_DOUBLE_EQ(vals[0], 1.0);
  EXPECT_DOUBLE_EQ(vals[1], -2.0);
}

