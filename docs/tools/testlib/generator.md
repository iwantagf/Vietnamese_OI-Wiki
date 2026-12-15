Generator là trình sinh dữ liệu (bộ sinh test). Khi dữ liệu rất lớn và việc tạo thủ công sẽ vô cùng mệt mỏi, chúng ta cần đến nó để hỗ trợ sinh dữ liệu tự động.

## Ví dụ đơn giản

Sinh hai số nguyên trong phạm vi $[1,n]$:

```cpp
// clang-format off

#include "testlib.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
  registerGen(argc, argv, 1);
  int n = atoi(argv[1]);
  cout << rnd.next(1, n) << " ";
  cout << rnd.next(1, n) << endl;
}
```

## Tại sao phải sử dụng Testlib?

Có người nói viết generator không cần dùng Testlib, nó chẳng giúp ích gì ở đây. Thực tế đây là một suy nghĩ không đúng. Một generator tốt cần thỏa mãn điều này: **trong mọi môi trường, với cùng một đầu vào, nó phải cho ra cùng một đầu ra**. Viết generator thì không thể tránh khỏi việc sinh giá trị ngẫu nhiên; thông thường chúng ta hay dùng `rand()` hoặc `mt19937/uniform_int_distribution` của C++11, nhưng khi hệ điều hành khác nhau, biên dịch bằng trình biên dịch khác nhau, hoặc chạy ở thời điểm khác nhau, kết quả của chúng đều có thể khác nhau (với cách dùng rất phổ biến là `srand(time(nullptr))`, điều này là hiển nhiên), và điều đó sẽ mang lại tính bất định cho dữ liệu được sinh ra.

Lưu ý, một khi đã sử dụng Testlib, bạn không thể dùng các hàm sinh số ngẫu nhiên trong thư viện chuẩn như `srand()`, `rand()`, nếu không sẽ báo lỗi khi biên dịch. Do đó, **hãy đảm bảo mọi hàm liên quan đến ngẫu nhiên đều sử dụng hàm do Testlib cung cấp chứ không phải thư viện chuẩn.**

Trong khi đó, các hàm sinh giá trị ngẫu nhiên trong Testlib đảm bảo rằng cùng một lời gọi sẽ xuất ra cùng một giá trị, không phụ thuộc vào bản thân generator hay nền tảng. Ngoài ra, nó mang lại rất nhiều tiện ích cho việc sinh các giá trị ngẫu nhiên theo nhiều yêu cầu khác nhau, chẳng hạn `rnd.next("[a-z]{1,10}")` sẽ sinh ra một string có độ dài trong phạm vi $[1,10]$ với mỗi ký tự từ `a` đến `z`, rất tiện lợi phải không!

## Testlib có thể làm gì?

Trước tiên thực hiện `registerGen(argc, argv, 1)` để khởi tạo Testlib (trong đó `1` là phiên bản generator được sử dụng, thông thường giữ nguyên), sau đó có thể sử dụng đối tượng `rnd` để sinh giá trị ngẫu nhiên. Seed (hạt giống ngẫu nhiên) được lấy từ giá trị băm của các tham số dòng lệnh; đối với một generator `g.cpp`, `g 100` (Unix-Like) và `g.exe "100"` (Windows) sẽ có cùng đầu ra, còn `g 100 0` thì sẽ khác với chúng.

Đối tượng `rnd` có kiểu `random_t`, bạn có thể tạo một đối tượng sinh giá trị ngẫu nhiên mới, nhưng thông thường bạn không cần làm vậy.

Đối tượng này có rất nhiều hàm thành viên hữu ích, dưới đây là một số ví dụ:

| Lời gọi                                      | Ý nghĩa                                                                                                                                                                                                                                                                                                                                                                                                             |
| -------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `rnd.next(4)`                                | Sinh một số nguyên trong phạm vi $[0,4)$ với xác suất đều                                                                                                                                                                                                                                                                                                                                                           |
| `rnd.next(4, 100)`                           | Sinh một số nguyên trong phạm vi $[4,100]$ với xác suất đều                                                                                                                                                                                                                                                                                                                                                         |
| `rnd.next(10.0)`                             | Sinh một số thực trong phạm vi $[0,10.0)$ với xác suất đều                                                                                                                                                                                                                                                                                                                                                          |
| <code>rnd.next("one \| two \| three")</code> | Trả về ngẫu nhiên một trong ba string `one`, `two`, `three` với xác suất đều                                                                                                                                                                                                                                                                                                                                        |
| `rnd.wnext(4, t)`                            | `wnext()` là một hàm sinh phân phối không đều (có kỳ vọng lệch)[^note1], $t+1$ biểu thị số lần gọi `next()` và lấy giá trị lớn nhất trong các giá trị sinh ra. Ví dụ `rnd.wnext(3, 1)` tương đương với `max({rnd.next(3), rnd.next(3)})`; `rnd.wnext(4, 2)` tương đương với `max({rnd.next(4), rnd.next(4), rnd.next(4)})`. Nếu $t<0$, gọi $-t+1$ lần và lấy giá trị nhỏ nhất; nếu $t=0$, tương đương với `next()`. |
| `rnd.any(container)`                         | Trả về tham chiếu đến một phần tử trong container có random-access iterator (như `std::vector` và `std::string`) với xác suất đều                                                                                                                                                                                                                                                                                   |

Phụ lục: Định nghĩa hình thức về `rnd.wnext(i,t)`:

$$
\operatorname{wnext}(i,t)=
\begin{cases}
\operatorname{next}(i) & t=0 \\
\max(\operatorname{next}(i),\operatorname{wnext}(i,t-1)) & t>0 \\
\min(\operatorname{next}(i),\operatorname{wnext}(i,t+1)) & t<0
\end{cases}
$$

Ngoài ra, đừng sử dụng `std::random_shuffle()`, hãy sử dụng `shuffle()` trong Testlib, nó cũng nhận một cặp iterator. Nó dùng `rnd` để xáo trộn dãy, tức là thỏa mãn yêu cầu "generator tốt" như đã nêu ở trên.

## Ví dụ: Sinh một cây

Dưới đây là đoạn mã chính để sinh một cây, nó nhận hai tham số — số đỉnh và độ trải dài (elongation). Ví dụ, khi $n=10,t=1000$, có khả năng sinh ra một xích (đường thẳng); khi $n=10,t=-1000$, có khả năng sinh ra một cây sao.

```cpp
#define forn(i, n) for (int i = 0; i < int(n); i++)

registerGen(argc, argv, 1);

int n = atoi(argv[1]);
int t = atoi(argv[2]);

vector<int> p(n);

/* Gán nút cha cho các nút 1..n-1 */
forn(i, n) if (i > 0) p[i] = rnd.wnext(i, t);

printf("%d\n", n);

/* Xáo trộn các nút 1..n-1 */
vector<int> perm(n);
forn(i, n) perm[i] = i;
shuffle(perm.begin() + 1, perm.end());

/* Thêm cạnh theo thứ tự các nút đã xáo trộn */
vector<pair<int, int>> edges;
for (int i = 1; i < n; i++)
  if (rnd.next(2))
    edges.push_back(make_pair(perm[i], perm[p[i]]));
  else
    edges.push_back(make_pair(perm[p[i]], perm[i]));

/* Xáo trộn các cạnh */
shuffle(edges.begin(), edges.end());

for (int i = 0; i + 1 < n; i++)
  printf("%d %d\n", edges[i].first + 1, edges[i].second + 1);
```

## Sinh nhiều bộ test cùng một lúc

Cũng giống như khi không dùng Testlib, bạn chỉ cần chuyển hướng luồng đầu ra trước mỗi lần xuất, nhưng Testlib cung cấp sẵn hàm trợ giúp `startTest(test_index)`, giúp bạn chuyển hướng luồng đầu ra sang tệp `test_index`.

## Một số lưu ý

-   Tuân thủ nghiêm ngặt yêu cầu định dạng của đề bài, chẳng hạn dấu cách và xuống dòng; lưu ý cuối tệp nên có một ký tự xuống dòng.
-   Với dữ liệu lớn nên ưu tiên `printf` thay vì `cout` để tăng hiệu năng. (Không khuyến khích tắt đồng bộ hóa luồng khi sử dụng Testlib)
-   Không sử dụng UB (Undefined Behavior, hành vi không xác định), chẳng hạn ở ví dụ đầu bài viết này, nếu phần xuất viết thành `cout << rnd.next(1, n) << " " << rnd.next(1, n) << endl;`, thì thứ tự gọi `rnd.next()` không được xác định.

## Tính năng mới: Phân tích tham số dòng lệnh

Trước đây, chúng ta thường viết kiểu `int n = atoi(argv[3]);`, nhưng làm vậy không tốt vì các lý do sau:

-   Không an toàn khi không tồn tại tham số dòng lệnh thứ ba;
-   Tham số dòng lệnh thứ ba có thể không phải là số nguyên 32-bit hợp lệ.

Bây giờ, bạn có thể viết như sau: `int n = opt<int>(3)`. Đồng thời, bạn cũng có thể sử dụng `int64_t m = opt<int64_t>(1);`, `bool t = opt<bool>(2);` và `string s = opt(4);`, v.v.

Ngoài ra, testlib cũng hỗ trợ tham số có tên (named options). Nếu có nhiều tham số, viết kiểu `g 10 20000 a true` sẽ khó đọc hơn nhiều so với `g -n10 -m200000 -t=a -increment`.

Trong trường hợp này, hiện tại bạn có thể dùng đoạn mã sau trong generator:

```cpp
int n = opt<int>("n");
long long n = opt<long long>("m");
string t = opt("t");
bool increment = opt<bool>("increment");
```

Bạn có thể tự do kết hợp cách đọc tham số theo chỉ số và theo tên.

Các cú pháp được hỗ trợ để viết tham số có tên gồm có:

-   `--key=value` hoặc `-key=value`;
-   `--key value` hoặc `-key value` — nếu `value` không phải phần mở đầu của một tham số mới (không bắt đầu bằng dấu gạch nối `-` hoặc không có chữ cái theo sau một/hai dấu gạch nối);
-   `--k12345` hoặc `-k12345` — nếu key `k` là một chữ cái và theo sau nó là một số;
-   `-prop` hoặc `--prop` — bật thuộc tính bool.

Dưới đây là một số ví dụ:

```text
g1 -n1
g2 --len=4 --s=oops
g3 -inc -shuffle -n=5
g4 --length 5 --total 21 -ord
```

## Thêm ví dụ

Có thể tìm thấy tại [GitHub](https://github.com/MikeMirzayanov/testlib/tree/master/generators).

**Bài viết này chủ yếu được dịch từ [Генераторы на testlib.h - Codeforces](https://codeforces.com/blog/entry/18291). Phần tính năng mới được dịch từ [Testlib: Opts—parsing command line options](https://codeforces.com/blog/entry/72702). Kho lưu trữ GitHub của `testlib.h` là [MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib).**

[^note1]: Thực tế, khi `i` là số thực, `rnd.wnext(i, t)` tuân theo [phân phối Beta](https://en.wikipedia.org/wiki/Beta_distribution) trên $[0,i)$: khi $t>0$, tuân theo $i\cdot \mathrm{Beta}(t+1,1)$; khi $t<0$, tuân theo $i\cdot \mathrm{Beta}(1,1-t)$.
