#include "../../femera.hpp"
#include "Bar1.hpp"
#include "../elem/Bars.hpp"// Used for quality test.

#include <gtest/gtest.h>

#include <type_traits>

auto  mini = fmr::new_jobs ();

fmr::Exit_int main (int argc, char** argv) {
  mini->init (&argc, argv);
  //
  //
  return mini->exit ();
}
TEST( GridTileBar1, TrivialTest ){
  EXPECT_TRUE( true );
}
namespace femera { namespace grid { namespace tile {

TEST( GridTileBar1, IsStateless ){
  EXPECT_TRUE( (std::is_empty<Tile<Bar1>>::value) );
}

TEST( TileElemBar1, ElementOrderNodeCounts ){
  EXPECT_EQ( Tile<Bar1>::get_tile_vert_n (), 2 );
  EXPECT_EQ( Tile<Bar1>::get_elem_node_n (), 2 );

  constexpr Tile<Bar1> linear;
  constexpr Tile<Bar1, 2> quadratic;
  constexpr Tile<Bar1, 3> cubic;

  EXPECT_EQ( linear.get_tile_vert_n (), 2 );
  EXPECT_EQ( quadratic.get_tile_vert_n (), 2 );
  EXPECT_EQ( cubic.get_tile_vert_n (), 2 );

  EXPECT_EQ( linear.get_elem_node_n (), 2 );
  EXPECT_EQ( quadratic.get_elem_node_n (), 3 );
  EXPECT_EQ( cubic.get_elem_node_n (), 4 );
}
TEST( GridTileBar1, TileMetadata ){
  constexpr Tile<Bar1> bar1;
  EXPECT_EQ( static_cast<fmr::Local_int>(bar1.get_elem_n ()), 1u );
  EXPECT_EQ( static_cast<fmr::Local_int>(bar1.get_elem_node_n ()), 2u );
  EXPECT_EQ( static_cast<fmr::Local_int>(bar1.get_tile_vert_n ()), 2u );
  EXPECT_EQ( bar1.get_elem_n (), 1u );
  constexpr fmr::Local_int tile0 = 0;
  constexpr fmr::Local_int tile1 = 1;
  EXPECT_EQ( tile0, 0u );
  EXPECT_EQ( tile1, 1u );
}
TEST( GridTileBar1, TileMetadataWithoutInstance ){
  EXPECT_EQ( Tile<Bar1>::get_tile_vert_n (), 2 );
  EXPECT_EQ( Tile<Bar1>::get_elem_node_n (), 2 );
  EXPECT_EQ( Tile<Bar1>::get_elem_n (), 1 );
}

struct TileDispatchTestShape {
  static constexpr bool calc_tile_vert_conn (fmr::Local_int* conn,
    fmr::Local_int tile_i, const fmr::Local_int* part_size,
    fmr::Local_int p) noexcept {
    conn[0] = tile_i + p;
    return tile_i < part_size[0];
  }
};
constexpr bool tile_dispatch_constexpr_test () {
  const Tile<TileDispatchTestShape, 3> shape;
  const fmr::Local_int part_size[1] = {4};
  fmr::Local_int conn[1] = {0};
  return shape.get_tile_vert_conn (conn, 2, part_size) && conn[0] == 5;
}
static_assert (tile_dispatch_constexpr_test (), "Tile dispatch must be constexpr");

TEST( GridTileBar1, TileJacobianDeterminantSize ){
  constexpr auto linear_size = Tile<Bar1>::get_elem_jacs_dets_size ();
  constexpr auto quadratic_size = Tile<Bar1, 2>::get_elem_jacs_dets_size ();
  constexpr auto cubic_size = Tile<Bar1, 3, float>::get_elem_jacs_dets_size ();
  static_assert (linear_size == 2 && quadratic_size == 2 && cubic_size == 2,
    "Bar Jacobians require two scalars per integration point");
  EXPECT_EQ( linear_size, 2u );
  EXPECT_EQ( quadratic_size, 2u );
  EXPECT_EQ( cubic_size, 2u );
  EXPECT_TRUE( noexcept(Tile<Bar1>::get_elem_jacs_dets_size ()) );
}

constexpr bool bar_jacobian_constexpr_test () {
  const double size[1] = {4.0};
  const double points[2] = {0.25, 0.75};
  double result[4] = {};
  return Tile<Bar1>::get_elem_jacs_invt_dets (result, points, 2, 7, size)
    && result[0] > 0.0 && result[1] > 0.0
    && Tile<Bar1, 3>::get_elem_jacs_invt_dets (
      result, points, 2, 7, size, TilePattern{2, 0, 0})
    && result[2] < 0.0 && result[3] < 0.0;
}
static_assert (bar_jacobian_constexpr_test (), "Bar Jacobians must be constexpr");

template <fmr::Dim_int P, typename F, typename Y>
void check_bar_jacobians () {
  constexpr Tile<Bar1, P, F> tile;
  constexpr auto result_size = 4u * tile.get_elem_jacs_dets_size ();
  const Y points[4] = {Y(0), Y(0.25), Y(0.75), Y(1)};
  for (const F length : {F(4), F(-4)}) {
    const F size[3] = {length, F(7), F(-9)};
    for (fmr::Local_int variant = 0; variant < 4; ++variant) {
      for (fmr::Local_int offset = 0; offset < 2; ++offset) {
        for (fmr::Local_int el = 0; el < 4; ++el) {
          const TilePattern pattern = {variant, offset, 1};
          const bool reversed = variant == 1
            || (variant == 2 && (el + offset) % 2 == 1)
            || (variant == 3 && (el + offset) % 2 == 0);
          const Y jac = reversed ? -Y(length) : Y(length);
          Y result[result_size + 1u] = {};
          result[result_size] = Y(99);
          ASSERT_TRUE( tile.get_elem_jacs_invt_dets (
            result, points, 4, el, size, pattern) );
          Y gradients[4u * (P + 1u)] = {};
          ASSERT_TRUE( (elem::Elem<elem::Bars, P, Y>::get_poly_node_grad (
            gradients, points, P + 1, 4)) );
          for (fmr::Local_int ip = 0; ip < 4; ++ip) {
            Y reference_jac = Y(0);
            for (fmr::Local_int node = 0; node < P + 1u; ++node) {
              const Y fraction = node == 0 ? Y(0)
                : (node == 1 ? Y(1) : Y(node - 1) / Y(P));
              const Y coordinate = reversed
                ? Y(length) * (Y(1) - fraction) : Y(length) * fraction;
              reference_jac += gradients[ip * (P + 1u) + node] * coordinate;
            }
            EXPECT_NEAR( result[2u * ip + 1u], reference_jac, 1e-5 );
            EXPECT_EQ( result[2u * ip], Y(1) / jac );
            EXPECT_EQ( result[2u * ip + 1u], jac );
          }
          EXPECT_EQ( result[result_size], Y(99) );
        }
      }
    }
  }
}

TEST( GridTileBar1, TileJacobians ){
  check_bar_jacobians<1, double, double> ();
  check_bar_jacobians<2, double, double> ();
  check_bar_jacobians<3, double, double> ();
  check_bar_jacobians<1, float, float> ();
  check_bar_jacobians<2, double, float> ();
  check_bar_jacobians<3, float, double> ();
}

TEST( GridTileBar1, TileJacobianArguments ){
  const double size[1] = {4.0};
  const double zero_size[1] = {0.0};
  const double point[1] = {0.5};
  double result[3] = {99.0, 99.0, 99.0};
  EXPECT_FALSE( Tile<Bar1>::get_elem_jacs_invt_dets (
    result, point, 0, 0, size) );
  EXPECT_FALSE( Tile<Bar1>::get_elem_jacs_invt_dets (
    result, point, 1, 0, size, 0) );
  EXPECT_FALSE( Tile<Bar1>::get_elem_jacs_invt_dets (
    result, point, 1, 0, size, TilePattern{4, 0, 0}) );
  EXPECT_FALSE( Tile<Bar1>::get_elem_jacs_invt_dets (
    result, point, 1, 0, zero_size) );
  EXPECT_FALSE( Tile<Bar1>::get_elem_jacs_invt_dets (
    result, point, 1, 0, nullptr) );
  EXPECT_FALSE( Tile<Bar1>::get_elem_jacs_invt_dets<double> (
    nullptr, point, 1, 0, size) );
  for (const double value : result) EXPECT_DOUBLE_EQ( value, 99.0 );

  EXPECT_TRUE( Tile<Bar1>::get_elem_jacs_invt_dets<double> (
    result, nullptr, 1, 0, size, 3) );
  EXPECT_DOUBLE_EQ( result[0], 0.25 );
  EXPECT_DOUBLE_EQ( result[1], 4.0 );
  EXPECT_DOUBLE_EQ( result[2], 99.0 );
  EXPECT_TRUE( Tile<Bar1>::get_elem_jacs_invt_dets (
    result, point, 1, 0, size, TilePattern{1, 0, 0}, 2) );
  EXPECT_DOUBLE_EQ( result[0], -0.25 );
  EXPECT_DOUBLE_EQ( result[1], -4.0 );
}

// Tiling tests ===============================================================

TEST( GridTileBar1, TilePartElemCount ){
  //get_part_elem_n
  constexpr Tile<Bar1> bar1; // only [0] is used for Bar1.
  const fmr::Local_int part_elem_dims_a[3] = {2, 0, 0};
  const fmr::Local_int part_elem_dims_b[3] = {2, 3, 4};
  const fmr::Local_int part_elem_dims_c[3] = {0, 0, 0};
  const fmr::Local_int part_elem_dims_d[3] = {0, 3, 4};
  //NOTE only [0] is used for 1D elements like Bar1
  EXPECT_EQ( bar1.get_part_elem_n (part_elem_dims_a), 2);
  EXPECT_EQ( bar1.get_part_elem_n (part_elem_dims_b), 2);
  EXPECT_EQ( bar1.get_part_elem_n (part_elem_dims_c), 0);
  EXPECT_EQ( bar1.get_part_elem_n (part_elem_dims_d), 0);

  EXPECT_EQ( Tile<Bar1>::get_part_elem_n (part_elem_dims_a), 2);
}

TEST( GridTileBar1, TileVertexConnectivity ){
  constexpr Tile<Bar1> bar1_1;
  const fmr::Local_int part_size[1] = {4};
  fmr::Local_int conn[bar1_1.get_tile_vert_n ()] = {0, 0};

  EXPECT_TRUE( bar1_1.get_tile_vert_conn (conn, 0u, part_size) );
  EXPECT_EQ( conn[0], 0 );
  EXPECT_EQ( conn[1], 1 );
  EXPECT_TRUE( bar1_1.get_tile_vert_conn (conn, 3, part_size) );
  EXPECT_EQ( conn[0], 3 );
  EXPECT_EQ( conn[1], 4 );
  EXPECT_FALSE( bar1_1.get_tile_vert_conn (conn, 4, part_size) );

  EXPECT_TRUE( Tile<Bar1>::get_tile_vert_conn (conn, 0u, part_size) );
}

TEST( GridTileBar1, TileVertexConnectivityPeriodic ){
  constexpr Tile<Bar1> bar1_1;// linear
  const fmr::Local_int part_size[1] = {4};
  fmr::Local_int conn[bar1_1.get_tile_vert_n ()] = {0, 0};

  EXPECT_TRUE( bar1_1.get_tile_vert_conn_prdc (conn, 0, part_size) );
  EXPECT_EQ( conn[0], 0 );
  EXPECT_EQ( conn[1], 1 );
  EXPECT_TRUE( bar1_1.get_tile_vert_conn_prdc (conn, 3, part_size) );
  EXPECT_EQ( conn[0], 3 );
  EXPECT_EQ( conn[1], 0 );
  EXPECT_FALSE( bar1_1.get_tile_vert_conn_prdc (conn, 4, part_size) );
}

TEST( GridTileBar1, HigherOrderTileVertexConnectivity ){
  constexpr Tile<Bar1, 2> quadratic;
  constexpr Tile<Bar1, 3> cubic;
  const fmr::Local_int part_size[1] = {4};
  const fmr::Local_int empty_part[1] = {0};
  fmr::Local_int conn[2] = {0, 0};

  EXPECT_TRUE( quadratic.get_tile_vert_conn (conn, 2, part_size) );
  EXPECT_EQ( conn[0], 4 );
  EXPECT_EQ( conn[1], 6 );
  EXPECT_TRUE( cubic.get_tile_vert_conn (conn, 3, part_size) );
  EXPECT_EQ( conn[0], 9 );
  EXPECT_EQ( conn[1], 12 );
  EXPECT_TRUE( quadratic.get_tile_vert_conn_prdc (conn, 2, part_size) );
  EXPECT_EQ( conn[0], 4 );
  EXPECT_EQ( conn[1], 6 );
  EXPECT_TRUE( cubic.get_tile_vert_conn_prdc (conn, 3, part_size) );
  EXPECT_EQ( conn[0], 9 );
  EXPECT_EQ( conn[1], 0 );
  EXPECT_TRUE( quadratic.get_tile_vert_conn (conn, 1, part_size, 3) );
  EXPECT_EQ( conn[0], 3 );
  EXPECT_EQ( conn[1], 6 );
  EXPECT_FALSE( quadratic.get_tile_vert_conn_prdc (conn, 0, empty_part) );

  EXPECT_TRUE( (Tile<Bar1, 2>::get_tile_vert_conn (conn, 2, part_size)) );
}

TEST( GridTileBar1, TileNodeConnectivity ){
  constexpr Tile<Bar1> linear;
  constexpr Tile<Bar1, 2> quadratic;
  constexpr Tile<Bar1, 3> cubic;
  const fmr::Local_int part_size[1] = {4};
  fmr::Local_int linear_conn[2] = {0, 0};
  fmr::Local_int quadratic_conn[3] = {0, 0, 0};
  fmr::Local_int cubic_conn[4] = {0, 0, 0, 0};

  EXPECT_TRUE( linear.get_tile_node_conn (linear_conn, 2, part_size) );
  EXPECT_EQ( linear_conn[0], 2 );
  EXPECT_EQ( linear_conn[1], 3 );

  EXPECT_TRUE( quadratic.get_tile_node_conn (quadratic_conn, 2, part_size) );
  EXPECT_EQ( quadratic_conn[0], 4 );
  EXPECT_EQ( quadratic_conn[1], 6 );
  EXPECT_EQ( quadratic_conn[2], 5 );

  EXPECT_TRUE( cubic.get_tile_node_conn (cubic_conn, 2, part_size) );
  EXPECT_EQ( cubic_conn[0], 6 );
  EXPECT_EQ( cubic_conn[1], 9 );
  EXPECT_EQ( cubic_conn[2], 7 );
  EXPECT_EQ( cubic_conn[3], 8 );

  EXPECT_FALSE( cubic.get_tile_node_conn (cubic_conn, 4, part_size) );

  EXPECT_TRUE( (Tile<Bar1>::get_tile_node_conn (linear_conn, 2, part_size)) );
}

template <fmr::Dim_int P, typename F>
void check_bar_mesh (const F* orig_coor) {
  constexpr Tile<Bar1, P, F> tile;
  const fmr::Local_int dims[3] = {4, 1, 1};
  const F tile_size[1] = {F(6)};
  fmr::Local_int conn[4u * (P + 1u)] = {};
  F coor[4u * P + 2u] = {};
  coor[4u * P + 1u] = F(99);
  EXPECT_EQ( tile.get_part_mesh (conn, coor, tile_size, dims, orig_coor), 2 );
  const fmr::Local_int sorted_elems[4] = {0, 3, 1, 2};
  for (fmr::Local_int el = 0; el < 4; ++el) {
    EXPECT_EQ( conn[el * (P + 1)], sorted_elems[el] * P );
    EXPECT_EQ( conn[el * (P + 1) + 1], (sorted_elems[el] + 1) * P );
    for (fmr::Local_int j = 1; j < P; ++j) {
      EXPECT_EQ( conn[el * (P + 1) + j + 1], sorted_elems[el] * P + j );
    }
  }
  for (fmr::Local_int n = 0; n < 4 * P + 1; ++n) {
    const F expected = (orig_coor ? orig_coor[0] : F(0))
      + F(n) * tile_size[0] / F(P);
    EXPECT_NEAR( coor[n], expected, 1e-5 );
  }
  EXPECT_EQ(coor[4u * P + 1u], F(99));
}

TEST( GridTileBar1, WholeMesh ){
  const double origin[1] = {1.0};
  check_bar_mesh<1> (origin);
  check_bar_mesh<2> (origin);
  check_bar_mesh<3> (origin);
  check_bar_mesh<3, float> (nullptr);
}

TEST( GridTileBar1, EmptyAndSmallPartitions ){
  using Mesh = Tile<Bar1, 2>;
  const double size[] = {-2.0};
  const double origin[] = {3.0};
  for (fmr::Local_int count = 0; count <= 4; ++count) {
    const fmr::Local_int dims[] = {count};
    const auto halos = count < 2 ? count : 2;
    EXPECT_EQ(Mesh::get_part_elem_n(dims), count);
    EXPECT_EQ(Mesh::get_part_node_n(dims), count ? 2 * count + 1 : 0);
    EXPECT_EQ(Mesh::get_halo_elem_n(dims), halos);
    EXPECT_EQ(Mesh::get_halo_node_n(dims), count ? 2 : 0);
    fmr::Local_int conn[14] = {};
    double nodes[10] = {};
    double vertices[6] = {};
    conn[3 * count] = 77;
    const auto node_count = count ? 2 * count + 1 : 0;
    const auto vert_count = count ? count + 1 : 0;
    nodes[node_count] = 77;
    vertices[vert_count] = 77;
    EXPECT_EQ(Mesh::get_part_mesh(conn, nodes, size, dims, origin), halos);
    EXPECT_EQ(Mesh::get_part_vert_coor(vertices, size, dims, origin), halos);
    EXPECT_EQ(conn[3 * count], 77);
    EXPECT_DOUBLE_EQ(nodes[node_count], 77);
    EXPECT_DOUBLE_EQ(vertices[vert_count], 77);
    for (fmr::Local_int n = 0; n < node_count; ++n)
      EXPECT_DOUBLE_EQ(nodes[n], 3.0 - n);
    for (fmr::Local_int v = 0; v < vert_count; ++v)
      EXPECT_DOUBLE_EQ(vertices[v], 3.0 - 2.0 * v);
    if (count) {
      EXPECT_EQ(Mesh::get_halo_node(0, dims), 0);
      EXPECT_EQ(Mesh::get_halo_node(1, dims), node_count - 1);
    }
    for (fmr::Local_int i = 0; i < count; ++i) {
      const auto element = i == 0 ? 0 : (i == 1 ? count - 1 : i - 1);
      EXPECT_EQ(Mesh::get_halo_sort_elem(i, dims), element);
      EXPECT_EQ(conn[3 * i], 2 * element);
      EXPECT_EQ(conn[3 * i + 1], 2 * element + 2);
      EXPECT_EQ(conn[3 * i + 2], 2 * element + 1);
    }
  }
}

TEST( GridTileBar1, WholeMeshDefaultOrigin ){
  constexpr Tile<Bar1, 2, double> tile;
  const fmr::Local_int dims[3] = {2, 1, 1};
  const double tile_size[3] = {6.0, 3.0, -3.0};
  fmr::Local_int conn[6] = {};
  double coor[15] = {};

  EXPECT_EQ( tile.get_part_mesh (conn, coor, tile_size, dims), 2 );
  const fmr::Local_int expected_conn[6] = {0, 2, 1, 2, 4, 3};
  for (fmr::Local_int i = 0; i < 6; ++i) {
    EXPECT_EQ( conn[i], expected_conn[i] );
  }
  for (fmr::Local_int n = 0; n < 5; ++n) {
    EXPECT_DOUBLE_EQ( coor[n], double(n) * tile_size[0] / 2.0 );
  }
}

TEST( GridTileBar1, WholeMeshParts ){
  constexpr Tile<Bar1, 2, double> tile;
  const fmr::Local_int dims[3] = {4, 1, 1};
  const double tile_size[3] = {6.0, 3.0, -3.0};
  const double origin[3] = {1.0, -2.0, 4.0};
  fmr::Local_int conn[12] = {};
  fmr::Local_int mesh_conn[12] = {};
  double node_coor[27] = {};
  double mesh_node_coor[27] = {};
  double vert_coor[15] = {};

  EXPECT_EQ( tile.get_part_elem_conn (conn, dims), 2 );
  EXPECT_EQ( tile.get_part_nodes_coor (
    node_coor, tile_size, dims, origin), 2 );
  EXPECT_EQ( tile.get_part_vert_coor (
    vert_coor, tile_size, dims, origin), 2 );
  EXPECT_EQ( tile.get_part_mesh (
    mesh_conn, mesh_node_coor, tile_size, dims, origin), 2 );

  for (fmr::Local_int i = 0; i < 12; ++i) {
    EXPECT_EQ( conn[i], mesh_conn[i] );
  }
  for (fmr::Local_int i = 0; i < 9; ++i) {
    EXPECT_DOUBLE_EQ( node_coor[i], mesh_node_coor[i] );
  }
  for (fmr::Local_int v = 0; v < 5; ++v) {
    EXPECT_DOUBLE_EQ( vert_coor[v], origin[0] + v * tile_size[0] );
  }
}

TEST( GridTileBar1, PartitionedTileVertexConnectivity ){
  constexpr Tile<Bar1> bar1;
  const fmr::Local_int part_size[1] = {3};
  fmr::Local_int conn[bar1.get_tile_vert_n ()] = {0, 0};

  EXPECT_FALSE( bar1.get_tile_vert_conn (conn, 4, part_size) );
  EXPECT_FALSE( bar1.get_tile_vert_conn (conn, 5, part_size) );
}

TEST( GridTileBar1, TileVertexCoordinates ){
  Tile<Bar1> bar1;
  const fmr::Geom_float part_orig[3] = {0.0, 0.0, 0.0};
  const fmr::Geom_float elem_size[3] = {1.0, 1.0, 1.0};
  //const fmr::Local_int part_node_dims[3] = {3,0,0};
  const fmr::Local_int vert_n = 3;
  fmr::Geom_float coor[3];

  EXPECT_TRUE( bar1.get_tile_vert_coor(coor, 0, vert_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 0.0 );
  EXPECT_TRUE( bar1.get_tile_vert_coor(coor, 2, vert_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 2.0 );
  EXPECT_FALSE( bar1.get_tile_vert_coor(coor, 3, vert_n, elem_size, part_orig) );
}

TEST( GridTileBar1, MoreTileVertexCoordinates ){
  Tile<Bar1> bar1;
  const fmr::Geom_float part_orig[3] = {0.0, 0.0, 0.0};
  const fmr::Geom_float elem_size[3] = {1.0,2.0, 3.0};
  const fmr::Local_int vert_n = 3;
  fmr::Geom_float coor[3];

  EXPECT_TRUE( bar1.get_tile_vert_coor(coor, 0, vert_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 0.0 );
  EXPECT_TRUE( bar1.get_tile_vert_coor(coor, 2, vert_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 2.0 );
  EXPECT_FALSE( bar1.get_tile_vert_coor(coor, 3, vert_n, elem_size, part_orig) );
}
TEST( GridTileBar1, TileNodeCountAndCoordinates ){
  constexpr Tile<Bar1> bar1_p1;// linear default, 4 nodes in 3 elems
  constexpr Tile<Bar1, 2> bar1_p2;// 7 nodes in 3 elems
  constexpr Tile<Bar1, 3> bar1_p3;// 10 nodes in 3 elems
  const fmr::Geom_float part_orig[3] = {0.0, 1.0, 2.0};
  const fmr::Geom_float elem_size[3] = {1.0, 1.0, 1.0};
  const fmr::Local_int part_elem_dims[3] = {3,0,0};
  fmr::Geom_float coor[3];
  //
  EXPECT_EQ( bar1_p1.get_part_node_n(part_elem_dims), 4 );
  EXPECT_EQ( bar1_p2.get_part_node_n(part_elem_dims), 7 );
  EXPECT_EQ( bar1_p3.get_part_node_n(part_elem_dims), 10 );
  //
  EXPECT_TRUE( bar1_p1.get_part_node_coor(coor, 0, part_elem_dims, elem_size) );
  EXPECT_DOUBLE_EQ( coor[0], 0.0 );// default origin

  EXPECT_TRUE( bar1_p1.get_part_node_coor(coor, 2, part_elem_dims, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 2.0 );
  EXPECT_TRUE( bar1_p1.get_part_node_coor(coor, 3, part_elem_dims, elem_size, part_orig) );
  EXPECT_FALSE( bar1_p1.get_part_node_coor(coor, 4, part_elem_dims, elem_size, part_orig) );

  EXPECT_TRUE( bar1_p2.get_part_node_coor(coor, 2, part_elem_dims, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 1.0 );
  EXPECT_TRUE( bar1_p2.get_part_node_coor(coor, 3, part_elem_dims, elem_size, part_orig) );
  EXPECT_FALSE( bar1_p2.get_part_node_coor(coor, 7, part_elem_dims, elem_size, part_orig) );

  EXPECT_TRUE( bar1_p3.get_part_node_coor(coor, 2, part_elem_dims, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( coor[0], 2.0/3.0 );
  EXPECT_TRUE( bar1_p3.get_part_node_coor(coor, 9, part_elem_dims, elem_size, part_orig) );
  EXPECT_FALSE( bar1_p3.get_part_node_coor(coor, 10, part_elem_dims, elem_size, part_orig) );
}

TEST( GridTileBar1, TileElementVertexCoordinatesAOS ){
  Tile<Bar1> bar1;
  const fmr::Geom_float part_orig[3] = {0.0, 0.0, 0.0};
  const fmr::Geom_float elem_size[3] = {1.0, 1.0, 1.0};
  const fmr::Local_int elem_n = 2;
  fmr::Geom_float vert_coor[bar1.get_elem_n () * 2 * 3];
  // 2 vertices per element, 3 coordinates each
  EXPECT_TRUE( bar1.get_elem_vert_coor(vert_coor, 0, elem_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( vert_coor[0], 0.0 );
  EXPECT_DOUBLE_EQ( vert_coor[1], 1.0 );
  EXPECT_TRUE( bar1.get_elem_vert_coor(vert_coor, 1, elem_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( vert_coor[0], 1.0 );
  EXPECT_DOUBLE_EQ( vert_coor[1], 2.0 );
  EXPECT_FALSE( bar1.get_elem_vert_coor(vert_coor, 2, elem_n, elem_size, part_orig) );
}

TEST( GridTileBar1, TileElementVertexCoordinatesSOA ){
  Tile<Bar1> bar1;
  const fmr::Geom_float part_orig[3] = {0.0, 0.0, 0.0};
  const fmr::Geom_float elem_size[3] = {1.0, 1.0, 1.0};
  const fmr::Local_int elem_n = 2;
  fmr::Geom_float vert_coor[bar1.get_elem_n () * 2 * 3];
  // 2 vertices per element, 3 coordinates each
  EXPECT_TRUE( bar1.get_elem_coor_vert(vert_coor, 0, elem_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( vert_coor[0], 0.0 );
  EXPECT_DOUBLE_EQ( vert_coor[1], 1.0 );
  EXPECT_TRUE( bar1.get_elem_coor_vert(vert_coor, 1, elem_n, elem_size, part_orig) );
  EXPECT_DOUBLE_EQ( vert_coor[0], 1.0 );
  EXPECT_DOUBLE_EQ( vert_coor[1], 2.0 );
  EXPECT_FALSE( bar1.get_elem_coor_vert(vert_coor, 2, elem_n, elem_size, part_orig) );
}
// Check halo nodes and elements for the Bar1 tile
TEST( GridTileBar1, HaloNodesAndElements){
  Tile<Bar1> bars;
  const fmr::Local_int part_elem_dims[1] = {4};
  EXPECT_EQ( bars.get_halo_node_n(part_elem_dims), 2 );
  EXPECT_EQ( bars.get_halo_elem_n(part_elem_dims), 2 );
  EXPECT_EQ( bars.get_halo_sort_elem(0, part_elem_dims), 0 );
  EXPECT_EQ( bars.get_halo_sort_elem(1, part_elem_dims), \
    bars.get_part_elem_n(part_elem_dims) - 1 );
  EXPECT_EQ( bars.get_halo_sort_elem(2, part_elem_dims), 1 );
  EXPECT_EQ( bars.get_halo_sort_elem(3, part_elem_dims), 2 );
  EXPECT_EQ( bars.get_halo_node(0, part_elem_dims), 0 );
  EXPECT_EQ( bars.get_halo_node(1, part_elem_dims), \
    bars.get_part_node_n(part_elem_dims) - 1 );
}

TEST( GridTileBar1, TileElementEdgeDeltaQuality){
  constexpr Tile<Bar1> bar1;
  constexpr femera::grid::elem::Elem<femera::grid::elem::Bars> bars;

  // Use get_tile_vert_coor to get the vertex coordinates of the element.
  const fmr::Geom_float part_orig[3] = {0.0, 0.0, 0.0};
  const fmr::Geom_float elem_size[3] = {1.0, 1.0, 1.0};
  const fmr::Local_int elem_n = 2;
  fmr::Geom_float vert_coor[bar1.get_elem_n () * 2 * 3];
  // 2 vertices per element, 3 coordinates each
  EXPECT_TRUE( bar1.get_elem_vert_coor(vert_coor, 0, elem_n, elem_size, part_orig) );
  const double delt_qual = bars.get_delt_qual(vert_coor, 1);
  EXPECT_DOUBLE_EQ( delt_qual, 1.0 );
  //
  const fmr::Geom_float tiny_size[3] = {1e-6, 0.0,0.0};
  const fmr::Local_int tiny_n = 1000000;
  EXPECT_TRUE( bar1.get_elem_vert_coor(vert_coor, 0, tiny_n, tiny_size, part_orig) );
  const double tiny_delt_qual = bars.get_delt_qual(vert_coor, 1);
  EXPECT_GT( tiny_delt_qual, 0.0 );
  // Loop through elements and count those with "low" delta quality.
  const double qual_min = 2e-6;// just for this test, so half look bad
  fmr::Local_int low_quality_count = 0;
  for(fmr::Local_int i=0; i<tiny_n; ++i){
    EXPECT_TRUE( bar1.get_elem_vert_coor(vert_coor, i, tiny_n, tiny_size, part_orig) );
    const double dq = bars.get_delt_qual(vert_coor, 1);
    if(dq < qual_min) ++low_quality_count;
  }
  // Check the return squared variant (avoids sqrt()).
  // This uses the is_squared=true flag in get_delt_qual.
  EXPECT_GT(low_quality_count, 0);
  EXPECT_EQ(low_quality_count, tiny_n / 2);
  const double qual_min2 = qual_min * qual_min;
  fmr::Local_int low_quality_count2 = 0;
  for(fmr::Local_int i=0; i<tiny_n; ++i){
    EXPECT_TRUE( bar1.get_elem_vert_coor(vert_coor, i, tiny_n, tiny_size, part_orig) );
    const double dq2 = bars.get_delt_qual(vert_coor, 1, true);
    //if(dq2 < qual_min2) ++low_quality_count2;
    low_quality_count2 += (dq2 < qual_min2) ? 1 : 0;
  }
  EXPECT_GT(low_quality_count2, 0);
  EXPECT_EQ(low_quality_count2, tiny_n / 2);
}

} } } // end namespace femera::grid::tile
