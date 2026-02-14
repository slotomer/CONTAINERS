#include <gtest/gtest.h>

#include <ostream>

#include "s21_containersplus.h"

TEST(multiset_capacity, empty_multiset_00) {
  s21::multiset<int> ms;
  ASSERT_EQ(ms.empty(), true);
  ASSERT_EQ(ms.size(), 0);
}
TEST(multiset_capacity, size_00) {
  s21::multiset<int> ms;
  std::multiset<int> sms;
  ASSERT_EQ(ms.max_size(), sms.max_size());
}

TEST(multiset_main, size_01) {
  s21::multiset<int> ms1({{1}, {2}});
  ASSERT_EQ(ms1.size(), 2);
}

TEST(multiset_iter, Iterators_00) {
  s21::multiset<int> ms1({1, 3, 5, 6});
  s21::multiset<int>::iterator it = ms1.begin();
  ASSERT_EQ((*it).first, 1);
  ++it;
  ++it;
  ASSERT_EQ((*--it).first, 3);
}

TEST(multiset_mod, remove_00) {
  s21::multiset<int> ms1({1, 3, 5, 6, 7, 99});
  s21::multiset<int>::iterator it = ms1.begin();
  ms1.erase(++it);
  it = ms1.begin();
  ASSERT_EQ((*++it).first, 5);
}

TEST(multiset_mod, erase_root_single_node) {
  s21::multiset<int> ms = {10};
  s21::multiset<int>::iterator it = ms.begin();
  ms.erase(it);
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0);
}

TEST(multiset_mod, erase_leaf_node) {
  s21::multiset<int> ms = {10, 5, 15};
  s21::multiset<int>::iterator it = ms.find(5);
  ms.erase(it);
  EXPECT_EQ(ms.size(), 2);
  EXPECT_FALSE(ms.contains(5));
  EXPECT_TRUE(ms.contains(10));
  EXPECT_TRUE(ms.contains(15));
}

TEST(multiset_mod, erase_node_with_one_child) {
  s21::multiset<int> ms = {10, 5, 15, 20};
  s21::multiset<int>::iterator it = ms.find(15);
  ms.erase(it);
  EXPECT_EQ(ms.size(), 3);
  EXPECT_FALSE(ms.contains(15));
  EXPECT_TRUE(ms.contains(10));
  EXPECT_TRUE(ms.contains(5));
  EXPECT_TRUE(ms.contains(20));
}

TEST(multiset_mod, erase_node_with_two_children) {
  s21::multiset<int> ms = {10, 5, 15, 12, 20};
  s21::multiset<int>::iterator it = ms.find(15);
  ms.erase(it);
  EXPECT_EQ(ms.size(), 4);
  EXPECT_FALSE(ms.contains(15));
  EXPECT_TRUE(ms.contains(10));
  EXPECT_TRUE(ms.contains(5));
  EXPECT_TRUE(ms.contains(12));
  EXPECT_TRUE(ms.contains(20));
}

TEST(multiset_mod, erase_non_existent_element) {
  s21::multiset<int> ms = {10, 5, 15};
  s21::multiset<int>::iterator it = ms.find(25);
  ms.erase(it);  // Should do nothing
  EXPECT_EQ(ms.size(), 3);
  EXPECT_TRUE(ms.contains(10));
  EXPECT_TRUE(ms.contains(5));
  EXPECT_TRUE(ms.contains(15));
}

TEST(multiset_mod, erase_from_empty_multiset) {
  s21::multiset<int> ms;
  s21::multiset<int>::iterator it = ms.find(10);
  ms.erase(it);  // Should do nothing
  EXPECT_TRUE(ms.empty());
}

TEST(multiset_mod, clean_00) {
  s21::multiset<int> ms1({1, 3, 5, 6, 7, 99});
  ms1.clear();
  ASSERT_EQ(ms1.empty(), true);
}
TEST(multiset_mod, insert_00) {
  s21::multiset<int> ms1;
  auto it_res = ms1.insert(35);
  ASSERT_EQ((*it_res).first, 35);
}

TEST(multiset_mod, merge_00) {
  s21::multiset<int> ms1({3, 5, 6, 7});
  s21::multiset<int> ms2({14, 21});
  ms1.merge(ms2);
  s21::multiset<int>::iterator it = ms1.begin();
  ASSERT_EQ((*it).first, 3);
}

TEST(multiset_access, bounds_00) {
  s21::multiset<int> ms{1, 3, 7, 23, 55};
  std::multiset<int> std_ms{1, 3, 7, 23, 55};
  auto it = ms.equal_range(7);
  auto std_it = std_ms.equal_range(7);
  ASSERT_EQ((*(it.first)).first, *(std_it.first));
  ASSERT_EQ((*(it.second)).first, *(std_it.second));
}

TEST(multiset_access, find_00) {
  s21::multiset<int> ms{1, 3, 7, 23, 55};
  auto it = ms.find(23);
  ASSERT_EQ((*it).first, 23);
}

TEST(multiset_access, find_existent_element) {
  s21::multiset<int> ms = {10, 20, 30, 20};
  s21::multiset<int>::iterator it = ms.find(20);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 20);
}

TEST(multiset_access, find_non_existent_element) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.find(15);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, find_in_empty_multiset) {
  s21::multiset<int> ms;
  s21::multiset<int>::iterator it = ms.find(10);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, const_find_existent_element) {
  const s21::multiset<int> ms = {10, 20, 30, 20};
  s21::multiset<int>::const_iterator it = ms.find(20);
  EXPECT_NE(it, ms.cend());
  EXPECT_EQ((*it).first, 20);
}

TEST(multiset_access, const_find_non_existent_element) {
  const s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::const_iterator it = ms.find(15);
  EXPECT_EQ(it, ms.cend());
}

TEST(multiset_mod, swap_00) {
  s21::multiset<int> ms1({21, 33, 51});
  s21::multiset<int> ms2({999, 45});
  ms1.swap(ms2);
  s21::multiset<int>::iterator it = ms1.begin();
  ASSERT_EQ((*it).first, 45);
}

TEST(multiset_access, count_00) {
  s21::multiset<int> ms{1, 3, 3, 7, 23, 3};
  int count = ms.count(3);
  ASSERT_EQ(count, 3);
}

TEST(multiset_access, count_multiple_elements) {
  s21::multiset<int> ms = {10, 20, 20, 30, 20};
  EXPECT_EQ(ms.count(20), 3);
}

TEST(multiset_access, count_single_element) {
  s21::multiset<int> ms = {10, 20, 30};
  EXPECT_EQ(ms.count(10), 1);
}

TEST(multiset_access, count_non_existent_element) {
  s21::multiset<int> ms = {10, 20, 30};
  EXPECT_EQ(ms.count(15), 0);
}

TEST(multiset_access, count_in_empty_multiset) {
  s21::multiset<int> ms;
  EXPECT_EQ(ms.count(10), 0);
}

TEST(multiset_access, contains_existent_element) {
  s21::multiset<int> ms = {10, 20, 30, 20};
  EXPECT_TRUE(ms.contains(20));
}

TEST(multiset_access, contains_non_existent_element) {
  s21::multiset<int> ms = {10, 20, 30};
  EXPECT_FALSE(ms.contains(15));
}

TEST(multiset_access, contains_in_empty_multiset) {
  s21::multiset<int> ms;
  EXPECT_FALSE(ms.contains(10));
}

TEST(multiset_access, lower_bound_existent_element) {
  s21::multiset<int> ms = {10, 20, 30, 20};
  s21::multiset<int>::iterator it = ms.lower_bound(20);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 20);
}

TEST(multiset_access, lower_bound_non_existent_element_greater) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.lower_bound(25);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, lower_bound_non_existent_element_less) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.lower_bound(5);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 10);
}

TEST(multiset_access, lower_bound_element_equal_to_max) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.lower_bound(30);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, lower_bound_element_greater_than_max) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.lower_bound(35);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, lower_bound_in_empty_multiset) {
  s21::multiset<int> ms;
  s21::multiset<int>::iterator it = ms.lower_bound(10);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, const_lower_bound_existent_element) {
  const s21::multiset<int> ms = {10, 20, 30, 20};
  s21::multiset<int>::const_iterator it = ms.lower_bound(20);
  EXPECT_NE(it, ms.cend());
  EXPECT_EQ((*it).first, 20);
}

TEST(multiset_access, const_lower_bound_non_existent_element_greater) {
  const s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::const_iterator it = ms.lower_bound(25);
  EXPECT_NE(it, ms.cend());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, const_lower_bound_in_empty_multiset) {
  const s21::multiset<int> ms;
  s21::multiset<int>::const_iterator it = ms.lower_bound(10);
  EXPECT_EQ(it, ms.cend());
}

TEST(multiset_access, upper_bound_existent_element) {
  s21::multiset<int> ms = {10, 20, 30, 20};
  s21::multiset<int>::iterator it = ms.upper_bound(20);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, upper_bound_non_existent_element_greater) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.upper_bound(25);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, upper_bound_non_existent_element_less) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.upper_bound(5);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ((*it).first, 10);
}

TEST(multiset_access, upper_bound_element_equal_to_max) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.upper_bound(30);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, upper_bound_element_greater_than_max) {
  s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::iterator it = ms.upper_bound(35);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, upper_bound_in_empty_multiset) {
  s21::multiset<int> ms;
  s21::multiset<int>::iterator it = ms.upper_bound(10);
  EXPECT_EQ(it, ms.end());
}

TEST(multiset_access, const_upper_bound_existent_element) {
  const s21::multiset<int> ms = {10, 20, 30, 20};
  s21::multiset<int>::const_iterator it = ms.upper_bound(20);
  EXPECT_NE(it, ms.cend());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, const_upper_bound_non_existent_element_greater) {
  const s21::multiset<int> ms = {10, 20, 30};
  s21::multiset<int>::const_iterator it = ms.upper_bound(25);
  EXPECT_NE(it, ms.cend());
  EXPECT_EQ((*it).first, 30);
}

TEST(multiset_access, const_upper_bound_in_empty_multiset) {
  const s21::multiset<int> ms;
  s21::multiset<int>::const_iterator it = ms.upper_bound(10);
  EXPECT_EQ(it, ms.cend());
}

TEST(multiset_access, equal_range_existent_element) {
  s21::multiset<int> ms = {10, 20, 20, 30};
  auto range = ms.equal_range(20);
  EXPECT_NE(range.first, ms.end());
  EXPECT_NE(range.second, ms.end());
  EXPECT_EQ((*range.first).first, 20);
  EXPECT_EQ((*range.second).first, 30);
}

TEST(multiset_access, equal_range_non_existent_element) {
  s21::multiset<int> ms = {10, 20, 30};
  auto range = ms.equal_range(25);
  EXPECT_NE(range.first, ms.end());
  EXPECT_NE(range.second, ms.end());  // Исправлено
  EXPECT_EQ((*range.first).first, 30);
  EXPECT_EQ((*range.second).first, 30);  // Добавлено
}

TEST(multiset_access, equal_range_in_empty_multiset) {
  s21::multiset<int> ms;
  auto range = ms.equal_range(10);
  EXPECT_EQ(range.first, ms.end());
  EXPECT_EQ(range.second, ms.end());
}

TEST(multiset_access, equal_range_only_one_element_of_key) {
  s21::multiset<int> ms = {10, 20, 30};
  auto range = ms.equal_range(20);
  EXPECT_NE(range.first, ms.end());
  EXPECT_NE(range.second, ms.end());
  EXPECT_EQ((*range.first).first, 20);
  EXPECT_EQ((*range.second).first, 30);
}

TEST(multiset_access, const_equal_range_existent_element) {
  const s21::multiset<int> ms = {10, 20, 20, 30};
  auto range = ms.equal_range(20);
  EXPECT_NE(range.first, ms.cend());
  EXPECT_NE(range.second, ms.cend());
  EXPECT_EQ((*range.first).first, 20);
  EXPECT_EQ((*range.second).first, 30);
}

TEST(multiset_access, const_equal_range_non_existent_element) {
  const s21::multiset<int> ms = {10, 20, 30};
  auto range = ms.equal_range(25);
  EXPECT_NE(range.first, ms.cend());
  EXPECT_NE(range.second, ms.cend());  // Исправлено
  EXPECT_EQ((*range.first).first, 30);
  EXPECT_EQ((*range.second).first, 30);  // Добавлено
}

TEST(multiset_access, const_equal_range_in_empty_multiset) {
  const s21::multiset<int> ms;
  auto range = ms.equal_range(10);
  EXPECT_EQ(range.first, ms.cend());
  EXPECT_EQ(range.second, ms.cend());
}

TEST(multiset_main, move_00) {
  s21::multiset<std::string> ms1{"one", "two", "three"};
  s21::multiset<std::string> ms2(std::move(ms1));
  EXPECT_EQ(ms2.size(), 3);
  EXPECT_EQ(ms2.contains("one"), true);
  s21::multiset<std::string> ms3{"1", "2"};
  ms3 = std::move(ms1);
  EXPECT_EQ(ms3.size(), 0);
  EXPECT_EQ(ms3.contains("2"), false);
}

TEST(multiset_main, copy_00) {
  s21::multiset<int> ms1{1, 1, 2, 3, 5, 8};
  s21::multiset<int> ms2 = ms1;
  ms2 = ms2;
  EXPECT_EQ(ms2.contains(5), true);
}

TEST(multiset_main, copy_assignment_operator) {
  s21::multiset<int> ms1 = {1, 2, 3};
  s21::multiset<int> ms2;
  ms2 = ms1;
  EXPECT_EQ(ms2.size(), 3);
  EXPECT_TRUE(ms2.contains(1));
  EXPECT_TRUE(ms2.contains(2));
  EXPECT_TRUE(ms2.contains(3));
  EXPECT_EQ(ms1.size(), 3);
}

TEST(multiset_main, copy_assignment_operator_self_assignment) {
  s21::multiset<int> ms1 = {1, 2, 3};
  ms1 = ms1;
  EXPECT_EQ(ms1.size(), 3);
  EXPECT_TRUE(ms1.contains(1));
  EXPECT_TRUE(ms1.contains(2));
  EXPECT_TRUE(ms1.contains(3));
}

TEST(multiset_main, move_assignment_operator) {
  s21::multiset<int> ms1 = {1, 2, 3};
  s21::multiset<int> ms2;
  ms2 = std::move(ms1);
  EXPECT_EQ(ms2.size(), 3);
  EXPECT_TRUE(ms2.contains(1));
  EXPECT_TRUE(ms2.contains(2));
  EXPECT_TRUE(ms2.contains(3));
  EXPECT_TRUE(ms1.empty());
}

TEST(multiset_mod, insert_duplicate_value) {
  s21::multiset<int> ms;
  ms.insert(10);
  ms.insert(10);
  ms.insert(10);
  EXPECT_EQ(ms.size(), 3);
  EXPECT_EQ(ms.count(10), 3);
}

TEST(multiset_iter, begin_end_empty_multiset) {
  s21::multiset<int> ms;
  EXPECT_EQ(ms.begin(), ms.end());
  EXPECT_TRUE(ms.empty());
}

TEST(multiset_iter, cbegin_cend_empty_multiset) {
  const s21::multiset<int> ms;
  EXPECT_EQ(ms.cbegin(), ms.cend());
  EXPECT_TRUE(ms.empty());
}

TEST(multiset_iter, cbegin_cend_non_empty_multiset_iteration) {
  s21::multiset<int> ms = {10, 20, 20, 30};
  const s21::multiset<int>& const_ms = ms;
  s21::multiset<int>::const_iterator it = const_ms.cbegin();
  EXPECT_EQ((*it).first, 10);
  ++it;
  EXPECT_EQ((*it).first, 20);
  ++it;
  EXPECT_EQ((*it).first, 20);
  ++it;
  EXPECT_EQ((*it).first, 30);
  ++it;
  EXPECT_EQ(it, const_ms.cend());
}

TEST(multiset_access, lower_bound_with_duplicates) {
  s21::multiset<int> ms = {10, 20, 20, 30, 30, 30, 40};
  auto it = ms.lower_bound(30);
  EXPECT_EQ((*it).first, 30);
  // Check that it points to the first occurrence of 30
  int count_before_30 = 0;
  for (auto current_it = ms.begin(); current_it != it; ++current_it) {
    if ((*current_it).first < 30) {
      count_before_30++;
    }
  }
  EXPECT_EQ(count_before_30, 3);  // 10 and 20 (first and second occurrence)
}

TEST(multiset_access, upper_bound_with_duplicates) {
  s21::multiset<int> ms = {10, 20, 20, 30, 30, 30, 40};
  auto it = ms.upper_bound(30);
  EXPECT_EQ((*it).first, 40);
  // Check that it points to the element *after* the last occurrence of 30
  int count_30 = 0;
  for (auto current_it = ms.begin(); current_it != ms.end(); ++current_it) {
    if ((*current_it).first == 30) {
      count_30++;
    }
  }
  EXPECT_EQ(count_30, 3);
}

TEST(multiset_access, equal_range_with_duplicates) {
  s21::multiset<int> ms = {10, 20, 20, 30, 30, 30, 40};
  auto range = ms.equal_range(30);
  EXPECT_EQ((*range.first).first, 30);
  EXPECT_EQ((*range.second).first, 40);
}

TEST(multiset_access, const_lower_bound_with_duplicates) {
  const s21::multiset<int> ms = {10, 20, 20, 30, 30, 30, 40};
  auto it = ms.lower_bound(30);
  EXPECT_EQ((*it).first, 30);
  // Check that it points to the first occurrence of 30
  int count_before_30 = 0;
  for (auto current_it = ms.cbegin(); current_it != it; ++current_it) {
    if ((*current_it).first < 30) {
      count_before_30++;
    }
  }
  EXPECT_EQ(count_before_30, 3);  // 10 and 20 (first and second occurrence)
}

TEST(multiset_access, const_upper_bound_with_duplicates) {
  const s21::multiset<int> ms = {10, 20, 20, 30, 30, 30, 40};
  auto it = ms.upper_bound(30);
  EXPECT_EQ((*it).first, 40);
  // Check that it points to the element *after* the last occurrence of 30
  int count_30 = 0;
  for (auto current_it = ms.cbegin(); current_it != ms.cend(); ++current_it) {
    if ((*current_it).first == 30) {
      count_30++;
    }
  }
  EXPECT_EQ(count_30, 3);
}

TEST(multiset_access, const_equal_range_with_duplicates) {
  const s21::multiset<int> ms = {10, 20, 20, 30, 30, 30, 40};
  auto range = ms.equal_range(30);
  EXPECT_EQ((*range.first).first, 30);
  EXPECT_EQ((*range.second).first, 40);
}

TEST(multiset_main, initializer_list_constructor_empty) {
  s21::multiset<int> ms({});
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0);
}

TEST(multiset_main, copy_constructor_empty_multiset) {
  s21::multiset<int> original_ms;
  s21::multiset<int> copied_ms = original_ms;
  EXPECT_TRUE(copied_ms.empty());
  EXPECT_EQ(copied_ms.size(), 0);
}

TEST(multiset_main, move_constructor_empty_multiset) {
  s21::multiset<int> original_ms;
  s21::multiset<int> moved_ms = std::move(original_ms);
  EXPECT_TRUE(moved_ms.empty());
  EXPECT_EQ(moved_ms.size(), 0);
  EXPECT_TRUE(original_ms.empty());
}

TEST(multiset_mod, merge_self_assignment_empty) {
  s21::multiset<int> ms;
  ms.merge(ms);
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0);
}

TEST(multiset_mod, merge_self_assignment_non_empty) {
  s21::multiset<int> ms = {1, 2, 2, 3};
  s21::multiset<int> original_ms = ms;  // Copy before merge for comparison
  ms.merge(ms);                         // Self-merge

  EXPECT_EQ(ms.size(), original_ms.size());  // Size should remain unchanged
  EXPECT_EQ(ms.count(1), 1);
  EXPECT_EQ(ms.count(2), 2);
  EXPECT_EQ(ms.count(3), 1);

  // Verify original_ms is unchanged to confirm deep copy behavior in self-merge
  EXPECT_EQ(original_ms.count(1), 1);
  EXPECT_EQ(original_ms.count(2), 2);
  EXPECT_EQ(original_ms.count(3), 1);
}

TEST(multiset_mod, insert_many_zero_args_with_elements) {
  s21::multiset<int> ms = {1, 2, 3};
  ms.insert_many();  // Should do nothing
  EXPECT_EQ(ms.size(), 3);
  EXPECT_TRUE(ms.contains(1));
  EXPECT_TRUE(ms.contains(2));
  EXPECT_TRUE(ms.contains(3));
}