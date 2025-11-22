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

#include "./B_node.hpp"

class B_tree
{
public:
  using key_type = int;
  using mapped_type = T;
  using value_type = std::pair<key_type, mapped_type>;

  explicit B_tree(int t_min_degree) : root_(nullptr), min_degree_(t_min_degree)
  {
    max_keys_ = 2 * min_degree_ - 1;
    min_keys_ = min_degree_ - 1;
  }

  ~B_tree() { delete root_; }

  // Disable copying due to raw pointer management
  B_tree(const B_tree &) = delete;
  B_tree &operator=(const B_tree &) = delete;

  void insert(value_type t_pair)
  {
    if (root_ == nullptr) {
      root_ = new b_node(true);
      root_->keys.push_back(t_pair.first);
      root_->values.push_back(t_pair.second);
      return;
    }

    if (is_node_full(root_)) {
      auto *new_root = new b_node(false);
      new_root->children.push_back(root_);
      root_ = new_root;
      split_child(root_, 0);
    }

    insert_non_full(root_, t_pair);
  }

  std::optional<mapped_type> search(key_type t_key) { return search_recursive(root_, t_key); }

  void remove(key_type t_key)
  {
    if (root_ == nullptr) { return; }

    remove_recursive(root_, t_key);

    if (root_->keys.empty() && !root_->is_leaf) {
      b_node *old_root = root_;
      root_ = root_->children[0];
      old_root->children.clear();
      delete old_root;
    } else if (root_->keys.empty()) {
      delete root_;
      root_ = nullptr;
    }
  }

  bool is_empty() { return root_ == nullptr || root_->keys.empty(); }

private:
  b_node *root_;
  int min_degree_;
  int max_keys_;
  int min_keys_;

  // Supporting the split into two vectors:
  // This design separates keys (used for all B-tree operations and logic) from
  // values (payload data). During search operations, only keys are compared,
  // allowing better cache locality and reduced memory bandwidth since values
  // don't need to be loaded into cache during comparison phases.

  bool is_node_full(b_node *t_node) { return static_cast<int>(t_node->keys.size()) == max_keys_; }

  bool is_node_min_size(b_node *t_node) { return static_cast<int>(t_node->keys.size()) == min_keys_; }

  void insert_non_full(b_node *t_node, value_type t_pair)
  {
    int i = static_cast<int>(t_node->keys.size()) - 1;

    if (t_node->is_leaf) {
      t_node->keys.push_back(0);
      t_node->values.push_back(0);

      while (i >= 0 && t_pair.first < t_node->keys[i]) {
        t_node->keys[i + 1] = t_node->keys[i];
        t_node->values[i + 1] = t_node->values[i];
        i--;
      }

      t_node->keys[i + 1] = t_pair.first;
      t_node->values[i + 1] = t_pair.second;
    } else {
      while (i >= 0 && t_pair.first < t_node->keys[i]) { i--; }
      i++;

      if (is_node_full(t_node->children[i])) {
        split_child(t_node, i);
        if (t_pair.first > t_node->keys[i]) { i++; }
      }

      insert_non_full(t_node->children[i], t_pair);
    }
  }

  void split_child(b_node *t_parent, int t_index)
  {
    b_node *left_child = t_parent->children[t_index];
    b_node *right_child = new b_node(left_child->is_leaf);

    int median_key = left_child->keys[min_degree_];
    char median_value = left_child->values[min_degree_];

    t_parent->keys.insert(t_parent->keys.begin() + t_index, median_key);
    t_parent->values.insert(t_parent->values.begin() + t_index, median_value);
    t_parent->children.insert(t_parent->children.begin() + t_index + 1, right_child);

    right_child->keys.assign(left_child->keys.begin() + min_degree_ + 1, left_child->keys.end());
    right_child->values.assign(left_child->values.begin() + min_degree_ + 1, left_child->values.end());

    left_child->keys.resize(min_degree_);
    left_child->values.resize(min_degree_);

    if (!left_child->is_leaf) {
      right_child->children.assign(left_child->children.begin() + min_degree_ + 1, left_child->children.end());
      left_child->children.resize(min_degree_ + 1);
    }
  }

  std::optional<mapped_type> search_recursive(b_node *t_node, key_type t_key)
  {
    if (t_node == nullptr) { return std::nullopt; }

    int i = 0;
    while (i < static_cast<int>(t_node->keys.size()) && t_key > t_node->keys[i]) { i++; }

    if (i < static_cast<int>(t_node->keys.size()) && t_key == t_node->keys[i]) { return t_node->values[i]; }

    if (t_node->is_leaf) { return std::nullopt; }

    return search_recursive(t_node->children[i], t_key);
  }

  void remove_recursive(b_node *t_node, key_type t_key)
  {
    int idx = 0;
    while (idx < static_cast<int>(t_node->keys.size()) && t_key > t_node->keys[idx]) { idx++; }

    bool is_key_present = (idx < static_cast<int>(t_node->keys.size()) && t_key == t_node->keys[idx]);

    if (is_key_present) {
      if (t_node->is_leaf) {
        remove_from_leaf(t_node, idx);
      } else {
        remove_from_non_leaf(t_node, idx);
      }
    } else {
      if (t_node->is_leaf) { return; }

      bool is_last_child = (idx == static_cast<int>(t_node->keys.size()));
      if (static_cast<int>(t_node->children[idx]->keys.size()) < min_degree_) { fill_child(t_node, idx); }

      if (is_last_child && idx > static_cast<int>(t_node->keys.size())) {
        remove_recursive(t_node->children[idx - 1], t_key);
      } else {
        remove_recursive(t_node->children[idx], t_key);
      }
    }
  }

  void remove_from_leaf(b_node *t_node, int t_index)
  {
    t_node->keys.erase(t_node->keys.begin() + t_index);
    t_node->values.erase(t_node->values.begin() + t_index);
  }

  void remove_from_non_leaf(b_node *t_node, int t_index)
  {
    if (static_cast<int>(t_node->children[t_index]->keys.size()) >= min_degree_) {
      int pred_key = get_predecessor_key(t_node, t_index);
      char pred_val = get_predecessor_value(t_node, t_index);
      t_node->keys[t_index] = pred_key;
      t_node->values[t_index] = pred_val;
      remove_recursive(t_node->children[t_index], pred_key);
    } else if (static_cast<int>(t_node->children[t_index + 1]->keys.size()) >= min_degree_) {
      int succ_key = get_successor_key(t_node, t_index);
      char succ_val = get_successor_value(t_node, t_index);
      t_node->keys[t_index] = succ_key;
      t_node->values[t_index] = succ_val;
      remove_recursive(t_node->children[t_index + 1], succ_key);
    } else {
      merge(t_node, t_index);
      remove_recursive(t_node->children[t_index], t_node->keys[t_index]);
    }
  }

  int get_predecessor_key(b_node *t_node, int t_index)
  {
    b_node *current = t_node->children[t_index];
    while (!current->is_leaf) { current = current->children[current->children.size() - 1]; }
    return current->keys[current->keys.size() - 1];
  }

  char get_predecessor_value(b_node *t_node, int t_index)
  {
    b_node *current = t_node->children[t_index];
    while (!current->is_leaf) { current = current->children[current->children.size() - 1]; }
    return current->values[current->values.size() - 1];
  }

  int get_successor_key(b_node *t_node, int t_index)
  {
    b_node *current = t_node->children[t_index + 1];
    while (!current->is_leaf) { current = current->children[0]; }
    return current->keys[0];
  }

  char get_successor_value(b_node *t_node, int t_index)
  {
    b_node *current = t_node->children[t_index + 1];
    while (!current->is_leaf) { current = current->children[0]; }
    return current->values[0];
  }

  void fill_child(b_node *t_node, int t_index)
  {
    if (t_index != 0 && static_cast<int>(t_node->children[t_index - 1]->keys.size()) >= min_degree_) {
      borrow_from_prev(t_node, t_index);
    } else if (t_index != static_cast<int>(t_node->keys.size())
               && static_cast<int>(t_node->children[t_index + 1]->keys.size()) >= min_degree_) {
      borrow_from_next(t_node, t_index);
    } else {
      if (t_index != static_cast<int>(t_node->keys.size())) {
        merge(t_node, t_index);
      } else {
        merge(t_node, t_index - 1);
      }
    }
  }

  void borrow_from_prev(b_node *t_node, int t_index)
  {
    b_node *child = t_node->children[t_index];
    b_node *sibling = t_node->children[t_index - 1];

    child->keys.insert(child->keys.begin(), t_node->keys[t_index - 1]);
    child->values.insert(child->values.begin(), t_node->values[t_index - 1]);

    if (!child->is_leaf) {
      child->children.insert(child->children.begin(), sibling->children[sibling->children.size() - 1]);
      sibling->children.pop_back();
    }

    t_node->keys[t_index - 1] = sibling->keys[sibling->keys.size() - 1];
    t_node->values[t_index - 1] = sibling->values[sibling->values.size() - 1];

    sibling->keys.pop_back();
    sibling->values.pop_back();
  }

  void borrow_from_next(b_node *t_node, int t_index)
  {
    b_node *child = t_node->children[t_index];
    b_node *sibling = t_node->children[t_index + 1];

    child->keys.push_back(t_node->keys[t_index]);
    child->values.push_back(t_node->values[t_index]);

    t_node->keys[t_index] = sibling->keys[0];
    t_node->values[t_index] = sibling->values[0];

    sibling->keys.erase(sibling->keys.begin());
    sibling->values.erase(sibling->values.begin());

    if (!child->is_leaf) {
      child->children.push_back(sibling->children[0]);
      sibling->children.erase(sibling->children.begin());
    }
  }

  void merge(b_node *t_node, int t_index)
  {
    b_node *child = t_node->children[t_index];
    b_node *sibling = t_node->children[t_index + 1];

    child->keys.push_back(t_node->keys[t_index]);
    child->values.push_back(t_node->values[t_index]);

    child->keys.insert(child->keys.end(), sibling->keys.begin(), sibling->keys.end());
    child->values.insert(child->values.end(), sibling->values.begin(), sibling->values.end());

    if (!child->is_leaf) {
      child->children.insert(child->children.end(), sibling->children.begin(), sibling->children.end());
    }

    t_node->keys.erase(t_node->keys.begin() + t_index);
    t_node->values.erase(t_node->values.begin() + t_index);
    t_node->children.erase(t_node->children.begin() + t_index + 1);

    delete sibling;
  }

  void destroy_tree(b_node *t_node) { delete t_node; }
};