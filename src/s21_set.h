#ifndef S21_SET_H
#define S21_SET_H

#include <initializer_list>

#include "binary_tree.h"
#include "s21_vector.h"

namespace s21 {

template <typename Key>
class set {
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
  set() = default;

  set(std::initializer_list<value_type> items) {
    for (const auto& item : items) insert(item);
  }

  set(const set& other) : tree_(other.tree_) {}

  set(set&& other) noexcept : tree_(std::move(other.tree_)) {}

  ~set() = default;

  // Операторы присваивания
  set& operator=(const set& other) {
    tree_ = other.tree_;
    return *this;
  }

  set& operator=(set&& other) noexcept {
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

  std::pair<iterator, bool> insert(const value_type& value) {
    return tree_.insert_unique({value, value});
  }

  void erase(iterator pos) { tree_.erase(pos); }

  void swap(set& other) noexcept { tree_.swap(other.tree_); }

  void merge(set& other) {
    if (this == &other) return;

    s21::vector<key_type> keys;
    for (auto it = other.begin(); it != other.end(); ++it) {
      keys.push_back(it->first);  // Извлекаем ключ из пары
    }

    for (const key_type& key : keys) {
      auto it = other.find(key);
      if (it != other.end()) {
        if (insert(it->first).second) {  // Извлекаем ключ из пары
          other.erase(it);
        }
      }
    }
  }

  // Lookup
  iterator find(const key_type& key) { return tree_.find(key); }
  const_iterator find(const key_type& key) const { return tree_.find(key); }

  bool contains(const key_type& key) const { return tree_.contains(key); }

  // insert_many
  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args) {
    s21::vector<std::pair<iterator, bool>> results;
    (results.push_back(insert(std::forward<Args>(args))), ...);
    return results;
  }
};

}  // namespace s21

#endif  // S21_SET_H