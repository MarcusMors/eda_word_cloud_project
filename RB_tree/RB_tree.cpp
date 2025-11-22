// Copyright (C) 2025 José Enrique Vilca Campana
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "./RB_node.cpp"

#include <iostream>


template<typename T> class RB_tree
{
private:
  Node<T> *m_root;
  Node<T> *m_nil;

  void left_rotate(Node<T> *t_x)
  {
    Node<T> *t_y = t_x->m_right;
    t_x->m_right = t_y->m_left;

    if (t_y->m_left != m_nil) { t_y->m_left->m_parent = t_x; }

    t_y->m_parent = t_x->m_parent;

    if (t_x->m_parent == m_nil) {
      m_root = t_y;
    } else if (t_x == t_x->m_parent->m_left) {
      t_x->m_parent->m_left = t_y;
    } else {
      t_x->m_parent->m_right = t_y;
    }

    t_y->m_left = t_x;
    t_x->m_parent = t_y;
  }

  void right_rotate(Node<T> *t_y)
  {
    Node<T> *t_x = t_y->m_left;
    t_y->m_left = t_x->m_right;

    if (t_x->m_right != m_nil) { t_x->m_right->m_parent = t_y; }

    t_x->m_parent = t_y->m_parent;

    if (t_y->m_parent == m_nil) {
      m_root = t_x;
    } else if (t_y == t_y->m_parent->m_left) {
      t_y->m_parent->m_left = t_x;
    } else {
      t_y->m_parent->m_right = t_x;
    }

    t_x->m_right = t_y;
    t_y->m_parent = t_x;
  }

  void insert_fixup(Node<T> *t_z)
  {
    while (t_z->m_parent->is_red) {
      if (t_z->m_parent == t_z->m_parent->m_parent->m_left) {
        Node<T> *t_y = t_z->m_parent->m_parent->m_right;

        if (t_y->is_red) {
          t_z->m_parent->is_red = false;
          t_y->is_red = false;
          t_z->m_parent->m_parent->is_red = true;
          t_z = t_z->m_parent->m_parent;
        } else {
          if (t_z == t_z->m_parent->m_right) {
            t_z = t_z->m_parent;
            left_rotate(t_z);
          }

          t_z->m_parent->is_red = false;
          t_z->m_parent->m_parent->is_red = true;
          right_rotate(t_z->m_parent->m_parent);
        }
      } else {
        Node<T> *t_y = t_z->m_parent->m_parent->m_left;

        if (t_y->is_red) {
          t_z->m_parent->is_red = false;
          t_y->is_red = false;
          t_z->m_parent->m_parent->is_red = true;
          t_z = t_z->m_parent->m_parent;
        } else {
          if (t_z == t_z->m_parent->m_left) {
            t_z = t_z->m_parent;
            right_rotate(t_z);
          }

          t_z->m_parent->is_red = false;
          t_z->m_parent->m_parent->is_red = true;
          left_rotate(t_z->m_parent->m_parent);
        }
      }
    }

    m_root->is_red = false;
  }

  void transplant(Node<T> *t_u, Node<T> *t_v)
  {
    if (t_u->m_parent == m_nil) {
      m_root = t_v;
    } else if (t_u == t_u->m_parent->m_left) {
      t_u->m_parent->m_left = t_v;
    } else {
      t_u->m_parent->m_right = t_v;
    }

    t_v->m_parent = t_u->m_parent;
  }

  Node<T> *minimum(Node<T> *t_x)
  {
    while (t_x->m_left != m_nil) { t_x = t_x->m_left; }
    return t_x;
  }

  void delete_fixup(Node<T> *t_x)
  {
    while (t_x != m_root && !t_x->is_red) {
      if (t_x == t_x->m_parent->m_left) {
        Node<T> *t_w = t_x->m_parent->m_right;

        if (t_w->is_red) {
          t_w->is_red = false;
          t_x->m_parent->is_red = true;
          left_rotate(t_x->m_parent);
          t_w = t_x->m_parent->m_right;
        }

        if (!t_w->m_left->is_red && !t_w->m_right->is_red) {
          t_w->is_red = true;
          t_x = t_x->m_parent;
        } else {
          if (!t_w->m_right->is_red) {
            t_w->m_left->is_red = false;
            t_w->is_red = true;
            right_rotate(t_w);
            t_w = t_x->m_parent->m_right;
          }

          t_w->is_red = t_x->m_parent->is_red;
          t_x->m_parent->is_red = false;
          t_w->m_right->is_red = false;
          left_rotate(t_x->m_parent);
          t_x = m_root;
        }
      } else {
        Node<T> *t_w = t_x->m_parent->m_left;

        if (t_w->is_red) {
          t_w->is_red = false;
          t_x->m_parent->is_red = true;
          right_rotate(t_x->m_parent);
          t_w = t_x->m_parent->m_left;
        }

        if (!t_w->m_right->is_red && !t_w->m_left->is_red) {
          t_w->is_red = true;
          t_x = t_x->m_parent;
        } else {
          if (!t_w->m_left->is_red) {
            t_w->m_right->is_red = false;
            t_w->is_red = true;
            left_rotate(t_w);
            t_w = t_x->m_parent->m_left;
          }

          t_w->is_red = t_x->m_parent->is_red;
          t_x->m_parent->is_red = false;
          t_w->m_left->is_red = false;
          right_rotate(t_x->m_parent);
          t_x = m_root;
        }
      }
    }

    t_x->is_red = false;
  }

  void destroy_tree(Node<T> *t_node)
  {
    if (t_node != m_nil) {
      destroy_tree(t_node->m_left);
      destroy_tree(t_node->m_right);
      delete t_node;
    }
  }

  void inorder_helper(Node<T> *t_node) const
  {
    if (t_node != m_nil) {
      inorder_helper(t_node->m_left);
      std::cout << "[" << t_node->m_key << ": " << t_node->m_data_1 << ", " << t_node->m_data_2 << "] ";
      inorder_helper(t_node->m_right);
    }
  }

public:
  RB_tree()
  {
    m_nil = new Node<T>("", T(), T());
    m_nil->is_red = false;
    m_root = m_nil;
  }

  ~RB_tree()
  {
    destroy_tree(m_root);
    delete m_nil;
  }

  RB_tree(const RB_tree &) = delete;
  RB_tree &operator=(const RB_tree &) = delete;
  RB_tree(RB_tree &&) = delete;
  RB_tree &operator=(RB_tree &&) = delete;

  // Public interface for operator[]
  class Tree_proxy
  {
  private:
    Node<T> *m_node;

  public:
    explicit Tree_proxy(Node<T> *t_node) : m_node(t_node) {}

    void operator=(const std::pair<T, T> &t_values)
    {
      m_node->m_data_1 = t_values.first;
      m_node->m_data_2 = t_values.second;
    }

    void operator=(std::pair<T, T> &&t_values)
    {
      m_node->m_data_1 = std::move(t_values.first);
      m_node->m_data_2 = std::move(t_values.second);
    }

    operator std::pair<T, T>() const { return { m_node->m_data_1, m_node->m_data_2 }; }

    T &data_1() { return m_node->m_data_1; }
    T &data_2() { return m_node->m_data_2; }
    const T &data_1() const { return m_node->m_data_1; }
    const T &data_2() const { return m_node->m_data_2; }
  };

  Tree_proxy operator[](const std::string &t_key)
  {
    Node<T> *t_node = search(t_key);
    if (t_node != nullptr) { return Tree_proxy(t_node); }

    insert(t_key, T(), T());
    t_node = search(t_key);
    return Tree_proxy(t_node);
  }

  void insert(const std::string &t_key, const T &t_data_1, const T &t_data_2)
  {
    Node<T> *t_z = new Node<T>(t_key, t_data_1, t_data_2);
    Node<T> *t_y = m_nil;
    Node<T> *t_x = m_root;

    while (t_x != m_nil) {
      t_y = t_x;
      if (t_z->m_key < t_x->m_key) {
        t_x = t_x->m_left;
      } else {
        t_x = t_x->m_right;
      }
    }

    t_z->m_parent = t_y;

    if (t_y == m_nil) {
      m_root = t_z;
    } else if (t_z->m_key < t_y->m_key) {
      t_y->m_left = t_z;
    } else {
      t_y->m_right = t_z;
    }

    t_z->m_left = m_nil;
    t_z->m_right = m_nil;
    t_z->is_red = true;

    insert_fixup(t_z);
  }

  void insert(std::string &&t_key, T &&t_data_1, T &&t_data_2)
  {
    Node<T> *t_z = new Node<T>(std::move(t_key), std::move(t_data_1), std::move(t_data_2));
    Node<T> *t_y = m_nil;
    Node<T> *t_x = m_root;

    while (t_x != m_nil) {
      t_y = t_x;
      if (t_z->m_key < t_x->m_key) {
        t_x = t_x->m_left;
      } else {
        t_x = t_x->m_right;
      }
    }

    t_z->m_parent = t_y;

    if (t_y == m_nil) {
      m_root = t_z;
    } else if (t_z->m_key < t_y->m_key) {
      t_y->m_left = t_z;
    } else {
      t_y->m_right = t_z;
    }

    t_z->m_left = m_nil;
    t_z->m_right = m_nil;
    t_z->is_red = true;

    insert_fixup(t_z);
  }

  // Non-const search
  Node<T> *search(const std::string &t_key)
  {
    Node<T> *t_current = m_root;
    while (t_current != m_nil && t_current->m_key != t_key) {
      if (t_key < t_current->m_key) {
        t_current = t_current->m_left;
      } else {
        t_current = t_current->m_right;
      }
    }
    return (t_current == m_nil) ? nullptr : t_current;
  }

  // Const search
  const Node<T> *search(const std::string &t_key) const
  {
    const Node<T> *t_current = m_root;
    while (t_current != m_nil && t_current->m_key != t_key) {
      if (t_key < t_current->m_key) {
        t_current = t_current->m_left;
      } else {
        t_current = t_current->m_right;
      }
    }
    return (t_current == m_nil) ? nullptr : t_current;
  }

  void delete_node(const std::string &t_key)
  {
    Node<T> *t_z = search(t_key);

    if (t_z == nullptr) {
      return;// Node not found
    }

    Node<T> *t_y = t_z;
    Node<T> *t_x;
    bool y_original_color = t_y->is_red;

    if (t_z->m_left == m_nil) {
      t_x = t_z->m_right;
      transplant(t_z, t_z->m_right);
    } else if (t_z->m_right == m_nil) {
      t_x = t_z->m_left;
      transplant(t_z, t_z->m_left);
    } else {
      t_y = minimum(t_z->m_right);
      y_original_color = t_y->is_red;
      t_x = t_y->m_right;

      if (t_y->m_parent == t_z) {
        t_x->m_parent = t_y;
      } else {
        transplant(t_y, t_y->m_right);
        t_y->m_right = t_z->m_right;
        t_y->m_right->m_parent = t_y;
      }

      transplant(t_z, t_y);
      t_y->m_left = t_z->m_left;
      t_y->m_left->m_parent = t_y;
      t_y->is_red = t_z->is_red;
    }

    delete t_z;

    if (!y_original_color) { delete_fixup(t_x); }
  }

  void inorder_traversal() const
  {
    inorder_helper(m_root);
    std::cout << std::endl;
  }

  bool is_empty() const { return m_root == m_nil; }
};

// Example usage
int main()
{
  RB_tree<int> tree;

  // Assignment to new key
  tree["apple"] = { 100, 200 };

  // Assignment to existing key
  tree["apple"] = { 300, 400 };

  // Reading values
  std::pair<int, int> values = tree["apple"];
  std::cout << "apple: " << values.first << ", " << values.second << std::endl;

  // Direct access via proxy
  tree["banana"] = { 500, 600 };
  tree["hello"] = { 500, 600 };
  tree["bye"] = { 500, 600 };
  tree["good morning"] = { 500, 600 };
  tree["Donald Trump"] = { 500, 600 };
  // tree.

  int first = tree["banana"].data_1();
  std::cout << "banana first: " << first << std::endl;

  return 0;
}
