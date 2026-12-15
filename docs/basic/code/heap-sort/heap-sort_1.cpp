#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

// --8<-- [start:sort]
void sift_down(int arr[], int start, int end) {
  // Tính chỉ số của nút cha và nút con
  int parent = start;
  int child = parent * 2 + 1;
  while (child <= end) {  // Chỉ so sánh khi chỉ số nút con nằm trong phạm vi
    // So sánh hai nút con trước, chọn nút lớn nhất
    if (child + 1 <= end && arr[child] < arr[child + 1]) child++;
    // Nếu nút cha lớn hơn nút con, việc điều chỉnh hoàn tất, thoát hàm ngay
    if (arr[parent] >= arr[child])
      return;
    else {  // Ngược lại, hoán đổi nút cha và nút con, rồi tiếp tục so sánh nút
            // con với nút cháu
      swap(arr[parent], arr[child]);
      parent = child;
      child = parent * 2 + 1;
    }
  }
}

void heap_sort(int arr[], int len) {
  // Bắt đầu sift down từ nút cha của nút cuối cùng để hoàn thành việc tạo heap
  // (heapify)
  for (int i = (len - 1 - 1) / 2; i >= 0; i--) sift_down(arr, i, len - 1);
  // Đổi chỗ phần tử đầu tiên với phần tử ngay trước các phần tử đã sắp xếp, rồi
  // điều chỉnh lại (các phần tử trước phần tử vừa đổi), cho đến khi sắp xếp
  // xong
  for (int i = len - 1; i > 0; i--) {
    swap(arr[0], arr[i]);
    sift_down(arr, 0, i - 1);
  }
}

// --8<-- [end:sort]

int main() {
  int n;
  if (!(cin >> n) || n < 0) return 0;
  vector<int> a(n + 1);
  for (int i = 0; i < n; ++i) cin >> a[i];
  heap_sort(a.data(), n);
  for (int i = 0; i < n; ++i) cout << a[i] << ' ';
  cout << '\n';
}
