#ifndef RB_TREE_H
#define RB_TREE_H

#include <stdexcept>
#include <utility>

namespace s21 {

enum class Color { RED, BLACK };

// Предварительное объявление
template <typename Key, typename Value, typename Compare, typename Allocator>
class RBTree;

// Внутренняя структура узла
template <typename Key, typename Value>
struct RBTreeNode {
  using value_type = std::pair<const Key, Value>;

  value_type data;
  RBTreeNode* left = nullptr;
  RBTreeNode* right = nullptr;
  RBTreeNode* parent = nullptr;
  Color color = Color::RED;

  template <typename... Args>
  RBTreeNode(Args&&... args) : data(std::forward<Args>(args)...) {}

  bool is_left_child() const { return parent && this == parent->left; }
  bool is_right_child() const { return parent && this == parent->right; }
};

// Класс итератора
template <typename Key, typename Value, typename Compare, typename Allocator>
class RBTreeIterator {
 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = std::pair<const Key, Value>;
  using pointer = value_type*;
  using reference = value_type&;
  using difference_type = std::ptrdiff_t;
  using Node = RBTreeNode<Key, Value>;

 private:
  Node* node_;
  const RBTree<Key, Value, Compare, Allocator>* tree_;

  Node* find_min(Node* node) const {
    while (node && node->left) node = node->left;
    return node;
  }

  Node* find_max(Node* node) const {
    while (node && node->right) node = node->right;
    return node;
  }

 public:
  RBTreeIterator() : node_(nullptr), tree_(nullptr) {}
  RBTreeIterator(Node* node, const RBTree<Key, Value, Compare, Allocator>* tree)
      : node_(node), tree_(tree) {}

  reference operator*() const {
    if (!node_) throw std::runtime_error("Dereferencing end iterator");
    return node_->data;
  }

  pointer operator->() const {
    if (!node_) throw std::runtime_error("Dereferencing end iterator");
    return &node_->data;
  }

  RBTreeIterator& operator++() {
    if (!node_) {
      if (tree_) node_ = tree_->get_min_node();
      return *this;
    }

    if (node_->right) {
      node_ = find_min(node_->right);
    } else {
      while (node_->parent && node_->is_right_child()) {
        node_ = node_->parent;
      }
      node_ = node_->parent;
    }
    return *this;
  }

  RBTreeIterator operator++(int) {
    RBTreeIterator temp = *this;
    ++(*this);
    return temp;
  }

  RBTreeIterator& operator--() {
    if (!node_) {
      if (tree_) node_ = tree_->get_max_node();
      return *this;
    }

    if (node_->left) {
      node_ = find_max(node_->left);
    } else {
      while (node_->parent && node_->is_left_child()) {
        node_ = node_->parent;
      }
      node_ = node_->parent;
    }
    return *this;
  }

  RBTreeIterator operator--(int) {
    RBTreeIterator temp = *this;
    --(*this);
    return temp;
  }

  bool operator==(const RBTreeIterator& other) const {
    return node_ == other.node_;
  }

  bool operator!=(const RBTreeIterator& other) const {
    return node_ != other.node_;
  }

  Node* get_node() const { return node_; }
  const RBTree<Key, Value, Compare, Allocator>* get_tree() const {
    return tree_;
  }
};

// Константный итератор
template <typename Key, typename Value, typename Compare, typename Allocator>
class RBTreeConstIterator {
 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = std::pair<const Key, Value>;
  using pointer = const value_type*;
  using reference = const value_type&;
  using difference_type = std::ptrdiff_t;
  using Node = RBTreeNode<Key, Value>;

 private:
  const Node* node_;
  const RBTree<Key, Value, Compare, Allocator>* tree_;

  const Node* find_min(const Node* node) const {
    while (node && node->left) node = node->left;
    return node;
  }

  const Node* find_max(const Node* node) const {
    while (node && node->right) node = node->right;
    return node;
  }

 public:
  RBTreeConstIterator() : node_(nullptr), tree_(nullptr) {}
  RBTreeConstIterator(const Node* node,
                      const RBTree<Key, Value, Compare, Allocator>* tree)
      : node_(node), tree_(tree) {}
  RBTreeConstIterator(
      const RBTreeIterator<Key, Value, Compare, Allocator>& other)
      : node_(other.get_node()), tree_(other.get_tree()) {}

  reference operator*() const {
    if (!node_) throw std::runtime_error("Dereferencing end iterator");
    return node_->data;
  }

  pointer operator->() const {
    if (!node_) throw std::runtime_error("Dereferencing end iterator");
    return &node_->data;
  }

  RBTreeConstIterator& operator++() {
    if (!node_) {
      if (tree_) node_ = tree_->get_min_node();
      return *this;
    }

    if (node_->right) {
      node_ = find_min(node_->right);
    } else {
      while (node_->parent && node_ == node_->parent->right) {
        node_ = node_->parent;
      }
      node_ = node_->parent;
    }
    return *this;
  }

  RBTreeConstIterator operator++(int) {
    RBTreeConstIterator temp = *this;
    ++(*this);
    return temp;
  }

  RBTreeConstIterator& operator--() {
    if (!node_) {
      if (tree_) node_ = tree_->get_max_node();
      return *this;
    }

    if (node_->left) {
      node_ = find_max(node_->left);
    } else {
      while (node_->parent && node_ == node_->parent->left) {
        node_ = node_->parent;
      }
      node_ = node_->parent;
    }
    return *this;
  }

  RBTreeConstIterator operator--(int) {
    RBTreeConstIterator temp = *this;
    --(*this);
    return temp;
  }

  bool operator==(const RBTreeConstIterator& other) const {
    return node_ == other.node_;
  }

  bool operator!=(const RBTreeConstIterator& other) const {
    return node_ != other.node_;
  }
};

// Класс для балансировки
template <typename Node>
class TreeBalancer {
 private:
  static void rotate_left(Node* x, Node*& root) {
    Node* y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->parent = x->parent;

    if (!x->parent) {
      root = y;
    } else if (x->is_left_child()) {
      x->parent->left = y;
    } else {
      x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
  }

  static void rotate_right(Node* x, Node*& root) {
    Node* y = x->left;
    x->left = y->right;
    if (y->right) y->right->parent = x;
    y->parent = x->parent;

    if (!x->parent) {
      root = y;
    } else if (x->is_right_child()) {
      x->parent->right = y;
    } else {
      x->parent->left = y;
    }

    y->right = x;
    x->parent = y;
  }

  static Node* get_uncle(Node* node) {
    if (!node || !node->parent || !node->parent->parent) return nullptr;

    if (node->parent->is_left_child()) {
      return node->parent->parent->right;
    } else {
      return node->parent->parent->left;
    }
  }

 public:
  static void fix_insert(Node* node, Node*& root) {
    while (node != root && node->parent->color == Color::RED) {
      Node* uncle = get_uncle(node);

      if (uncle && uncle->color == Color::RED) {
        // Case 1: Uncle is red
        node->parent->color = Color::BLACK;
        uncle->color = Color::BLACK;
        node->parent->parent->color = Color::RED;
        node = node->parent->parent;
      } else {
        // Case 2 & 3: Uncle is black
        if (node->parent->is_left_child()) {
          if (node->is_right_child()) {
            node = node->parent;
            rotate_left(node, root);
          }
          node->parent->color = Color::BLACK;
          node->parent->parent->color = Color::RED;
          rotate_right(node->parent->parent, root);
        } else {
          if (node->is_left_child()) {
            node = node->parent;
            rotate_right(node, root);
          }
          node->parent->color = Color::BLACK;
          node->parent->parent->color = Color::RED;
          rotate_left(node->parent->parent, root);
        }
      }
    }
    root->color = Color::BLACK;
  }
};

// Основной класс дерева
template <typename Key, typename Value, typename Compare = std::less<Key>,
          typename Allocator = std::allocator<std::pair<const Key, Value>>>
class RBTree {
 public:
  using value_type = std::pair<const Key, Value>;
  using allocator_type = Allocator;
  using iterator = RBTreeIterator<Key, Value, Compare, Allocator>;
  using const_iterator = RBTreeConstIterator<Key, Value, Compare, Allocator>;
  using size_type = size_t;

 private:
  using Node = RBTreeNode<Key, Value>;

  // Аллокатор для узлов (rebind)
  using node_allocator = typename std::allocator_traits<
      allocator_type>::template rebind_alloc<Node>;
  using node_alloc_traits = std::allocator_traits<node_allocator>;

  Node* root_ = nullptr;
  size_type size_ = 0;
  Compare compare_;
  [[no_unique_address]] node_allocator node_alloc_;

  // Вспомогательные методы для работы с аллокатором
  Node* allocate_node() { return node_alloc_traits::allocate(node_alloc_, 1); }

  template <typename... Args>
  Node* create_node(Args&&... args) {
    Node* node = allocate_node();
    try {
      node_alloc_traits::construct(node_alloc_, node,
                                   std::forward<Args>(args)...);
    } catch (...) {
      node_alloc_traits::deallocate(node_alloc_, node, 1);
      throw;
    }
    return node;
  }

  void destroy_node(Node* node) {
    if (node) {
      node_alloc_traits::destroy(node_alloc_, node);
      node_alloc_traits::deallocate(node_alloc_, node, 1);
    }
  }

  void clear_subtree(Node* node) {
    if (!node) return;
    clear_subtree(node->left);
    clear_subtree(node->right);
    destroy_node(node);
  }

  Node* copy_subtree(Node* node, Node* parent = nullptr) {
    if (!node) return nullptr;

    Node* new_node = create_node(node->data);
    new_node->color = node->color;
    new_node->parent = parent;

    try {
      new_node->left = copy_subtree(node->left, new_node);
      new_node->right = copy_subtree(node->right, new_node);
    } catch (...) {
      clear_subtree(new_node);
      throw;
    }

    return new_node;
  }

  Node* insert_node(Node* node, Node* parent, const value_type& value,
                    bool unique) {
    if (!node) {
      Node* new_node = create_node(value);
      new_node->parent = parent;
      return new_node;
    }

    if (compare_(value.first, node->data.first)) {
      node->left = insert_node(node->left, node, value, unique);
    } else if (compare_(node->data.first, value.first)) {
      node->right = insert_node(node->right, node, value, unique);
    } else {
      if (unique) return node;
      node->right = insert_node(node->right, node, value, unique);
    }
    return node;
  }

  Node* find_node(Node* node, const Key& key) const {
    while (node) {
      if (compare_(key, node->data.first)) {
        node = node->left;
      } else if (compare_(node->data.first, key)) {
        node = node->right;
      } else {
        return node;
      }
    }
    return nullptr;
  }

 public:
  // Публичные методы доступа для итераторов
  Node* get_min_node() const {
    Node* node = root_;
    while (node && node->left) node = node->left;
    return node;
  }

  Node* get_max_node() const {
    Node* node = root_;
    while (node && node->right) node = node->right;
    return node;
  }

 private:
  // Приватные вспомогательные методы
  Node* min_node(Node* node) const {
    while (node && node->left) node = node->left;
    return node;
  }

  Node* max_node(Node* node) const {
    while (node && node->right) node = node->right;
    return node;
  }

  Node* lower_bound_node(Node* node, const Key& key) const {
    Node* result = nullptr;
    while (node) {
      if (!compare_(node->data.first, key)) {
        result = node;
        node = node->left;
      } else {
        node = node->right;
      }
    }
    return result;
  }

  Node* upper_bound_node(Node* node, const Key& key) const {
    Node* result = nullptr;
    while (node) {
      if (compare_(key, node->data.first)) {
        result = node;
        node = node->left;
      } else {
        node = node->right;
      }
    }
    return result;
  }

  // Упрощенное удаление
  void erase_node(Node* z) {
    if (!z) return;

    // Случай 1: листовой узел или с одним ребенком
    if (!z->left || !z->right) {
      Node* child = z->left ? z->left : z->right;

      // Заменяем z на его ребенка
      if (!z->parent) {
        root_ = child;
      } else if (z == z->parent->left) {
        z->parent->left = child;
      } else {
        z->parent->right = child;
      }

      if (child) {
        child->parent = z->parent;
      }

      destroy_node(z);
    }
    // Случай 2: два ребенка
    else {
      // Находим преемника (минимальный в правом поддереве)
      Node* successor = z->right;
      while (successor->left) {
        successor = successor->left;
      }

      // В учебных целях: меняем данные между z и successor
      // Создаем новый узел с данными successor
      Node* new_node = create_node(successor->data);
      new_node->color = z->color;
      new_node->parent = z->parent;
      new_node->left = z->left;
      new_node->right = z->right;

      if (new_node->left) new_node->left->parent = new_node;
      if (new_node->right) new_node->right->parent = new_node;

      // Заменяем z на new_node
      if (!z->parent) {
        root_ = new_node;
      } else if (z == z->parent->left) {
        z->parent->left = new_node;
      } else {
        z->parent->right = new_node;
      }

      // Удаляем старый узел z
      destroy_node(z);

      // Рекурсивно удаляем successor из его исходной позиции
      // (теперь там пусто или у successor только правый ребенок)
      erase_node(successor);
    }
  }

 public:
  // Конструкторы
  RBTree() = default;

  explicit RBTree(const Compare& comp,
                  const allocator_type& alloc = allocator_type())
      : compare_(comp), node_alloc_(alloc) {}

  explicit RBTree(const allocator_type& alloc) : node_alloc_(alloc) {}

  RBTree(const RBTree& other)
      : compare_(other.compare_),
        node_alloc_(node_alloc_traits::select_on_container_copy_construction(
            other.node_alloc_)) {
    root_ = copy_subtree(other.root_);
    size_ = other.size_;
  }

  RBTree(RBTree&& other) noexcept
      : root_(other.root_),
        size_(other.size_),
        compare_(std::move(other.compare_)),
        node_alloc_(std::move(other.node_alloc_)) {
    other.root_ = nullptr;
    other.size_ = 0;
  }

  // Конструктор с аллокатором для перемещения
  RBTree(RBTree&& other, const allocator_type& alloc) noexcept
      : root_(other.root_),
        size_(other.size_),
        compare_(std::move(other.compare_)),
        node_alloc_(alloc) {
    other.root_ = nullptr;
    other.size_ = 0;
  }

  RBTree& operator=(const RBTree& other) {
    if (this != &other) {
      RBTree temp(other);
      swap(temp);
    }
    return *this;
  }

  RBTree& operator=(RBTree&& other) noexcept {
    if (this != &other) {
      clear();

      // Проверяем совместимость аллокаторов
      if (node_alloc_traits::propagate_on_container_move_assignment::value ||
          node_alloc_ == other.node_alloc_) {
        clear();
        root_ = other.root_;
        size_ = other.size_;
        compare_ = std::move(other.compare_);
        if (node_alloc_traits::propagate_on_container_move_assignment::value) {
          node_alloc_ = std::move(other.node_alloc_);
        }
        other.root_ = nullptr;
        other.size_ = 0;
      } else {
        // Аллокаторы разные, нужно копировать элементы
        *this = other;
      }
    }
    return *this;
  }

  ~RBTree() { clear(); }

  // Основные методы
  std::pair<iterator, bool> insert_unique(const value_type& value) {
    Node* found = find_node(root_, value.first);
    if (found) return {iterator(found, this), false};

    root_ = insert_node(root_, nullptr, value, true);
    Node* inserted = find_node(root_, value.first);
    if (inserted) {
      TreeBalancer<Node>::fix_insert(inserted, root_);
      ++size_;
      return {iterator(inserted, this), true};
    }
    return {end(), false};
  }

  std::pair<iterator, bool> insert_non_unique(const value_type& value) {
    root_ = insert_node(root_, nullptr, value, false);
    Node* inserted = find_node(root_, value.first);
    if (inserted) {
      TreeBalancer<Node>::fix_insert(inserted, root_);
      ++size_;
      return {iterator(inserted, this), true};
    }
    return {end(), false};
  }

  template <typename... Args>
  std::pair<iterator, bool> emplace_unique(Args&&... args) {
    value_type value(std::forward<Args>(args)...);
    return insert_unique(value);
  }

  template <typename... Args>
  std::pair<iterator, bool> emplace_non_unique(Args&&... args) {
    value_type value(std::forward<Args>(args)...);
    return insert_non_unique(value);
  }

  iterator find(const Key& key) {
    return iterator(find_node(root_, key), this);
  }

  const_iterator find(const Key& key) const {
    return const_iterator(find_node(root_, key), this);
  }

  bool contains(const Key& key) const {
    return find_node(root_, key) != nullptr;
  }

  void erase(iterator pos) {
    if (pos.get_tree() != this) {
      throw std::runtime_error("Iterator does not belong to this tree");
    }

    Node* node = pos.get_node();
    if (node) {
      erase_node(node);
      --size_;
    }
  }

  iterator begin() { return iterator(min_node(root_), this); }

  const_iterator begin() const { return const_iterator(min_node(root_), this); }

  const_iterator cbegin() const {
    return const_iterator(min_node(root_), this);
  }

  iterator end() { return iterator(nullptr, this); }

  const_iterator end() const { return const_iterator(nullptr, this); }

  const_iterator cend() const { return const_iterator(nullptr, this); }

  iterator lower_bound(const Key& key) {
    return iterator(lower_bound_node(root_, key), this);
  }

  const_iterator lower_bound(const Key& key) const {
    return const_iterator(lower_bound_node(root_, key), this);
  }

  iterator upper_bound(const Key& key) {
    return iterator(upper_bound_node(root_, key), this);
  }

  const_iterator upper_bound(const Key& key) const {
    return const_iterator(upper_bound_node(root_, key), this);
  }

  size_type size() const { return size_; }
  bool empty() const { return size_ == 0; }

  size_type max_size() const noexcept {
    return node_alloc_traits::max_size(node_alloc_);
  }

  void clear() {
    clear_subtree(root_);
    root_ = nullptr;
    size_ = 0;
  }

  void swap(RBTree& other) noexcept {
    using std::swap;
    swap(root_, other.root_);
    swap(size_, other.size_);
    swap(compare_, other.compare_);

    if (node_alloc_traits::propagate_on_container_swap::value ||
        node_alloc_traits::is_always_equal::value) {
      swap(node_alloc_, other.node_alloc_);
    }
  }

  Compare get_compare() const { return compare_; }

  allocator_type get_allocator() const noexcept {
    return allocator_type(node_alloc_);
  }

  // Доступ к корню (для итераторов)
  Node* get_root() const { return root_; }
};

}  // namespace s21

#endif  // RB_TREE_H