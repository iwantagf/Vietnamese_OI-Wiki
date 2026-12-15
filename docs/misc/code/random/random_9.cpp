
constexpr int SEED = 5489;

// --8<-- [start:core]

#include <iostream>
#include <random>
#include <vector>

using namespace std;

struct myrand {
  vector<unsigned int> vec;
  int l, j, k, cur;

  template <class URBG>
  myrand(int l, int j, int k, URBG &&rng) {
    this->l = l;
    this->j = j;
    this->k = k;
    cur = 0;
    for (int i = 0; i < l; i++) {
      vec.push_back(rng());  // Dùng phương pháp khác để tạo các phần tử đầu
                             // tiên của dãy ngẫu nhiên trước
    }
  }

  unsigned int next() {
    vec[cur] = vec[(cur - j + l) % l] * vec[(cur - k + l) % l];
    // Dùng kiểu unsigned ở đây để tự động lấy modulo theo 2^32
    return vec[cur++];
  }
};

// Tham số cuối có thể thay bằng bộ sinh số ngẫu nhiên khác, tự đặt seed
myrand rnd(11, 4, 7, mt19937(SEED));

int main() {
  unsigned int x = rnd.next();
  cout << x << endl;
  return 0;
}

// --8<-- [end:core]