author: inclyc

Ngôn ngữ lập trình phổ biến trong giới OI là C++. Đã sử dụng ngôn ngữ này thì chắc chắn phải làm việc với trình biên dịch và chuẩn ngôn ngữ. Như mọi người đều biết, C++ rất phức tạp và khó lường; bài viết này nhằm cung cấp những kiến thức thực tiễn về trình biên dịch, đủ dùng cho thi đấu.

## Giới thiệu về tối ưu hóa trình biên dịch

### Tối ưu hóa (Optimization) là gì

Theo [Quy tắc như thể (The as-if Rule)](https://en.cppreference.com/w/cpp/language/as_if), trình biên dịch có thể tăng tốc độ chạy hoặc giảm kích thước tệp thực thi với điều kiện giữ nguyên ngữ nghĩa của chương trình.

<!-- ### Những kỳ thi nào bật tối ưu hóa? -->

<!-- TODO: Các kỳ thi bật O2 -->

## Các tối ưu hóa trình biên dịch phổ biến

### Constant Folding { #gấp-hằng-constant-folding }

**Constant Folding** tính trước các biểu thức có toán hạng đã biết ngay khi biên dịch. **Constant Propagation** thay một biến bằng giá trị đã biết tại nơi biến được dùng. Hai kỹ thuật thường phối hợp với nhau. Chẳng hạn, sau khi thay `y` bằng `1`, trình biên dịch có thể tính luôn `2 * y` thành `2`.

```cpp
int x = 1;
int y = x;  // x = 1, => y = 1
x = 3;
int z = 2 * y;   // z => 2 * y = 2 * 1 = 2
int y2 = x * 2;  // x = 3, => y2 = 6
```

Trình biên dịch có thể chuyển đoạn mã này ngay trong thời gian biên dịch thành:

```cpp
int x = 1;
int y = 1;
x = 3;
int z = 2;
int y2 = 6;
```

Ví dụ: <https://godbolt.org/z/oEfY35TTd>

### Loại bỏ mã chết (Deadcode Elimination)

Đúng như tên gọi, đây là việc xóa bỏ những đoạn mã không được sử dụng.

```cpp
int test() {
  int a = 233;
  int b = a * 2;
  int c = 234;
  return c;
}
```

Sẽ được chuyển thành

```cpp
int test() { return 234; }
```

Constant Folding xác định trước giá trị trả về là 234. Trình biên dịch có thể loại bỏ `a` và `b` vì chúng không còn được sử dụng.

### Xoay vòng lặp (Loop Rotate)

Chuyển đổi vòng lặp từ dạng "for" sang dạng "do-while", đồng thời thêm một bước kiểm tra điều kiện ở phía trước. Phép biến đổi này chủ yếu nhằm chuẩn bị cho các phép biến đổi khác.

```cpp
for (int i = 0; i < n; ++i) {
  auto v = *p;
  use(v);
}
```

Biến đổi thành

```cpp
if (0 < n) {
  do {
    auto v = *p;
    use(v);
    ++i;
  } while (i < n);
}
```

### Đưa bất biến vòng lặp ra ngoài (Loop Invariant Code Motion)

Dựa trên phân tích bí danh (Alias Analysis), đưa những đoạn mã trong vòng lặp đã được chứng minh là bất biến (có thể bao gồm truy cập bộ nhớ load/store, do đó phụ thuộc vào phân tích bí danh) ra khỏi thân vòng lặp, giúp bên trong thân vòng lặp có ít mã hơn.

```cpp
for (int i = 0; i < n; ++i) {
  auto v = *p;
  use(v);
}
```

Nhìn trực quan, đoạn mã này có thể đưa ra ngoài thành:

```cpp
auto v = *p;
for (int i = 0; i < n; ++i) {
  use(v);
}
```

Nhưng trên thực tế, nếu `n <= 0`, chương trình sẽ không bao giờ đi vào vòng lặp này, nhưng chúng ta lại thực thi thêm một lệnh thừa (có thể gây tác dụng phụ!). Do đó, thông thường trình biên dịch sẽ Rotate vòng lặp thành dạng do-while trước để chèn một "loop guard", sau đó mới đưa bất biến vòng lặp ra ngoài.

```cpp
if (0 < n) {  // loop guard
  auto v = *p;
  do {
    use(v);
    ++i;
  } while (i < n);
}
```

### Mở rộng vòng lặp (Loop Unroll)

Vòng lặp bao gồm thân vòng lặp và các câu lệnh rẽ nhánh khác nhau, đòi hỏi CPU hiện đại phải thực hiện dự đoán nhánh nhất định. Mở rộng trực tiếp vòng lặp giúp đánh đổi kích thước mã lấy thời gian chạy.

```cpp
for (int i = 0; i < 3; i++) {
  a[i] = i;
}
```

Biến đổi thành:

```cpp
a[0] = 0;
a[1] = 1;
a[2] = 2;
```

### Tách điều kiện khỏi vòng lặp (Loop Unswitching)

Tách điều kiện khỏi vòng lặp sẽ di chuyển biểu thức điều kiện bên trong vòng lặp ra ngoài vòng lặp, sau đó đặt một vòng lặp vào mỗi nhánh ở bên ngoài; điều này làm tăng khả năng vector hóa và song song hóa vòng lặp (thông thường vòng lặp đơn giản dễ vector hóa hơn).

```cpp
// clang-format off
void before(int x) {
  for(;/* i in some range */;) {
    /* A */;
    if (/* condition */ x % 2) {
      /* B */;
    }
    /* C */;
  }
}

void after(int x) {
  if (/* condition */ x % 2) {
    for(;/* i in some range */;) {
      /* A */;
      /* B */; // Thực thi trực tiếp B, không kiểm tra điều kiện lặp
      /* C */;
    }
  } else {
     for(;/* i in some range */;) {
      /* A */; 
               // Không thực thi B
      /* C */;
    }
  }
}
```

### Tối ưu hóa bố cục mã (Code Layout Optimizations)

Khi chương trình thực thi, các đường dẫn thực thi có thể được chia thành đường dẫn nóng và đường dẫn lạnh (cold/hot path). Việc CPU nhảy (jump) để thực thi trong đa số trường hợp không nhanh bằng thực thi tuần tự trực tiếp; các tác giả trình biên dịch thường gọi trường hợp sau là "fallthrough". Tương ứng, mã thường xuyên được thực thi gọi là mã nóng (hot code), còn ngược lại gọi là mã lạnh (cold code). Trong mã OI, nếu có một đoạn xử lý riêng cho điều kiện biên trong vòng lặp, hoặc xử lý ngoại lệ và các logic tương tự, thì phần mã đó là mã lạnh.

Khối cơ bản (Basic Block) là cấu trúc cơ bản của luồng điều khiển; một thủ tục (Procedure) gồm nhiều khối cơ bản tạo thành một đồ thị có hướng. Khi sinh tệp thực thi, trình biên dịch cần sắp xếp bố cục (Layout) của các khối cơ bản; cách bố trí như thế nào chính là trọng tâm của tối ưu hóa này.

Về nguyên tắc, nên ưu tiên đặt mã nóng cạnh nhau và tách biệt với mã lạnh, nhằm cải thiện tính cục bộ của mã nóng và tận dụng tốt hơn bộ nhớ đệm lệnh (instruction cache).

```cpp
// clang-format off
int hotpath; // <-- Nóng!
if (/* điều kiện biên */ false) {
    // <-- Lạnh!
}
int hotpath_again;  // <-- Nóng!
```

#### Sắp xếp khối cơ bản (Basic Block Placement)

Chúng ta dùng nhãn (label) để biểu diễn một loại "mã máy giả"; chương trình C++ này có hai cách dịch:

???+ note "Bố cục 1"
    ```cpp
    // clang-format off
    hotblock1:
        Stmts; // <-- Nóng!
        if (/* điều kiện biên không thỏa mãn */ true)
            goto hotblock2; // Thường xuyên xảy ra! ------+
    coldblock:                           /*   |   */
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |  Nhảy qua rất nhiều lệnh, chi phí cao!
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
    hotblock2:                          /*    |   */
        Stmts; // <- Nóng!          <----------+
    ```

Một bố cục khác là:

???+ note "Bố cục 2"
    ```cpp
    // clang-format off
    hotblock1:
        Stmts; // <-- Nóng!
        if (/* điều kiện biên */ false)
            goto coldblock; // Hiếm khi xảy ra
    hotblock2:                         /*   |  Chi phí thấp!  */
        Stmts; // <- Nóng!  <----------------+
    coldblock:
        Stmt; // <- Lạnh
        Stmt; // <- Lạnh
        Stmt; // <- Lạnh
        Stmt; // <- Lạnh
        Stmt; // <- Lạnh
    ```

Ta thấy bố cục sau đặt hai khối mã nóng cạnh nhau, hiệu năng thực thi tốt hơn.

Để cho trình biên dịch biết một nhánh có dễ được thực thi hay không, có thể sử dụng `[[likely]]` và `[[unlikely]]` của C++20: <https://en.cppreference.com/w/cpp/language/attributes/likely>

Nếu kỳ thi không sử dụng chuẩn C++20 trở lên, có thể dùng `__builtin_expect` (GNU Extension).

```cpp
#define likely(x) __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)

if (unlikely(/* một số kiểm tra điều kiện biên */ false)) {
  // mã lạnh
}
```

#### Tách mã nóng - lạnh (Hot Cold Splitting)

Khi một thủ tục (Procedure) chứa cả đường dẫn nóng và đường dẫn lạnh, mà mã lạnh khá dài, cách tốt hơn là tách mã lạnh thành một lời gọi hàm, thay vì làm gián đoạn đường dẫn nóng. Điều này cũng nhắc nhở chúng ta không nên tự ý cho mọi hàm đều `inline`. Mã lạnh cản trở tốc độ thực thi nhiều hơn rất nhiều so với chi phí gọi hàm.

???+ note "Bố cục mã không tốt"
    ```cpp
    // clang-format off
    void foo() {
          // clang-format off
    hotblock1:
        Stmts; // <-- Nóng!
        if (/* điều kiện biên không thỏa mãn */ true)
            goto hotblock2; // Thường xuyên xảy ra! ------+
    coldblock:                           /*   |   */
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |  Nhảy qua rất nhiều lệnh, chi phí cao!
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
        Stmt; // <- Lạnh                      |
    hotblock2:                          /*    |   */
        Stmts; // <- Nóng!          <----------+
    }
    ```

???+ note "Bố cục mã tốt"
    ```cpp
    // clang-format off
    void foo() {
    hotblock1:
      Stmts;  // <-- Nóng!
      if (/* điều kiện biên */ false)
        coldBlock();  // Tách mã lạnh ra ngoài giúp đường nóng thân thiện hơn với cache
    hotblock2:
      Stmts;  // <- Nóng!
    }
    
    void coldBlock() {
      Stmt;  // <- Lạnh
      Stmt;  // <- Lạnh
      Stmt;  // <- Lạnh
      Stmt;  // <- Lạnh
      Stmt;  // <- Lạnh
      Stmt;  // <- Lạnh
      Stmt;  // <- Lạnh
    }
    ```

Tách mã nóng - lạnh thực chất là thao tác ngược lại của nội tuyến hàm (Function Inlining). Sự tồn tại của tối ưu hóa này cho thấy nội tuyến hàm không nhất thiết làm chương trình chạy nhanh hơn. Thậm chí nếu mã được nội tuyến là mã lạnh, nó còn có thể khiến chương trình chạy chậm hơn! Một số trình biên dịch có tùy chọn ép buộc nội tuyến, nhưng không khuyến khích sử dụng. Bên trong trình biên dịch có một quá trình phân tích tĩnh để tính xác suất của từng khối cơ bản, từng nhánh, cùng một mô hình chi phí liên quan đến lời gọi hàm để quyết định có nội tuyến hay không; việc tự quyết định nội tuyến không chắc đã tốt hơn quyết định của trình biên dịch.

Thực tế, khi không có thông tin bổ sung, trình biên dịch thường giả định xác suất nhảy và không nhảy ở một nhánh là ngang nhau, từ đó lan truyền mức độ nóng/lạnh của các đường dẫn luồng điều khiển. Một phần của PGO (Profile Guided Optimization) chính là thông qua nhiều lần kiểm thử hiệu năng và thực nghiệm để thu được xác suất phân nhánh của chương trình trong môi trường thực tế; những thông tin này giúp bố cục mã trở nên tối ưu hơn.

### Nội tuyến hàm (Function Inlining)

Lời gọi hàm thường cần thanh ghi và ngăn xếp (stack) để truyền tham số; cả bên gọi (caller) và bên được gọi (callee) đều cần lưu một số trạng thái thanh ghi, quá trình này thường được gọi là quy ước gọi hàm (calling convention). Do đó, một lời gọi hàm sẽ tiêu tốn một khoảng thời gian, còn hàm nội tuyến nghĩa là viết trực tiếp thân hàm vào vị trí của bên gọi mà không thực hiện lời gọi hàm thực sự.

```cpp
int add(int x) { return x + 1; }

int foo() {
  int a = 1;
  a = add(a);
}
```

`add()` có thể được nội tuyến vào trong `foo()`:

```cpp
int foo() {
  int a = 1;
  a = a + 1;  // <-- thân hàm add(), không qua bước truyền tham số
}
```

#### `always_inline`, `__force_inline`

<https://clang.llvm.org/docs/AttributeReference.html#always-inline-force-inline>

Một số trình biên dịch cung cấp cách nội tuyến lời gọi hàm thủ công bằng cách thêm `__attribute__((always_inline))` trước hàm. Dùng cách này không nhất thiết nhanh hơn lời gọi hàm thông thường; lúc này trình biên dịch tin rằng lập trình viên có khả năng phán đoán đủ tốt.

### Tối ưu hóa lời gọi đuôi (Tail Call Optimization)

Khi một lời gọi hàm nằm ở cuối thân hàm, lời gọi hàm đó được gọi là lời gọi đuôi (Tail Call). Dạng lời gọi đặc biệt này có thể thực hiện một số tối ưu hóa riêng. Đa số kiến trúc phần cứng đều có Frame Pointer (viết tắt là FP) và Stack Pointer (viết tắt là SP) để duy trì khung lời gọi (Frame) của hàm; nếu lời gọi nằm ở cuối hàm, ta có thể không cần giữ lại bản ghi lời gọi của hàm ngoài mà thay thế trực tiếp bằng hàm bên trong.

#### Thay thế lời gọi hàm bằng lệnh nhảy

Lời gọi hàm trên đa số kiến trúc cần lưu vị trí bộ đếm chương trình `$pc` hiện tại và lưu một số thanh ghi do bên gọi bảo toàn (caller-saved register) để quay lại ngữ cảnh cũ. Còn lời gọi đuôi không cần quá trình này mà sẽ được dịch thẳng thành lệnh nhảy (jump), vì đệ quy đuôi sẽ không bao giờ quay lại vị trí thực thi của hàm ban đầu.

Một ví dụ đơn giản: <https://godbolt.org/z/e7b1safaW>

```cpp
int test(int a);

int tailCall(int x) { return test(x); }
```

```nasm
tailCall(int):                           ; @tailCall(int)
        jmp     test(int)@PLT                    ; TAILCALL
```

#### Tự động viết lại đệ quy đuôi

Nếu lời gọi đuôi của một hàm là chính nó, thì hàm đó là đệ quy đuôi. Nói rộng ra, đệ quy gián tiếp (do từ hai hàm trở lên cùng tạo thành đệ quy) mà tất cả đều là lời gọi đuôi cũng thuộc phạm trù đệ quy đuôi. Trình biên dịch có thể tối ưu hóa đệ quy đuôi thành dạng không đệ quy, giảm chi phí ngăn xếp phụ thêm và chi phí gọi hàm. Nhiều thí sinh thi đấu thuật toán thích viết mã không đệ quy; khi không bật tối ưu hóa, cách này giúp tối ưu hằng số của mã rất nhiều, tuy nhiên nếu bật tối ưu hóa thì chất lượng mã nhị phân sinh ra từ mã đệ quy không khác gì mã viết tay.

```cpp
int fac(int n) {
  if (n < 2) return 1;
  return /* sử dụng */ n * fac(n - 1); /* Đã sử dụng biến n, không thể tối ưu
                                          hóa đệ quy đuôi trực tiếp! */
}
```

Nhận thấy hàm này không phải là đệ quy đuôi, nhưng có thể viết lại thành:

```cpp
int fac(int acc, int n) {
  if (n < 2) return acc;
  return fac(acc * n, n - 1);
}
```

Mã mới đã là đệ quy đuôi.

Nếu mã có khả năng viết lại thành đệ quy đuôi, trình biên dịch hiện đại có thể nhận diện dạng này và tự động hoàn thành việc viết lại.

#### Loại bỏ đệ quy đuôi `-Rpass=tailcallelim`

Vì hàm đã là đệ quy đuôi, ta có thể xóa trực tiếp câu lệnh đệ quy và thông qua phân tích tĩnh nhất định để chuyển hàm thẳng sang dạng không đệ quy. Ở đây ta không đi sâu vào cách các tác giả trình biên dịch thực hiện điều này; xét theo trải nghiệm thực tế, đa số mã OI nếu tồn tại cả phiên bản đệ quy và không đệ quy thì nhìn chung có thể tự động tối ưu thành phiên bản không đệ quy. Dưới đây là một số ví dụ cụ thể cho bạn đọc:

???+ note "[GCD](https://godbolt.org/z/8Wb6WEnzv)"
    ```cpp
    int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }
    ```

???+ note "[Dãy Fibonacci](https://godbolt.org/z/4enof6Wcb)"
    ```cpp
    // Khai triển hạng tử fib(n - 2)
    // fib(n - 1) không thể chuyển thành không đệ quy, mã sau tối ưu vẫn có độ phức
    // tạp hàm mũ
    int fib(int n) {
      if (n < 2) return 1;
      return fib(n - 1) + fib(n - 2);
    }
    ```

???+ note "[Giai thừa](https://godbolt.org/z/n64e75xrf)"
    ```cpp
    // Khai triển thành vòng lặp vô hướng, sau đó thực hiện tự động vector hóa, mã
    // sinh ra là SIMD
    unsigned fac(unsigned n) {
      if (n < 2) return 1;
      return n * fac(n - 1);
    }
    ```

Mã hợp ngữ (assembly) sau khi tối ưu của các hàm này hoàn toàn giống với phiên bản không đệ quy; trình biên dịch sẽ loại bỏ đệ quy trực tiếp. Đối với thí sinh OI, khi bật O2 có thể yên tâm viết phiên bản đệ quy của các thuật toán, sẽ không có sự khác biệt nào so với phiên bản không đệ quy. Nếu hàm bạn viết vốn dĩ không thể viết lại thành dạng không đệ quy, thì trình biên dịch cũng đành bó tay.

### Strength Reduction { #giảm-độ-mạnh-phép-toán-strength-reduction }

Là một tối ưu hóa biên dịch phổ biến. Ví dụ đơn giản nhất là biến `x * 2` thành `x << 1`; cách viết thứ hai rất thường gặp trong OI. Trình biên dịch sẽ tự động thực hiện tối ưu hóa tương tự; sau khi bật cờ tối ưu hóa, `x * 2` và `x << 1` hoàn toàn tương đương. Strength Reduction chuyển đổi các lệnh có chi phí cao thành các lệnh có chi phí thấp hơn.

#### Biến đổi toán tử vô hướng

##### Dùng phép dịch bit thay cho phép nhân

```cpp
int a;
a = x * 2;   // bad!
a = x << 1;  // good!
```

Lưu ý rằng số có dấu và số không dấu có sự khác biệt rõ rệt về mặt dịch bit (shifting) và thăng cấp kiểu (promotion). Bit dấu được xử lý đặc biệt khi dịch bit, bao gồm hai loại là dịch số học và dịch logic. Điều này đặc biệt rõ khi viết các đoạn mã chứa nhiều phép chia hai như tìm kiếm nhị phân / Segment Tree: phép chia số nguyên có dấu không thể tối ưu trực tiếp thành một bước dịch phải.

```cpp
int l, r;
/* codes */
int mid = (l + r) / 2; /* Nếu trình biên dịch không thể giả định l, r không âm,
                          sẽ sinh ra mã kém hiệu quả hơn */
                       // Không thể tối ưu thành
                       // mid = (l + r) >> 1
                       // Phản ví dụ:
                       // mid = -127
                       // mid / 2 = -63
                       // mid >> 1 = -64
```

```cpp
int mid = (l + r);
int sign = mid >> 31; /* Dịch phải logic, lấy bit dấu */
mid += sign;
mid >>= 1; /* Dịch phải số học */
```

Giải pháp khả thi:

-   Dùng `unsigned l, r;`, vốn dĩ chỉ số mảng cũng nên là kiểu không dấu
-   Sử dụng phép dịch bit trực tiếp trong mã nguồn

##### Dùng phép nhân thay cho phép chia

```cpp
int x = a / 3;
```

Quá trình này có thể biến đổi thành `x = a * 0x55555556 >> 32`; chi tiết có thể xem [bài trả lời Zhihu này](https://zhuanlan.zhihu.com/p/151038723) hoặc [bài báo gốc](https://dl.acm.org/doi/10.1145/773473.178249).

#### Tối ưu biến chỉ số (IndVars) { #giảm-độ-mạnh-biến-chỉ-số-indvars }

Trình biên dịch tự động nhận diện biến chỉ số trong vòng lặp và chuyển đổi các thao tác chi phí cao liên quan thành chi phí thấp.

```cpp
int a = 0;
for (int i = 1; i < 10; i++) {
  a = 3 * i;  // bad!
  a = a + 3;  // good!
}
```

Ở đây việc dùng trực tiếp `a = 3 * i` rất phổ biến trong OI, nhưng trình biên dịch có thể tự động phân tích để biến đổi tương đương thành `a = a + 3`, dùng phép cộng có chi phí thấp hơn thay cho phép nhân. Việc phân tích quá trình lặp của biến vòng lặp được gọi là SCEV (Scalar Evolution).

SCEV còn có thể tối ưu hóa một số vòng lặp:

```cpp
int test(int n) {
  int ans = 1;
  for (int i = 0; i < n; i++) {
    ans += i * (i + 1);
  }
  return ans;
}
```

Hàm này sẽ được tối ưu thành công thức tính tổng $O(1)$, tham khảo <https://godbolt.org/z/ET8d89vvK>. Hành vi này hiện chỉ xuất hiện ở các trình biên dịch dựa trên LLVM, còn trình biên dịch GCC thận trọng hơn.

```nasm
test(int):                               # @test(int)
        test    edi, edi
        jle     .LBB0_1
        lea     eax, [rdi - 1]
        lea     ecx, [rdi - 2]
        imul    rcx, rax
        lea     eax, [rdi - 3]
        imul    rax, rcx
        shr     rax
        imul    eax, eax, 1431655766
        and     ecx, -2
        lea     eax, [rax + 2*rcx]
        lea     eax, [rax + 2*rdi]
        dec     eax
        ret
.LBB0_1:
        mov     eax, 1
        ret
```

### Tự động vector hóa (Auto-Vectorization)

Một luồng lệnh nhiều luồng dữ liệu (SIMD) là phương pháp rất tốt để cung cấp song song hóa trên đơn nhân. Sử dụng loại lệnh này có thể tận dụng các thanh ghi SIMD của CPU, rộng hơn thanh ghi đa dụng thông thường, ví dụ chứa 4 số nguyên cùng lúc rồi tính toán. Thí sinh OI không cần hiểu chi tiết về tự động vector hóa; thông thường, trình biên dịch Clang thực hiện tự động vector hóa mạnh tay hơn GCC:

```cpp
// https://godbolt.org/z/h1hx5sWoE
void test(int *a, int *b, int n) {
  for (int i = 0; i < n; i++) {
    a[i] += b[i];
  }
}
```

#### Từ khóa kiểu `__restrict` (GNU, MSVC)

Vùng nhớ tương ứng của hai con trỏ bất kỳ có thể bị chồng lấn (overlap), lúc này cần kiểm tra riêng xem có thể dùng mã vector hay không. Hình dưới đây minh họa một ví dụ về chồng lấn con trỏ:

![](./images/overlap.svg)

`__restrict` đóng vai trò như một cam kết giúp trình biên dịch giả định rằng vùng nhớ do hai con trỏ trỏ tới sẽ không bao giờ chồng lấn lên nhau.

```cpp
void test(int* __restrict a, int* __restrict b, int n) {
  for (int i = 0; i < n; i++) {
    a[i] += b[i];
  }
}
```

`__restrict` không phải là một phần của chuẩn C++, nhưng các trình biên dịch lớn đều hỗ trợ. Từ khóa này ảnh hưởng đến chất lượng sinh mã của tự động vector hóa, có thể sử dụng khi cần ép hằng số (tối ưu cực hạn).

## Những hiểu lầm phổ biến về ngôn ngữ liên quan đến tối ưu hóa biên dịch

### `inline` - Nội tuyến

Sau khi bật O2, việc nội tuyến hàm thường do trình biên dịch tự động hoàn thành. `inline` trong định nghĩa `struct` là hoàn toàn dư thừa; nếu kỳ thi chuẩn bị tham gia bật tối ưu hóa O2 thì hoàn toàn không cần khai báo nội tuyến. Nếu không bật O2 thì dùng `inline` cũng không khiến trình biên dịch thực sự nội tuyến.

Từ khóa `inline` trong C++ hiện đại được xem là một hành vi ngữ nghĩa về liên kết (linkage) và xuất ký hiệu (symbol export), chứ không phải để nội tuyến hàm.

### `register` - Gợi ý thanh ghi giả tạo

Trình biên dịch hiện đại sẽ bỏ qua trực tiếp từ khóa `register` của bạn; việc phân bổ thanh ghi mà bạn tự nghĩ ra thường không thông minh bằng việc trình biên dịch chạy trực tiếp thuật toán phân bổ thanh ghi. Từ khóa này đã bị đánh dấu lỗi thời (deprecated) từ C++11 và bị loại bỏ từ C++17[^p0001r1].

<https://en.cppreference.com/w/cpp/keyword/register>

## Hành vi không xác định (Undefined Behavior) và tối ưu hóa biên dịch

Trình biên dịch có thể coi rằng chương trình C++ không tồn tại [hành vi không xác định](https://en.cppreference.com/w/cpp/language/ub) (undefined behavior, UB), do đó khi biên dịch chương trình có UB, trình biên dịch có thể tạo ra những kết quả không lường trước được. Đồng thời, dựa trên giả định không tồn tại UB, trình biên dịch cũng có thể thực hiện các tối ưu hóa mạnh tay và tự do hơn.

Các UB thường gặp gồm:

1.  [Tràn số có dấu](https://users.cs.utah.edu/~regehr/papers/overflow12.pdf);
2.  Sử dụng biến chưa khởi tạo;
3.  Truy cập vượt quá giới hạn (out-of-bounds);
4.  Giải tham chiếu con trỏ rỗng (null pointer dereference);
5.  Vòng lặp vô hạn không có tác dụng phụ.

Các UB khác và ví dụ có thể tìm hiểu chi tiết qua phần đọc mở rộng.

### Tràn số có dấu

```cpp
int f(int x) { return x * 2 / 2; }
```

Trình biên dịch có thể giả định chương trình không tồn tại hành vi tràn số có dấu, từ đó hàm này có thể được tối ưu thành

```cpp
int f(int x) { return x; }
```

Ví dụ: <https://godbolt.org/z/WKv3W5hvM>, <https://godbolt.org/z/qqE9nxP1j>.

Có thể tắt giả định này thông qua tùy chọn [`-fwrapv`](https://gcc.gnu.org/onlinedocs/gcc-13.2.0/gcc/Code-Gen-Options.html#index-fwrapv). Ví dụ: <https://godbolt.org/z/5x3K5KGnr>, <https://godbolt.org/z/4r4a4EzMW>.

### Sử dụng biến chưa khởi tạo

```cpp
int f(int x) {
  int a;
  if (x)  // either x nonzero or UB
    a = 42;
  return a;
}
```

Trình biên dịch có thể giả định chương trình không tồn tại hành vi sử dụng biến chưa khởi tạo, nên `a` chắc chắn sẽ được khởi tạo, từ đó hàm này có thể được tối ưu thành

```cpp
int f(int) { return 42; }
```

Ví dụ: <https://godbolt.org/z/8WYMYYjdG>, <https://godbolt.org/z/qvGd1nvv9>.

### Truy cập vượt quá giới hạn

```cpp
int table[4] = {};

bool exists_in_table(int v) {
  // return true in one of the first 4 iterations or UB due to out-of-bounds
  // access
  for (int i = 0; i <= 4; i++)
    if (table[i] == v) return true;
  return false;
}
```

Trình biên dịch có thể giả định chương trình không tồn tại hành vi truy cập vượt quá giới hạn, nên hàm này chắc chắn sẽ trả về trước khi xảy ra truy cập ngoài phạm vi, từ đó hàm này có thể được tối ưu thành

```cpp
bool exists_in_table(int) { return true; }
```

Ví dụ: <https://godbolt.org/z/xfePeYsE3>.

### Giải tham chiếu con trỏ rỗng

```cpp
int f(int* p) {
  int x = *p;
  if (!p)
    return x;  // Either UB above or this branch is never taken
  else
    return 0;
}
```

Trình biên dịch có thể giả định chương trình không tồn tại hành vi giải tham chiếu con trỏ rỗng, do đó `!p` luôn là `false`, từ đó hàm này có thể được tối ưu thành

```cpp
int f(int*) { return 0; }
```

Ví dụ: <https://godbolt.org/z/GY1jvsrb5>, <https://godbolt.org/z/4ronPsnxf>.

### Vòng lặp vô hạn không có tác dụng phụ

???+ note "Kiểm chứng định lý lớn Fermat"
    Theo [Định lý lớn Fermat](https://en.wikipedia.org/wiki/Fermat%27s_Last_Theorem), phương trình vô định $a^3=b^3+c^3$ không có nghiệm nguyên dương. Chương trình dưới đây thử duyệt các số nguyên trong đoạn $[1,1000]$ để kiểm tra phương trình này có thỏa mãn hay không; nếu trả về `true` nghĩa là đã tìm thấy một bộ nghiệm nguyên trong phạm vi $[1,1000]$, từ đó chứng minh định lý lớn Fermat sai.
    
    ```cpp
    #include <iostream>
    
    bool fermat() {
      const int max_value = 1000;
    
      // Endless loop with no side effects is UB
      for (int a = 1, b = 1, c = 1; true;) {
        if (((a * a * a) == ((b * b * b) + (c * c * c))))
          return true;  // disproved :()
        a++;
        if (a > max_value) {
          a = 1;
          b++;
        }
        if (b > max_value) {
          b = 1;
          c++;
        }
        if (c > max_value) c = 1;
      }
    
      return false;  // not disproved
    }
    
    int main() {
      std::cout << "Fermat's Last Theorem ";
      fermat() ? std::cout << "has been disproved!\n"
               : std::cout << "has not been disproved.\n";
    }
    ```

Trình biên dịch có thể giả định chương trình không tồn tại vòng lặp vô hạn không có tác dụng phụ, từ đó cho rằng vòng lặp `for` trong hàm `fermat()` chắc chắn sẽ dừng tại một thời điểm nào đó và trả về `true`, cuối cùng chương trình có thể xuất ra:

```text
Fermat's Last Theorem has been disproved!
```

Ví dụ: <https://godbolt.org/z/d834MK7bz>, <https://godbolt.org/z/Eov9nsKqf>.

## Sanitizer

Công cụ kiểm tra tính hợp lệ lúc chạy (Sanitizer). Kiểm tra trong thời gian chạy xem chương trình của bạn có hành vi không xác định, vượt quá giới hạn mảng, con trỏ rỗng, v.v. hay không.
Ở chế độ gỡ lỗi cục bộ (local debug), khuyến khích bật một số sanitizer để rút ngắn đáng kể thời gian Debug của bạn. Các sanitizer này do Google phát triển, đa số có thể dùng trong GCC và Clang. Sanitizer trên LLVM hoàn thiện hơn, vì vậy khuyến khích thí sinh dùng trình biên dịch Clang trên máy cá nhân để dò tìm các lỗi liên quan.

### Address Sanitizer `-fsanitize=address`

<https://clang.llvm.org/docs/AddressSanitizer.html>

Cả GCC và Clang đều hỗ trợ Sanitizer này. Bao gồm các mục kiểm tra sau:

-   Truy cập vượt quá giới hạn
-   Sử dụng sau khi giải phóng (use-after-free)
-   Sử dụng sau khi hàm trả về (use-after-return)
-   Giải phóng hai lần (double-free)
-   Rò rỉ bộ nhớ (memory-leaks)
-   Sử dụng sau khi ra khỏi phạm vi (use-after-scope)

Áp dụng kiểm tra này sẽ làm chương trình của bạn chậm đi khoảng 2x.

### Undefined Behavior Sanitizer `-fsanitize=undefined`

<https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html>

Undefined Behavior Sanitizer (viết tắt là UBSan) dùng để kiểm tra hành vi không xác định trong mã nguồn. Cả GCC và Clang đều hỗ trợ Sanitizer này, tự động kiểm tra xem chương trình của bạn có hành vi không xác định hay không. Các mục kiểm tra của UBSan bao gồm:

-   Tràn dịch bit, ví dụ dịch trái 72 bit đối với số nguyên 32 bit
-   Tràn số nguyên có dấu
-   Tràn dữ liệu khi ép kiểu từ số thực dấu phẩy động sang số nguyên

Các mục kiểm tra của UBSan có thể tùy chọn; về mức độ ảnh hưởng đến chương trình, hãy tham khảo địa chỉ trang web đã cung cấp.

## Linh tinh

### Compiler Explorer

Quan sát hành vi và mã hợp ngữ của các trình biên dịch khác nhau tại đây: <https://godbolt.org>

## Đọc mở rộng

1.  [The LLVM Project Blog: What Every C Programmer Should Know About Undefined Behavior #1/3](https://blog.llvm.org/2011/05/what-every-c-programmer-should-know.html)
2.  [The LLVM Project Blog: What Every C Programmer Should Know About Undefined Behavior #2/3](https://blog.llvm.org/2011/05/what-every-c-programmer-should-know_14.html)
3.  [The LLVM Project Blog: What Every C Programmer Should Know About Undefined Behavior #3/3](https://blog.llvm.org/2011/05/what-every-c-programmer-should-know_21.html)

## Tài liệu tham khảo và chú thích

[^p0001r1]: [Remove Deprecated Use of the register Keyword (open-std.org)](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2015/p0001r1.html)
