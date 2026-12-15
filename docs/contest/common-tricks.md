author: H-J-Granger, Ir1d, ChungZH, Marcythm, StudyingFather, billchenchina, Suyun514, Psycho7, greyqz, Xeonacid, partychicken

Trang này chủ yếu liệt kê một số mẹo nhỏ trong lập trình thi đấu.

## Tận dụng tính cục bộ

Tính cục bộ (locality) đề cập đến việc chương trình có xu hướng truy cập các mục dữ liệu nằm gần các mục dữ liệu vừa được truy cập gần đây, hoặc chính các mục dữ liệu vừa được truy cập gần đây. Tính cục bộ được chia thành tính cục bộ theo thời gian (temporal locality) và tính cục bộ theo không gian (spatial locality).

Để biết thêm chi tiết, bạn có thể tham khảo [Trải vòng lặp (Loop Unroll)](../lang/optimizations.md#mở-rộng-vòng-lặp-loop-unroll), [Tối ưu hóa bố cục mã (Code Layout Optimizations)](../lang/optimizations.md#tối-ưu-hóa-bố-cục-mã-code-layout-optimizations) và các nội dung liên quan.

## Định nghĩa macro vòng lặp

Đoạn mã sau có thể được rút gọn bằng cách sử dụng định nghĩa macro:

```cpp
for (int i = 0; i < N; i++) {
  // Nội dung vòng lặp được lược bỏ
}

// Rút gọn bằng macro
#define f(x, y, z) for (int x = (y), __ = (z); x < __; ++x)

// Khi viết vòng lặp như vậy, có thể rút gọn thành `f(i, 0, N)`. Ví dụ:
// a is a STL container
f(i, 0, a.size()) { ... }
```

Ngoài ra, xin giới thiệu một định nghĩa macro khá hữu ích:

```cpp
#define _rep(i, a, b) for (int i = (a); i <= (b); ++i)
```

## Tận dụng namespace

Sử dụng namespace giúp chương trình dễ đọc hơn và thuận tiện cho việc gỡ lỗi (debug).

??? note "Bài tập ví dụ: NOI 2018 Đồ Long Dũng Sĩ"
    ```cpp
    // Code ăn 40 điểm thành phần bài NOI 2018 Đồ Long Dũng Sĩ
    #include <algorithm>
    #include <cmath>
    #include <cstring>
    #include <iostream>
    using namespace std;
    long long n, m, a[100005], p[100005], aw[100005], atk[100005];
    
    namespace one_game {
    // Thực ra trong namespace cũng có thể khai báo biến
    void solve() {
      for (int y = 0;; y++)
        if ((a[1] + p[1] * y) % atk[1] == 0) {
          cout << (a[1] + p[1] * y) / atk[1] << endl;
          return;
        }
    }
    }  // namespace one_game
    
    namespace p_1 {
    void solve() {
      if (atk[1] == 1) {  // solve 1-2
        sort(a + 1, a + n + 1);
        cout << a[n] << endl;
        return;
      } else if (m == 1) {  // solve 3-4
        long long k = atk[1], kt = ceil(a[1] * 1.0 / k);
        for (int i = 2; i <= n; i++)
          k = aw[i - 1], kt = max(kt, (long long)ceil(a[i] * 1.0 / k));
        cout << k << endl;
      }
    }
    }  // namespace p_1
    
    int main() {
      int T;
      cin >> T;
      while (T--) {
        memset(a, 0, sizeof(a));
        memset(p, 0, sizeof(p));
        memset(aw, 0, sizeof(aw));
        memset(atk, 0, sizeof(atk));
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) cin >> p[i];
        for (int i = 1; i <= n; i++) cin >> aw[i];
        for (int i = 1; i <= m; i++) cin >> atk[i];
        if (n == 1 && m == 1)
          one_game::solve();  // solve 8-13
        else if (p[1] == 1)
          p_1::solve();  // solve 1-4 or 14-15
        else
          cout << -1 << endl;
      }
      return 0;
    }
    ```

## Sử dụng macro để gỡ lỗi

Khi kiểm thử ở máy cục bộ (local), lập trình viên thường thêm các câu lệnh gỡ lỗi (debug). Nhưng khi cần nộp bài lên OJ, để đầu ra của các câu lệnh gỡ lỗi không làm ảnh hưởng đến việc hệ thống đánh giá kết quả đầu ra của chương trình, ta phải xóa hết chúng đi, rất tốn thời gian. Lúc này ta có thể định nghĩa macro để tiết kiệm thời gian. Khung chương trình đại khái sẽ như sau:

```cpp
#define DEBUG
#ifdef DEBUG
// do something when DEBUG is defined
#endif
// or
#ifndef DEBUG
// do something when DEBUG isn't defined
#endif
```

`#ifdef` sẽ kiểm tra xem trong chương trình có định danh tương ứng được `#define` hay không; nếu có định nghĩa, nó sẽ thực thi các câu lệnh phía sau. Còn `#ifndef` sẽ thực thi các câu lệnh phía sau trong trường hợp định danh tương ứng chưa được định nghĩa.

Như vậy, chỉ cần viết mã dùng để gỡ lỗi trong `#ifdef DEBUG` và viết mã thực sự để nộp bài trong `#ifndef DEBUG`, ta có thể kiểm thử dễ dàng trên máy cục bộ. Khi nộp chương trình, chỉ cần chú thích (comment) dòng `#define DEBUG` đi là được. Ngoài ra, ta cũng có thể không định nghĩa định danh trong chương trình, mà định nghĩa định danh `DEBUG` lúc biên dịch thông qua tùy chọn biên dịch `-DDEBUG`. Như vậy khi nộp bài sẽ không cần sửa mã nguồn chương trình.

Nhiều OJ đã bật sẵn tùy chọn biên dịch `-DONLINE_JUDGE`, tận dụng tốt đặc điểm này có thể tiết kiệm được khá nhiều thời gian.

## Đối chiếu kết quả (Stress Test)

Đối chiếu kết quả là một phương pháp kiểm chứng hoặc gỡ lỗi, giúp kiểm tra tính đúng đắn của chương trình thông qua việc so sánh đầu ra của hai chương trình. Ta có thể so sánh đầu ra của chương trình mình với đầu ra của chương trình khác để phán đoán xem chương trình của mình có đúng hay không.

Việc đối chiếu cần thực hiện lặp đi lặp lại, do đó cần dùng tập lệnh xử lý hàng loạt (batch) để tự động hóa.

Cụ thể, việc đối chiếu cần một [trình sinh dữ liệu](../tools/testlib/generator.md) và hai chương trình cần so sánh đầu ra.

Mỗi lần chạy trình sinh dữ liệu sẽ ghi dữ liệu vừa tạo vào tệp đầu vào, thông qua chuyển hướng (redirection) để hai chương trình đọc dữ liệu và ghi đầu ra vào các tệp chỉ định, cuối cùng sử dụng lệnh `fc` trên Windows (lệnh `diff` trên Linux) để so sánh các tệp nhằm kiểm tra tính đúng đắn của chương trình. Nếu phát hiện chương trình bị sai, ta có thể sử dụng trực tiếp bộ dữ liệu vừa sinh ra đó để gỡ lỗi.

Khung chương trình đối chiếu đại khái như sau:

```cpp
#include <cstdio>
#include <cstdlib>

int main() {
  // For Windows
  // Khi đối chiếu không bật nhập xuất bằng tệp
  // Tất nhiên, đoạn chương trình này cũng có thể viết lại dưới dạng tập lệnh
  // batch
  while (true) {
    system("gen.exe > test.in");  // Trình sinh dữ liệu ghi dữ liệu vừa tạo vào
                                  // tệp đầu vào
    system("test1.exe < test.in > a.out");  // Lấy đầu ra của chương trình 1
    system("test2.exe < test.in > b.out");  // Lấy đầu ra của chương trình 2
    if (system("fc a.out b.out")) {
      // Dòng lệnh này so sánh đầu ra
      // fc trả về 0 khi đầu ra giống nhau, ngược lại biểu thị có chỗ khác biệt
      system("pause");  // Tiện cho việc xem chỗ khác biệt
      return 0;
      // Dữ liệu đầu vào này đã được lưu trong tệp test.in, có thể dùng trực
      // tiếp để gỡ lỗi
    }
  }
}
```

## Memory Pool (Bể bộ nhớ)

Khi cấp phát bộ nhớ động, việc sử dụng `new`/`malloc` thường xuyên sẽ tiêu tốn nhiều thời gian và không gian, thậm chí tạo ra nhiều phân mảnh bộ nhớ làm giảm hiệu năng của chương trình, có thể khiến một chương trình vốn đúng bị TLE/MLE.

Lúc này ta cần sử dụng kỹ thuật «Memory Pool» (bể bộ nhớ): trước khi thực sự sử dụng bộ nhớ, xin cấp phát trước một lượng bộ nhớ có kích thước nhất định để dự phòng. Khi cần cấp phát động thì lấy trực tiếp một khối từ vùng nhớ dự phòng đó.

Trong đa số các bài toán OI, ta có thể tính trước lượng bộ nhớ tối đa cần sử dụng và xin cấp phát một lần duy nhất.

Ví dụ:

```cpp
// Xin cấp phát động mảng số nguyên có dấu 32-bit:
int* newarr(int sz) {
  static int pool[MAXN], *allocp = pool;
  return allocp += sz, allocp - sz;
}

// Mã tạo nút động cho Cây phân đoạn (Segment Tree):
Node* newnode() {
  static Node pool[MAXN << 1], *allocp = pool - 1;
  return ++allocp;
}
```

## Tài liệu tham khảo

[Nhật báo Luogu #86](https://studyingfather.blog.luogu.org/some-coding-tips-for-oiers)

《算法竞赛入门经典 习题与解答》
