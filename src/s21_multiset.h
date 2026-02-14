#ifndef S21_MULTISET_H
#define S21_MULTISET_H

#include <initializer_list>

#include "binary_tree.h"
#include "s21_vector.h"

namespace s21 {

template <typename Key>
class multiset {
 private:
  RBTree<Key, Key> tree_;

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename RBTree<Key, Key>::iterator;
  using const_iterator = typename RBTree<Key, Key>::const_iterator;
  using size_type = size_t;

  // Конструкторы
  multiset() = default;

  multiset(std::initializer_list<value_type> items) {
    for (const auto& item : items) insert(item);
  }

  multiset(const multiset& other) : tree_(other.tree_) {}

  multiset(multiset&& other) noexcept : tree_(std::move(other.tree_)) {}

  ~multiset() = default;

  // Операторы присваивания
  multiset& operator=(const multiset& other) {
    tree_ = other.tree_;
    return *this;
  }

  multiset& operator=(multiset&& other) noexcept {
    tree_ = std::move(other.tree_);
    return *this;
  }

  // Iterators
  iterator begin() noexcept { return tree_.begin(); }
  iterator end() noexcept { return tree_.end(); }

  const_iterator begin() const noexcept { return tree_.begin(); }
  const_iterator end() const noexcept { return tree_.end(); }

  const_iterator cbegin() const noexcept { return tree_.cbegin(); }
  const_iterator cend() const noexcept { return tree_.cend(); }

  // Capacity
  bool empty() const noexcept { return tree_.empty(); }
  size_type size() const noexcept { return tree_.size(); }
  size_type max_size() const noexcept { return tree_.max_size(); }

  // Modifiers
  void clear() noexcept { tree_.clear(); }

  iterator insert(const value_type& value) {
    return tree_.insert_non_unique({value, value}).first;
  }

  void erase(iterator pos) { tree_.erase(pos); }

  void swap(multiset& other) noexcept { tree_.swap(other.tree_); }

  void merge(multiset& other) {
    if (this == &other) return;

    s21::vector<value_type> values;
    for (auto it = other.begin(); it != other.end(); ++it) {
      values.push_back(it->first);  // Извлекаем ключ из пары
    }

    for (const value_type& value : values) {
      auto it = other.find(value);
      if (it != other.end()) {
        insert(it->first);  // Извлекаем ключ из пары
        other.erase(it);
      }
    }
  }

  // Lookup
  iterator find(const key_type& key) { return tree_.find(key); }
  const_iterator find(const key_type& key) const { return tree_.find(key); }

  bool contains(const key_type& key) const { return tree_.contains(key); }

  size_type count(const key_type& key) const {
    size_type cnt = 0;

    // Используем equal_range для нахождения всех элементов с данным ключом
    auto range = equal_range(key);

    // Считаем элементы в диапазоне
    auto it = range.first;
    while (it != range.second) {
      ++cnt;
      ++it;
    }

    return cnt;
  }

  // lower_bound и upper_bound
  iterator lower_bound(const key_type& key) { return tree_.lower_bound(key); }
  const_iterator lower_bound(const key_type& key) const {
    return tree_.lower_bound(key);
  }

  iterator upper_bound(const key_type& key) { return tree_.upper_bound(key); }
  const_iterator upper_bound(const key_type& key) const {
    return tree_.upper_bound(key);
  }

  // equal_range
  std::pair<iterator, iterator> equal_range(const key_type& key) {
    return {lower_bound(key), upper_bound(key)};
  }

  std::pair<const_iterator, const_iterator> equal_range(
      const key_type& key) const {
    return {lower_bound(key), upper_bound(key)};
  }

  // insert_many
  template <typename... Args>
  s21::vector<iterator> insert_many(Args&&... args) {
    s21::vector<iterator> results;
    (results.push_back(insert(std::forward<Args>(args))), ...);
    return results;
  }
};

}  // namespace s21

#endif  // S21_MULTISET_H