author: Dev-jqe, HeRaNO, huaruoji

## Ứng dụng phổ biến

Trong lập trình thi đấu, khi cần duy trì thông tin đa chiều, ta thường sử dụng cấu trúc cây lồng cây (tree-in-tree). Nếu cần duy trì phần tử đứng trước (tiền nhiệm), phần tử đứng sau (hậu nhiệm), phần tử lớn thứ $k$, thứ hạng (rank) của một số, hoặc hỗ trợ thêm và xóa, ta thường cần dùng đến cây cân bằng, tức là Cây phân đoạn (Segment Tree) lồng cây cân bằng.

## Quy trình

Dưới đây lấy bài toán **Cây cân bằng (二逼平衡树)** làm ví dụ để giải thích nguyên lý cài đặt.

Khi khởi tạo, cây phân đoạn ở lớp ngoài được xây dựng như bình thường, sau đó tạo một cây cân bằng cho mỗi nút để chứa dãy con mà nút đó quản lý. Ta có thể lần lượt chèn từng phần tử của dãy vào; mỗi khi đi qua một nút của cây phân đoạn, ta thêm phần tử đó vào cây cân bằng của nút tương ứng.

Thao tác 1: Tìm thứ hạng (rank) của một giá trị trong một đoạn: cây phân đoạn lớp ngoài truy vấn như bình thường, cây cân bằng tại các nút thuộc đoạn truy vấn sẽ trả về số lượng phần tử nhỏ hơn giá trị đó, khi hợp nhất các đoạn ta chỉ cần lấy tổng. Cuối cùng cộng thêm $1$ vào giá trị trả về, đó chính là thứ hạng của giá trị đó trong đoạn.

Thao tác 2: Tìm giá trị có thứ hạng $k$ trong một đoạn: có thể áp dụng chiến lược tìm kiếm nhị phân. Một giá trị có thể xuất hiện nhiều lần, tương ứng với một khoảng thứ hạng, và có những giá trị không tồn tại trong dãy ban đầu. Do đó, tương tự như thao tác 1, ta dùng số lượng phần tử nhỏ hơn giá trị đó làm căn cứ để tìm kiếm nhị phân thì sẽ tìm được đáp án.

Thao tác 3: Thay thế một số bằng một số khác: ta chỉ cần xóa số cũ trong tất cả các cây cân bằng có chứa nó, sau đó chèn số mới vào. Lớp ngoài vẫn thực hiện thao tác cây phân đoạn như bình thường.

Thao tác 4: Tìm phần tử đứng trước (tiền nhiệm) của một giá trị trong một đoạn: cây phân đoạn lớp ngoài truy vấn như bình thường, cây cân bằng tại các nút thuộc đoạn truy vấn trả về tiền nhiệm của giá trị đó, khi hợp nhất kết quả các đoạn ta chỉ cần lấy giá trị lớn nhất.

## Tính chất

### Độ phức tạp không gian

Mỗi phần tử được thêm vào $O(\log n)$ cây cân bằng, nên độ phức tạp không gian là $O((n + q)\log{n})$.

### Độ phức tạp thời gian

-   Các thao tác 1, 3, 4 thực hiện $O(\log{n})$ lần thao tác trên cây phân đoạn lớp ngoài, mỗi lần lại thực hiện $O(\log{n})$ lần thao tác trên một cây cân bằng lớp trong, do đó độ phức tạp thời gian là $O(\log^2{n})$.
-   Đối với thao tác 2, có thêm một bước tìm kiếm nhị phân nên độ phức tạp là $O(\log^3{n})$.

## Bài tập ví dụ kinh điển

[Cây cân bằng (二逼平衡树)](https://loj.ac/problem/106): Lớp ngoài là cây phân đoạn, lớp trong là cây cân bằng.

## Cài đặt

Phần mã nguồn cây cân bằng vui lòng tham khảo [Splay](./splay.md) và các mục liên quan khác.

Thao tác 1:

```cpp
int vec_rank(int k, int l, int r, int x, int y, int t) {
  if (x <= l && r <= y) {
    return spy[k].chk_rank(t);
  }
  int mid = l + r >> 1;
  int res = 0;
  if (x <= mid) res += vec_rank(k << 1, l, mid, x, y, t);
  if (y > mid) res += vec_rank(k << 1 | 1, mid + 1, r, x, y, t);
  if (x <= mid && y > mid) res--;
  return res;
}
```

Thao tác 2:

```cpp
int el = 0, er = 100000001, emid;
while (el != er) {
  emid = el + er >> 1;
  if (vec_rank(1, 1, n, tl, tr, emid) - 1 < tk)
    el = emid + 1;
  else
    er = emid;
}
printf("%d\n", el - 1);
```

Thao tác 3:

```cpp
void vec_chg(int k, int l, int r, int loc, int x) {
  int t = spy[k].find(dat[loc]);
  spy[k].dele(t);
  spy[k].insert(x);
  if (l == r) return;
  int mid = l + r >> 1;
  if (loc <= mid) vec_chg(k << 1, l, mid, loc, x);
  if (loc > mid) vec_chg(k << 1 | 1, mid + 1, r, loc, x);
}
```

Thao tác 4:

```cpp
int vec_front(int k, int l, int r, int x, int y, int t) {
  if (x <= l && r <= y) return spy[k].chk_front(t);
  int mid = l + r >> 1;
  int res = 0;
  if (x <= mid) res = max(res, vec_front(k << 1, l, mid, x, y, t));
  if (y > mid) res = max(res, vec_front(k << 1 | 1, mid + 1, r, x, y, t));
  return res;
}
```

## Thuật toán liên quan

Khi gặp các bài toán có thông tin đa chiều, nếu đề bài không yêu cầu xử lý trực tuyến (online), ta còn có thể cân nhắc các thuật toán chia để trị như [CDQ](../misc/cdq-divide.md) hoặc [Tìm kiếm nhị phân song song (Parallel Binary Search)](../misc/parallel-binsearch.md) để tránh phải dùng các cấu trúc dữ liệu phức tạp, qua đó giảm độ khó khi cài đặt.
