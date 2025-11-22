#include <algorithm>
#include <cstdint>
#include <fstream>
#include <print>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#define all(x) (x).begin(), (x).end()

using namespace std;

unordered_map<string, uint32_t> read_counter_binary(const string &filename)
{
  ifstream file(filename, ios::binary);
  unordered_map<string, uint32_t> counter;

  uint64_t num_entries;
  file.read(reinterpret_cast<char *>(&num_entries), sizeof(num_entries));

  for (uint64_t i = 0; i < num_entries; ++i) {
    uint32_t str_len;
    file.read(reinterpret_cast<char *>(&str_len), sizeof(str_len));

    string key(str_len, '\0');
    file.read(&key[0], str_len);

    uint32_t count;
    file.read(reinterpret_cast<char *>(&count), sizeof(count));

    counter[key] = count;
  }

  return counter;
}


int main()
{
  auto counter = read_counter_binary("string_counter.bin");
  // vector<pair<string,int>> keys;
  vector<string> words;
  for (auto [key, value] : counter) {
    if (value > 3) {
      // println("\"{}\",", key);
      words.push_back(key);
    }
  }

  sort(all(words));
  for (auto &&w : words) { println("\"{}\",", w); }


  return 0;
}

/*
,
.
pin:19591886
:14088255
uuid:7953017
’
“
”
's
''
``
)
(
?
—
$
--
mr.
;
!
–
'
-
...
%
|
‘
&
[
2
]
@
5
4
*
6
8
#
7
9
{
}

*/