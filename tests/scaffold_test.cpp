#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <utility>

static_assert(__cplusplus >= 201700L, "geolab3D requires at least C++17");

TEST(Scaffold, DoubleIsIeeeBinary64) {
    EXPECT_TRUE(std::numeric_limits<double>::is_specialized);
    EXPECT_FALSE(std::numeric_limits<double>::is_integer);
    EXPECT_EQ(std::numeric_limits<double>::digits, 53);
    EXPECT_GT(std::numeric_limits<double>::epsilon(), 0.0);
    EXPECT_LT(std::numeric_limits<double>::epsilon(), 1e-15);
}

TEST(Scaffold, StandardLibraryMathIsLinkable) {
    EXPECT_DOUBLE_EQ(std::hypot(3.0, 4.0), 5.0);
}

class ParameterRange : public ::testing::Test {
protected:
    static std::pair<double, double> valid_range() { return {0.0, 1.0}; }
};

TEST_F(ParameterRange, FixtureSuppliesAnOrderedRange) {
    const auto range = valid_range();
    EXPECT_LT(range.first, range.second);
}
