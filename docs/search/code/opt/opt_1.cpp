#include <iostream>
constexpr int N = 16;
int is_working[N] = {0};  // Công việc đã được phân công hay chưa
int tm[N][N];             // Thời gian cần thiết để hoàn thành một công việc
int cost_time_total_min;  // Tổng thời gian nhỏ nhất để hoàn thành n công việc

// i là người thứ mấy, count là tổng chi phí thời gian công việc
void work(int i, int count, int n) {
  // Nếu i vượt quá số lượng công việc tối đa có thể phân công, tức là đã phân công xong,
  // và count nhỏ hơn cost_time_total_min hiện tại, thì cập nhật giá trị cost_time_total_min
  if (i > n && count < cost_time_total_min) {
    cost_time_total_min = count;
    return;
  }
  // Tư tưởng quay lui
  if (count < cost_time_total_min) {
    // j là công việc thứ mấy
    for (int j = 1; j <= n; j++) {
      // Nếu công việc chưa được phân công (is_working = 0)
      if (is_working[j] == 0) {
        // Phân công công việc (is_working = 1)
        is_working[j] = 1;
        // Giao công việc tiếp theo cho người thứ i + 1
        work(i + 1, count + tm[i][j], n);
        // Sau khi hoàn thành một nhánh đệ quy, quay lui về người trước đó để phân công lại công việc này
        // Đặt lại is_working[j] về 0
        is_working[j] = 0;
      }
    }
  }
}

using std::cin;
using std::cout;

int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      cin >> tm[i][j];
    }
    cost_time_total_min += tm[i][i];
  }
  work(1, 0, n);
  cout << cost_time_total_min << '\n';
  return 0;
}
