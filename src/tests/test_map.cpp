#include <gtest/gtest.h>

#include <ostream>

#include "s21_containers.h"

TEST(map_capacity, empty_map_00) {
  s21::map<int, int> m1;
  ASSERT_EQ(m1.empty(), true);
  ASSERT_EQ(m1.size(), 0);
}

TEST(map_capacity, size_00) {
  s21::map<int, int> m1;
  std::map<int, int> smap;
  ASSERT_EQ(m1.max_size(), smap.max_size());
}

TEST(map_main, size_01) {
  s21::map<int, int> m1({{2, 42}, {4, 0}, {1, 21}, {3, 33}});
  ASSERT_EQ(m1.size(), 4);
}

TEST(map_iter, Iterators_00) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {3, 33}, {5, 51}});
  s21::map<int, int>::iterator it = m1.begin();
  ASSERT_EQ((*it).first, 1);
  ASSERT_EQ((*++it).first, 2);
  ASSERT_EQ((*++it).first, 3);
  ASSERT_EQ((*++it).first, 5);
  s21::map<int, int>::iterator it0 = m1.end();
  ASSERT_EQ(++it == it0, true);
}

TEST(map_iter, Iterators_01) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {3, 33}, {5, 51}});
  s21::map<int, int>::iterator it = m1.begin();
  s21::map<int, int>::iterator cit = m1.begin();
  ASSERT_EQ(it == cit, true);
  ++cit;
  ASSERT_EQ(it == cit, false);
}

TEST(map_mod, remove_00) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {3, 33}, {5, 51}});
  s21::map<int, int>::iterator it = m1.begin();
  m1.erase(++it);
  it = m1.begin();
  ASSERT_EQ((*++it).first, 3);
}

TEST(map_mod, swap_00) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {5, 51}, {3, 33}});
  s21::map<int, int> m2({{999, 0}, {45, 2}});
  m1.swap(m2);
  EXPECT_EQ(m1.contains(45), true);
  EXPECT_EQ(m1.contains(1), false);
}

TEST(map_mod, clear_00) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {3, 33}, {5, 51}});
  m1.clear();
  ASSERT_EQ(m1.empty(), true);
}

TEST(map_mod, clear_01) {
  s21::map<int, int> m1;
  m1.clear();
  ASSERT_EQ(m1.empty(), true);
}

TEST(map_main, copy_00) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {3, 33}, {4, 0}});
  s21::map<int, int> m2 = m1;
  m2 = m2;
  ASSERT_EQ(m2.size(), 4);
}

TEST(map_main, copy_assignment_operator_empty_to_non_empty) {
  s21::map<int, int> m1;
  s21::map<int, int> m2 = {{1, 10}, {2, 20}};
  m1 = m2;
  EXPECT_EQ(m1.size(), 2);
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
}

TEST(map_main, copy_assignment_operator_non_empty_to_empty) {
  s21::map<int, int> m1 = {{1, 10}, {2, 20}};
  s21::map<int, int> m2;
  m1 = m2;
  EXPECT_TRUE(m1.empty());
  EXPECT_EQ(m1.size(), 0);
}

TEST(map_main, move_assignment_operator_empty_to_non_empty) {
  s21::map<int, int> m1;
  s21::map<int, int> m2 = {{1, 10}, {2, 20}};
  m1 = std::move(m2);
  EXPECT_EQ(m1.size(), 2);
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
  EXPECT_TRUE(m2.empty());
}

TEST(map_main, move_assignment_operator_non_empty_to_empty) {
  s21::map<int, int> m1 = {{1, 10}, {2, 20}};
  s21::map<int, int> m2;
  m1 = std::move(m2);
  EXPECT_TRUE(m1.empty());
  EXPECT_EQ(m1.size(), 0);
  EXPECT_TRUE(m2.empty());
}

TEST(map_main, move_00) {
  s21::map<int, int> m1({{1, 21}, {2, 42}, {3, 33}, {4, 0}});
  s21::map<int, int> m2(std::move(m1));
  ASSERT_EQ(m2.size(), 4);
  s21::map<int, int> m3({{9, 99}, {10, 100}});
  m3 = std::move(m1);
  ASSERT_EQ(m3.size(), 0);
}

TEST(map_mod, insert_01) {
  s21::map<std::string, int> m1{{"One", 1}, {"Two", 2}, {"Three", 3}};
  m1.insert("Four", 4);
  s21::map<std::string, int> m2{{"Seven", 7}, {"Six", 6}, {"Five", 5}};
  m1.merge(m2);
  auto it = m1.begin();
  EXPECT_EQ((*it).first, "Five");
  m1.insert_or_assign("abc", 123);
  m1.insert_or_assign("abc", 321);
}

TEST(map_access, at_00) {
  s21::map<std::string, int> m1{{"One", 1}, {"Two", 2}, {"Three", 3}};
  EXPECT_EQ(m1.at("One"), 1);
  EXPECT_EQ(m1["Three"], 3);
}

TEST(map_access, at_existent_key) {
  s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(2), "two");
}

TEST(map_access, at_non_existent_key_throws) {
  s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  EXPECT_THROW(m.at(3), std::out_of_range);
}

TEST(map_access, const_at_existent_key) {
  const s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  EXPECT_EQ(m.at(1), "one");
  EXPECT_EQ(m.at(2), "two");
}

TEST(map_access, const_at_non_existent_key_throws) {
  const s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  EXPECT_THROW(m.at(3), std::out_of_range);
}

TEST(map_access, operator_square_brackets_existent_key) {
  s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  EXPECT_EQ(m[1], "one");
  EXPECT_EQ(m[2], "two");
  m[1] = "uno";
  EXPECT_EQ(m[1], "uno");
}

TEST(map_access, operator_square_brackets_non_existent_key_inserts) {
  s21::map<int, std::string> m = {{1, "one"}};
  EXPECT_EQ(m[2], "");  // Default-constructed for std::string
  EXPECT_EQ(m.size(), 2);
  EXPECT_TRUE(m.contains(2));
}

TEST(map_access, operator_square_brackets_rvalue_key_inserts) {
  s21::map<std::string, int> m;
  std::string key = "test";
  m[std::move(key)] = 100;
  EXPECT_EQ(m["test"], 100);
  EXPECT_EQ(m.size(), 1);
  EXPECT_TRUE(m.contains("test"));
  // The moved-from key is in an unspecified but valid state, can't assume it's
  // empty EXPECT_TRUE(key.empty()); // This might not be true based on
  // std::move semantics.
}

TEST(map_mod, insert_02) {
  s21::map<int, int> m1{{3, 1}, {2, 2}, {1, 3}};
  m1.insert_many(std::make_pair(4, -1), std::make_pair(-1, 4));
  EXPECT_EQ(m1.contains(-1), true);
  EXPECT_EQ(m1.contains(4), true);
}

TEST(map_mod, insert_or_assign_existent_key) {
  s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  auto pair = m.insert_or_assign(1, "uno");
  EXPECT_EQ(m.size(), 2);
  EXPECT_FALSE(pair.second);  // Should not be a new insertion
  EXPECT_EQ(m[1], "uno");
}

TEST(map_mod, insert_or_assign_non_existent_key) {
  s21::map<int, std::string> m = {{1, "one"}};
  auto pair = m.insert_or_assign(2, "two");
  EXPECT_EQ(m.size(), 2);
  EXPECT_TRUE(pair.second);  // Should be a new insertion
  EXPECT_EQ(m[2], "two");
}

TEST(map_mod, merge_into_empty_map) {
  s21::map<int, int> m1;
  s21::map<int, int> m2 = {{1, 10}, {2, 20}};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 2);
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
  EXPECT_EQ(m2.size(), 0);
}

TEST(map_mod, merge_with_duplicates) {
  s21::map<int, int> m1 = {{1, 10}, {3, 30}};
  s21::map<int, int> m2 = {{2, 20}, {3, 33}, {4, 40}};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 4);  // Duplicates in m2 should not be inserted
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
  EXPECT_TRUE(m1.contains(3));
  EXPECT_TRUE(m1.contains(4));
  EXPECT_EQ(m1[3], 30);     // Existing value for key 3 should remain
  EXPECT_EQ(m2.size(), 1);  // Only {3,33} should remain in m2
  EXPECT_TRUE(m2.contains(3));
  EXPECT_FALSE(m2.contains(2));
  EXPECT_FALSE(m2.contains(4));
}

TEST(map_mod, merge_empty_other_map) {
  s21::map<int, int> m1 = {{1, 10}, {2, 20}};
  s21::map<int, int> m2;
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 2);
  EXPECT_EQ(m2.size(), 0);
}

TEST(map_mod, insert_duplicate_key_value_type) {
  s21::map<int, int> m = {{1, 10}, {2, 20}};
  auto pair_res = m.insert({1, 100});  // Duplicate key
  EXPECT_EQ(m.size(), 2);
  EXPECT_FALSE(pair_res.second);  // Should not be inserted
  EXPECT_EQ((*pair_res.first).first, 1);
  EXPECT_EQ((*pair_res.first).second, 10);  // Original value should remain
}

TEST(map_mod, insert_duplicate_key_key_value_type) {
  s21::map<int, int> m = {{1, 10}, {2, 20}};
  auto pair_res = m.insert(1, 100);  // Duplicate key
  EXPECT_EQ(m.size(), 2);
  EXPECT_FALSE(pair_res.second);  // Should not be inserted
  EXPECT_EQ((*pair_res.first).first, 1);
  EXPECT_EQ((*pair_res.first).second, 10);  // Original value should remain
}

TEST(map_mod, insert_duplicate_key_rvalue_key_value_type) {
  s21::map<int, int> m = {{1, 10}, {2, 20}};
  int key = 1;
  int value = 100;
  auto pair_res = m.insert(std::move(key), std::move(value));  // Duplicate key
  EXPECT_EQ(m.size(), 2);
  EXPECT_FALSE(pair_res.second);  // Should not be inserted
  EXPECT_EQ((*pair_res.first).first, 1);
  EXPECT_EQ((*pair_res.first).second, 10);  // Original value should remain
}

TEST(map_mod, erase_root_node_two_children) {
  s21::map<int, int> m = {{50, 500}, {30, 300}, {70, 700}, {20, 200},
                          {40, 400}, {60, 600}, {80, 800}};
  auto it = m.find(50);  // Root
  m.erase(it);
  EXPECT_FALSE(m.contains(50));
  EXPECT_EQ(m.size(), 6);
  EXPECT_TRUE(m.contains(60));  // Successor of 50 is 60
}

TEST(map_mod, erase_leaf_node) {
  s21::map<int, int> m = {{50, 500}, {30, 300}, {70, 700}};
  auto it = m.find(30);  // Leaf node
  m.erase(it);
  EXPECT_FALSE(m.contains(30));
  EXPECT_EQ(m.size(), 2);
}

TEST(map_mod, erase_node_one_child) {
  s21::map<int, int> m = {{50, 500}, {30, 300}, {70, 700}, {20, 200}};
  auto it = m.find(30);  // Node with one child (left)
  m.erase(it);
  EXPECT_FALSE(m.contains(30));
  EXPECT_TRUE(m.contains(20));
  EXPECT_EQ(m.size(), 3);
}

TEST(map_mod, erase_non_existent_element) {
  s21::map<int, int> m = {{1, 10}, {2, 20}};
  s21::map<int, int>::iterator it = m.end();  // Non-existent element
  m.erase(it);
  EXPECT_EQ(m.size(), 2);
}

TEST(map_mod, merge_self_assignment) {
  s21::map<int, int> m = {{1, 10}, {2, 20}};
  m.merge(m);  // Self-assignment
  EXPECT_EQ(m.size(), 2);
  EXPECT_TRUE(m.contains(1));
  EXPECT_TRUE(m.contains(2));
}

TEST(map_mod, insert_many_zero_args) {
  s21::map<int, int> m;
  auto results = m.insert_many();
  EXPECT_TRUE(results.empty());
  EXPECT_TRUE(m.empty());
}

TEST(map_mod, insert_many_multiple_args) {
  s21::map<int, int> m;
  auto results = m.insert_many(std::make_pair(1, 10), std::make_pair(2, 20),
                               std::make_pair(3, 30));
  EXPECT_EQ(results.size(), 3);
  EXPECT_EQ(m.size(), 3);
  EXPECT_TRUE(m.contains(1));
  EXPECT_TRUE(m.contains(2));
  EXPECT_TRUE(m.contains(3));
}

TEST(map_access, operator_square_brackets_existent_key_returns_ref) {
  s21::map<int, std::string> m = {{1, "one"}, {2, "two"}};
  m[1] = "uno";  // Modify existing value
  EXPECT_EQ(m.at(1), "uno");
  EXPECT_EQ(m.size(), 2);
}

TEST(map_iter, begin_end_empty_map) {
  s21::map<int, int> m;
  EXPECT_EQ(m.begin(), m.end());
  EXPECT_TRUE(m.empty());
}

TEST(map_iter, cbegin_cend_empty_map) {
  const s21::map<int, int> m;
  EXPECT_EQ(m.cbegin(), m.cend());
  EXPECT_TRUE(m.empty());
}

TEST(map_iter, cbegin_cend_non_empty_map_iteration) {
  s21::map<int, int> m = {{1, 10}, {2, 20}, {3, 30}};
  const s21::map<int, int>& const_m = m;
  s21::map<int, int>::const_iterator it = const_m.cbegin();
  EXPECT_EQ((*it).first, 1);
  EXPECT_EQ((*it).second, 10);
  ++it;
  EXPECT_EQ((*it).first, 2);
  EXPECT_EQ((*it).second, 20);
  ++it;
  EXPECT_EQ((*it).first, 3);
  EXPECT_EQ((*it).second, 30);
  ++it;
  EXPECT_EQ(it, const_m.cend());
}

TEST(map_main, copy_constructor_empty_map) {
  s21::map<int, int> original_map;
  s21::map<int, int> copied_map = original_map;
  EXPECT_TRUE(copied_map.empty());
  EXPECT_EQ(copied_map.size(), 0);
}

TEST(map_main, copy_assignment_operator_self_assignment) {
  s21::map<int, int> m = {{1, 10}, {2, 20}};
  m = m;  // Self-assignment
  EXPECT_EQ(m.size(), 2);
  EXPECT_TRUE(m.contains(1));
  EXPECT_TRUE(m.contains(2));
}

TEST(map_main, move_constructor_empty_map) {
  s21::map<int, int> original_map;
  s21::map<int, int> moved_map = std::move(original_map);
  EXPECT_TRUE(moved_map.empty());
  EXPECT_EQ(moved_map.size(), 0);
  EXPECT_TRUE(original_map.empty());  // Source should be empty after move
}

TEST(map_main, initializer_list_constructor_empty) {
  s21::map<int, int> m({});
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0);
}

TEST(map_main, copy_assignment_operator_empty_source_non_empty_dest) {
  s21::map<int, int> m1 = {{1, 10}, {2, 20}};
  s21::map<int, int> m2;
  m1 = m2;
  EXPECT_TRUE(m1.empty());
  EXPECT_EQ(m1.size(), 0);
}

TEST(map_main, move_assignment_operator_empty_source_non_empty_dest) {
  s21::map<int, int> m1 = {{1, 10}, {2, 20}};
  s21::map<int, int> m2;
  m1 = std::move(m2);
  EXPECT_TRUE(m1.empty());
  EXPECT_EQ(m1.size(), 0);
  EXPECT_TRUE(m2.empty());
}

// TEST(map_main, move_assignment_operator_self_assignment) {
//   s21::map<int, int> m = {{1, 10}, {2, 20}};
//   m = std::move(m); // Self-assignment, often leads to UB or warnings
//   EXPECT_EQ(m.size(), 2);
//   EXPECT_TRUE(m.contains(1));
//   EXPECT_TRUE(m.contains(2));
// }

TEST(map_mod, merge_with_no_duplicates_and_empty_this) {
  s21::map<int, int> m1;
  s21::map<int, int> m2 = {{1, 10}, {2, 20}, {3, 30}};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 3);
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
  EXPECT_TRUE(m1.contains(3));
  EXPECT_TRUE(m2.empty());
}

TEST(map_mod, merge_with_duplicates_and_non_empty_this) {
  s21::map<int, int> m1 = {{1, 10}, {2, 20}};
  s21::map<int, int> m2 = {{2, 22}, {3, 30}};
  m1.merge(m2);
  EXPECT_EQ(m1.size(), 3);
  EXPECT_TRUE(m1.contains(1));
  EXPECT_TRUE(m1.contains(2));
  EXPECT_TRUE(m1.contains(3));
  EXPECT_EQ(m1[2], 20);     // Value from m1 should be kept
  EXPECT_EQ(m2.size(), 1);  // Only {2,22} should remain in m2
  EXPECT_TRUE(m2.contains(2));
  EXPECT_FALSE(m2.contains(3));
}