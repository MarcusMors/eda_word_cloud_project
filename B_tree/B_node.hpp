#ifndef __B_NODE_H__
#define __B_NODE_H__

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
#include <algorithm>
#include <optional>
#include <vector>

// Type definition as specified
using T = char;

struct B_node
{
  bool is_leaf;
  std::vector<int> keys;// Keys for ordering and B-tree logic
  std::vector<char> values;// Associated values (type T)
  std::vector<B_node *> children;

  explicit B_node(bool t_is_leaf) : is_leaf(t_is_leaf) {}

  ~B_node()
  {
    if (!is_leaf) {
      for (auto child : children) { delete child; }
    }
  }
};

#endif// __B_NODE_H__