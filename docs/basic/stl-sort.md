Trang này sẽ giới thiệu ngắn gọn các thuật toán sắp xếp được cài đặt trong thư viện chuẩn của C và C++.

Ngoại trừ các hàm đã được ghi chú riêng, các hàm được liệt kê trong trang này mặc định được định nghĩa trong tệp tiêu đề `<algorithm>`.

## qsort

Xem thêm: [`qsort`](https://zh.cppreference.com/w/c/algorithm/qsort), [`std::qsort`](https://zh.cppreference.com/w/cpp/algorithm/qsort)

Hàm này là hàm sắp xếp mảng tổng quát của thư viện chuẩn C, thuật toán cụ thể do trình cài đặt thư viện quyết định, được định nghĩa trong `<stdlib.h>`. Trong thư viện chuẩn C++, hàm này được định nghĩa trong `<cstdlib>`.

???+ warning "Chú ý[^note2]"
    Mặc dù hàm này có tên là `qsort`, nhưng cả chuẩn C và chuẩn POSIX đều không yêu cầu hàm này phải sử dụng [Sắp xếp nhanh](./quick-sort.md), và cũng chưa từng đảm bảo bất kỳ độ phức tạp hay tính ổn định nào.

### Hàm so sánh của qsort và bsearch

Hàm `qsort` có bốn tham số: tên mảng, số lượng phần tử, kích thước phần tử, và quy tắc so sánh. Trong đó, quy tắc so sánh được quyết định bởi hàm so sánh được chỉ định; chỉ định các hàm so sánh khác nhau có thể thực hiện các quy tắc sắp xếp khác nhau.

Tham số của hàm so sánh được giới hạn là hai tham số có kiểu `const void *`. Giá trị trả về được quy định là số dương, số âm và 0.

Một ví dụ về cách viết hàm so sánh là:

```c
int compare(const void* p1, const void* p2)  // Hàm so sánh cho mảng kiểu int
{
  int* a = (int*)p1;
  int* b = (int*)p2;
  if (*a > *b)
    return 1;  // Trả về số dương biểu thị a lớn hơn b
  else if (*a < *b)
    return -1;  // Trả về số âm biểu thị a nhỏ hơn b
  else
    return 0;  // Trả về 0 biểu thị a và b tương đương
}
```

Chú ý: Việc dùng hiệu của hai phần tử làm giá trị trả về thay cho số dương và số âm là một lỗi viết điển hình, vì làm như vậy có thể dẫn đến lỗi tràn số.

Dưới đây là một ví dụ về sắp xếp struct:

```c
struct eg  // Struct ví dụ
{
  int e;
  int g;
};

// Hàm so sánh cho mảng kiểu struct eg: sắp xếp theo thành phần e
int compare(const void* p1, const void* p2) {
  struct eg* a = (struct eg*)p1;
  struct eg* b = (struct eg*)p2;
  if (a->e > b->e)
    return 1;  // Trả về số dương biểu thị a lớn hơn b
  else if (a->e < b->e)
    return -1;  // Trả về số âm biểu thị a nhỏ hơn b
  else
    return 0;  // Trả về 0 biểu thị a và b tương đương
}
```

Ở đây cũng có thể thấy, tương đương không có nghĩa là bằng nhau, mà chỉ có nghĩa là hai phần tử tương đương nhau dưới quy tắc so sánh này.

## std::sort

Xem thêm: [`std::sort`](https://zh.cppreference.com/w/cpp/algorithm/sort)

Cách dùng:

```cpp
// a[0] .. a[n - 1] là dãy số cần sắp xếp
// Sắp xếp tại chỗ mảng a theo thứ tự tăng dần
std::sort(a, a + n);

// cmp là hàm so sánh tự định nghĩa
std::sort(a, a + n, cmp);
```

Chú ý: Giá trị trả về của hàm so sánh trong `sort` là `true` và `false`, dùng `true` và `false` để biểu thị quan hệ lớn nhỏ (thứ tự trước sau) giữa hai phần tử, điều này hoàn toàn khác với ngữ nghĩa hàm so sánh ba giá trị của `qsort`. Chi tiết xem trong tài liệu của `sort` được dẫn ở trên.

Nếu `cmp` định nghĩa một thứ tự yếu nghiêm ngặt (strict weak ordering), khi chuyển sang quy tắc so sánh ba giá trị của `qsort` cần trả về `cmp(a,b) ? -1 : cmp(b,a) ? 1 : 0`, các phần tử tương đương bắt buộc phải trả về 0.

Hàm `std::sort` là hàm sắp xếp của thư viện C++ được sử dụng phổ biến hơn. Tham số cuối cùng của hàm này là hàm so sánh hai ngôi; khi không chỉ định hàm `cmp`, mặc định sắp xếp theo thứ tự tăng dần.

Trong các chuẩn C++ cũ hơn, nó chỉ yêu cầu độ phức tạp thời gian **trung bình** đạt $O(n\log n)$. Chuẩn C++11 và các chuẩn về sau yêu cầu độ phức tạp thời gian **trong trường hợp xấu nhất** đạt $O(n\log n)$.

Chuẩn C++ không quy định nghiêm ngặt thuật toán cài đặt của hàm này, cách cài đặt cụ thể phụ thuộc vào thư viện chuẩn. Ví dụ, các bản cài đặt trong [libstdc++ 14.2.0](https://github.com/gcc-mirror/gcc/blob/releases/gcc-14.2.0/libstdc%2B%2B-v3/include/bits/stl_algo.h#L1876-L1908) và [libc++ 20.1.8](https://github.com/llvm/llvm-project/blob/llvmorg-20.1.8/libcxx/include/__algorithm/sort.h#L709-L727) đều sử dụng [Introsort](./quick-sort.md#introsort-sắp-xếp-nội-tỉnh).

## std::nth\_element

Xem thêm: [`std::nth_element`](https://zh.cppreference.com/w/cpp/algorithm/nth_element)

Cách dùng:

```cpp
std::nth_element(first, nth, last);
std::nth_element(first, nth, last, cmp);
```

Hàm này sắp xếp lại các phần tử trong `[first, last)`, đưa phần tử mà `nth` trỏ tới thành phần tử sẽ xuất hiện tại vị trí đó sau khi `[first, last)` được sắp xếp. Mọi phần tử đứng trước phần tử `nth` mới này đều nhỏ hơn hoặc bằng mọi phần tử đứng sau phần tử `nth` mới.

Cách cài đặt cụ thể do thư viện chuẩn quyết định; các cài đặt phổ biến sử dụng các thuật toán như [Quickselect](https://en.wikipedia.org/wiki/Quickselect) hoặc [Introselect](https://en.wikipedia.org/wiki/Introselect), sau mỗi lần phân hoạch chỉ tiếp tục xử lý một phía có chứa vị trí mục tiêu.

Đối với cả hai cách dùng trên, chuẩn C++ yêu cầu độ phức tạp thời gian trung bình của nó là $O(n)$, trong đó $n$ là `std::distance(first, last)`.

Nó thường được dùng để xây dựng [K-D Tree](../ds/kdt.md).

## std::stable\_sort

Xem thêm: [`std::stable_sort`](https://zh.cppreference.com/w/cpp/algorithm/stable_sort)

Cách dùng:

```cpp
std::stable_sort(first, last);
std::stable_sort(first, last, cmp);
```

Sắp xếp ổn định, đảm bảo vị trí tương đối của các phần tử bằng nhau sau khi sắp xếp giống với dãy ban đầu.

Độ phức tạp thời gian là $O(n\log^2 n)$, khi có thêm bộ nhớ phụ khả dụng, độ phức tạp là $O(n\log n)$.

## std::partial\_sort

Xem thêm: [`std::partial_sort`](https://zh.cppreference.com/w/cpp/algorithm/partial_sort)

Cách dùng:

```cpp
// mid = first + k
std::partial_sort(first, mid, last);
std::partial_sort(first, mid, last, cmp);
```

Chọn ra `k` phần tử đứng đầu nhất theo thứ tự sắp xếp của `cmp` từ `[first,last)`, sắp xếp chúng và đặt vào `[first,mid)`; thứ tự của phần còn lại không được đảm bảo. Khi không chỉ định hàm `cmp`, mặc định sắp xếp theo thứ tự tăng dần.

Độ phức tạp: khoảng $(\textit{last}-\textit{first})\log(\textit{mid}-\textit{first})$ lần gọi `cmp`.

Nguyên lý:

Ý tưởng của `std::partial_sort` là: thực hiện thao tác `make_heap()` lên đoạn `[first, mid)` trong container ban đầu để dựng một max-heap, sau đó so sánh từng phần tử trong `[mid, last)` với `first`, đảm bảo phần tử tại `first` là giá trị lớn nhất trong heap. Nếu phần tử đang xét nhỏ hơn giá trị lớn nhất đó, thì hoán đổi vị trí hai phần tử và điều chỉnh lại các phần tử trong `[first, mid)` để duy trì tính chất max-heap. Sau khi so sánh xong, thực hiện một lần Heap Sort `sort_heap()` lên các phần tử trong `[first, mid)` để sắp xếp chúng theo thứ tự tăng dần. Chú ý rằng thứ tự heap và thứ tự tăng dần là khác nhau.

## Tự định nghĩa phép so sánh

Xem thêm: [Nạp chồng toán tử](https://zh.cppreference.com/w/cpp/language/operators)

Các kiểu dữ liệu dựng sẵn (như `int`) và struct do người dùng định nghĩa cho phép tùy chỉnh hàm so sánh được sử dụng khi gọi các hàm sắp xếp của STL. Khi gọi hàm đó, có thể truyền vào tham số cuối cùng một hàm thực hiện phép so sánh hai ngôi.

Đối với struct do người dùng định nghĩa, trước khi sử dụng hàm sắp xếp của STL trên nó, bắt buộc phải định nghĩa ít nhất một loại toán tử quan hệ, hoặc cung cấp hàm so sánh hai ngôi khi gọi hàm. Thông thường khuyến nghị định nghĩa `operator<`.[^note1]

Ví dụ:

```cpp
int a[1009], n = 10;
// ...
std::sort(a + 1, a + 1 + n);                  // Sắp xếp tăng dần
std::sort(a + 1, a + 1 + n, greater<int>());  // Sắp xếp giảm dần
```

```cpp
struct data {
  int a, b;

  bool operator<(const data rhs) const {
    return (a == rhs.a) ? (b < rhs.b) : (a < rhs.a);
  }
} da[1009];

bool cmp(const data u1, const data u2) {
  return (u1.a == u2.a) ? (u1.b > u2.b) : (u1.a > u2.a);
}

// ...
std::sort(
    da + 1,
    da + 1 +
        10);  // Dùng toán tử < được định nghĩa trong struct, sắp xếp tăng dần
std::sort(da + 1, da + 1 + 10,
          cmp);  // Dùng hàm cmp để so sánh, sắp xếp giảm dần
```

### Thứ tự yếu nghiêm ngặt

Xem thêm: [Ứng dụng trong C++ - Lý thuyết thứ tự](../math/order-theory.md#ứng-dụng-trong-c)

Toán tử dùng để sắp xếp bắt buộc phải thỏa mãn [Thứ tự yếu nghiêm ngặt](../math/order-theory.md#quan-hệ-hai-ngôi), nếu không sẽ xảy ra các tình huống không lường trước được (như lỗi thực thi runtime error, không thể sắp xếp đúng).

Các cách làm sai phổ biến:

-   Dùng `<=` để định nghĩa toán tử nhỏ hơn trong sắp xếp.
-   Khi gọi toán tử sắp xếp, đọc mảng bên ngoài có giá trị có thể thay đổi (thường gặp trong các thuật toán đường đi ngắn nhất).
-   Dùng kết quả so sánh giá trị lớn nhất hoặc nhỏ nhất của nhiều số làm toán tử sắp xếp (như lỗi kinh điển trong bài Hoàng hậu / Lập lịch gia công sản xuất).

## Liên kết ngoài

-   [Bàn sơ lược về ứng dụng của sắp xếp đổi chỗ phần tử kề nhau và các vấn đề cần lưu ý](https://ouuan.github.io/浅谈邻项交换排序的应用以及需要注意的问题/)

## Tài liệu tham khảo và chú thích

[^note1]: Bởi vì phần lớn các thuật toán chuẩn mặc định dùng `operator<` để so sánh.

[^note2]: [qsort, qsort\_s - cppreference.com](https://en.cppreference.com/c/algorithm/qsort)
