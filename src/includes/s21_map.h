#ifndef S21_MAP_H
#define S21_MAP_H

#include <initializer_list>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

namespace s21 {

enum Color { RED, BLACK };

template <typename K, typename V>
class MapIterator;

template <typename K, typename V>
class MapConstIterator;

template <typename Key, typename T>
class map {
 private:
  friend class MapIterator<Key, T>;
  friend class MapConstIterator<Key, T>;

 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = MapIterator<Key, T>;
  using const_iterator = MapConstIterator<Key, T>;
  using size_type = size_t;

 private:
  struct Node {
    value_type value_;
    Color color_;
    Node *parent_;
    Node *left_;
    Node *right_;

    explicit Node(value_type value, Color color = RED, Node *parent = nullptr,
                  Node *left = nullptr, Node *right = nullptr)
        : value_(value),
          color_(color),
          parent_(parent),
          left_(left),
          right_(right) {}
  };

  Node *root;
  size_t size_;

  void FixInsertion(Node *node) {
    while (node->parent_->color_ == RED) {
      if (node->parent_ == node->parent_->parent_->left_) {
        if (node->parent_->parent_->right_ &&
            node->parent_->parent_->right_->color_ == RED) {
          node->parent_->color_ = BLACK;
          node->parent_->parent_->right_->color_ = BLACK;
          node->parent_->parent_->color_ = RED;
          node = node->parent_->parent_;
        } else {
          if (node == node->parent_->right_) {
            node = node->parent_;
            RotateLeft(node);
          }
          node->parent_->color_ = BLACK;
          node->parent_->parent_->color_ = RED;
          RotateRight(node->parent_->parent_);
        }
      } else {
        if (node->parent_->parent_->left_ &&
            node->parent_->parent_->left_->color_ == RED) {
          node->parent_->color_ = BLACK;
          node->parent_->parent_->left_->color_ = BLACK;
          node->parent_->parent_->color_ = RED;
          node = node->parent_->parent_;
        } else {
          if (node == node->parent_->left_) {
            node = node->parent_;
            RotateRight(node);
          }
          node->parent_->color_ = BLACK;
          node->parent_->parent_->color_ = RED;
          RotateLeft(node->parent_->parent_);
        }
      }
      if (node == root) {
        break;
      }
    }
    root->color_ = BLACK;
  }

  void DeleteNode(Node *del, bool move) {
    Node *fix = nullptr;
    if (!del) return;
    size_--;
    if (del->right_ == nullptr && del->left_ == nullptr) {
      if (root == del) {
        if (!move) delete root;
        root = nullptr;
        return;
      }
      if (del->parent_->left_ == del) {
        del->parent_->left_ = nullptr;
      } else {
        del->parent_->right_ = nullptr;
      }
      fix = del->parent_;
    } else if ((del->right_ && !del->left_) || (del->left_ && !del->right_)) {
      if (del == root) {
        root = (del->right_) ? del->right_ : del->left_;
        if (!move) delete del;
        root->color_ = BLACK;
        root->parent_ = nullptr;
        return;
      }
      if (del->parent_->left_ && del->parent_->left_ == del) {
        del->parent_->left_ = (del->right_) ? del->right_ : del->left_;
      } else {
        del->parent_->right_ = (del->right_) ? del->right_ : del->left_;
      }
      if (del->right_) {
        del->right_->parent_ = del->parent_;
      } else {
        del->left_->parent_ = del->parent_;
      }
      fix = (del->right_) ? del->right_ : del->left_;
    } else {
      Node *tmp = del->right_;
      while (tmp != nullptr) {
        fix = tmp;
        tmp = tmp->left_;
      }
      tmp = (fix->right_)
                ? fix->right_
                : ((del->right_ == fix || del->left_ == fix) ? fix
                                                             : fix->parent_);
      if (fix->right_) {
        fix->right_->parent_ = fix->parent_;
        if (fix->parent_->right_ == fix) {
          fix->parent_->right_ = fix->right_;
        } else {
          fix->parent_->left_ = fix->right_;
        }
      } else {
        if (fix->parent_->right_ == fix) {
          fix->parent_->right_ = nullptr;
        } else {
          fix->parent_->left_ = nullptr;
        }
      }
      fix->parent_ = del->parent_;
      fix->left_ = (del->left_ != fix) ? del->left_ : nullptr;
      fix->right_ = (del->right_ != fix) ? del->right_ : nullptr;
      if (del->right_ && del->right_ != fix) {
        del->right_->parent_ = fix;
      }
      if (del->left_ && del->left_ != fix) {
        del->left_->parent_ = fix;
      }
      if (del == root) {
        root = fix;
        fix->parent_ = nullptr;
        fix->color_ = BLACK;
        FixDeleting(tmp);
        if (!move) delete del;
        return;
      }
      if (del->parent_->right_ == del) {
        del->parent_->right_ = fix;
      } else {
        del->parent_->left_ = fix;
      }
      fix = tmp;
      tmp = nullptr;
    }
    if (del->color_ == BLACK) {
      FixDeleting(fix);
    }
    if (!move) delete del;
  }

  void FixDeleting(Node *node) {
    while (node != root && node->color_ == BLACK) {
      if (node->parent_->left_ && node == node->parent_->left_) {
        if (node->parent_->right_ && node->parent_->right_->color_ == RED) {
          node->parent_->right_->color_ = BLACK;
          node->parent_->color_ = RED;
          RotateLeft(node->parent_);
        }
        if (node->parent_->right_ &&
            GetColor(node->parent_->right_->left_) == BLACK &&
            GetColor(node->parent_->right_->right_) == BLACK) {
          node->parent_->right_->color_ = RED;
          node = node->parent_;
        } else {
          if (node->parent_->right_ && node->parent_->right_->left_ &&
              node->parent_->right_->right_ &&
              GetColor(node->parent_->right_->right_) == BLACK) {
            node->parent_->right_->left_->color_ = BLACK;
            node->parent_->right_->color_ = RED;
            RotateRight(node->parent_->right_);
          }
          if (node->parent_->right_) {
            node->parent_->right_->color_ = node->parent_->color_;
          }
          node->parent_->color_ = BLACK;
          if (node->parent_->right_ && node->parent_->right_->right_)
            node->parent_->right_->right_->color_ = BLACK;
          RotateLeft(node->parent_);
          node = root;
        }
      } else {
        if (node->parent_->left_ && node->parent_->left_->color_ == RED) {
          node->parent_->left_->color_ = BLACK;
          node->parent_->color_ = RED;
          RotateRight(node->parent_);
        }
        if (node->parent_->left_ &&
            GetColor(node->parent_->left_->left_) == BLACK &&
            GetColor(node->parent_->left_->right_) == BLACK) {
          node->parent_->left_->color_ = RED;
          node = node->parent_;
        } else {
          if (node->parent_->left_ &&
              GetColor(node->parent_->left_->left_) == BLACK &&
              node->parent_->left_->right_ && node->parent_->left_) {
            node->parent_->left_->right_->color_ = BLACK;
            node->parent_->left_->color_ = RED;
            RotateLeft(node->parent_->left_);
          }
          if (node->parent_->left_) {
            node->parent_->left_->color_ = node->parent_->color_;
          }
          node->parent_->color_ = BLACK;
          if (node->parent_->left_ && node->parent_->left_->left_)
            node->parent_->left_->left_->color_ = BLACK;
          RotateRight(node->parent_);
          node = root;
        }
      }
      root->color_ = BLACK;
    }
  }

  void RotateLeft(Node *x) {
    if (x->right_) {
      Node *y = x->right_;
      x->right_ = y->left_;
      if (y->left_) y->left_->parent_ = x;
      y->parent_ = x->parent_;
      if (x->parent_ == nullptr) {
        root = y;
      } else if (x == x->parent_->left_) {
        x->parent_->left_ = y;
      } else {
        x->parent_->right_ = y;
      }
      y->left_ = x;
      x->parent_ = y;
    }
  }

  void RotateRight(Node *y) {
    if (y->left_) {
      Node *x = y->left_;
      y->left_ = x->right_;
      if (x->right_) x->right_->parent_ = y;
      x->parent_ = y->parent_;
      if (y->parent_ == nullptr) {
        root = x;
      } else if (y == y->parent_->right_) {
        y->parent_->right_ = x;
      } else {
        y->parent_->left_ = x;
      }
      x->right_ = y;
      y->parent_ = x;
    }
  }

  Node *SearchNode(Key key) {
    if (empty()) return nullptr;
    Node *temp_ptr = root;
    Node *node_ptr = nullptr;
    do {
      if (key < temp_ptr->value_.first) {
        temp_ptr = temp_ptr->left_;
      } else if (key > temp_ptr->value_.first) {
        temp_ptr = temp_ptr->right_;
      } else {
        node_ptr = temp_ptr;
        temp_ptr = nullptr;
      }
    } while (temp_ptr);
    return node_ptr;
  }

  Node *CopyTree(Node *node) {
    if (!node) {
      return nullptr;
    }
    Node *new_node = new Node(node->value_, node->color_);
    new_node->left_ = CopyTree(node->left_);
    if (new_node->left_) {
      new_node->left_->parent_ = new_node;
    }
    new_node->right_ = CopyTree(node->right_);
    if (new_node->right_) {
      new_node->right_->parent_ = new_node;
    }
    return new_node;
  }

  void DeleteTree(Node *node) {
    if (node) {
      DeleteTree(node->left_);
      DeleteTree(node->right_);
      delete node;
    }
  }

  Color GetColor(Node *node) {
    return (node == nullptr) ? BLACK : node->color_;
  }

 public:
  map() : root(nullptr), size_(0) {}

  map(std::initializer_list<value_type> const &items)
      : root(nullptr), size_(0) {
    for (const auto &item : items) {
      insert(item.first, item.second);
    }
  }

  map(map &other) : root(nullptr), size_(other.size_) {
    if (other.empty()) return;
    root = CopyTree(other.root);
  }

  map(map &&other) noexcept : root(other.root), size_(other.size_) {
    other.root = nullptr;
    other.size_ = 0;
  }

  ~map() { DeleteTree(root); }

  map &operator=(map &&m) noexcept {
    if (this == &m) {
      return *this;
    }
    if (root) {
      DeleteTree(root);
      root = nullptr;
      size_ = 0;
    }
    root = m.root;
    size_ = m.size_;
    m.root = nullptr;
    m.size_ = 0;
    return *this;
  }

  void clear() {
    DeleteTree(root);
    root = nullptr;
    size_ = 0;
  }

  std::pair<iterator, bool> insert_or_assign(const Key &key, const T &obj) {
    Node *new_node = new Node({key, obj});
    if (root == nullptr) {
      root = new_node;
      root->color_ = BLACK;
      root->parent_ = nullptr;
    } else {
      Node *temp_node = root;
      Node *temp_prev_node = nullptr;
      int path = -1;
      while (temp_node) {
        temp_prev_node = temp_node;
        if (new_node->value_.first < temp_node->value_.first) {
          temp_node = temp_node->left_;
          path = 0;
        } else if (new_node->value_.first > temp_node->value_.first) {
          temp_node = temp_node->right_;
          path = 1;
        } else {
          temp_node->value_.second = new_node->value_.second;
          delete new_node;
          new_node = nullptr;
          return {iterator(temp_node), false};
        }
      }
      temp_node = new_node;
      temp_node->parent_ = temp_prev_node;
      temp_node->color_ = RED;
      if (path == 0) {
        temp_prev_node->left_ = temp_node;
      } else if (path == 1) {
        temp_prev_node->right_ = temp_node;
      }
      FixInsertion(temp_node);
    }
    size_++;
    return {iterator(new_node), true};
  }

  std::pair<iterator, bool> insert(const Key &key, const T &obj) {
    Node *new_node = SearchNode(key);
    if (new_node) {
      return {iterator(new_node), false};
    }
    return insert_or_assign(key, obj);
  }

  std::pair<iterator, bool> insert(const value_type &value) {
    return insert(value.first, value.second);
  }

  void erase(iterator pos) {
    if (pos.node_ && pos.node_ == SearchNode(pos->first)) {
      DeleteNode(pos.node_, false);
    }
  }

  void swap(map &other) noexcept {
    Node *tmp = other.root;
    size_t t = other.size_;
    other.root = root;
    root = tmp;
    other.size_ = size_;
    size_ = t;
  }

  void DeleteMove(Node *node) {
    if (node && node == SearchNode(node->value_.first)) {
      DeleteNode(node, true);
    }
  }

  Node *InsertMove(Node *node) {
    if (!root) {
      root = node;
      return nullptr;
    }
    Node *new_node = root;
    Node *prev_node = new_node;
    int left_or_right = 0;
    while (new_node) {
      prev_node = new_node;
      if (node->value_.first < new_node->value_.first) {
        new_node = new_node->left_;
        left_or_right = -1;
      } else {
        new_node = new_node->right_;
        left_or_right = 1;
      }
    }
    if (left_or_right < 0) {
      prev_node->left_ = node;
    } else {
      prev_node->right_ = node;
    }
    return prev_node;
  }

  void FixMove(Node *prev_node, Node *new_node) {
    if (new_node == root) {
      root->color_ = BLACK;
      root->parent_ = nullptr;
      root->left_ = nullptr;
      root->right_ = nullptr;
      size_++;
      return;
    }
    new_node->parent_ = prev_node;
    new_node->left_ = nullptr;
    new_node->right_ = nullptr;
    new_node->color_ = RED;
    size_++;
    FixInsertion(new_node);
  }

  void merge(map &other) {
    if (this == &other) return;
    for (auto iter = other.begin(); iter != other.end();) {
      if (!SearchNode(iter->first)) {
        Node *tmp = InsertMove(iter.node_);
        other.DeleteMove(iter.node_);
        FixMove(tmp, iter.node_);
        iter = other.begin();
      } else {
        ++iter;
      }
    }
  }

  T &at(const Key &key) {
    Node *node = SearchNode(key);
    if (!node) {
      throw std::out_of_range("Key not found");
    }
    return node->value_.second;
  }

  T &operator[](const Key &key) {
    auto iter = insert(key, {});
    return iter.first->second;
  }

  iterator begin() {
    if (!root) return end();
    Node *node = root;
    while (node->left_) {
      node = node->left_;
    }
    return iterator(node);
  }

  const_iterator c_begin() {
    if (!root) return c_end();
    Node *node = root;
    while (node->left_) {
      node = node->left_;
    }
    return const_iterator(node);
  }

  iterator end() { return iterator(nullptr); }

  const_iterator c_end() { return const_iterator(nullptr); }

  bool empty() { return (root) ? false : true; }

  size_type size() { return size_; }

  size_type max_size() {
    return std::numeric_limits<size_type>::max() / sizeof(Node);
  }

  bool contains(const Key &key) { return (SearchNode(key)) ? true : false; }

  iterator find(Key key) {
    Node *node = SearchNode(key);
    return iterator(node);
  }

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args) {
    std::vector<std::pair<iterator, bool>> results;
    results.reserve(sizeof...(args));
    (results.emplace_back(this->insert(std::forward<Args>(args))), ...);
    return results;
  }
};

template <typename Key, typename T>
class MapIterator {
 private:
  friend class map<Key, T>;
  using node_ptr_t = typename map<Key, T>::Node *;

  node_ptr_t node_;

  typename map<Key, T>::Node *NextNode(typename map<Key, T>::Node *node) {
    if (!node) return nullptr;
    if (node->right_) {
      node = node->right_;
      while (node->left_) {
        node = node->left_;
      }
    } else {
      typename map<Key, T>::Node *tmp = node;
      while (tmp->parent_ && tmp == tmp->parent_->right_) {
        tmp = tmp->parent_;
      }
      if (tmp->parent_) {
        tmp = tmp->parent_;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

  node_ptr_t PrevNode(node_ptr_t node) {
    if (!node) return node;
    if (node->left_) {
      node = node->left_;
      while (node->right_) {
        node = node->right_;
      }
    } else {
      node_ptr_t tmp = node;
      while (tmp->parent_ && tmp == tmp->parent_->left_) {
        tmp = tmp->parent_;
      }
      if (tmp->parent_) {
        tmp = tmp->parent_;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

 public:
  using value_type = std::pair<const Key, T>;
  using reference = value_type &;
  using pointer = value_type *;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;

  explicit MapIterator(typename map<Key, T>::Node *node = nullptr)
      : node_(node) {}

  reference operator*() const { return node_->value_; }

  pointer operator->() const { return &node_->value_; }

  MapIterator &operator++() {
    node_ = NextNode(node_);
    return *this;
  }

  MapIterator operator++(int) {
    MapIterator old = *this;
    node_ = NextNode(node_);
    return old;
  }

  MapIterator &operator--() {
    node_ = PrevNode(node_);
    return *this;
  }

  MapIterator operator--(int) {
    MapIterator old = *this;
    node_ = PrevNode(node_);
    return old;
  }

  bool operator==(const MapIterator &other) const {
    return node_ == other.node_;
  }
  bool operator!=(const MapIterator &other) const {
    return !(node_ == other.node_);
  }
};

template <typename Key, typename T>
class MapConstIterator {
 private:
  friend class map<Key, T>;

  using node_ptr_t = const typename map<Key, T>::Node *;

  node_ptr_t node_;

  const typename map<Key, T>::Node *NextNode(
      const typename map<Key, T>::Node *node) {
    if (!node) return nullptr;
    if (node->right_) {
      node = node->right_;
      while (node->left_) {
        node = node->left_;
      }
    } else {
      const typename map<Key, T>::Node *tmp = node;
      while (tmp->parent_ && tmp == tmp->parent_->right_) {
        tmp = tmp->parent_;
      }
      if (tmp->parent_) {
        tmp = tmp->parent_;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

  node_ptr_t PrevNode(node_ptr_t node) {
    if (!node) return node;
    if (node->left_) {
      node = node->left_;
      while (node->right_) {
        node = node->right_;
      }
    } else {
      node_ptr_t tmp = node;
      while (tmp->parent_ && tmp == tmp->parent_->left_) {
        tmp = tmp->parent_;
      }
      if (tmp->parent_) {
        tmp = tmp->parent_;
        node = tmp;
      } else {
        node = nullptr;
      }
    }
    return node;
  }

 public:
  using value_type = std::pair<const Key, T>;
  using const_reference = const value_type &;
  using const_pointer = const value_type *;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;

  explicit MapConstIterator(const typename map<Key, T>::Node *node = nullptr)
      : node_(node) {}

  const_reference operator*() const { return node_->value_; }

  const_pointer operator->() const { return &node_->value_; }

  MapConstIterator &operator++() {
    node_ = NextNode(node_);
    return *this;
  }

  MapConstIterator operator++(int) {
    MapConstIterator old = *this;
    node_ = NextNode(node_);
    return old;
  }

  MapConstIterator &operator--() {
    node_ = PrevNode(node_);
    return *this;
  }

  MapConstIterator operator--(int) {
    MapConstIterator old = *this;
    node_ = PrevNode(node_);
    return old;
  }

  bool operator==(const MapConstIterator &other) const {
    return node_ == other.node_;
  }
  bool operator!=(const MapConstIterator &other) const {
    return !(node_ == other.node_);
  }
};
}  // namespace s21
#endif
