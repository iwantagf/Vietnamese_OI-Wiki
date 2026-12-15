author: i-Yirannn, Xeonacid, ouuan

## Giới thiệu

`std::bitset` là một container có kích thước cố định lưu trữ các giá trị `0/1` trong thư viện chuẩn. Nói một cách chặt chẽ, nó không thuộc về STL.

??? note "bitset và STL"
    > The C++ standard library provides some special container classes, the so-called container adapters (stack, queue, priority queue). In addition, a few classes provide a container-like interface (for example, strings, bitsets, and valarrays). All these classes are covered separately.1 Container adapters and bitsets are covered in Chapter 12.
    >
    > The C++ standard library provides not only the containers for the STL framework but also some containers that fit some special needs and provide simple, almost self-explanatory, interfaces. You can group these containers into either the so-called container adapters, which adapt standard STL containers to fit special needs, or a bitset, which is a containers for bits or Boolean values. There are three standard container adapters: stacks, queues, and priority queues. In priority queues, the elements are sorted automatically according to a sorting criterion. Thus, the "next" element of a priority queue is the element with the "highest" value. A bitset is a bitfield with an arbitrary but fixed number of bits. Note that the C++ standard library also provides a special container with a variable size for Boolean values: vector.
    
    ——Trích từ 《The C++ Standard Library 2nd Edition》
    
    Từ đây có thể thấy, `bitset` không thuộc STL, mà là một "Special Container" trong thư viện chuẩn. Trên thực tế, với tư cách là một container, nó cũng không đáp ứng các yêu cầu của container STL. Nếu gọi nó là adapter, nó cũng không phụ thuộc vào các container STL khác làm tầng cài đặt bên dưới.

Do địa chỉ bộ nhớ được đánh địa chỉ theo byte (`byte`), chứ không phải theo bit (`bit`), nên một biến kiểu `bool`, mặc dù chỉ có thể biểu diễn `0/1`, vẫn chiếm 1 byte bộ nhớ.

`bitset` thông qua tối ưu hóa cố định giúp 8 bit trong một byte có thể lưu trữ riêng biệt 8 giá trị `0/1`.

Đối với một biến `int` 4 byte, xét theo ý nghĩa chỉ lưu `0/1`, không gian mà `bitset` chiếm dụng chỉ bằng $\frac{1}{32}$ của nó, và khi tính toán một số thông tin, thời gian cần thiết cũng chỉ bằng $\frac 1{32}$.

Trong một số trường hợp, `bitset` có thể nâng cao hiệu suất chạy của chương trình. Việc nó tối ưu hóa độ phức tạp hay hằng số tùy thuộc vào góc độ tính toán độ phức tạp. Thông thường độ phức tạp của `bitset` có các cách ký hiệu sau: (giả sử độ phức tạp ban đầu là $O(n)$)

1.  $O(n)$, cách ký hiệu này cho rằng `bitset` hoàn toàn không tối ưu hóa độ phức tạp.
2.  $O(\frac n{32})$, cách ký hiệu này chưa thật sự chặt chẽ (trong độ phức tạp không nên xuất hiện hằng số), nhưng thể hiện được việc `bitset` có thể tối ưu thời gian xuống còn $\frac 1{32}$.
3.  $O(\frac n w)$, trong đó $w=32$ (số bit của máy tính), cách ký hiệu này được chấp nhận rộng rãi hơn.
4.  $O(\frac n {\log w})$, trong đó $w$ là kích thước của một biến kiểu số nguyên trên máy tính.

Ngoài ra, một bản đặc biệt hóa của `vector` là `vector<bool>` có cách lưu trữ giống hệt `bitset`, điểm khác biệt là nó hỗ trợ cấp phát không gian động, còn `bitset` thì giống như mảng tĩnh thông thường của chúng ta, được cấp phát sẵn tại thời điểm biên dịch. Tuy nhiên, `bitset` có một số hàm thư viện rất hữu ích, không chỉ tiện lợi mà đôi khi còn có thể thực hiện SIMD qua đó giảm hằng số. Bên cạnh đó, một phần hành vi của `vector<bool>` không nhất quán với `vector` (ví dụ đối với `std::vector<bool> vec`, `&vec[0] + i` không bằng `&vec[i]`). Vì vậy, thông thường không sử dụng `vector<bool>`.

## Cách sử dụng

Tham khảo [std::bitset - cppreference.com](https://en.cppreference.com/w/cpp/utility/bitset).

### Tệp tiêu đề

```cpp
#include <bitset>
```

### Chỉ định kích thước

```cpp
std::bitset<1000> bs;  // a bitset with 1000 bits
```

### Hàm tạo (Constructor)

-   `bitset()`: mọi bit đều là `false`.
-   `bitset(unsigned long val)`: thiết lập thành dạng nhị phân của `val`.
-   `bitset(const string& str)`: thiết lập thành string $01$ `str`.

### Toán tử

-   `operator []`: truy cập một bit cụ thể.

-   `operator ==`/`operator !=`: so sánh nội dung của hai `bitset` có hoàn toàn giống nhau hay không.

-   `operator &`/`operator &=`/`operator |`/`operator |=`/`operator ^`/`operator ^=`/`operator ~`: thực hiện các phép toán bit AND / OR / XOR / NOT.

    Lưu ý: **`bitset` chỉ có thể thực hiện phép toán bit với `bitset`**, nếu muốn thực hiện phép toán bit với kiểu số nguyên, trước tiên phải chuyển kiểu số nguyên sang `bitset`.

-   `operator <<`/`operator >>`/`operator <<=`/`operator >>=`: thực hiện phép dịch trái / dịch phải nhị phân.

Ngoài ra, `bitset` còn hỗ trợ luồng nhập xuất (stream IO) của C++, bạn có thể nhập xuất thông qua `cin/cout`.

### Hàm thành viên

-   `count()`: trả về số lượng bit `true`.
-   `size()`: trả về kích thước của `bitset`.
-   `test(pos)`: có tác dụng giống như `at()` trong `vector`, điểm khác biệt so với toán tử `[]` là có kiểm tra vượt quá giới hạn (out-of-bounds check).
-   `any()`: nếu tồn tại một bit nào đó là `true` thì trả về `true`, ngược lại trả về `false`.
-   `none()`: nếu tất cả các bit đều là `false` thì trả về `true`, ngược lại trả về `false`.
-   `all()`: nếu tất cả các bit đều là `true` thì trả về `true`, ngược lại trả về `false`.
-   1.  `set()`: đặt toàn bộ `bitset` thành `true`.
    2.  `set(pos, val = true)`: đặt một bit nào đó thành `true`/`false`.
-   1.  `reset()`: đặt toàn bộ `bitset` thành `false`.
    2.  `reset(pos)`: đặt một bit nào đó thành `false`. Tương đương với `set(pos, false)`.
-   1.  `flip()`: đảo ngược từng bit. ($0\leftrightarrow1$, tương đương với việc XOR với một `bitset` toàn bit $1$)
    2.  `flip(pos)`: đảo ngược một bit nào đó.
-   `to_string()`: trả về biểu diễn dạng string sau khi chuyển đổi.
-   `to_ulong()`: trả về biểu diễn dạng `unsigned long` sau khi chuyển đổi (`long` trên hệ thống NT và POSIX 32-bit giống với `int`, trên hệ thống POSIX 64-bit giống với `long long`).
-   `to_ullong()`: (từ **C++11** trở đi) trả về biểu diễn dạng `unsigned long long` sau khi chuyển đổi.

Ngoài ra, trong libstdc++ có một số hàm thành viên nội bộ khá hữu ích[^bitset1]:

-   `_Find_first()`: trả về chỉ số của bit `true` đầu tiên trong `bitset`, nếu không có bit `true` nào thì trả về kích thước của `bitset`.
-   `_Find_next(pos)`: trả về chỉ số của bit `true` đầu tiên đứng sau `pos` (vị trí có chỉ số lớn hơn hẳn `pos`), nếu sau `pos` không có bit `true` nào thì trả về kích thước của `bitset`.

## Ứng dụng

### [「LibreOJ β Round #2」Tham lam chỉ qua được test mẫu](https://loj.ac/problem/515)

Bài này có thể làm bằng quy hoạch động (DP), công thức chuyển trạng thái rất đơn giản:

$f(i,j)$ biểu thị tổng bình phương của $i$ số đầu tiên có thể bằng $j$ hay không, khi đó $f(i,j)=\bigvee\limits_{k=a}^bf(i-1,j-k^2)$ (lấy phép OR lại).

Nhưng độ phức tạp nếu làm trực tiếp là $O(n^5)$, (trông có vẻ) không qua được.

Nhận thấy có thể dùng `bitset` để tối ưu, chỉ cần dịch trái rồi OR lại là được:

??? note "Lịch sử nộp bài: [std::bitset](https://loj.ac/submission/395274)"
    ```cpp
    #include <bitset>
    #include <cstdio>
    #include <iostream>
    
    using namespace std;
    
    constexpr int N = 101;
    
    int n, a[N], b[N];
    bitset<N * N * N> f[N];
    
    int main() {
      int i, j;
    
      cin >> n;
    
      for (i = 1; i <= n; ++i) cin >> a[i] >> b[i];
    
      f[0][0] = 1;
    
      for (i = 1; i <= n; ++i) {
        for (j = a[i]; j <= b[i]; ++j) {
          f[i] |= (f[i - 1] << (j * j));
        }
      }
    
      cout << f[n].count();
    
      return 0;
    }
    ```

Do cài đặt của libstdc++ nén `__CHAR_BIT__ * sizeof(unsigned long)` bit[^bitset2], trên một số nền tảng giá trị này là $32$. Do đó, có thể tự cài đặt `bitset` (chỉ cần hỗ trợ thao tác dịch trái rồi OR lại) nén $64$ bit (`__CHAR_BIT__ * sizeof(unsigned long long)`) để tối ưu hơn nữa:

??? note "Lịch sử nộp bài: [Tự cài đặt bitset](https://loj.ac/submission/395619)"
    ```cpp
    #include <cstdio>
    #include <iostream>
    
    using namespace std;
    
    constexpr int N = 101;
    constexpr int W = 64;
    
    struct Bitset {
      unsigned long long a[N * N * N >> 6];
    
      void shiftor(const Bitset &y, int p, int l, int r) {
        int t = p - p / W * W;
        int tt = (t == 0 ? 0 : W - t);
        int to = (r + p) / W;
        int qaq = (p + W - 1) / W;
    
        for (int i = (l + p) / W; i <= to; ++i) {
          if (i - qaq >= 0) a[i] |= y.a[i - qaq] >> tt;
    
          a[i] |= ((y.a[i - qaq + 1] & ((1ull << tt) - 1)) << t);
        }
      }
    } f[N];
    
    int main() {
      int n, a, b, l = 0, r = 0, ans = 0;
    
      scanf("%d", &n);
    
      f[0].a[0] = 1;
    
      for (int i = 1; i <= n; ++i) {
        scanf("%d%d", &a, &b);
    
        for (int j = a; j <= b; ++j) f[i].shiftor(f[i - 1], j * j, l, r);
    
        l += a * a;
        r += b * b;
      }
    
      for (int i = l / W; i <= r / W; ++i)
        ans += __builtin_popcount(f[n].a[i] & 0xffffffffu) +
               __builtin_popcount(f[n].a[i] >> 32);
    
      printf("%d", ans);
    
      return 0;
    }
    ```

Ngoài ra, thuật toán vét cạn có thêm một vài nhánh cận cũng có thể qua được:

??? note "Lịch sử nộp bài: [Vét cạn có thêm vài nhánh cận](https://loj.ac/submission/395673)"
    ```cpp
    #include <cstdio>
    #include <iostream>
    
    using namespace std;
    
    constexpr int N = 101;
    constexpr int W = 64;
    
    bool f[N * N * N];
    
    int main() {
      int n, i, j, k, a, b, l = 0, r = 0, ans = 0;
    
      scanf("%d", &n);
    
      f[0] = true;
    
      for (i = 1; i <= n; ++i) {
        scanf("%d%d", &a, &b);
        l += a * a;
        r += b * b;
    
        for (j = r; j >= l; --j) {
          f[j] = false;
    
          for (k = a; k <= b; ++k) {
            if (j - k * k < l - a * a) break;
    
            if (f[j - k * k]) {
              f[j] = true;
              break;
            }
          }
        }
      }
    
      for (i = l; i <= r; ++i) ans += f[i];
    
      printf("%d", ans);
    
      return 0;
    }
    ```

### [CF1097F Alex and a TV Show](https://codeforces.com/contest/1097/problem/F)

#### Đề bài

Cho $n$ đa tập hợp (multiset), có bốn loại thao tác:

1.  Gán một đa tập hợp bằng một số.
2.  Gán một đa tập hợp bằng hợp (cộng lại) của hai đa tập hợp khác.
3.  Gán một đa tập hợp bằng $\gcd$ của từng cặp phần tử lấy từ hai đa tập hợp khác. Tức là: $A=\{\gcd(x,y)|x\in B,y\in C\}$.
4.  Truy vấn số lượng của một số trong một đa tập hợp, **theo modulo 2**.

Số lượng đa tập hợp là $10^5$, số lượng thao tác là $10^6$, miền giá trị là $7000$.

#### Cách làm

Khi thấy "theo modulo $2$", có thể nghĩ đến việc dùng `bitset` để duy trì mỗi đa tập hợp.

Khi đó, thao tác $1$ gán trực tiếp, thao tác $2$ chính là phép XOR (vì theo modulo $2$), thao tác $4$ tra trực tiếp, nhưng... thao tác $3$ thì làm thế nào?

Ta có thể thử duy trì đa tập hợp tạo bởi tất cả các ước của mọi phần tử trong mỗi đa tập hợp, khi đó thao tác $3$ chính là phép AND bit trực tiếp.

Ta có thể tiền xử lý `bitset` gồm các ước của mỗi số trong miền giá trị, như vậy thao tác $1$ đã được giải quyết. Thao tác $2$ vẫn là phép XOR.

Vấn đề hiện tại là làm sao từ đa tập hợp các ước của một đa tập hợp để thu được số lượng của một số trong đa tập hợp ban đầu.

Gọi đa tập hợp ban đầu là $A$, đa tập hợp các ước của nó là $A'$, ta cần tìm số lượng số $x$ trong $A$, sử dụng [Nghịch đảo Möbius](../../math/number-theory/mobius.md) để biến đổi:

$$
\begin{aligned}&\sum\limits_{i\in A}[\frac i x=1]\\=&\sum\limits_{i\in A}\sum\limits_{d|\frac i x}\mu(d)\\=&\sum\limits_{d\in A',x|d}\mu(\frac d x)\end{aligned}
$$

Do đang xét theo modulo $2$, $-1$ và $1$ là giống nhau, chỉ cần xem $\frac d x$ có chứa ước chính phương hay không. Vì vậy, với mỗi số trong miền giá trị, ta có thể tiền xử lý `bitset` gồm các bội của nó mà khi chia cho nó không chứa ước chính phương; khi tính đáp án chỉ cần AND bit rồi gọi `count()` là được.

Khi đó, độ phức tạp cho mỗi truy vấn là $O(\frac v w)$ ($v=7000,\,w=32$).

Về phần tiền xử lý, tiền xử lý $O(v\sqrt v)$ hoặc $O(v^2)$ khá đơn giản, tiền xử lý $\log$ thì như trong đoạn mã dưới đây, độ phức tạp là chuỗi điều hòa, nên là $O(v\log v)$.

??? note "Mã tham khảo"
    ```cpp
    #include <bitset>
    #include <cctype>
    #include <cmath>
    #include <cstdio>
    #include <iostream>
    
    using namespace std;
    
    int read() {
      int out = 0;
      char c;
      while (!isdigit(c = getchar()));
      for (; isdigit(c); c = getchar()) out = out * 10 + c - '0';
      return out;
    }
    
    constexpr int N = 100005;
    constexpr int M = 1000005;
    constexpr int V = 7005;
    
    bitset<V> pre[V], pre2[V], a[N], mu;
    int n, m, tot;
    char ans[M];
    
    int main() {
      int i, j, x, y, z;
    
      n = read();
      m = read();
    
      mu.set();
      for (i = 2; i * i < V; ++i) {
        for (j = 1; i * i * j < V; ++j) {
          mu[i * i * j] = 0;
        }
      }
      for (i = 1; i < V; ++i) {
        for (j = 1; i * j < V; ++j) {
          pre[i * j][i] = 1;
          pre2[i][i * j] = mu[j];
        }
      }
    
      while (m--) {
        switch (read()) {
          case 1:
            x = read();
            y = read();
            a[x] = pre[y];
            break;
          case 2:
            x = read();
            y = read();
            z = read();
            a[x] = a[y] ^ a[z];
            break;
          case 3:
            x = read();
            y = read();
            z = read();
            a[x] = a[y] & a[z];
            break;
          case 4:
            x = read();
            y = read();
            ans[tot++] = ((a[x] & pre2[y]).count() & 1) + '0';
            break;
        }
      }
    
      printf("%s", ans);
    
      return 0;
    }
    ```

### Kết hợp với sàng Eratosthenes

Hiệu suất đọc ghi liên tiếp cao của `bitset` khiến nó rất thích hợp để kết hợp với [Sàng Eratosthenes](../../math/number-theory/sieve.md#sàng-eratosthenes) để lập bảng số nguyên tố.

Cách dùng cũng rất đơn giản, chỉ cần thay thế mảng boolean trong sàng Eratosthenes bằng `bitset`.

??? note "Kiểm tra tốc độ"
    Sử dụng [Quick C++ Benchmarks](https://quick-bench.com) để kiểm tra, trình biên dịch sử dụng `GCC 13.2`, tham số biên dịch là `-std=c++20 -O2`.
    
    | Thuật toán                                                                | Tên hàm                  |
    | ------------------------------------------------------------------------- | ------------------------ |
    | Sàng Eratosthenes + mảng bool kiểu C, không lưu các số nguyên tố đã sàng  | `Eratosthenes_CArray`    |
    | Sàng Eratosthenes + `vector<bool>`, không lưu các số nguyên tố đã sàng    | `Eratosthenes_vector`    |
    | Sàng Eratosthenes + `bitset`, không lưu các số nguyên tố đã sàng          | `Eratosthenes_bitset`    |
    | Sàng Eratosthenes + mảng bool kiểu C, có lưu các số nguyên tố đã sàng     | `Eratosthenes_CArray_sp` |
    | Sàng Eratosthenes + `vector<bool>`, có lưu các số nguyên tố đã sàng       | `Eratosthenes_vector_sp` |
    | Sàng Eratosthenes + `bitset`, có lưu các số nguyên tố đã sàng             | `Eratosthenes_bitset_sp` |
    | Sàng Euler + mảng bool kiểu C                                             | `Euler_CArray`           |
    | Sàng Euler + `vector<bool>`                                               | `Euler_vector`           |
    | Sàng Euler + `bitset`                                                     | `Euler_bitset`           |
    
    -   Khi sàng Eratosthenes **có lưu** các số nguyên tố đã sàng:
    
        -   [Kết quả kiểm tra](https://quick-bench.com/q/iQL9FhsZ6PVV81HKABsidRw8hB8) với $N=5 \times 10^7 + 1$:
    
            ![](./images/bitset-5e7sp.png)
        -   [Kết quả kiểm tra](https://quick-bench.com/q/pwEamEFUW-6nXeXEALRsYPd8FWI) với $N=10^8 + 1$:
    
            ![](./images/bitset-1e8sp.png)
    -   Khi sàng Eratosthenes **không lưu** các số nguyên tố đã sàng:
    
        -   [Kết quả kiểm tra](https://quick-bench.com/q/rg2mCUxT02a44w9fWvHtZoNTJyU) với $N=5 \times 10^7 + 1$:
    
            ![](./images/bitset-5e7.png)
        -   [Kết quả kiểm tra](https://quick-bench.com/q/lusNWxWsR0VXoRBof7uBtqfvJuY) với $N=10^8 + 1$:
    
            ![](./images/bitset-1e8.png)
    
    Từ kết quả kiểm tra có thể thấy:
    
    1.  Sàng Eratosthenes có độ phức tạp thời gian $O(n \log \log n)$ sau khi tối ưu bằng `bitset` hoặc `vector<bool>`, hiệu năng thậm chí còn vượt qua sàng Euler có độ phức tạp thời gian $O(n)$;
    2.  Hiệu quả tối ưu của sàng Euler sau khi dùng `bitset` hoặc `vector<bool>` trong đa số trường hợp đều không rõ rệt;
    3.  Hiệu quả tối ưu của `bitset` nhỉnh hơn một chút so với `vector<bool>`.

??? note "Mã tham khảo"
    Cần cài đặt [google/benchmark](https://github.com/google/benchmark).
    
    ```cpp
    #include <benchmark/benchmark.h>
    #include <bits/stdc++.h>
    using namespace std;
    using u32 = uint32_t;
    using u64 = uint64_t;
    
    #define ERATOSTHENES_STORAGE_PRIME
    #define ENABLE_EULER
    constexpr u32 N = 5e7 + 1;
    
    #ifndef ERATOSTHENES_STORAGE_PRIME
    
    void Eratosthenes_CArray(benchmark::State &state) {
      static bool is_prime[N];
      for (auto _ : state) {
        fill(is_prime, is_prime + N, true);
        is_prime[0] = is_prime[1] = false;
        for (u32 i = 2; (u64)i * i < N; ++i)
          if (is_prime[i])
            for (u32 j = i * i; j < N; j += i) is_prime[j] = false;
        benchmark::DoNotOptimize(0);
      }
    }
    
    BENCHMARK(Eratosthenes_CArray);
    
    void Eratosthenes_vector(benchmark::State &state) {
      static vector<bool> is_prime(N);
      for (auto _ : state) {
        fill(is_prime.begin(), is_prime.end(), true);
        is_prime[0] = is_prime[1] = false;
        for (u32 i = 2; (u64)i * i < N; ++i)
          if (is_prime[i])
            for (u32 j = i * i; j < N; j += i) is_prime[j] = false;
        benchmark::DoNotOptimize(0);
      }
    }
    
    BENCHMARK(Eratosthenes_vector);
    
    void Eratosthenes_bitset(benchmark::State &state) {
      static bitset<N> is_prime;
      for (auto _ : state) {
        is_prime.set();
        is_prime.reset(0);
        is_prime.reset(1);
        for (u32 i = 2; (u64)i * i < N; ++i)
          if (is_prime[i])
            for (u32 j = i * i; j < N; j += i) is_prime.reset(j);
        benchmark::DoNotOptimize(0);
      }
    }
    
    BENCHMARK(Eratosthenes_bitset);
    
    #else
    
    void Eratosthenes_CArray_sp(benchmark::State &state) {
      static bool is_prime[N];
      for (auto _ : state) {
        vector<u32> prime;
        fill(is_prime, is_prime + N, true);
        is_prime[0] = is_prime[1] = false;
        for (u32 i = 2; (u64)i * i < N; ++i)
          if (is_prime[i])
            for (u32 j = i * i; j < N; j += i) is_prime[j] = false;
        for (u32 i = 2; i < N; ++i)
          if (is_prime[i]) prime.push_back(i);
        benchmark::DoNotOptimize(prime);
      }
    }
    
    BENCHMARK(Eratosthenes_CArray_sp);
    
    void Eratosthenes_vector_sp(benchmark::State &state) {
      static vector<bool> is_prime(N);
      for (auto _ : state) {
        vector<u32> prime;
        fill(is_prime.begin(), is_prime.end(), true);
        is_prime[0] = is_prime[1] = false;
        for (u32 i = 2; (u64)i * i < N; ++i)
          if (is_prime[i])
            for (u32 j = i * i; j < N; j += i) is_prime[j] = false;
        for (u32 i = 2; i < N; ++i)
          if (is_prime[i]) prime.push_back(i);
        benchmark::DoNotOptimize(prime);
      }
    }
    
    BENCHMARK(Eratosthenes_vector_sp);
    
    void Eratosthenes_bitset_sp(benchmark::State &state) {
      static bitset<N> is_prime;
      for (auto _ : state) {
        vector<u32> prime;
        is_prime.set();
        is_prime.reset(0);
        is_prime.reset(1);
        for (u32 i = 2; (u64)i * i < N; ++i)
          if (is_prime[i])
            for (u32 j = i * i; j < N; j += i) is_prime.reset(j);
        for (u32 i = 2; i < N; ++i)
          if (is_prime[i]) prime.push_back(i);
        benchmark::DoNotOptimize(prime);
      }
    }
    
    BENCHMARK(Eratosthenes_bitset_sp);
    
    #endif
    
    #ifdef ENABLE_EULER
    
    void Euler_CArray(benchmark::State &state) {
      static bool not_prime[N];
      for (auto _ : state) {
        vector<u32> prime;
        fill(not_prime, not_prime + N, false);
        not_prime[0] = not_prime[1] = true;
        for (u32 i = 2; i < N; ++i) {
          if (!not_prime[i]) prime.push_back(i);
          for (u32 pri_j : prime) {
            if (i * pri_j >= N) break;
            not_prime[i * pri_j] = true;
            if (i % pri_j == 0) break;
          }
        }
        benchmark::DoNotOptimize(prime);
      }
    }
    
    BENCHMARK(Euler_CArray);
    
    void Euler_vector(benchmark::State &state) {
      static vector<bool> not_prime(N);
      for (auto _ : state) {
        vector<u32> prime;
        fill(not_prime.begin(), not_prime.end(), false);
        not_prime[0] = not_prime[1] = true;
        for (u32 i = 2; i < N; ++i) {
          if (!not_prime[i]) prime.push_back(i);
          for (u32 pri_j : prime) {
            if (i * pri_j >= N) break;
            not_prime[i * pri_j] = true;
            if (i % pri_j == 0) break;
          }
        }
        benchmark::DoNotOptimize(prime);
      }
    }
    
    BENCHMARK(Euler_vector);
    
    void Euler_bitset(benchmark::State &state) {
      static bitset<N> not_prime;
      for (auto _ : state) {
        vector<u32> prime;
        not_prime.reset();
        not_prime.set(0);
        not_prime.set(1);
        for (u32 i = 2; i < N; ++i) {
          if (!not_prime[i]) prime.push_back(i);
          for (u32 pri_j : prime) {
            if (i * pri_j >= N) break;
            not_prime.set(i * pri_j);
            if (i % pri_j == 0) break;
          }
        }
        benchmark::DoNotOptimize(prime);
      }
    }
    
    BENCHMARK(Euler_bitset);
    
    #endif
    
    static void Noop(benchmark::State &state) {
      for (auto _ : state) benchmark::DoNotOptimize(0);
    }
    
    BENCHMARK(Noop);
    BENCHMARK_MAIN();
    ```

### Kết hợp với chia khối trên cây (Tree Decomposition)

`bitset` kết hợp với chia khối trên cây có thể giải quyết một lớp bài toán tìm hợp thông tin của nhiều đường đi trên cây, xem chi tiết tại [Cấu trúc dữ liệu/Chia khối trên cây](../../ds/tree-decompose.md).

### Kết hợp với Mo's Algorithm

Xem chi tiết tại [Kiến thức tổng hợp/Mo's Algorithm kết hợp bitset](../../misc/mo-algo-with-bitset.md).

### Tính thứ tự bộ phận nhiều chiều

Xem chi tiết tại [Bài giảng của FHR](https://github.com/OI-wiki/libs/blob/master/lang/csl/FHR-分块bitset求高维偏序.pdf).

## Tài liệu tham khảo và chú thích

[^bitset1]: [libstdc++: SGI STL extensions](https://gcc.gnu.org/onlinedocs/libstdc++/libstdc++-html-USERS-4.4/a00994.html#g32541eb0d6581b915af48b5a51006dff)

[^bitset2]: [libstdc++: std::bitset<\_Nb> Class Template Reference](https://gcc.gnu.org/onlinedocs/libstdc++/libstdc++-html-USERS-4.4/a00219.html)
