#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

// --8<-- [start:sort]
// Tham số template T biểu thị kiểu phần tử, kiểu này cần định nghĩa phép toán
// nhỏ hơn (<)
template <typename T>
// arr là mảng phạm vi tìm kiếm, rk là thứ hạng cần tìm (bắt đầu từ 0), len là
// độ dài mảng
T find_kth_element(T arr[], int rk, const int len) {
  if (len <= 1) return arr[0];
  // Chọn ngẫu nhiên phần tử chốt (pivot)
  const T pivot = arr[rand() % len];
  // i: chỉ số phần tử đang xét
  // arr[0, j): lưu các phần tử nhỏ hơn pivot
  // arr[k, len): lưu các phần tử lớn hơn pivot
  int i = 0, j = 0, k = len;
  // Thực hiện một lượt Quick Sort 3 đường, chia dãy thành:
  // Các phần tử nhỏ hơn pivot | Các phần tử bằng pivot | Các phần tử lớn hơn
  // pivot
  while (i < k) {
    if (arr[i] < pivot)
      swap(arr[i++], arr[j++]);
    else if (pivot < arr[i])
      swap(arr[i], arr[--k]);
    else
      i++;
  }
  // Dựa vào thứ hạng cần tìm và vị trí hai ranh giới, đệ quy tìm kiếm ở các
  // đoạn khác nhau phần tử có chỉ số tăng dần là k Nếu số phần tử nhỏ hơn pivot
  // nhiều hơn k, thì phần tử có chỉ số tăng dần là k chắc chắn là một phần tử
  // nhỏ hơn pivot
  if (rk < j) return find_kth_element(arr, rk, j);
  // Ngược lại, nếu tổng số phần tử nhỏ hơn và bằng pivot vẫn không nhiều bằng
  // k, thì phần tử có chỉ số tăng dần là k chắc chắn là một phần tử lớn hơn
  // pivot
  else if (rk >= k)
    return find_kth_element(arr + k, rk - k, len - k);
  // Ngược lại, pivot chính là phần tử có chỉ số tăng dần là k
  return pivot;
}

// --8<-- [end:sort]

int main() {
  int n, k;
  if (!(cin >> n >> k) || n <= 0 || k < 0 || k >= n) return 0;
  vector<int> a(n);
  for (int& x : a) cin >> x;
  cout << find_kth_element(a.data(), k, n) << '\n';
}
