#ifndef S21_SET_H
#define S21_SET_H

#include <iostream>
#include <limits>

#include "s21_tree.h"

namespace s21 {

template <typename Key>
class SetIterator;

template <typename Key>
class SetConstIterator;

template <typename Key>
class set {
 private:
  friend class SetIterator<Key>;
  friend class SetConstIterator<Key>;

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = SetIterator<Key>;
  using const_iterator = SetConstIterator<Key>;
  using size_type = size_t;

 private:
  struct Node {
    Key key;
    Color color;
    Node *parent;
    Node *left;
    Node *right;
    explicit Node(Key key_, Color color_ = RED, Node *parent_ = nullptr,
                  Node *left_ = nullptr, Node *right_ = nullptr)
        : key(key_),
          color(color_),
          parent(parent_),
          left(left_),
          right(right_) {}
  };

  S21Tree<Node, Key> tree;

 public:
  set() {}

  set(std::initializer_list<value_type> const &items) : tree(items) {}

  set(const set &s) : tree(s.tree) {}

  set(set &&s) noexcept : tree(std::move(s.tree)) {}

  ~set() {}

  void operator=(set &&s) noexcept { tree = std::move(s.tree); }

  bool empty() { return (tree.root) ? false : true; }

  bool empty() const { return (tree.root) ? false : true; }

  size_type size() { return tree.size; }

  size_type max_size() {
    return std::numeric_limits<size_type>::max() / sizeof(Node);
  }

  iterator begin() {
    if (!tree.root) return end();
    Node *node = tree.root;
    while (node->left) {
      node = node->left;
    }
    return iterator(node);
  }

  const_iterator c_begin() {
    if (!tree.root) return c_end();
    Node *node = tree.root;
    while (node->left) {
      node = node->left;
    }
    return const_iterator(node);
  }

  iterator end() { return iterator(nullptr); }

  const_iterator c_end() { return const_iterator(nullptr); }

  void clear() {
    tree.DeleteTree(tree.root);
    tree.root = nullptr;
    tree.size = 0;
    tree.DeleteDelList();
    tree.deleted = nullptr;
  }

  void swap(set &other) noexcept {
    Node *tmp = other.tree.root;
    size_t t = other.tree.size;
    other.tree.root = tree.root;
    tree.root = tmp;
    other.tree.size = tree.size;
    tree.size = t;
  }

  void merge(set &other) {
    if (this == &other) return;
    for (auto iter = other.begin(); iter != other.end();) {
      if (!tree.SearchNode(*iter)) {
        tree.InsertNode(*iter);
        other.tree.DeleteNode(iter.node_);
        iter = other.begin();
      } else {
        ++iter;
      }
    }
  }

  void erase(iterator pos) {
    if (pos.node_ && pos.node_ == tree.SearchNode(*pos)) {
      tree.DeleteNode(pos.node_);
    }
  }

  std::pair<iterator, bool> insert(const value_type &value) {
    if (!tree.SearchNode(value)) {
      return {iterator((tree.InsertNode(value)).first), true};
    }
    return {iterator(nullptr), false};
  }

  iterator find(const Key &key) { return iterator(tree.SearchNode(key)); }

  bool contains(const Key &key) {
    return (tree.SearchNode(key)) ? true : false;
  }

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args) {
    std::vector<std::pair<iterator, bool>> results;
    results.reserve(sizeof...(args));
    (results.emplace_back(this->insert(std::forward<Args>(args))), ...);
    return results;
  }
};

template <typename Key>
class SetIterator {
 private:
  friend class set<Key>;

  using Node_t = typename set<Key>::Node *;
  Node_t node_;

  typename set<Key>::Node *NextNode(typename set<Key>::Node *node) {
    if (!node) return nullptr;
    if (node->right) {
      node = node->right;
      while (node->left) {
        node = node->left;
      }
    } else {
      typename set<Key>::Node *tmp = node;
      while (tmp->parent && tmp == tmp->parent->right) {
        tmp = tmp->parent;
      }
      if (tmp->parent) {
        tmp = tmp->parent;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

  typename set<Key>::Node *PrevNode(typename set<Key>::Node *node) {
    if (!node) return nullptr;
    if (node->left) {
      node = node->left;
      while (node->right) {
        node = node->right;
      }
    } else {
      typename set<Key>::Node *tmp = node;
      while (tmp->parent && tmp == tmp->parent->left) {
        tmp = tmp->parent;
      }
      if (tmp->parent) {
        tmp = tmp->parent;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using pointer = value_type *;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;

  explicit SetIterator(typename set<Key>::Node *node = nullptr) : node_(node) {}

  reference operator*() const { return node_->key; }

  pointer operator->() const { return &node_->key; }

  SetIterator &operator++() {
    node_ = NextNode(node_);
    return *this;
  }

  SetIterator operator++(int) {
    SetIterator old = *this;
    node_ = NextNode(node_);
    return old;
  }

  SetIterator &operator--() {
    node_ = PrevNode(node_);
    return *this;
  }

  SetIterator operator--(int) {
    SetIterator old = *this;
    node_ = PrevNode(node_);
    return old;
  }

  bool operator==(const SetIterator &other) const {
    return node_ == other.node_;
  }
  bool operator!=(const SetIterator &other) const {
    return !(node_ == other.node_);
  }
};

template <typename Key>
class SetConstIterator {
 private:
  friend class set<Key>;

  using Node_t = const typename set<Key>::Node *;
  Node_t node_;

  const typename set<Key>::Node *NextNode(const typename set<Key>::Node *node) {
    if (!node) return nullptr;
    if (node->right) {
      node = node->right;
      while (node->left) {
        node = node->left;
      }
    } else {
      const typename set<Key>::Node *tmp = node;
      while (tmp->parent && tmp == tmp->parent->right) {
        tmp = tmp->parent;
      }
      if (tmp->parent) {
        tmp = tmp->parent;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

  const typename set<Key>::Node *PrevNode(const typename set<Key>::Node *node) {
    if (!node) return node;
    if (node->left) {
      node = node->left;
      while (node->right) {
        node = node->right;
      }
    } else {
      const typename set<Key>::Node *tmp = node;
      while (tmp->parent && tmp == tmp->parent->left) {
        tmp = tmp->parent;
      }
      if (tmp->parent) {
        tmp = tmp->parent;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

 public:
  using key_type = const Key;
  using value_type = const Key;
  using reference = const value_type &;
  using pointer = const value_type *;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;

  explicit SetConstIterator(const typename set<Key>::Node *node = nullptr)
      : node_(node) {}

  reference operator*() const { return node_->key; }

  pointer operator->() const { return &node_->key; }

  SetConstIterator &operator++() {
    node_ = NextNode(node_);
    return *this;
  }

  SetConstIterator operator++(int) {
    SetConstIterator old = *this;
    node_ = NextNode(node_);
    return old;
  }

  SetConstIterator &operator--() {
    node_ = PrevNode(node_);
    return *this;
  }

  SetConstIterator operator--(int) {
    SetConstIterator old = *this;
    node_ = PrevNode(node_);
    return old;
  }

  bool operator==(const SetConstIterator &other) const {
    return node_ == other.node_;
  }
  bool operator!=(const SetConstIterator &other) const {
    return !(node_ == other.node_);
  }
};
}  // namespace s21
#endif
