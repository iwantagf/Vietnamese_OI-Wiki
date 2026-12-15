#include <cstdio>
using namespace std;
constexpr int N = 500010;

char s[N];
int n, m, ch[N][26], tag[N], tot = 1;

int main() {
  scanf("%d", &n);

  for (int i = 1; i <= n; ++i) {
    scanf("%s", s + 1);
    int u = 1;
    for (int j = 1; s[j]; ++j) {
      int c = s[j] - 'a';
      // Nếu nút con của nút này chưa có ký tự này, thêm vào và gán chỉ số nút
      // của ký tự đó bằng ++tot
      if (!ch[u][c]) ch[u][c] = ++tot;
      u = ch[u][c];  // Đi xuống tầng sâu hơn
    }
    tag[u] =
        1;  // Tên có ký tự cuối tại nút u chưa được truy cập, đánh dấu là 1
  }

  scanf("%d", &m);

  while (m--) {
    scanf("%s", s + 1);
    int u = 1;
    for (int j = 1; s[j]; ++j) {
      int c = s[j] - 'a';
      u = ch[u][c];
      if (!u)
        break;  // Không tồn tại cạnh ra ứng với ký tự nghĩa là tên không tồn
                // tại
    }
    if (tag[u] == 1) {
      tag[u] = 2;  // Tên có ký tự cuối tại nút u đã được truy cập
      puts("OK");
    } else if (tag[u] == 2)  // Đã được truy cập, truy cập lặp lại
      puts("REPEAT");
    else
      puts("WRONG");
  }

  return 0;
}