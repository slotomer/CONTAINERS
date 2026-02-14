#ifndef S21_MAP_H
#define S21_MAP_H

#include <initializer_list>
#include <stdexcept>

#include "binary_tree.h"
#include "s21_vector.h"

namespace s21 {

template <typename Key, typename T>
class map {
 private:
  RBTree<Key, T> tree_;

 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = typename RBTree<Key, T>::iterator;
  using const_iterator = typename RBTree<Key, T>::const_iterator;
  using size_type = size_t;

  // Конструкторы
  map() = default;

  map(std::initializer_list<value_type> items) {
    for (const auto& item : items) insert(item);
  }

  map(const map& other) : tree_(other.tree_) {}

  map(map&& other) noexcept : tree_(std::move(other.tree_)) {}

  ~map() = default;

  // Операторы присваивания
  map& operator=(const map& other) {
    tree_ = other.tree_;
    return *this;
  }

  map& operator=(map&& other) noexcept {
    tree_ = std::move(other.tree_);
    return *this;
  }

  // Element access
  T& at(const Key& key) {
    auto it = tree_.find(key);
    if (it == end()) throw std::out_of_range("map::at");
    return it->second;
  }

  const T& at(const Key& key) const {
    auto it = tree_.find(key);
    if (it == end()) throw std::out_of_range("map::at");
    return it->second;
  }

  T& operator[](const Key& key) {
    auto result = tree_.insert_unique({key, T{}});
    return result.first->second;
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
    return tree_.insert_unique(value);
  }

  std::pair<iterator, bool> insert(const Key& key, const T& obj) {
    return insert({key, obj});
  }

  std::pair<iterator, bool> insert_or_assign(const Key& key, const T& obj) {
    auto it = tree_.find(key);
    if (it != end()) {
      it->second = obj;
      return {it, false};
    }
    return insert({key, obj});
  }

  void erase(iterator pos) { tree_.erase(pos); }

  void swap(map& other) noexcept { tree_.swap(other.tree_); }

  void merge(map& other) {
    if (this == &other) return;

    s21::vector<key_type> keys;
    for (auto it = other.begin(); it != other.end(); ++it) {
      keys.push_back(it->first);
    }

    for (const key_type& key : keys) {
      auto it = other.find(key);
      if (it != other.end()) {
        if (insert(*it).second) {
          other.erase(it);
        }
      }
    }
  }

  // Lookup
  iterator find(const Key& key) { return tree_.find(key); }
  const_iterator find(const Key& key) const { return tree_.find(key); }

  bool contains(const Key& key) const { return tree_.contains(key); }

  // insert_many
  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args) {
    s21::vector<std::pair<iterator, bool>> results;
    (results.push_back(insert(std::forward<Args>(args))), ...);
    return results;
  }
};

}  // namespace s21

#endif  // S21_MAP_H