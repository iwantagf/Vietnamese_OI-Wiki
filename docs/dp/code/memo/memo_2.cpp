#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

const int INF = 0x3f3f3f3f;
int n, t;
int tcost[103], mget[103];
int mem[103][1003];

int dfs(int pos, int tleft) {
  if (mem[pos][tleft] != -1)
    return mem[pos][tleft];  // Trạng thái đã được thăm, trả về trực tiếp giá
                             // trị đã lưu trước đó
  if (pos == n + 1) return mem[pos][tleft] = 0;
  int dfs1, dfs2 = -INF;
  dfs1 = dfs(pos + 1, tleft);
  if (tleft >= tcost[pos])
    dfs2 = dfs(pos + 1, tleft - tcost[pos]) + mget[pos];  // Chuyển trạng thái
  return mem[pos][tleft] = max(
             dfs1, dfs2);  // Cuối cùng lưu lại giá trị của trạng thái hiện tại
}

int main() {
  memset(mem, -1, sizeof(mem));
  cin >> t >> n;
  for (int i = 1; i <= n; i++) cin >> tcost[i] >> mget[i];
  cout << dfs(1, t) << endl;
  return 0;
}