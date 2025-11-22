#ifndef __BP_TREE_H__
#define __BP_TREE_H__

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

#include "./Bp_node.cpp"

#include <algorithm>
#include <string>
#include <vector>


struct Bp_node
{
  bool is_leaf;
  std::vector<int> keys;
  std::vector<Bp_node *> children;
  std::vector<map_node *> values;
  Bp_node *next;
  Bp_node *prev;
  Bp_node *parent;

  bool is_overflow(int t_min_degree) const
  {
    return is_leaf ? values.size() > 2 * t_min_degree : keys.size() > 2 * t_min_degree - 1;
  }

  bool is_underflow(int t_min_degree) const
  {
    return is_leaf ? values.size() < t_min_degree : keys.size() < t_min_degree - 1;
  }

  int find_entry(map_node *t_map_node) const
  {
    for (size_t i = 0; i < values.size(); ++i) {
      if (values[i] == t_map_node) return static_cast<int>(i);
    }
    return -1;
  }
};

class Bp_tree
{
public:
  explicit Bp_tree(int t_min_degree) : m_min_degree(std::max(2, t_min_degree)), m_root(allocate_node(true)) {}

  ~Bp_tree() { destroy_subtree(m_root); }

  Bp_tree(const Bp_tree &) = delete;
  Bp_tree &operator=(const Bp_tree &) = delete;

  Bp_node *insert(int t_key, map_node *t_map_node)
  {
    if (m_root->is_overflow(m_min_degree)) { split_root(); }
    insert_nonfull(m_root, t_key, t_map_node);
    return t_map_node->btree_ptr;
  }

  void remove(map_node *t_map_node)
  {
    Bp_node *leaf = t_map_node->btree_ptr;
    if (!leaf || !leaf->is_leaf) return;

    remove_from_leaf(leaf, t_map_node);
    if (leaf->is_underflow(m_min_degree)) { fix_underflow(leaf); }

    if (!m_root->is_leaf && m_root->keys.empty()) {
      auto old_root = m_root;
      m_root = m_root->children[0];
      m_root->parent = nullptr;
      delete old_root;
    }
  }

  Bp_node *find_leaf(int t_key) const
  {
    Bp_node *current = m_root;
    while (current && !current->is_leaf) {
      int i = 0;
      while (i < current->keys.size() && t_key >= current->keys[i]) ++i;
      current = current->children[i];
    }
    return current;
  }

private:
  int m_min_degree;
  Bp_node *m_root;

  Bp_node *allocate_node(bool t_is_leaf)
  {
    auto node = new Bp_node();
    node->is_leaf = t_is_leaf;
    node->next = node->prev = node->parent = nullptr;
    return node;
  }

  void destroy_subtree(Bp_node *t_node)
  {
    if (!t_node) return;
    if (!t_node->is_leaf) {
      for (auto child : t_node->children) destroy_subtree(child);
    }
    delete t_node;
  }

  void split_root()
  {
    auto old_root = m_root;
    m_root = allocate_node(false);
    m_root->children.push_back(old_root);
    old_root->parent = m_root;
    split_child(m_root, 0);
  }

  void split_child(Bp_node *t_parent, int t_index)
  {
    Bp_node *full_child = t_parent->children[t_index];
    Bp_node *new_child = allocate_node(full_child->is_leaf);

    if (full_child->is_leaf) {
      int split_idx = m_min_degree;
      int separator_key = full_child->keys[split_idx];

      new_child->keys.assign(full_child->keys.begin() + split_idx, full_child->keys.end());
      new_child->values.assign(full_child->values.begin() + split_idx, full_child->values.end());
      new_child->next = full_child->next;
      new_child->prev = full_child;
      new_child->parent = t_parent;

      for (auto mn : new_child->values) mn->btree_ptr = new_child;

      full_child->keys.erase(full_child->keys.begin() + split_idx, full_child->keys.end());
      full_child->values.erase(full_child->values.begin() + split_idx, full_child->values.end());
      if (full_child->next) full_child->next->prev = new_child;
      full_child->next = new_child;

      t_parent->keys.insert(t_parent->keys.begin() + t_index, separator_key);
      t_parent->children.insert(t_parent->children.begin() + t_index + 1, new_child);
    } else {
      int split_idx = m_min_degree - 1;
      int separator_key = full_child->keys[split_idx];

      new_child->keys.assign(full_child->keys.begin() + split_idx + 1, full_child->keys.end());
      new_child->children.assign(full_child->children.begin() + split_idx + 1, full_child->children.end());
      new_child->parent = t_parent;

      for (auto child : new_child->children) child->parent = new_child;

      full_child->keys.erase(full_child->keys.begin() + split_idx, full_child->keys.end());
      full_child->children.erase(full_child->children.begin() + split_idx + 1, full_child->children.end());

      t_parent->keys.insert(t_parent->keys.begin() + t_index, separator_key);
      t_parent->children.insert(t_parent->children.begin() + t_index + 1, new_child);
    }
  }

  void insert_nonfull(Bp_node *t_node, int t_key, map_node *t_map_node)
  {
    if (t_node->is_leaf) {
      int i = static_cast<int>(t_node->keys.size()) - 1;
      while (i >= 0 && t_key < t_node->keys[i]) --i;
      ++i;
      t_node->keys.insert(t_node->keys.begin() + i, t_key);
      t_node->values.insert(t_node->values.begin() + i, t_map_node);
      t_map_node->btree_ptr = t_node;
    } else {
      int i = 0;
      while (i < t_node->keys.size() && t_key >= t_node->keys[i]) ++i;

      if (t_node->children[i]->is_overflow(m_min_degree)) {
        split_child(t_node, i);
        if (i < t_node->keys.size() && t_key >= t_node->keys[i]) ++i;
      }
      insert_nonfull(t_node->children[i], t_key, t_map_node);
    }
  }

  void remove_from_leaf(Bp_node *t_leaf, map_node *t_map_node)
  {
    int idx = t_leaf->find_entry(t_map_node);
    if (idx < 0) return;
    t_leaf->keys.erase(t_leaf->keys.begin() + idx);
    t_leaf->values.erase(t_leaf->values.begin() + idx);
    t_map_node->btree_ptr = nullptr;
  }

  void fix_underflow(Bp_node *t_node)
  {
    if (t_node == m_root) return;
    Bp_node *parent = t_node->parent;

    int node_idx = 0;
    while (node_idx < parent->children.size() && parent->children[node_idx] != t_node) ++node_idx;

    if (node_idx > 0) {
      Bp_node *left_sib = parent->children[node_idx - 1];
      if (left_sib->values.size() > m_min_degree) {
        redistribute(left_sib, t_node, parent, node_idx - 1);
        return;
      }
    }

    if (node_idx < parent->children.size() - 1) {
      Bp_node *right_sib = parent->children[node_idx + 1];
      if (right_sib->values.size() > m_min_degree) {
        redistribute(t_node, right_sib, parent, node_idx);
        return;
      }
    }

    if (node_idx > 0) {
      merge(parent->children[node_idx - 1], t_node, parent, node_idx - 1);
    } else {
      merge(t_node, parent->children[1], parent, 0);
    }
  }

  void redistribute(Bp_node *t_left, Bp_node *t_right, Bp_node *t_parent, int t_sep_idx)
  {
    if (t_left->is_leaf) {
      // Move one entry from right to left
      t_left->keys.push_back(t_right->keys.front());
      t_left->values.push_back(t_right->values.front());
      t_right->values.front()->btree_ptr = t_left;
      t_right->keys.erase(t_right->keys.begin());
      t_right->values.erase(t_right->values.begin());
      t_parent->keys[t_sep_idx] = t_right->keys.front();
    } else {
      // Move one child from right to left
      t_left->keys.push_back(t_parent->keys[t_sep_idx]);
      t_parent->keys[t_sep_idx] = t_right->keys.front();
      t_left->children.push_back(t_right->children.front());
      t_right->children.front()->parent = t_left;
      t_right->keys.erase(t_right->keys.begin());
      t_right->children.erase(t_right->children.begin());
    }
  }

  void merge(Bp_node *t_left, Bp_node *t_right, Bp_node *t_parent, int t_sep_idx)
  {
    if (t_left->is_leaf) {
      t_left->keys.insert(t_left->keys.end(), t_right->keys.begin(), t_right->keys.end());
      t_left->values.insert(t_left->values.end(), t_right->values.begin(), t_right->values.end());
      for (auto mn : t_right->values) mn->btree_ptr = t_left;
      t_left->next = t_right->next;
      if (t_right->next) t_right->next->prev = t_left;
    } else {
      t_left->keys.push_back(t_parent->keys[t_sep_idx]);
      t_left->keys.insert(t_left->keys.end(), t_right->keys.begin(), t_right->keys.end());
      t_left->children.insert(t_left->children.end(), t_right->children.begin(), t_right->children.end());
      for (auto child : t_right->children) child->parent = t_left;
    }

    t_parent->keys.erase(t_parent->keys.begin() + t_sep_idx);
    t_parent->children.erase(t_parent->children.begin() + t_sep_idx + 1);
    delete t_right;
  }
};

#endif// __BP_TREE_H__