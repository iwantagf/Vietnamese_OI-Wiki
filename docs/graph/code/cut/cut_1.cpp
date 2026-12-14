/*
Luogu P3388 [Mẫu] Khớp (Đỉnh cắt)
*/
#include <iostream>
#include <vector>
using namespace std;
int n, m;  // n: số đỉnh, m: số cạnh
int dfn[100001], low[100001], idx, res;
// dfn: lưu dấu thời gian của mỗi đỉnh
// low: chỉ số nhỏ nhất có thể tới mà không qua đỉnh cha, idx: dấu thời gian, res: số lượng đáp án
bool vis[100001], flag[100001];  // flag: đáp án, vis: đánh dấu đã thăm hay chưa
vector<int> edge[100001];        // Dùng để lưu đồ thị

void Tarjan(int u, int fa) {  // u: chỉ số đỉnh hiện tại, fa: chỉ số đỉnh cha
  vis[u] = true;              // Đánh dấu
  low[u] = dfn[u] = ++idx;    // Gán dấu thời gian
  int child = 0;              // Số lượng con của mỗi đỉnh
  for (const auto &v : edge[u]) {  // Duyệt tất cả các đỉnh kề của đỉnh này (C++11)
    if (!vis[v]) {
      child++;                       // Có thêm một đỉnh con
      Tarjan(v, u);                  // Tiếp tục
      low[u] = min(low[u], low[v]);  // Cập nhật chỉ số đỉnh nhỏ nhất có thể tới
      if (fa != u && low[v] >= dfn[u] && !flag[u]) {  // Phần code chính
        // Nếu không phải gốc, đỉnh nhỏ nhất quay về không qua cha thỏa mãn điều kiện khớp và chưa được đánh dấu
        // Điều kiện là: xóa cha thì không liên thông được nữa, tức tối đa chỉ nối tới cha
        flag[u] = true;
        res++;  // Lưu đáp án
      }
    } else if (v != fa) {
      // Nếu đỉnh này không phải cha của nó, cập nhật chỉ số đỉnh nhỏ nhất có thể tới
      low[u] = min(low[u], dfn[v]);
    }
  }
  // Phần code chính, nếu là gốc thì cần ít nhất 2 đỉnh con
  if (fa == u && child >= 2 && !flag[u]) {
    flag[u] = true;
    res++;  // Lưu đáp án
  }
}

int main() {
  cin >> n >> m;                  // Đọc dữ liệu
  for (int i = 1; i <= m; i++) {  // Lưu ý đỉnh được đánh số từ 1
    int x, y;
    cin >> x >> y;
    edge[x].push_back(y);
    edge[y].push_back(x);
  }  // Dùng vector để lưu đồ thị
  for (int i = 1; i <= n; i++)  // Vì đồ thị chạy Tarjan không nhất thiết liên thông
    if (!vis[i]) {
      idx = 0;       // Khởi tạo dấu thời gian bằng 0
      Tarjan(i, i);  // Bắt đầu từ đỉnh thứ i, cha là chính nó
    }
  cout << res << endl;
  for (int i = 1; i <= n; i++)
    if (flag[i]) cout << i << " ";  // In kết quả
  return 0;
}