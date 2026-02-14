#include <array>

#include "gtest/gtest.h"
#include "s21_containersplus.h"

TEST(TestArray, BasicConstructor_1) {
  s21::array<int, 6> arr_instance_s21;
  std::array<int, 6> arr_instance_std;
  ASSERT_EQ(arr_instance_s21.size(), arr_instance_std.size());
  for (size_t i = 0; i < arr_instance_s21.size(); i++) {
    ASSERT_EQ(arr_instance_s21[i], 0);
  }
}

TEST(TestArray, BasicConstructor_2) {
  s21::array<char, 6> arr_instance_s21;
  std::array<char, 6> arr_instance_std;
  ASSERT_EQ(arr_instance_s21.size(), arr_instance_std.size());
  for (size_t i = 0; i < arr_instance_s21.size(); i++) {
    ASSERT_EQ(arr_instance_s21[i], 0);
  }
}

TEST(TestArray, BasicConstructor_3) {
  s21::array<int, 0> arr_instance_empty_s21;
  std::array<int, 0> arr_instance_empty_std;
  ASSERT_EQ(arr_instance_empty_s21.size(), arr_instance_empty_std.size());
}

TEST(TestArray, InitListConstructor_1) {
  s21::array<int, 6> arr_instance_s21{1, 2};
  std::array<int, 6> arr_instance_std{1, 2};
  ASSERT_EQ(arr_instance_s21.size(), arr_instance_std.size());
  for (size_t i = 0; i < arr_instance_s21.size(); i++) {
    ASSERT_EQ(arr_instance_s21[i], arr_instance_std[i]);
  }
}

TEST(TestArray, InitListConstructor_2) {
  s21::array<char, 2> arr_instance_s21{'a', 'v'};
  std::array<char, 2> arr_instance_std{'a', 'v'};
  ASSERT_EQ(arr_instance_s21.size(), arr_instance_std.size());
  for (size_t i = 0; i < arr_instance_s21.size(); i++) {
    ASSERT_EQ(arr_instance_s21[i], arr_instance_std[i]);
  }
}

TEST(TestArray, InitListConstructor_too_many_elements) {
  EXPECT_THROW(([]() { s21::array<int, 2>{1, 2, 3}; })(), std::out_of_range);
}

TEST(TestArray, InitListConstructor_ExactElements) {
  s21::array<int, 3> arr_s21{1, 2, 3};
  std::array<int, 3> arr_std{1, 2, 3};
  for (size_t i = 0; i < arr_s21.size(); ++i) {
    EXPECT_EQ(arr_s21[i], arr_std[i]);
  }
}

TEST(TestArray, CopyConstructor_1) {
  s21::array<char, 2> arr_instance_s21_1{'a', 'v'};
  s21::array<char, 2> arr_instance_s21_2(arr_instance_s21_1);
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_s21_2.size());
  ASSERT_NE(&arr_instance_s21_1, &arr_instance_s21_2);
  for (size_t i = 0; i < arr_instance_s21_2.size(); i++) {
    ASSERT_EQ(arr_instance_s21_1[i], arr_instance_s21_2[i]);
  }
}

TEST(TestArray, CopyConstructor_2) {
  s21::array<char, 2> arr_instance_s21_1{'a', 'v'};
  s21::array<char, 2> arr_instance_s21_2(arr_instance_s21_1);
  s21::array<char, 2> arr_instance_s21_3(arr_instance_s21_2);
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_s21_3.size());
  ASSERT_NE(&arr_instance_s21_1, &arr_instance_s21_3);
  for (size_t i = 0; i < arr_instance_s21_3.size(); i++) {
    ASSERT_EQ(arr_instance_s21_1[i], arr_instance_s21_3[i]);
  }
}

TEST(TestArray, MoveConstructor_1) {
  s21::array<char, 2> arr_instance_s21_1{'a', 'v'};
  s21::array<char, 2> arr_instance_s21_2(std::move(arr_instance_s21_1));
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_s21_2.size());
  ASSERT_NE(&arr_instance_s21_1, &arr_instance_s21_2);
  for (size_t i = 0; i < arr_instance_s21_2.size(); i++) {
    ASSERT_EQ(arr_instance_s21_1[i], arr_instance_s21_2[i]);
  }
}

TEST(TestArray, MoveConstructor_2) {
  s21::array<char, 2> arr_instance_s21_1{'a', 'v'};
  s21::array<char, 2> arr_instance_s21_2(std::move(arr_instance_s21_1));
  s21::array<char, 2> arr_instance_s21_3(std::move(arr_instance_s21_2));
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_s21_3.size());
  ASSERT_NE(&arr_instance_s21_1, &arr_instance_s21_3);
  for (size_t i = 0; i < arr_instance_s21_3.size(); i++) {
    ASSERT_EQ(arr_instance_s21_1[i], arr_instance_s21_3[i]);
  }
}

TEST(TestArray, MoveAssignConstructor_1) {
  s21::array<char, 2> arr_instance_s21_1{'a', 'v'};
  s21::array<char, 2> arr_instance_s21_2 = std::move(arr_instance_s21_1);
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_s21_2.size());
  ASSERT_NE(&arr_instance_s21_1, &arr_instance_s21_2);
  for (size_t i = 0; i < arr_instance_s21_2.size(); i++) {
    ASSERT_EQ(arr_instance_s21_1[i], arr_instance_s21_2[i]);
  }
}

TEST(TestArray, MoveAssignConstructor_2) {
  s21::array<char, 2> arr_instance_s21_1{'a', 'v'};
  s21::array<char, 2> arr_instance_s21_2 = std::move(arr_instance_s21_1);
  s21::array<char, 2> arr_instance_s21_3 = std::move(arr_instance_s21_2);
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_s21_3.size());
  ASSERT_NE(&arr_instance_s21_1, &arr_instance_s21_3);
  for (size_t i = 0; i < arr_instance_s21_3.size(); i++) {
    ASSERT_EQ(arr_instance_s21_1[i], arr_instance_s21_3[i]);
  }
}

TEST(TestArray, AssignConstructor_1) {
  s21::array<char, 2> arr_instance_s21;
  arr_instance_s21 = {'a', 'v'};
  std::array<char, 2> arr_instance_std;
  arr_instance_std = {'a', 'v'};
  ASSERT_EQ(arr_instance_s21.size(), arr_instance_std.size());
  for (size_t i = 0; i < arr_instance_s21.size(); i++) {
    ASSERT_EQ(arr_instance_s21[i], arr_instance_std[i]);
  }
}

TEST(TestArray, At_1) {
  s21::array<char, 9> arr_instance_s21{'a', 'v'};
  std::array<char, 9> arr_instance_std{'a', 'v'};
  ASSERT_EQ(arr_instance_s21.at(0), arr_instance_std.at(0));
  ASSERT_EQ(arr_instance_s21.at(1), arr_instance_std.at(1));
  ASSERT_EQ(arr_instance_s21.at(8), arr_instance_std.at(8));
  EXPECT_THROW(([]() {
                 s21::array<char, 9> a{'a', 'v'};
                 a.at(9);
               })(),
               std::out_of_range);
}

TEST(TestArray, OperatorBrackets) {
  s21::array<char, 9> arr_instance_s21{'a', 'v'};
  std::array<char, 9> arr_instance_std{'a', 'v'};
  ASSERT_EQ(arr_instance_s21[0], arr_instance_std[0]);
  ASSERT_EQ(arr_instance_s21[1], arr_instance_std[1]);
  ASSERT_EQ(arr_instance_s21[8], arr_instance_std[8]);
}

TEST(TestArray, Front) {
  s21::array<char, 9> arr_instance_s21{'a', 'v'};
  std::array<char, 9> arr_instance_std{'a', 'v'};
  ASSERT_EQ(arr_instance_s21.front(), arr_instance_std.front());
}

TEST(TestArray, Back) {
  s21::array<char, 9> arr_instance_s21{'a', 'v'};
  std::array<char, 9> arr_instance_std{'a', 'v'};
  ASSERT_EQ(arr_instance_s21.back(), arr_instance_std.back());
}

TEST(TestArray, Data) {
  s21::array<char, 9> arr_instance_s21{'a', 'v'};
  ASSERT_EQ(arr_instance_s21.data(), arr_instance_s21.begin());
}

TEST(TestArray, BeginEnd_1) {
  s21::array<char, 3> arr_instance_s21{'a', 'v', 'f'};
  auto element_1 = arr_instance_s21.begin() + 1;
  auto element_2 = arr_instance_s21.end() - 1;
  ASSERT_EQ(*element_1, 'v');
  ASSERT_EQ(*element_2, 'f');
  ASSERT_TRUE(element_1 == (element_2 - 1));
  ASSERT_TRUE(element_1 != element_2);
  ASSERT_EQ(++element_1, &arr_instance_s21[2]);
  ASSERT_EQ(--element_2, &arr_instance_s21[1]);
}

TEST(TestArray, Empty) {
  s21::array<char, 9> arr_instance_s21_1{'a', 'v'};
  std::array<char, 9> arr_instance_std_1{'a', 'v'};
  ASSERT_EQ(arr_instance_s21_1.empty(), arr_instance_std_1.empty());

  s21::array<char, 2> arr_instance_s21_2;
  std::array<char, 2> arr_instance_std_2;
  ASSERT_EQ(arr_instance_s21_2.empty(), arr_instance_std_2.empty());

  s21::array<char, 0> arr_instance_s21_3;
  std::array<char, 0> arr_instance_std_3;
  ASSERT_EQ(arr_instance_s21_3.empty(), arr_instance_std_3.empty());
}

TEST(TestArray, Size) {
  s21::array<char, 9> arr_instance_s21_1{'a', 'v'};
  std::array<char, 9> arr_instance_std_1{'a', 'v'};
  ASSERT_EQ(arr_instance_s21_1.size(), arr_instance_std_1.size());

  s21::array<char, 2> arr_instance_s21_2;
  std::array<char, 2> arr_instance_std_2;
  ASSERT_EQ(arr_instance_s21_2.size(), arr_instance_std_2.size());

  s21::array<char, 0> arr_instance_s21_3;
  std::array<char, 0> arr_instance_std_3;
  ASSERT_EQ(arr_instance_s21_3.size(), arr_instance_std_3.size());
}

TEST(TestArray, MaxSize) {
  s21::array<char, 9> arr_instance_s21_1{'a', 'v'};
  std::array<char, 9> arr_instance_std_1{'a', 'v'};
  ASSERT_EQ(arr_instance_s21_1.max_size(), arr_instance_std_1.max_size());

  s21::array<char, 2> arr_instance_s21_2;
  std::array<char, 2> arr_instance_std_2;
  ASSERT_EQ(arr_instance_s21_2.max_size(), arr_instance_std_2.max_size());

  s21::array<char, 0> arr_instance_s21_3;
  std::array<char, 0> arr_instance_std_3;
  ASSERT_EQ(arr_instance_s21_3.max_size(), arr_instance_std_3.max_size());
}

TEST(TestArray, Fill) {
  s21::array<char, 9> arr_instance_s21{'a', 'v'};
  std::array<char, 9> arr_instance_std{'a', 'v'};
  arr_instance_s21.fill('f');
  arr_instance_std.fill('f');
  for (size_t i = 0; i < 9; i++) {
    ASSERT_EQ(arr_instance_s21[i], arr_instance_std[i]);
  }
}

TEST(TestArray, Swap) {
  s21::array<int, 3> arr1 = {1, 2, 3};
  s21::array<int, 3> arr2 = {4, 5, 6};
  arr1.swap(arr2);
  EXPECT_EQ(arr1[0], 4);
  EXPECT_EQ(arr1[1], 5);
  EXPECT_EQ(arr1[2], 6);
  EXPECT_EQ(arr2[0], 1);
  EXPECT_EQ(arr2[1], 2);
  EXPECT_EQ(arr2[2], 3);
}

// Tests for N == 0 cases
TEST(TestArray, ZeroSizeConstructor) {
  s21::array<int, 0> arr;
  EXPECT_TRUE(arr.empty());
  EXPECT_EQ(arr.size(), 0);
  EXPECT_EQ(arr.max_size(), 0);
  EXPECT_EQ(arr.data(), nullptr);
}

TEST(TestArray, ZeroSizeInitializerListConstructor) {
  s21::array<int, 0> arr{};
  EXPECT_TRUE(arr.empty());
  EXPECT_EQ(arr.size(), 0);
  EXPECT_EQ(arr.data(), nullptr);
}

TEST(TestArray, ZeroSizeFrontBackThrows) {
  s21::array<int, 0> arr;
  EXPECT_THROW({ arr.front(); }, std::out_of_range);
  EXPECT_THROW({ arr.back(); }, std::out_of_range);
}

TEST(TestArray, ZeroSizeFill) {
  s21::array<int, 0> arr;
  arr.fill(5);  // Should do nothing
  EXPECT_TRUE(arr.empty());
}

TEST(TestArray, ZeroSizeSwap) {
  s21::array<int, 0> arr1;
  s21::array<int, 0> arr2;
  arr1.swap(arr2);  // Should do nothing
  EXPECT_TRUE(arr1.empty());
  EXPECT_TRUE(arr2.empty());
}

// Tests for operator= with initializer_list
TEST(TestArray, AssignInitializerListExcessElements) {
  s21::array<int, 3> arr;
  EXPECT_THROW(([]() {
                 s21::array<int, 3> temp_arr;
                 temp_arr = {1, 2, 3, 4};
               })(),
               std::out_of_range);
}

TEST(TestArray, AssignInitializerListFewerElements) {
  s21::array<int, 5> arr;
  arr = {1, 2, 3};
  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  EXPECT_EQ(arr[2], 3);
  EXPECT_EQ(arr[3], 0);
  EXPECT_EQ(arr[4], 0);
}

TEST(TestArray, AssignInitializerListExactElements) {
  s21::array<int, 3> arr;
  arr = {1, 2, 3};
  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  EXPECT_EQ(arr[2], 3);
}

// Tests for at() bounds checking
TEST(TestArray, AtBoundsChecking) {
  s21::array<int, 3> arr = {1, 2, 3};
  EXPECT_THROW(arr.at(3), std::out_of_range);
  EXPECT_THROW(arr.at(100), std::out_of_range);
  const s21::array<int, 3> const_arr = {1, 2, 3};
  EXPECT_THROW(const_arr.at(3), std::out_of_range);
  EXPECT_THROW(const_arr.at(100), std::out_of_range);
}

TEST(TestArray, ConstFrontBackNonEmptyList) {
  const s21::array<int, 3> arr = {10, 20, 30};
  EXPECT_EQ(arr.front(), 10);
  EXPECT_EQ(arr.back(), 30);
}

TEST(TestArray, DataNonEmpty) {
  s21::array<int, 3> arr = {1, 2, 3};
  int* ptr = arr.data();
  EXPECT_EQ(ptr[0], 1);
  const s21::array<int, 3> const_arr = {1, 2, 3};
  const int* const_ptr = const_arr.data();
  EXPECT_EQ(const_ptr[0], 1);
}

TEST(TestArray, CbeginCendNonEmpty) {
  s21::array<int, 3> arr = {1, 2, 3};
  s21::array<int, 3>::const_iterator cit = arr.begin();
  EXPECT_EQ(*cit, 1);
  cit++;
  EXPECT_EQ(*cit, 2);
  cit++;
  EXPECT_EQ(*cit, 3);
  cit++;
  EXPECT_EQ(cit, arr.end());
}

// TEST(TestArray, CopyAssignmentSelf) {
//   s21::array<int, 3> arr = {1, 2, 3};
//   arr = arr;
//   EXPECT_EQ(arr[0], 1);
//   EXPECT_EQ(arr[1], 2);
//   EXPECT_EQ(arr[2], 3);
// }

// TEST(TestArray, MoveAssignmentSelfViaAlias) {
//   s21::array<int, 3> arr = {1, 2, 3};
//   s21::array<int, 3>& alias = arr;
//   arr = std::move(alias);
//   EXPECT_EQ(arr[0], 1);
//   EXPECT_EQ(arr[1], 2);
//   EXPECT_EQ(arr[2], 3);
// }
