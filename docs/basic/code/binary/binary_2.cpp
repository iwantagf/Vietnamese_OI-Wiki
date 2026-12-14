#include <iostream>
using namespace std;

int a[1000005];
int n, m;

bool check(int k) {  // Kiểm tra tính khả thi, k là chiều cao lưỡi cưa
  long long sum = 0;
  for (int i = 1; i <= n; i++)       // Kiểm tra từng cây
    if (a[i] > k)                    // Nếu cây cao hơn chiều cao lưỡi cưa
      sum += (long long)(a[i] - k);  // Cộng dồn phần gỗ thu được
  return sum >= m;                   // Nếu đạt độ dài tối thiểu thì khả thi
}

int find() {
  int l = 0, r = 1e9 + 1;   // Vì là nửa khoảng đóng trái mở phải nên 10^9 cần cộng thêm 1
                            // Duy trì check(l) đúng, check(r) sai
  while (l + 1 < r) {       // Nếu hai điểm không kề nhau
    int mid = (l + r) / 2;  // Lấy giá trị ở giữa
    if (check(mid))         // Nếu khả thi
      l = mid;              // Tăng chiều cao lưỡi cưa
    else
      r = mid;  // Ngược lại giảm chiều cao lưỡi cưa
  }
  return l;  // Trả về giá trị bên trái
}

int main() {
  cin >> n >> m;
  for (int i = 1; i <= n; i++) cin >> a[i];
  cout << find();
  return 0;
}
