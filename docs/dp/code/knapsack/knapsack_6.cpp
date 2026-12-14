#include <iostream>
using namespace std;

int n, m, t, mi, ti, dp[220][220];

int main() {
  cin >> n >> m >> t;
  // --8<-- [start:core]
  for (int k = 1; k <= n; k++) {
    cin >> mi >> ti;
    for (int i = m; i >= mi; i--)    // Duyệt một vòng cho kinh phí
      for (int j = t; j >= ti; j--)  // Duyệt một vòng cho thời gian
        dp[i][j] = max(dp[i][j], dp[i - mi][j - ti] + 1);
  }
  // --8<-- [end:core]
  cout << dp[m][t] << '\n';
  return 0;
}
