#include <gtest/gtest.h>

#include <ostream>

#include "s21_containers.h"

TEST(set_capacity, empty_set_00) {
  s21::set<int> s;
  ASSERT_EQ(s.empty(), true);
  ASSERT_EQ(s.size(), 0);
}
TEST(set_capacity, size_00) {
  s21::set<int> ms;
  std::set<int> sms;
  ASSERT_EQ(ms.max_size(), sms.max_size());
}

TEST(set_main, size_01) {
  s21::set<int> s1({{1}, {2}});
  ASSERT_EQ(s1.size(), 2);
}

TEST(set_iter, Iterators_00) {
  s21::set<int> s1({1, 3, 5, 6, 7, 99});
  std::set<int> s2({1, 3, 5, 6, 7, 99});

  s21::set<int>::iterator init = s1.begin();
  s21::set<int>::iterator end = s1.end();

  std::set<int>::iterator init_ = s2.begin();
  for (; init != end; ++init, ++init_) {
    ASSERT_EQ((*init).first, *init_);
  }
}

TEST(set_mod, remove_00) {
  s21::set<int> s1({1, 3, 5, 6, 7, 99});
  s21::set<int>::iterator it = s1.begin();
  s1.erase(++it);
  it = s1.begin();
  ASSERT_EQ((*++it).first, 5);
}

TEST(set_mod, remove_01) {
  s21::set<int> s1{1, 8, 3, 5, 6, 11, 13, 14, 2, 4};
  s21::set<int>::iterator it = s1.find(8);
  s1.erase(it);
  EXPECT_EQ(s1.contains(8), false);
  EXPECT_EQ(s1.size(), 9);
  it = s1.find(5);
  s1.erase(it);
  EXPECT_EQ(s1.contains(5), false);
  EXPECT_EQ(s1.size(), 8);
}

TEST(set_mod, clean_00) {
  s21::set<int> s1({1, 3, 5, 6, 7, 99});
  s1.clear();
  ASSERT_EQ(s1.empty(), true);
}

TEST(set_mod, merge_00) {
  s21::set<int> s1({3, 5, 6, 7});
  s21::set<int> s2({14, 21});
  s1.merge(s2);
  s21::set<int>::iterator it = s1.begin();
  ASSERT_EQ((*it).first, 3);
}

TEST(set_mod, swap_00) {
  s21::set<int> s1({21, 42, 33, 51});
  s21::set<int> s2({999, 45});
  s1.swap(s2);
  s21::set<int>::iterator it = s1.begin();
  ASSERT_EQ((*it).first, 45);
}

TEST(set_main, move_00) {
  s21::set<std::string> s1{"one", "two", "three"};
  s21::set<std::string> s2(std::move(s1));
  EXPECT_EQ(s2.size(), 3);
  EXPECT_EQ(s2.contains("one"), true);
  s21::set<std::string> s3{"1", "2"};
  s3 = std::move(s1);
  EXPECT_EQ(s3.size(), 0);
  EXPECT_EQ(s3.contains("2"), false);
}

TEST(set_main, copy_00) {
  s21::set<int> s1{1, 1, 2, 3, 5, 8};
  s21::set<int> s2 = s1;
  s2 = s2;
  EXPECT_EQ(s2.contains(5), true);
}

TEST(set_access, find_00) {
  s21::set<int> s1{1, 1, 2, 3, 5, 8};
  auto it = s1.find(3);
  EXPECT_EQ((*it).first, 3);
}

TEST(set_iter, Iterators_01) {
  s21::set<int> s1({1, 3, 5, 6, 7, 99});
  s21::set<int>::const_iterator it = s1.cbegin();
  s21::set<int>::const_iterator it_ = s1.cbegin();
  EXPECT_EQ((it == it_), true);
  EXPECT_EQ((*(++it)).first, 3);
  EXPECT_EQ((*(++it)).first, 5);
  EXPECT_EQ((*(--it)).first, 3);
  EXPECT_EQ((it != it_), true);
}

TEST(set_mod, insert_02) {
  s21::set<int> s1{1, 8, 3};
  s1.insert_many(5, 6, 99);
  EXPECT_EQ(s1.contains(5), true);
  EXPECT_EQ(s1.contains(6), true);
  EXPECT_EQ(s1.contains(99), true);
}

TEST(set_mod, insert_00) {
  s21::set<int> s1;
  auto pair_res = s1.insert(35);
  ASSERT_EQ((*pair_res.first).first, 35);
  ASSERT_EQ(pair_res.second, true);
  ASSERT_EQ(s1.size(), 1);

  pair_res = s1.insert(35);  // Вставка дубликата
  ASSERT_EQ((*pair_res.first).first, 35);
  ASSERT_EQ(pair_res.second, false);
  ASSERT_EQ(s1.size(), 1);

  pair_res = s1.insert(10);
  ASSERT_EQ((*pair_res.first).first, 10);
  ASSERT_EQ(pair_res.second, true);
  ASSERT_EQ(s1.size(), 2);
}

TEST(set_mod, remove_02_root_single_node) {
  s21::set<int> s{10};
  auto it = s.find(10);
  s.erase(it);
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(set_mod, remove_03_leaf_node) {
  s21::set<int> s{10, 5, 15, 2, 7, 12, 17};
  auto it = s.find(2);
  s.erase(it);
  EXPECT_FALSE(s.contains(2));
  EXPECT_EQ(s.size(), 6);

  it = s.find(17);
  s.erase(it);
  EXPECT_FALSE(s.contains(17));
  EXPECT_EQ(s.size(), 5);
}

TEST(set_mod, remove_04_node_with_one_child) {
  s21::set<int> s{10, 5, 15, 2, 7};
  // Remove 5 (has only left child 2)
  auto it = s.find(5);
  s.erase(it);
  EXPECT_FALSE(s.contains(5));
  EXPECT_TRUE(s.contains(2));
  EXPECT_EQ(s.size(), 4);

  s21::set<int> s2{10, 5, 15, 7, 12};
  // Remove 15 (has only left child 12)
  it = s2.find(15);
  s2.erase(it);
  EXPECT_FALSE(s2.contains(15));
  EXPECT_TRUE(s2.contains(12));
  EXPECT_EQ(s2.size(), 4);

  s21::set<int> s3{10, 5, 15, 7, 12, 17};
  // Remove 5 (has only right child 7)
  it = s3.find(5);
  s3.erase(it);
  EXPECT_FALSE(s3.contains(5));
  EXPECT_TRUE(s3.contains(7));
  EXPECT_EQ(s3.size(), 5);
}

TEST(set_mod, remove_05_node_with_two_children) {
  s21::set<int> s{10, 5, 15, 2, 7, 12, 17};
  // Remove 10 (root with two children)
  auto it = s.find(10);
  s.erase(it);
  EXPECT_FALSE(s.contains(10));
  EXPECT_EQ(s.size(), 6);
  // Check remaining elements and order
  std::vector<int> expected = {2, 5, 7, 12, 15, 17};
  int i = 0;
  for (auto s21_it = s.begin(); s21_it != s.end(); ++s21_it) {
    EXPECT_EQ((*s21_it).first, expected[i++]);
  }

  s21::set<int> s2{50, 25, 75, 10, 30, 60, 90, 5, 15, 28, 35, 55, 65, 80, 95};
  // Remove 25 (node with two children)
  it = s2.find(25);
  s2.erase(it);
  EXPECT_FALSE(s2.contains(25));
  EXPECT_EQ(s2.size(), 14);
  EXPECT_TRUE(s2.contains(28));  // Successor of 25 is 28
}

TEST(set_mod, remove_06_non_existent_element) {
  s21::set<int> s{10, 5, 15};
  auto it = s.find(20);  // Not found
  // Erasing end() iterator or iterator to non-existent element should not crash
  // or alter size
  s.erase(it);
  EXPECT_EQ(s.size(), 3);
  EXPECT_TRUE(s.contains(10));
  EXPECT_TRUE(s.contains(5));
  EXPECT_TRUE(s.contains(15));
}

TEST(set_main, copy_01_empty_set) {
  s21::set<int> s1;
  s21::set<int> s2 = s1;
  EXPECT_TRUE(s2.empty());
  EXPECT_EQ(s2.size(), 0);
}

TEST(set_main, assign_copy_01_empty_source) {
  s21::set<int> s1{1, 2, 3};
  s21::set<int> s2;
  s1 = s2;
  EXPECT_TRUE(s1.empty());
  EXPECT_EQ(s1.size(), 0);
}

TEST(set_main, assign_copy_02_empty_dest) {
  s21::set<int> s1;
  s21::set<int> s2{4, 5, 6};
  s1 = s2;
  EXPECT_FALSE(s1.empty());
  EXPECT_EQ(s1.size(), 3);
  EXPECT_TRUE(s1.contains(4));
}

TEST(set_main, assign_copy_03_self_assignment) {
  s21::set<int> s1{1, 2, 3};
  s1 = s1;
  EXPECT_FALSE(s1.empty());
  EXPECT_EQ(s1.size(), 3);
  EXPECT_TRUE(s1.contains(1));
}

TEST(set_main, move_01_empty_set) {
  s21::set<std::string> s1;
  s21::set<std::string> s2(std::move(s1));
  EXPECT_TRUE(s2.empty());
  EXPECT_EQ(s2.size(), 0);
  EXPECT_TRUE(s1.empty());  // Source should be empty after move
}

TEST(set_main, assign_move_01_empty_source) {
  s21::set<int> s1{1, 2, 3};
  s21::set<int> s2;
  s1 = std::move(s2);
  EXPECT_TRUE(s1.empty());
  EXPECT_EQ(s1.size(), 0);
  EXPECT_TRUE(s2.empty());  // Source should be empty after move
}

TEST(set_main, assign_move_02_empty_dest) {
  s21::set<int> s1;
  s21::set<int> s2{4, 5, 6};
  s1 = std::move(s2);
  EXPECT_FALSE(s1.empty());
  EXPECT_EQ(s1.size(), 3);
  EXPECT_TRUE(s1.contains(4));
  EXPECT_TRUE(s2.empty());  // Source should be empty after move
}

TEST(set_mod, balance_00_ll_rotation) {
  s21::set<int> s;
  s.insert(30);
  s.insert(20);
  s.insert(10);
  // Ожидаемое дерево: 20 (корень), 10 (левый), 30 (правый)
  std::vector<int> expected = {10, 20, 30};
  int i = 0;
  for (auto it = s.begin(); it != s.end(); ++it) {
    EXPECT_EQ((*it).first, expected[i++]);
  }
  EXPECT_EQ(s.size(), 3);
}

TEST(set_mod, balance_01_rr_rotation) {
  s21::set<int> s;
  s.insert(10);
  s.insert(20);
  s.insert(30);
  // Ожидаемое дерево: 20 (корень), 10 (левый), 30 (правый)
  std::vector<int> expected = {10, 20, 30};
  int i = 0;
  for (auto it = s.begin(); it != s.end(); ++it) {
    EXPECT_EQ((*it).first, expected[i++]);
  }
  EXPECT_EQ(s.size(), 3);
}

TEST(set_mod, balance_02_lr_rotation) {
  s21::set<int> s;
  s.insert(30);
  s.insert(10);
  s.insert(20);
  // Ожидаемое дерево: 20 (корень), 10 (левый), 30 (правый)
  std::vector<int> expected = {10, 20, 30};
  int i = 0;
  for (auto it = s.begin(); it != s.end(); ++it) {
    EXPECT_EQ((*it).first, expected[i++]);
  }
  EXPECT_EQ(s.size(), 3);
}

TEST(set_mod, balance_03_rl_rotation) {
  s21::set<int> s;
  s.insert(10);
  s.insert(30);
  s.insert(20);
  // Ожидаемое дерево: 20 (корень), 10 (левый), 30 (правый)
  std::vector<int> expected = {10, 20, 30};
  int i = 0;
  for (auto it = s.begin(); it != s.end(); ++it) {
    EXPECT_EQ((*it).first, expected[i++]);
  }
  EXPECT_EQ(s.size(), 3);
}

TEST(set_mod, clear_empty_tree) {
  s21::set<int> s;
  s.clear();  // Clearing an already empty tree
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(set_iter, begin_empty_tree) {
  s21::set<int> s;
  EXPECT_EQ(s.begin(), s.end());
  EXPECT_TRUE(s.empty());
}

TEST(set_access, contains_empty_tree) {
  s21::set<int> s;
  EXPECT_FALSE(s.contains(5));
}

TEST(set_access, find_non_existent_element) {
  s21::set<int> s = {10, 20, 30};
  EXPECT_EQ(s.find(5), s.end());   // Smaller than min
  EXPECT_EQ(s.find(15), s.end());  // In between but not present
  EXPECT_EQ(s.find(35), s.end());  // Larger than max
}

TEST(set_access, minNode_empty_tree) {
  s21::set<int> s;
  // minNode() is called internally by begin()
  EXPECT_EQ(s.begin(), s.end());
}

TEST(set_access, const_minNode_getMax) {
  s21::set<int> s = {10, 20, 30};
  const s21::set<int>& const_s = s;

  // Test const_iterator begin() which uses const Node *getMin()
  s21::set<int>::const_iterator it = const_s.begin();
  EXPECT_EQ((*it).first, 10);  // Should be min element
}

TEST(set_iter, const_iter_increment_decrement) {
  s21::set<int> s = {10, 20, 30};
  const s21::set<int>& const_s = s;

  s21::set<int>::const_iterator it = const_s.begin();
  EXPECT_EQ((*it).first, 10);
  ++it;
  EXPECT_EQ((*it).first, 20);
  ++it;
  EXPECT_EQ((*it).first, 30);
  ++it;
  EXPECT_EQ(it, const_s.end());  // Should be end()

  --it;
  EXPECT_EQ((*it).first, 30);
  --it;
  EXPECT_EQ((*it).first, 20);
  --it;
  EXPECT_EQ((*it).first, 10);
  EXPECT_EQ(it, const_s.begin());
}

TEST(set_mod, insert_unique_existing_element) {
  s21::set<int> s = {10, 20, 30};
  auto pair_res = s.insert(20);  // Insert existing element
  EXPECT_EQ((*pair_res.first).first, 20);
  EXPECT_FALSE(pair_res.second);  // Should not be inserted
  EXPECT_EQ(s.size(), 3);
}

TEST(set_mod, remove_node_with_one_left_child_root) {
  s21::set<int> s;
  s.insert(20);
  s.insert(10);
  // Tree structure after inserts:
  // Root: 20, Left child: 10
  auto it = s.find(20);
  s.erase(it);  // Remove 20, 10 becomes root
  EXPECT_FALSE(s.contains(20));
  EXPECT_TRUE(s.contains(10));
  EXPECT_EQ(s.size(), 1);
  EXPECT_EQ((*s.begin()).first, 10);
}

TEST(set_mod, remove_node_with_one_right_child_root) {
  s21::set<int> s;
  s.insert(10);
  s.insert(20);
  // Tree structure after inserts:
  // Root: 10, Right child: 20
  auto it = s.find(10);
  s.erase(it);  // Remove 10, 20 becomes root
  EXPECT_FALSE(s.contains(10));
  EXPECT_TRUE(s.contains(20));
  EXPECT_EQ(s.size(), 1);
  EXPECT_EQ((*s.begin()).first, 20);
}

TEST(set_mod, remove_node_with_two_children_successor_right_child) {
  s21::set<int> s = {50, 30, 70, 60, 80};

  // Remove 70, successor is 60 (min of right subtree)
  auto it = s.find(70);
  s.erase(it);
  EXPECT_FALSE(s.contains(70));
  EXPECT_TRUE(s.contains(60));  // 60 should take 70's place
  EXPECT_EQ(s.size(), 4);
  std::vector<int> expected = {30, 50, 60, 80};
  int i = 0;
  for (auto s21_it = s.begin(); s21_it != s.end(); ++s21_it) {
    EXPECT_EQ((*s21_it).first, expected[i++]);
  }
}

TEST(set_mod, remove_node_with_two_children_successor_not_right_child) {
  s21::set<int> s = {50, 30, 70, 20, 40, 60, 80};

  // Remove 50 (root), successor is 60 (min of right subtree)
  auto it = s.find(50);
  s.erase(it);
  EXPECT_FALSE(s.contains(50));
  EXPECT_TRUE(s.contains(60));  // 60 should take 50's place
  EXPECT_EQ(s.size(), 6);
  std::vector<int> expected = {20, 30, 40, 60, 70, 80};
  int i = 0;
  for (auto s21_it = s.begin(); s21_it != s.end(); ++s21_it) {
    EXPECT_EQ((*s21_it).first, expected[i++]);
  }
}

TEST(set_access, find_empty_tree) {
  s21::set<int> s;
  EXPECT_EQ(s.find(10), s.end());
  EXPECT_EQ(static_cast<const s21::set<int>&>(s).find(10),
            static_cast<const s21::set<int>&>(s).end());
}

TEST(set_iter, move_forward_traverses_parent_chain) {
  s21::set<int> s = {30, 20, 40, 10, 25, 35, 50};
  auto it = s.find(25);  // Start at 25
  // Expected path: 25 -> 30 (parent) -> 35 (right child of 30's parent)
  ++it;  // Should go from 25 to 30
  EXPECT_EQ((*it).first, 30);
  ++it;  // Should go from 30 to 35 (min of right subtree of 30, which is 35)
  EXPECT_EQ((*it).first, 35);
}

TEST(set_iter, move_back_traverses_parent_chain) {
  s21::set<int> s = {30, 20, 40, 10, 25, 35, 50};
  auto it = s.find(35);  // Start at 35
  // Expected path: 35 -> 30 (parent) -> 25 (max of left subtree of 30's parent)
  --it;  // Should go from 35 to 30
  EXPECT_EQ((*it).first, 30);
  --it;  // Should go from 30 to 25 (max of left subtree of 30, which is 25)
  EXPECT_EQ((*it).first, 25);
}

TEST(set_mod, remove_root_two_children_successor_not_right_child_rebalance) {
  s21::set<int> s = {50, 25, 75, 10, 30, 60, 90, 5, 15, 28, 35, 55, 65, 80, 95};

  auto it_50 = s.find(50);  // Root
  s.erase(it_50);

  EXPECT_FALSE(s.contains(50));
  EXPECT_TRUE(s.contains(55));  // 55 should be the new root
  EXPECT_EQ(s.size(), 14);

  // Verify tree structure/order after complex removal and rebalancing
  std::vector<int> expected_elements = {5,  10, 15, 25, 28, 30, 35,
                                        55, 60, 65, 75, 80, 90, 95};
  std::vector<int> current_elements;
  for (const auto& pair : s) {
    current_elements.push_back(pair.first);
  }
  std::sort(expected_elements.begin(),
            expected_elements.end());                           // Ensure sorted
  std::sort(current_elements.begin(), current_elements.end());  // Ensure sorted

  EXPECT_EQ(current_elements.size(), expected_elements.size());
  for (size_t i = 0; i < current_elements.size(); ++i) {
    EXPECT_EQ(current_elements[i], expected_elements[i]);
  }
}

TEST(set_mod, remove_causing_lr_rotation) {
  s21::set<int> tree_for_rotation = {10, 30, 20, 5, 15};
  auto it_30 = tree_for_rotation.find(30);
  tree_for_rotation.erase(it_30);

  // Expected tree after removing 30 and rebalancing:
  EXPECT_FALSE(tree_for_rotation.contains(30));
  EXPECT_EQ(tree_for_rotation.size(), 4);

  std::vector<int> expected = {5, 10, 15, 20};
  int i = 0;
  for (auto s21_it = tree_for_rotation.begin();
       s21_it != tree_for_rotation.end(); ++s21_it) {
    EXPECT_EQ((*s21_it).first, expected[i++]);
  }
}

TEST(set, EmptyContainer) {
  s21::set<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(set, InsertDuplicate) {
  s21::set<int> s;
  s.insert(1);
  auto result = s.insert(1);
  EXPECT_FALSE(result.second);  // Вставка дубликата не должна пройти
}

TEST(set, EraseElement) {
  s21::set<int> s;
  s.insert(1);
  s.erase(s.find(1));
  EXPECT_TRUE(s.empty());
}

TEST(set, MergeWithSelf) {
  s21::set<int> s;
  s.insert(1);
  s.merge(s);  // Слияние с самим собой
  EXPECT_EQ(s.size(), 1);
}

TEST(set, InsertMany) {
  s21::set<int> s;
  auto results = s.insert_many(1, 2, 3);
  EXPECT_EQ(results.size(), 3);
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
}

TEST(set, FindNonExistent) {
  s21::set<int> s;
  s.insert(1);
  auto it = s.find(2);
  EXPECT_EQ(it, s.end());
}

TEST(set, InitializerListEmpty) {
  s21::set<int> s = {};
  EXPECT_TRUE(s.empty());
}

TEST(set, InsertManyOneElement) {
  s21::set<int> s;
  auto results = s.insert_many(1);
  EXPECT_EQ(results.size(), 1);
  EXPECT_TRUE(results[0].second);  // Вставка успешна
  EXPECT_TRUE(s.contains(1));
}

TEST(set, InsertManyMultipleElements) {
  s21::set<int> s;
  auto results = s.insert_many(1, 2, 3);
  EXPECT_EQ(results.size(), 3);
  EXPECT_TRUE(results[0].second);
  EXPECT_TRUE(results[1].second);
  EXPECT_TRUE(results[2].second);
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
}

TEST(set, InsertManyDuplicate) {
  s21::set<int> s;
  auto results = s.insert_many(1, 1, 2);
  EXPECT_EQ(results.size(), 3);
  EXPECT_TRUE(results[0].second);   // Первый раз успешен
  EXPECT_FALSE(results[1].second);  // Второй раз не успешен
  EXPECT_TRUE(results[2].second);   // Третий раз успешен
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
}

TEST(set, InsertManyEmpty) {
  s21::set<int> s;
  auto results = s.insert_many();
  EXPECT_EQ(results.size(), 0);
}

TEST(set, InsertManyDifferentTypes) {
  s21::set<int> s;
  auto results = s.insert_many(1, 2, 3, 2, 1);
  EXPECT_EQ(results.size(), 5);
  EXPECT_TRUE(results[0].second);
  EXPECT_TRUE(results[1].second);
  EXPECT_TRUE(results[2].second);
  EXPECT_FALSE(results[3].second);  // Дубликат
  EXPECT_FALSE(results[4].second);  // Дубликат
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
}
