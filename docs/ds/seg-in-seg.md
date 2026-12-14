author: Chrogeek, HeRaNO, Dev-XYS, Dev-jqe

## Ứng dụng phổ biến

Trong lập trình thi đấu, khi cần duy trì thông tin nhiều chiều, ta thường sử dụng cấu trúc cây lồng cây.

## Nguyên lý cài đặt

Dưới đây, ta xét cách dùng cây lồng cây để thực hiện cập nhật một điểm và truy vấn vùng trên mặt phẳng hai chiều. Xét cây phân đoạn (Segment Tree) lớp ngoài: các cây con của $n$ nút ở tầng đáy từ $1$ đến $n$ lần lượt đại diện cho cây phân đoạn của các hàng từ $1$ đến $n$. Khi đó, nút cha tương ứng của các nút tầng đáy này sẽ đại diện cho vùng hợp bởi các cây con của hai nút con của nó.

## Tính chất

### Độ phức tạp không gian

Thông thường, ta không thể tạo một cây phân đoạn con cho mọi nút của cây phân đoạn lớp ngoài vì bộ nhớ yêu cầu quá lớn. Cây lồng cây thường áp dụng chiến lược cấp phát nút động (dynamic node allocation). Với mỗi lần cập nhật, ta sẽ đi qua $\log{n}$ nút trên cây phân đoạn lớp ngoài, và trên cây con của mỗi nút lại liên quan đến $\log{n}$ nút, do đó không gian phát sinh tối đa cho một lần cập nhật là $\log^2{n}$.

### Độ phức tạp thời gian

Khi truy vấn, ta thực hiện $\log{n}$ thao tác trên cây phân đoạn lớp ngoài, mỗi lần lại thực hiện $\log{n}$ thao tác trên một cây phân đoạn lớp trong, nên độ phức tạp thời gian là $\log^2{n}$.
Thao tác cập nhật có độ phức tạp giống với thao tác truy vấn, cũng là $\log^2{n}$.

## Bài tập ví dụ kinh điển

[Mạch Thượng Hoa Khai (陌上花开)](https://www.luogu.com.cn/problem/P3810): Sắp xếp xử lý chiều thứ nhất, sau đó dùng cây lồng cây để duy trì chiều thứ hai và chiều thứ ba.

## Mã nguồn minh họa

Truy vấn chiều thứ hai

```cpp
int tree_query(int k, int l, int r, int x) {
  if (k == 0) return 0;
  if (1 <= l && r <= sec[x].y) return vec_query(ou_root[k], 1, p, 1, sec[x].z);
  int mid = l + r >> 1, res = 0;
  if (1 <= mid) res += tree_query(ou_ch[k][0], l, mid, x);
  if (sec[x].y > mid) res += tree_query(ou_ch[k][1], mid + 1, r, x);
  return res;
}
```

Cập nhật chiều thứ hai

```cpp
void tree_insert(int &k, int l, int r, int x) {
  if (k == 0) k = ++ou_tot;
  vec_insert(ou_root[k], 1, p, sec[x].z);
  if (l == r) return;
  int mid = l + r >> 1;
  if (sec[x].y <= mid)
    tree_insert(ou_ch[k][0], l, mid, x);
  else
    tree_insert(ou_ch[k][1], mid + 1, r, x);
}
```

Truy vấn chiều thứ ba

```cpp
int vec_query(int k, int l, int r, int x, int y) {
  if (k == 0) return 0;
  if (x <= l && r <= y) return data[k];
  int mid = l + r >> 1, res = 0;
  if (x <= mid) res += vec_query(ch[k][0], l, mid, x, y);
  if (y > mid) res += vec_query(ch[k][1], mid + 1, r, x, y);
  return res;
}
```

Cập nhật chiều thứ ba

```cpp
void vec_insert(int &k, int l, int r, int loc) {
  if (k == 0) k = ++tot;
  data[k]++;
  if (l == r) return;
  int mid = l + r >> 1;
  if (loc <= mid) vec_insert(ch[k][0], l, mid, loc);
  if (loc > mid) vec_insert(ch[k][1], mid + 1, r, loc);
}
```

## Thuật toán liên quan

Khi đối mặt với các bài toán có thông tin nhiều chiều, nếu đề bài không yêu cầu xử lý trực tuyến bắt buộc (online), ta còn có thể cân nhắc các thuật toán chia để trị như **chia để trị CDQ** hoặc **tìm kiếm nhị phân song song (Parallel Binary Search / 整体二分)** để tránh sử dụng các cấu trúc dữ liệu phức tạp và giảm độ khó khi cài đặt.
