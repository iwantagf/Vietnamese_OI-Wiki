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
// arr là mảng cần sắp xếp, len là độ dài mảng
void quick_sort(T arr[], const int len) {
  if (len <= 1) return;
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
  // Đệ quy thực hiện sắp xếp nhanh trên hai dãy con
  quick_sort(arr, j);
  quick_sort(arr + k, len - k);
}

// --8<-- [end:sort]

int main() {
  int n;
  if (!(cin >> n) || n < 0) return 0;
  vector<int> a(n + 1);
  for (int i = 0; i < n; ++i) cin >> a[i];
  quick_sort(a.data(), n);
  for (int i = 0; i < n; ++i) cout << a[i] << ' ';
  cout << '\n';
}
