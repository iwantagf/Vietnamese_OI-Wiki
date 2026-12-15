#include <cstdio>
using namespace std;

constexpr int mod = 1000000007;

int modadd(int a, int b) {
  if (a + b >= mod)
    return a + b - mod;  // Dùng phép trừ thay cho phép chia lấy dư để tăng tốc
                         // độ tính toán
  return a + b;
}

int vi[1000005];

int go[60][1000005];  // Khai báo mảng lớn hơn một chút để tránh tràn chỉ số,
                      // nên đặt chiều nhỏ hơn ở phía trước
int sum[60][1000005];

int main() {
  int n, k;
  scanf("%d%d", &n, &k);
  for (int i = 1; i <= n; ++i) {
    scanf("%d", vi + i);
  }

  for (int i = 1; i <= n; ++i) {
    go[0][i] = (i + k) % n + 1;
    sum[0][i] = vi[i];
  }

  // m <= 10^18, chỉ cần các tầng 0..59
  for (int i = 1; i < 60; ++i) {
    for (int j = 1; j <= n; ++j) {
      go[i][j] = go[i - 1][go[i - 1][j]];
      sum[i][j] = modadd(sum[i - 1][j], sum[i - 1][go[i - 1][j]]);
    }
  }

  long long m;
  scanf("%lld", &m);

  int ans = 0;
  int curx = 1;
  for (int i = 0; m; ++i) {
    if (m & (1ll << i)) {  // Xem phần phép toán bit; kiểm tra xem bit thứ i của
                           // m có bằng 1 hay không
      ans = modadd(ans, sum[i][curx]);
      curx = go[i][curx];
      m ^= 1ll << i;  // Đặt bit thứ i về 0
    }
  }

  printf("%d\n", ans);
}
