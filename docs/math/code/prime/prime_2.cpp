#include <iostream>

int p[16] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
unsigned long long n;
unsigned long long ans,
    ans_num;  // ans là phản nguyên tố lớn nhất trong phạm vi n (sẽ liên tục cập
              // nhật), ans_sum là số ước của ans.

// depth: đang duyệt đến số nguyên tố thứ mấy
// temp: giá trị khi số lượng ước hiện tại là num
// num: số lượng ước hiện tại
// up: số mũ của số nguyên tố trước đó, giới hạn trên của số mũ thừa số hiện tại
void dfs(int depth, unsigned long long temp, unsigned long long num, int up) {
  if (depth >= 16 || temp > n) return;
  if (num > ans_num) {  // Cập nhật đáp án
    ans = temp;
    ans_num = num;
  }
  if (num == ans_num && ans > temp) ans = temp;  // Cập nhật đáp án
  for (int i = 1; i <= up; i++) {
    if (temp * p[depth] > n)
      break;  // Cắt tỉa: nếu thêm thừa số này khiến kết quả lớn hơn ans thì
              // chắc chắn không phải phương án tối ưu
    dfs(depth + 1, temp *= p[depth], num * (i + 1),
        i);  // Chọn một thừa số này, tiếp tục tìm kiếm cho thừa số tiếp theo
  }
  return;
}

using std::cin;
using std::cout;

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  while (cin >> n) {
    ans_num = 0;
    dfs(0, 1, 1, 60);
    cout << ans << '\n';
  }
  return 0;
}
