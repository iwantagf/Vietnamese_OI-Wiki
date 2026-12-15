#include <iostream>
using namespace std;

int m, n, c[1010], w[1010], x, t[10010][1010], ts, cnt[10010], dp[1010];

int main() {
  cin >> m >> n;
  for (int i = 1; i <= n; i++) {
    cin >> w[i] >> c[i] >> x;
    t[x][++cnt[x]] = i, ts = max(ts, x);
  }
  // --8<-- [start:core]
  for (int k = 1; k <= ts; k++)          // Duyệt từng nhóm
    for (int i = m; i >= 0; i--)         // Duyệt sức chứa của túi
      for (int j = 1; j <= cnt[k]; j++)  // Duyệt từng vật phẩm trong nhóm
        if (i >= w[t[k][j]])             // Sức chứa túi đủ
          dp[i] = max(
              dp[i],
              dp[i - w[t[k][j]]] +
                  c[t[k][j]]);  // Chuyển trạng thái giống bài toán Knapsack 0-1
  // --8<-- [end:core]
  cout << dp[m] << '\n';
  return 0;
}
