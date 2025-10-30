#ifndef S21_TREE_H
#define S21_TREE_H

#include <initializer_list>

namespace s21 {
enum Color { RED, BLACK };

template <typename Node, typename Key>
class S21Tree {
 private:
  template <typename K>
  friend class set;

  template <typename K>
  friend class multiset;

  Node *root;
  Node *deleted;
  size_t size;

  std::pair<Node *, bool> InsertNode(const Key &key) {
    Node *new_node = nullptr;
    if (!deleted) {
      new_node = new Node(key);
    } else {
      new_node = deleted;
      new_node->key = key;
      deleted = deleted->left;
      new_node->left = nullptr;
    }
    if (root == nullptr) {
      root = new_node;
      root->color = BLACK;
      root->parent = nullptr;
    } else {
      Node *temp_node = root;
      Node *temp_prev_node = nullptr;
      int path = -1;
      while (temp_node) {
        temp_prev_node = temp_node;
        if (new_node->key < temp_node->key) {
          temp_node = temp_node->left;
          path = 0;
        } else if (new_node->key > temp_node->key) {
          temp_node = temp_node->right;
          path = 1;
        } else {
          setDelList(new_node);
          return {temp_node, false};
        }
      }
      new_node->parent = temp_prev_node;
      new_node->color = RED;
      if (path == 0) {
        temp_prev_node->left = new_node;
      } else if (path == 1) {
        temp_prev_node->right = new_node;
      }
      FixInsertion(new_node);
    }
    size++;
    return {new_node, true};
  }

  void setDelList(Node *node) {
    node->parent = nullptr;
    node->left = nullptr;
    node->right = nullptr;
    if (deleted) {
      node->left = deleted;
    }
    deleted = node;
  }

  Node *getDelNode() {
    Node *node = deleted;
    deleted = node->left;
    node->left = nullptr;
    return node;
  }

  void DeleteDelList() {
    if (deleted) {
      Node *tmp = deleted;
      do {
        tmp = tmp->left;
        delete deleted;
        deleted = tmp;
      } while (tmp);
    }
  }

  void DeleteNode(Node *del) {
    Node *fix = nullptr;
    if (!del) return;
    size--;
    if (del->right == nullptr && del->left == nullptr) {
      if (root == del) {
        setDelList(del);
        root = nullptr;
        return;
      }
      if (del->parent->left == del) {
        del->parent->left = nullptr;
      } else {
        del->parent->right = nullptr;
      }
      fix = del->parent;
    } else if ((del->right && !del->left) || (del->left && !del->right)) {
      if (del == root) {
        root = (del->right) ? del->right : del->left;
        setDelList(del);
        root->color = BLACK;
        root->parent = nullptr;
        return;
      }
      if (del->parent->left && del->parent->left == del) {
        del->parent->left = (del->right) ? del->right : del->left;
      } else {
        del->parent->right = (del->right) ? del->right : del->left;
      }
      if (del->right) {
        del->right->parent = del->parent;
      } else {
        del->left->parent = del->parent;
      }
      fix = (del->right) ? del->right : del->left;
    } else {
      Node *tmp = del->right;
      while (tmp != nullptr) {
        fix = tmp;
        tmp = tmp->left;
      }
      tmp = (fix->right)
                ? fix->right
                : ((del->right == fix || del->left == fix) ? fix : fix->parent);
      if (fix->right) {
        fix->right->parent = fix->parent;
        if (fix->parent->right == fix) {
          fix->parent->right = fix->right;
        } else {
          fix->parent->left = fix->right;
        }
      } else {
        if (fix->parent->right == fix) {
          fix->parent->right = nullptr;
        } else {
          fix->parent->left = nullptr;
        }
      }
      fix->parent = del->parent;
      fix->left = (del->left != fix) ? del->left : nullptr;
      fix->right = (del->right != fix) ? del->right : nullptr;
      if (del->right && del->right != fix) {
        del->right->parent = fix;
      }
      if (del->left && del->left != fix) {
        del->left->parent = fix;
      }
      if (del == root) {
        root = fix;
        fix->color = BLACK;
        fix->parent = nullptr;
        FixDeleting(tmp);
        setDelList(del);
        return;
      }
      if (del->parent->right == del) {
        del->parent->right = fix;
      } else {
        del->parent->left = fix;
      }
      fix = tmp;
    }
    if (del->color == BLACK) {
      FixDeleting(fix);
    }
    setDelList(del);
  }

  void FixInsertion(Node *node) {
    while (node->parent->color == RED) {
      if (node->parent == node->parent->parent->left) {
        if (node->parent->parent->right &&
            node->parent->parent->right->color == RED) {
          node->parent->color = BLACK;
          node->parent->parent->right->color = BLACK;
          node->parent->parent->color = RED;
          node = node->parent->parent;
        } else {
          if (node == node->parent->right) {
            node = node->parent;
            RotateLeft(node);
          }
          node->parent->color = BLACK;
          node->parent->parent->color = RED;
          RotateRight(node->parent->parent);
        }
      } else {
        if (node->parent->parent->left &&
            node->parent->parent->left->color == RED) {
          node->parent->color = BLACK;
          node->parent->parent->left->color = BLACK;
          node->parent->parent->color = RED;
          node = node->parent->parent;
        } else {
          if (node == node->parent->left) {
            node = node->parent;
            RotateRight(node);
          }
          node->parent->color = BLACK;
          node->parent->parent->color = RED;
          RotateLeft(node->parent->parent);
        }
      }
      if (node == root) {
        break;
      }
    }
    root->color = BLACK;
  }

  void FixDeleting(Node *node) {
    while (node != root && node->color == BLACK) {
      if (node->parent->left && node == node->parent->left) {
        if (node->parent->right && node->parent->right->color == RED) {
          node->parent->right->color = BLACK;
          node->parent->color = RED;
          RotateLeft(node->parent);
        }
        if (node->parent->right &&
            GetColor(node->parent->right->left) == BLACK &&
            GetColor(node->parent->right->right) == BLACK) {
          node->parent->right->color = RED;
          node = node->parent;
        } else {
          if (node->parent->right && node->parent->right->left &&
              node->parent->right->right &&
              GetColor(node->parent->right->right) == BLACK) {
            node->parent->right->left->color = BLACK;
            node->parent->right->color = RED;
            RotateRight(node->parent->right);
          }
          if (node->parent->right) {
            node->parent->right->color = node->parent->color;
          }
          node->parent->color = BLACK;
          if (node->parent->right && node->parent->right->right)
            node->parent->right->right->color = BLACK;
          RotateLeft(node->parent);
          node = root;
        }
      } else {
        if (node->parent->left && node->parent->left->color == RED) {
          node->parent->left->color = BLACK;
          node->parent->color = RED;
          RotateRight(node->parent);
        }
        if (node->parent->left && GetColor(node->parent->left->left) == BLACK &&
            GetColor(node->parent->left->right) == BLACK) {
          node->parent->left->color = RED;
          node = node->parent;
        } else {
          if (node->parent->left &&
              GetColor(node->parent->left->left) == BLACK &&
              node->parent->left->right && node->parent->left) {
            node->parent->left->right->color = BLACK;
            node->parent->left->color = RED;
            RotateLeft(node->parent->left);
          }
          if (node->parent->left) {
            node->parent->left->color = node->parent->color;
          }
          node->parent->color = BLACK;
          if (node->parent->left && node->parent->left->left)
            node->parent->left->left->color = BLACK;
          RotateRight(node->parent);
          node = root;
        }
      }
      root->color = BLACK;
    }
  }

  void RotateLeft(Node *x) {
    if (x->right) {
      Node *y = x->right;
      x->right = y->left;
      if (y->left) y->left->parent = x;
      y->parent = x->parent;
      if (x->parent == nullptr) {
        root = y;
      } else if (x == x->parent->left) {
        x->parent->left = y;
      } else {
        x->parent->right = y;
      }
      y->left = x;
      x->parent = y;
    }
  }

  void RotateRight(Node *y) {
    if (y->left) {
      Node *x = y->left;
      y->left = x->right;
      if (x->right) x->right->parent = y;
      x->parent = y->parent;
      if (y->parent == nullptr) {
        root = x;
      } else if (y == y->parent->right) {
        y->parent->right = x;
      } else {
        y->parent->left = x;
      }
      x->right = y;
      y->parent = x;
    }
  }

  Node *SearchNode(Key key) {
    if (!root) return nullptr;
    Node *temp_ptr = root;
    Node *node_ptr = nullptr;
    do {
      if (key < temp_ptr->key) {
        temp_ptr = temp_ptr->left;
      } else if (key > temp_ptr->key) {
        temp_ptr = temp_ptr->right;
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
    Node *new_node = new Node(node->key, node->color);
    new_node->left = CopyTree(node->left);
    if (new_node->left) {
      new_node->left->parent = new_node;
    }
    new_node->right = CopyTree(node->right);
    if (new_node->right) {
      new_node->right->parent = new_node;
    }
    return new_node;
  }

  void DeleteTree(Node *node) {
    if (node) {
      DeleteTree(node->left);
      DeleteTree(node->right);
      delete node;
    }
  }

  Color GetColor(Node *node) { return (node == nullptr) ? BLACK : node->color; }

 public:
  S21Tree() : root(nullptr), deleted(nullptr), size(0) {}

  S21Tree(std::initializer_list<Key> const &items)
      : root(nullptr), deleted(nullptr), size(0) {
    for (const auto &item : items) {
      InsertNode(item);
    }
  }

  S21Tree(const S21Tree &other)
      : root(nullptr), deleted(nullptr), size(other.size) {
    if (!other.root) return;
    root = CopyTree(other.root);
  }

  S21Tree(S21Tree &&other) noexcept
      : root(other.root), deleted(other.deleted), size(other.size) {
    other.root = nullptr;
    other.deleted = nullptr;
    other.size = 0;
  }

  ~S21Tree() {
    DeleteDelList();
    DeleteTree(root);
  }

  S21Tree &operator=(S21Tree &&m) noexcept {
    if (this == &m) {
      return *this;
    }
    if (root) {
      DeleteDelList();
      DeleteTree(root);
      root = nullptr;
      size = 0;
    }
    root = m.root;
    deleted = m.deleted;
    size = m.size;
    m.root = nullptr;
    m.deleted = nullptr;
    m.size = 0;
    return *this;
  }
};
}  // namespace s21
#endif
