#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include <initializer_list>
#include <stdexcept>

namespace s21 {

// Основная реализация для N > 0
template <typename T, std::size_t N>
class array {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = std::size_t;

 private:
  value_type data_[N];

 public:
  array() {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = value_type{};
    }
  }

  array(std::initializer_list<value_type> const &items) {
    if (items.size() > N) {
      throw std::out_of_range("array: too many initializers");
    }

    // Заполняем нулями
    for (size_type i = 0; i < N; ++i) {
      data_[i] = value_type{};
    }

    // Копируем элементы
    size_type i = 0;
    for (const auto &item : items) {
      data_[i++] = item;
    }
  }

  array(const array &other) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = other.data_[i];
    }
  }

  array(array &&other) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = std::move(other.data_[i]);
    }
  }

  ~array() = default;

  array &operator=(const array &other) {
    if (this != &other) {
      for (size_type i = 0; i < N; ++i) {
        data_[i] = other.data_[i];
      }
    }
    return *this;
  }

  array &operator=(array &&other) {
    if (this != &other) {
      for (size_type i = 0; i < N; ++i) {
        data_[i] = std::move(other.data_[i]);
      }
    }
    return *this;
  }

  // Доступ к элементам
  reference at(size_type pos) {
    if (pos >= N) {
      throw std::out_of_range("array::at");
    }
    return data_[pos];
  }

  const_reference at(size_type pos) const {
    if (pos >= N) {
      throw std::out_of_range("array::at");
    }
    return data_[pos];
  }

  reference operator[](size_type pos) { return data_[pos]; }
  const_reference operator[](size_type pos) const { return data_[pos]; }

  reference front() { return data_[0]; }
  const_reference front() const { return data_[0]; }

  reference back() { return data_[N - 1]; }
  const_reference back() const { return data_[N - 1]; }

  iterator data() noexcept { return data_; }
  const_iterator data() const noexcept { return data_; }

  // Итераторы
  iterator begin() noexcept { return data(); }
  iterator end() noexcept { return data() + N; }

  const_iterator begin() const noexcept { return data(); }
  const_iterator end() const noexcept { return data() + N; }

  // наполнение
  bool empty() const noexcept { return false; }  // N > 0, значит не пустой
  size_type size() const noexcept { return N; }
  size_type max_size() const noexcept { return N; }

  // Модификаторы
  void swap(array &other) {
    for (size_type i = 0; i < N; ++i) {
      std::swap(data_[i], other.data_[i]);
    }
  }

  void fill(const_reference value) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = value;
    }
  }
};

// Специализация для N = 0
template <typename T>
class array<T, 0> {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = std::size_t;

  array() = default;

  array(std::initializer_list<value_type> const &items) {
    // Игнорируем items, т.к. массив нулевого размера
    (void)items;  // чтобы избежать предупреждения о неиспользуемом параметре
  }

  array(const array &) = default;
  array(array &&) = default;

  array &operator=(const array &) = default;
  array &operator=(array &&) = default;

  ~array() = default;

  // Доступ к элементам
  reference at(size_type pos) {
    (void)pos;  // чтобы избежать предупреждения
    throw std::out_of_range("array::at");
  }

  const_reference at(size_type pos) const {
    (void)pos;
    throw std::out_of_range("array::at");
  }

  reference operator[](size_type pos) {
    (void)pos;
    throw std::out_of_range("array::operator[]");
  }

  const_reference operator[](size_type pos) const {
    (void)pos;
    throw std::out_of_range("array::operator[]");
  }

  reference front() { throw std::out_of_range("array::front"); }

  const_reference front() const { throw std::out_of_range("array::front"); }

  reference back() { throw std::out_of_range("array::back"); }

  const_reference back() const { throw std::out_of_range("array::back"); }

  iterator data() noexcept { return nullptr; }
  const_iterator data() const noexcept { return nullptr; }

  // Итераторы
  iterator begin() noexcept { return nullptr; }
  iterator end() noexcept { return nullptr; }

  const_iterator begin() const noexcept { return nullptr; }
  const_iterator end() const noexcept { return nullptr; }

  // наполнение
  bool empty() const noexcept { return true; }
  size_type size() const noexcept { return 0; }
  size_type max_size() const noexcept { return 0; }

  // Модификаторы
  void swap(array &) noexcept {
    // Ничего не делаем, т.к. оба массива пустые
  }

  void fill(const_reference) noexcept {
    // Ничего не делаем, т.к. нечего заполнять
  }
};

}  // namespace s21

#endif  // S21_ARRAY_H