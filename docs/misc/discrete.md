author: GavinZhengOI, PlanariaIce

## Giới thiệu

Rời rạc hóa (Discretization) là một kỹ thuật xử lý dữ liệu, về bản chất có thể xem như một dạng [Hash](../string/hash.md#tư-tưởng-của-hash), đảm bảo dữ liệu sau khi băm vẫn giữ nguyên quan hệ [thứ tự toàn phần/bán phần](../math/order-theory.md#tập-sắp-thứ-tự-bộ-phận) ban đầu.

Nói một cách dễ hiểu, nếu giá trị của dữ liệu quá lớn hoặc kiểu dữ liệu không hỗ trợ để dùng trực tiếp làm chỉ số mảng một cách thuận tiện, đồng thời chỉ có quan hệ lớn nhỏ tương đối giữa các phần tử ảnh hưởng đến kết quả cuối cùng, thì ta có thể xử lý dữ liệu theo thứ hạng; đó chính là rời rạc hóa.

Dữ liệu dùng để rời rạc hóa có thể là số nguyên lớn, số thực dấu phẩy động, string, v.v.

## Cài đặt

Rời rạc hóa mảng rồi thực hiện truy vấn là một tình huống ứng dụng phổ biến.

### Phương pháp 1

Thông thường trong mảng ban đầu sẽ có các phần tử trùng lặp; nói chung ta sẽ rời rạc hóa các phần tử giống nhau thành cùng một giá trị.

Cách thực hiện như sau:

1.  Tạo một bản sao của mảng ban đầu.

2.  Sắp xếp các giá trị trong bản sao theo thứ tự tăng dần.

3.  Loại bỏ các phần tử trùng lặp trong bản sao đã sắp xếp.

4.  Tìm vị trí của từng phần tử trong mảng ban đầu ở bản sao; vị trí đó chính là thứ hạng, dùng nó làm giá trị sau khi rời rạc hóa.

```cpp
// arr[i] là mảng ban đầu, phạm vi chỉ số là [1, n]

for (int i = 1; i <= n; ++i)  // bước 1
  tmp[i] = arr[i];
std::sort(tmp + 1, tmp + n + 1);                          // bước 2
int len = std::unique(tmp + 1, tmp + n + 1) - (tmp + 1);  // bước 3
for (int i = 1; i <= n; ++i)                              // bước 4
  arr[i] = std::lower_bound(tmp + 1, tmp + len + 1, arr[i]) - tmp;
```

Các thuật toán STL được sử dụng trong phần cài đặt tham khảo có thể xem tại [Thuật toán STL](../lang/csl/algorithm.md).

Tương tự, chúng ta cũng có thể rời rạc hóa [std::vector](../lang/csl/sequence-container.md#vector):

```cpp
// std::vector<int> arr;
std::vector<int> tmp(arr);  // tmp là một bản sao của arr
std::sort(tmp.begin(), tmp.end());
tmp.erase(std::unique(tmp.begin(), tmp.end()), tmp.end());
for (int i = 0; i < n; ++i)
  arr[i] = std::lower_bound(tmp.begin(), tmp.end(), arr[i]) - tmp.begin();
```

### Phương pháp 2

Tùy theo yêu cầu của bài toán, đôi khi các phần tử giống nhau sẽ được rời rạc hóa thành các giá trị khác nhau dựa theo thứ tự nhập vào.

Lúc này, việc tiếp tục dùng hàm `std::lower_bound()` để cài đặt sẽ hơi khó khăn, cần đổi sang một hướng tiếp cận khác:

1.  Tạo bản sao của mảng ban đầu, đồng thời ghi lại vị trí xuất hiện của mỗi phần tử.

2.  Sắp xếp bản sao theo giá trị tăng dần; khi giá trị bằng nhau, sắp xếp theo thứ tự xuất hiện tăng dần.

3.  Đặt các số sau khi rời rạc hóa trở lại mảng ban đầu.

```cpp
struct Data {
  int idx, val;

  bool operator<(const Data& o) const {
    if (val == o.val)
      return idx < o.idx;  // Khi giá trị bằng nhau, phần tử xuất hiện trước có
                           // giá trị sau rời rạc hóa nhỏ hơn
    return val < o.val;
  }
} tmp[MAXN];  // Cũng có thể dùng std::pair

for (int i = 1; i <= n; ++i) tmp[i] = Data{i, arr[i]};
std::sort(tmp + 1, tmp + n + 1);
for (int i = 1; i <= n; ++i) arr[tmp[i].idx] = i;
```

### Độ phức tạp

Đối với phương pháp 1, độ phức tạp loại bỏ phần tử trùng lặp là $O(n)$, độ phức tạp sắp xếp là $O(n \log n)$, và $n$ lần tìm kiếm cuối cùng có độ phức tạp $O(n \log n)$.

Đối với phương pháp 2, độ phức tạp sắp xếp là $O(n \log n)$.

Do đó, tổng độ phức tạp thời gian của cả hai phương pháp đều là $O(n \log n)$.

Độ phức tạp không gian là $O(n)$.

## Bài tập

-   [\[HAOI2014\] Dán áp phích](https://www.luogu.com.cn/problem/P3740)
-   [\[NOI2015\] Phân tích chương trình tự động](https://www.luogu.com.cn/problem/P1955)
