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

#include <concepts>
#include <cstddef>
#include <type_traits>
#include <vector>


template<std::integral T> static inline T LSB(T x) noexcept { return __builtin_ffs(x); }


namespace eda {
using szt = std::size_t;
// class FenwickTree
// {
// public:
// }

std::vector<int> tree;

template<class T> T sum(szt i)
{
  T sum = 0;
  while (i > 0) {
    sum += tree[i];
    i -= LSB(i);
  }
  return sum;
}

template<class T> T sum_range(szt l, szt r) { return sum(r) - sum(l - 1); }


}// namespace eda
