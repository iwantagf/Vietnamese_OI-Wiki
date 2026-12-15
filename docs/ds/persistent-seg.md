## Persistent Segment Tree trên miền giá trị { #cây-chủ-tịch }

Trong tài liệu tiếng Trung, cấu trúc này còn được gọi là 主席树. Xem [thảo luận trên Zhihu](https://www.zhihu.com/question/59195374).

???+ warning "Về Functional Segment Tree"
    **Functional Segment Tree** là Segment Tree sử dụng tư duy lập trình hàm. Trong tư duy lập trình hàm, các phép tính máy tính được xem như các hàm toán học, và tránh các trạng thái hoặc biến có thể thay đổi. Không khó để nhận ra rằng Functional Segment Tree là [fully persistent](persistent.md#bền-bỉ-hoàn-toàn-fully-persistent).

## Giới thiệu

Trước tiên, xét bài toán sau: Cho dãy $a$ gồm $n$ số nguyên, với mỗi đoạn $[l, r]$ được chỉ định, hãy truy vấn giá trị nhỏ thứ $k$ trong đoạn đó.

Bạn sẽ giải quyết bài toán này như thế nào?

Một phương án khả thi là: sử dụng Persistent Segment Tree.
Ý tưởng chính của Persistent Segment Tree là: lưu lại các phiên bản lịch sử sau mỗi thao tác chèn, nhằm phục vụ việc truy vấn phần tử nhỏ thứ $k$ trên đoạn.

Lưu bằng cách nào? Đơn giản thô sơ một chút thì mỗi lần tạo một Segment Tree mới.  
Thế thì bộ nhớ chẳng nổ tung mất sao?

## Giải thích

Quan sát cho thấy, số lượng nút bị thay đổi trong mỗi thao tác sửa đổi là như nhau.  
(Ví dụ như hình dưới đây, khi sửa đổi nút có giá trị tương ứng là 1 trong $[1,8]$, các nút màu đỏ chính là những nút bị thay đổi)  
![](./images/persistent-seg.svg)

Chỉ có $O(\log{n})$ nút bị thay đổi, tạo thành một chuỗi, nghĩa là số nút bị thay đổi mỗi lần = chiều cao của cây.  
Lưu ý rằng Persistent Segment Tree không thể sử dụng cách lưu trữ kiểu heap, tức là không thể dùng $x\times 2$ và $x\times 2+1$ để biểu diễn con trái và con phải, mà phải cấp phát nút động và lưu lại chỉ số con trái, con phải của mỗi nút.  
Do đó, chỉ cần ghi lại con trái, con phải và lưu nút gốc sau mỗi lần chèn một số là có thể hiện thực hóa tính persistent.

Chúng ta đơn giản hóa bài toán một chút: mỗi lần tìm giá trị nhỏ thứ $k$ trong đoạn $[1,r]$.  
Làm thế nào? Chỉ cần tìm phiên bản nút gốc khi chèn r, sau đó dùng Segment Tree giá trị thông thường (có nơi gọi là Segment Tree khóa-giá trị / Segment Tree miền giá trị) là được.

Điều này chắc hẳn mọi người đều có thể hiểu được, quay lại bài toán ban đầu——tìm giá trị nhỏ thứ $k$ trong đoạn $[l,r]$.  
Ở đây chúng ta liên hệ thêm một kiến thức khác: **Mảng cộng dồn (Prefix Sum)**.  
Mảng cộng dồn tận dụng tính chất trừ đoạn, sau khi tiền xử lý có thể trả lời mỗi truy vấn trong thời gian $O(1)$.

Chúng ta có thể nhận thấy thông tin thống kê của Persistent Segment Tree cũng thỏa mãn tính chất này.  
Vì vậy... nếu cần lấy thông tin thống kê của đoạn $[l,r]$, chỉ cần lấy thông tin của $[1,r]$ trừ đi thông tin của $[1,l - 1]$ là được.

Đến đây, bài toán đã được giải quyết!

Về vấn đề bộ nhớ, chúng ta phân tích một chút: do chúng ta cấp phát nút động, nên một Segment Tree sẽ chỉ có $2n-1$ nút.  
Sau đó, có $n$ lần sửa đổi, mỗi lần thêm tối đa $\lceil\log_2{n}\rceil+1$ nút. Do đó, trong trường hợp xấu nhất, tổng số nút sau $n$ lần sửa đổi sẽ đạt $2n-1+n(\lceil\log_2{n}\rceil+1)$.
Trong bài này $n \leq 10^5$, mỗi lần sửa đổi thêm tối đa $\lceil\log_2{10^5}\rceil+1 = 18$ nút, nên tổng số nút sau $n$ lần sửa đổi là $2\times 10^5-1+18\times 10^5$, bỏ qua $-1$ thì xấp xỉ khoảng $20\times 10^5$.

Cuối cùng xin đưa ra một lời khuyên: tuyệt đối đừng tiết kiệm bộ nhớ (trong đa số các bài toán, giới hạn bộ nhớ đều khá rộng rãi, nên thường không cần lo lắng vấn đề tràn bộ nhớ)! Hãy mạnh dạn lên, dùng thẳng $2^5\times 10^5$, gần gấp đôi không gian ban đầu (tức là `n << 5`).

## Cài đặt

```cpp
#include <algorithm>
#include <cstdio>
#include <cstring>
using namespace std;
constexpr int MAXN = 1e5;  // Giới hạn dữ liệu
int tot, n, m;
int sum[(MAXN << 5) + 10], rt[MAXN + 10], ls[(MAXN << 5) + 10],
    rs[(MAXN << 5) + 10];
int a[MAXN + 10], ind[MAXN + 10], len;

int getid(const int &val) {  // Rời rạc hóa
  return lower_bound(ind + 1, ind + len + 1, val) - ind;
}

int build(int l, int r) {  // Dựng cây
  int root = ++tot;
  if (l == r) return root;
  int mid = l + r >> 1;
  ls[root] = build(l, mid);
  rs[root] = build(mid + 1, r);
  return root;  // Trả về nút gốc của cây con này
}

int update(int k, int l, int r, int root) {  // Thao tác chèn
  int dir = ++tot;
  ls[dir] = ls[root], rs[dir] = rs[root], sum[dir] = sum[root] + 1;
  if (l == r) return dir;
  int mid = l + r >> 1;
  if (k <= mid)
    ls[dir] = update(k, l, mid, ls[dir]);
  else
    rs[dir] = update(k, mid + 1, r, rs[dir]);
  return dir;
}

int query(int u, int v, int l, int r, int k) {  // Thao tác truy vấn
  int mid = l + r >> 1,
      x = sum[ls[v]] - sum[ls[u]];  // Dùng phép trừ đoạn để lấy số lượng giá
                                    // trị được lưu trong con trái
  if (l == r) return l;
  if (k <= x)  // Nếu k nhỏ hơn hoặc bằng x, số nhỏ thứ k nằm ở con trái
    return query(ls[u], ls[v], l, mid, k);
  else  // Ngược lại thì nằm ở con phải
    return query(rs[u], rs[v], mid + 1, r, k - x);
}

void init() {
  scanf("%d%d", &n, &m);
  for (int i = 1; i <= n; ++i) scanf("%d", a + i);
  memcpy(ind, a, sizeof ind);
  sort(ind + 1, ind + n + 1);
  len = unique(ind + 1, ind + n + 1) - ind - 1;
  rt[0] = build(1, len);
  for (int i = 1; i <= n; ++i) rt[i] = update(getid(a[i]), 1, len, rt[i - 1]);
}

int l, r, k;

void work() {
  while (m--) {
    scanf("%d%d%d", &l, &r, &k);
    printf("%d\n",
           ind[query(rt[l - 1], rt[r], 1, len, k)]);  // Trả lời truy vấn
  }
}

int main() {
  init();
  work();
  return 0;
}
```

## Mở rộng: Persistent DSU dựa trên Persistent Segment Tree { #mở-rộng-dsu-bền-bỉ-dựa-trên-cây-chủ-tịch }

Persistent Segment Tree là một cách thuận tiện để cài đặt DSU (Disjoint Set Union) persistent, dưới đây cũng cung cấp một ví dụ cài đặt Persistent DSU dựa trên Persistent Segment Tree.

```cpp
--8<-- "docs/ds/code/persistent-seg/persistent-seg_1.cpp"
```

## Tham khảo

<https://en.wikipedia.org/wiki/Persistent_data_structure>

<https://www.cnblogs.com/zinthos/p/3899565.html>
