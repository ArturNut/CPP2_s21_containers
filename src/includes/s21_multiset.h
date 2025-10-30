#ifndef S21_Multiset_H
#define S21_Multiset_H

#include <limits>

#include "s21_tree.h"

namespace s21 {

template <typename Key>
class MultisetIterator;

template <typename Key>
class MultisetConstIterator;

template <typename Key>
class multiset {
 private:
  friend class MultisetIterator<Key>;
  friend class MultisetConstIterator<Key>;

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = MultisetIterator<Key>;
  using const_iterator = MultisetConstIterator<Key>;
  using size_type = size_t;

 private:
  struct Node {
    Key key;
    Color color;
    Node *parent;
    Node *left;
    Node *right;
    Node *equal;
    explicit Node(Key key_, Color color_ = RED, Node *parent_ = nullptr,
                  Node *left_ = nullptr, Node *right_ = nullptr,
                  Node *equal_ = nullptr)
        : key(key_),
          color(color_),
          parent(parent_),
          left(left_),
          right(right_),
          equal(equal_) {}
  };

  S21Tree<Node, Key> tree;

 public:
  multiset() {}

  multiset(std::initializer_list<value_type> const &items) {
    for (const auto &item : items) {
      insert(item);
    }
  }

  multiset(const multiset &s) {
    for (const auto &i : s) {
      insert(i);
    }
  }

  multiset(multiset &&s) noexcept : tree(std::move(s.tree)) {}

  ~multiset() { clear(); }

  void operator=(multiset &&s) noexcept { tree = std::move(s.tree); }

  bool empty() { return (tree.root) ? false : true; }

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

  const_iterator begin() const {
    if (!tree.root) return end();
    Node *node = tree.root;
    while (node->left) {
      node = node->left;
    }
    return const_iterator(node);
  }

  iterator end() { return iterator(nullptr); }

  const_iterator end() const { return const_iterator(nullptr); }

  void clear() {
    auto it = begin();
    for (auto iter = it; iter != end();) {
      ++it;
      if (iter.node_->equal) {
        if (iter.node_->right) {
          iter.node_->equal->right = iter.node_->right;
          iter.node_->right->parent = iter.node_->equal;
        }
        if (iter.node_->parent) {
          iter.node_->equal->parent = iter.node_->parent;
          iter.node_->parent->left = iter.node_->equal;
        } else {
          iter.node_->equal->parent = nullptr;
        }
        delete iter.node_;
        iter = it;
        continue;
      }
      if (iter.node_->right && iter.node_->parent) {
        iter.node_->parent->left = iter.node_->right;
        iter.node_->right->parent = iter.node_->parent;
      } else if (iter.node_->right) {
        iter.node_->right->parent = nullptr;
      } else {
        iter.node_->parent = nullptr;
      }
      delete iter.node_;
      iter = it;
    }
    tree.root = nullptr;
    tree.size = 0;
  }

  void swap(multiset &other) noexcept {
    Node *tmp = other.tree.root;
    size_t t = other.tree.size;
    other.tree.root = tree.root;
    tree.root = tmp;
    other.tree.size = tree.size;
    tree.size = t;
  }

  void merge(multiset &other) {
    if (this == &other) return;
    for (auto iter = other.begin(); iter != other.end(); ++iter) {
      insert(*iter);
    }
    other.clear();
  }

  void erase(iterator pos) {
    if (pos == end()) return;
    Node *tmp = tree.SearchNode(*pos);
    if (pos.node_ == tmp) {
      if (tmp->equal) {
        tmp->equal->parent = tmp->parent;
        tmp->equal->left = tmp->left;
        tmp->equal->right = tmp->right;
        tmp->equal->color = tmp->color;
        if (pos.node_ == tmp->parent->left) {
          tmp->parent->left = tmp->equal;
        } else {
          tmp->parent->right = tmp->equal;
        }
        if (tmp->left) {
          tmp->left->parent = tmp->equal;
        }
        if (tmp->right) {
          tmp->right->parent = tmp->equal;
        }
        tree.size--;
        delete pos.node_;
      } else {
        tree.DeleteNode(pos.node_);
      }
    } else {
      while (tmp->equal) {
        tmp = tmp->equal;
        if (pos.node_ == tmp) {
          if (tmp->equal) {
            tmp->equal->parent = tmp->parent;
            tmp->parent->equal = tmp->equal;
            tmp = tmp->equal;
          } else {
            tmp->parent->equal = nullptr;
            tmp = tmp->parent;
          }
          delete pos.node_;
          tree.size--;
        }
      }
    }
  }

  iterator insert(const value_type &value) {
    std::pair<Node *, bool> result;
    result = tree.InsertNode(value);
    if (result.second == false) {
      tree.size++;
      if (result.first->equal) {
        Node *tmp = result.first->equal;
        result.first->equal = tree.getDelNode();
        result.first->equal->parent = result.first;
        result.first->equal->equal = tmp;
        tmp->parent = result.first->equal;
      } else {
        result.first->equal = tree.getDelNode();
        result.first->equal->parent = result.first;
      }
    }
    return iterator(result.first);
  }

  iterator find(const Key &key) { return iterator(tree.SearchNode(key)); }

  bool contains(const Key &key) {
    return (tree.SearchNode(key)) ? true : false;
  }

  size_type count(const Key &key) {
    size_type count = 0;
    Node *node = tree.SearchNode(key);
    if (node) {
      ++count;
      while (node->equal) {
        ++count;
        node = node->equal;
      }
    }
    return count;
  }

  std::pair<iterator, iterator> equal_range(const Key &key) {
    Node *start_n = tree.SearchNode(key);
    Node *end_n = nullptr;
    if (start_n) {
      end_n = start_n;
      while (end_n->equal) {
        end_n = end_n->equal;
      }
    }
    return {iterator(start_n), iterator(end_n)};
  }

  iterator lower_bound(const Key &key) {
    if (!tree.root) return iterator(nullptr);
    Node *node = nullptr;
    node = tree.root;
    do {
      if (node->key < key) {
        node = node->right;
      } else {
        break;
      }
    } while (node);
    return iterator(node);
  }

  iterator upper_bound(const Key &key) {
    if (!tree.root) return iterator(nullptr);
    Node *node = nullptr;
    node = tree.root;
    do {
      if (node->key <= key) {
        node = node->right;
      } else {
        break;
      }
    } while (node);
    return iterator(node);
  }

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args) {
    std::vector<std::pair<iterator, bool>> results;
    results.reserve(sizeof...(args));
    (results.emplace_back(this->insert(std::forward<Args>(args)), true), ...);
    return results;
  }
};

template <typename Key>
class MultisetIterator {
 private:
  friend class multiset<Key>;

  using Node_t = typename multiset<Key>::Node *;
  Node_t node_;

  typename multiset<Key>::Node *NextNode(typename multiset<Key>::Node *node) {
    if (!node) return nullptr;
    if (node->equal) {
      node = node->equal;
      return node;
    }
    while (node->parent && node->key == node->parent->key) {
      node = node->parent;
    }
    if (node->right) {
      node = node->right;
      while (node->left) {
        node = node->left;
      }
    } else {
      typename multiset<Key>::Node *tmp = node;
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

  typename multiset<Key>::Node *PrevNode(typename multiset<Key>::Node *node) {
    if (!node) return nullptr;
    if (node->left) {
      node = node->left;
      while (node->right) {
        node = node->right;
      }
    } else {
      typename multiset<Key>::Node *tmp = node;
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

  explicit MultisetIterator(typename multiset<Key>::Node *node = nullptr)
      : node_(node) {}

  reference operator*() const { return node_->key; }

  pointer operator->() const { return &node_->key; }

  MultisetIterator &operator++() {
    node_ = NextNode(node_);
    return *this;
  }

  MultisetIterator operator++(int) {
    MultisetIterator old = *this;
    node_ = NextNode(node_);
    return old;
  }

  MultisetIterator &operator--() {
    node_ = PrevNode(node_);
    return *this;
  }

  MultisetIterator operator--(int) {
    MultisetIterator old = *this;
    node_ = PrevNode(node_);
    return old;
  }

  bool operator==(const MultisetIterator &other) const {
    return node_ == other.node_;
  }
  bool operator!=(const MultisetIterator &other) const {
    return !(node_ == other.node_);
  }
};

template <typename Key>
class MultisetConstIterator {
 private:
  friend class multiset<Key>;

  using Node_t = const typename multiset<Key>::Node *;
  Node_t node_;

  const typename multiset<Key>::Node *NextNode(
      const typename multiset<Key>::Node *node) {
    if (!node) return nullptr;
    if (node->equal) {
      node = node->equal;
      return node;
    }
    while (node->parent && node->key == node->parent->key) {
      node = node->parent;
    }
    if (node->right) {
      node = node->right;
      while (node->left) {
        node = node->left;
      }
    } else {
      const typename multiset<Key>::Node *tmp = node;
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

  const typename multiset<Key>::Node *PrevNode(
      const typename multiset<Key>::Node *node) {
    if (!node) return node;
    if (node->equal) {
      node = node->equal;
      return node;
    }
    while (node->parent && node->key == node->parent->key) {
      node = node->parent;
    }
    if (node->left) {
      node = node->left;
      while (node->right) {
        node = node->right;
      }
    } else {
      const typename multiset<Key>::Node *tmp = node;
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

  explicit MultisetConstIterator(
      const typename multiset<Key>::Node *node = nullptr)
      : node_(node) {}

  reference operator*() const { return node_->key; }

  pointer operator->() const { return &node_->key; }

  MultisetConstIterator &operator++() {
    node_ = NextNode(node_);
    return *this;
  }

  MultisetConstIterator operator++(int) {
    MultisetConstIterator old = *this;
    node_ = NextNode(node_);
    return old;
  }

  MultisetConstIterator &operator--() {
    node_ = PrevNode(node_);
    return *this;
  }

  MultisetConstIterator operator--(int) {
    MultisetConstIterator old = *this;
    node_ = PrevNode(node_);
    return old;
  }

  bool operator==(const MultisetConstIterator &other) const {
    return node_ == other.node_;
  }
  bool operator!=(const MultisetConstIterator &other) const {
    return !(node_ == other.node_);
  }
};
}  // namespace s21
#endif
