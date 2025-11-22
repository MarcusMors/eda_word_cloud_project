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
#include <string>
#include <utility>// for std::move, std::pair
template<typename T> struct Node
{
  std::string m_key;
  T m_data_1;
  T m_data_2;
  bool is_red;
  Node *m_left;
  Node *m_right;
  Node *m_parent;

  Node(const std::string &t_key, const T &t_data_1, const T &t_data_2)
    : m_key(t_key), m_data_1(t_data_1), m_data_2(t_data_2), is_red(true), m_left(nullptr), m_right(nullptr),
      m_parent(nullptr)
  {}

  Node(std::string &&t_key, T &&t_data_1, T &&t_data_2)
    : m_key(std::move(t_key)), m_data_1(std::move(t_data_1)), m_data_2(std::move(t_data_2)), is_red(true),
      m_left(nullptr), m_right(nullptr), m_parent(nullptr)
  {}
};
