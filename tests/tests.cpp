#include <gtest/gtest.h>

// some tests I stole from https://terminalroot.com/how-to-install-and-get-started-with-google-test/
constexpr auto sum = [](int a, int b){ 
  return a + b;
};

TEST(sum_test, sum_positive) {
  EXPECT_EQ(sum(2, 3), 5);
}

TEST(sum_test, sum_negative) {
  EXPECT_EQ(sum(-2, -3), -5);
}

TEST(new_tests, sum_negative) {
  EXPECT_EQ(sum(-2, -3), -5);
}
