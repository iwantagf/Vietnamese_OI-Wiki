#include <iostream>

int main() {
  int n = 0, u = 0, d = 0;
  std::cin >> u >> d >> n;
  int time = 0, dist = 0;
  while (true) {  // Dùng vòng lặp vô hạn để duyệt
    dist += u;
    time++;
    if (dist >= n) break;  // Thỏa mãn điều kiện thì thoát khỏi vòng lặp vô hạn
    dist -= d;
  }
  std::cout << time << '\n';  // Xuất kết quả thu được
  return 0;
}
