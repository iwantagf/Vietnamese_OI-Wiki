Thao tác bit là các phép toán một ngôi và hai ngôi trên biểu diễn nhị phân của số nguyên, được chia thành hai loại: **phép toán bit** và **dịch bit**. Thao tác bit là một trong những phép toán cơ bản nhất trong CPU, và tốc độ của chúng thường rất nhanh.

## Số nguyên và dãy bit

Xem thêm: [Kiểu số nguyên](../lang/var.md#kiểu-số-nguyên), [Phương pháp số bù](./numeral-sys/base.md#phương-pháp-phần-bù)

Chúng ta gọi một dãy có độ dài cố định chỉ gồm `0` hoặc `1` là dãy bit. Bit ngoài cùng bên trái gọi là bit cao nhất (MSB), bit ngoài cùng bên phải gọi là bit thấp nhất (LSB).

Trong máy tính, dãy bit được dùng để biểu diễn các số nguyên trong một phạm vi nhất định. Dãy bit có độ dài $N$ chỉ có $2^N$ trạng thái, do đó chỉ có thể thiết lập ánh xạ một-một với $2^N$ số nguyên. Ánh xạ một-một này có thể chia thành hai loại: **có dấu** (signed) và **không dấu** (unsigned). Có dấu nghĩa là các số nguyên tương ứng có số âm, còn không dấu nghĩa là tất cả các số nguyên tương ứng đều không âm.

-   Đối với ánh xạ không dấu, ta có thể lấy trực tiếp biểu diễn nhị phân của số nguyên làm dãy bit; nếu độ dài chưa đủ thì điền thêm `0` vào các bit cao.

    Theo ánh xạ không dấu, dãy bit có độ dài $N$ có thể biểu diễn các số nguyên trong đoạn $[0,2^N-1]$.

-   Đối với ánh xạ có dấu, ta có hai quy tắc biểu diễn: **bù 1** (ones' complement) và **bù 2** (two's complement).

    Đối với số nguyên không âm, quy tắc biểu diễn giống với quy tắc không dấu; đối với số nguyên âm, kết quả sau khi **đảo từng bit** (tức đổi `0` thành `1`, `1` thành `0`) dãy bit tương ứng của số đối của nó được gọi là mã bù 1. Chuyển mã bù 1 sang số nguyên theo ánh xạ không dấu, sau đó cộng thêm 1, cuối cùng chuyển lại thành dãy bit theo ánh xạ không dấu và bỏ đi phần vượt quá độ dài dãy bit ban đầu, ta thu được dãy mới gọi là mã bù 2.

    Theo ánh xạ bù 1, dãy bit có độ dài $N$ có thể biểu diễn các số nguyên trong đoạn $[-2^{N-1}+1,2^{N-1}-1]$.

    Theo ánh xạ bù 2, dãy bit có độ dài $N$ có thể biểu diễn các số nguyên trong đoạn $[-2^{N-1},2^{N-1}-1]$.

Lấy dãy bit $3$ bit làm ví dụ:

| Dãy bit | Số nguyên không dấu | Số nguyên có dấu (bù 1) | Số nguyên có dấu (bù 2) |
| ------- | ------------------- | ----------------------- | ----------------------- |
| `000`   | $0$                 | $0$                     | $0$                     |
| `001`   | $1$                 | $1$                     | $1$                     |
| `010`   | $2$                 | $2$                     | $2$                     |
| `011`   | $3$                 | $3$                     | $3$                     |
| `100`   | $4$                 | $-3$                    | $-4$                    |
| `101`   | $5$                 | $-2$                    | $-3$                    |
| `110`   | $6$                 | $-1$                    | $-2$                    |
| `111`   | $7$                 | $-0$                    | $-1$                    |

Có thể thấy vấn đề lớn nhất của mã bù 1 là xuất hiện giá trị $-0$ — một "số âm" thực chất không tồn tại, nên thông thường ta chỉ dùng mã bù 2. Vì khi biểu diễn số nguyên có dấu, dấu của nó chỉ do bit cao nhất của dãy bit quyết định, nên ta gọi bit này là **bit dấu**.

Việc chuyển dãy bit về số nguyên cũng rất dễ thực hiện: với số không âm không cần thao tác đặc biệt; với mã bù 1 chỉ cần đảo bit là được số đối tương ứng; với mã bù 2 chỉ cần đảo bit rồi cộng 1 là được số đối tương ứng.

## Phép toán bit

Phép toán bit là các phép toán áp dụng một số [hàm Boolean](./boolean-algebra.md#hàm-boolean) lên từng bit của dãy bit. Một cách hình thức, với hàm Boolean $f:\mathbf{B}^k\to \mathbf{B}$, phép toán bit là hàm có dạng

$$
\begin{aligned}
    F:\left(\mathbf{B}^m\right)^k&\to \mathbf{B}^m\\
    ((p_{1,1},\dots,p_{m,1}),\dots,(p_{1,k},\dots,p_{m,k}))&\mapsto (f(p_{1,1},\dots,p_{1,k}),\dots,f(p_{m,1},\dots,p_{m,k}))
\end{aligned}
$$

trong đó $m$ là độ dài của dãy bit. Tương tự, ta thường chỉ xét các phép toán bit một ngôi và hai ngôi. Nếu không có giải thích gì thêm, các phép toán bit dưới đây chỉ giới hạn trong trường hợp một ngôi và hai ngôi.

Thông thường, ta xem **đảo bit (NOT)**, **AND theo bit**, **OR theo bit**, **XOR theo bit** là các phép toán bit cơ bản; các phép toán bit còn lại đều có thể tạo thành bằng cách kết hợp các phép toán này.

| Phép toán bit | Ký hiệu toán học              | Hàm Boolean tương ứng | Toán tử C++     | Giải thích                                              |
| ------------- | ----------------------------- | --------------------- | --------------- | ------------------------------------------------------- |
| Đảo bit (NOT) | $\operatorname{NOT}$          | $\lnot$               | `~`             | $0$ thành $1$, $1$ thành $0$                            |
| AND theo bit  | $\operatorname{AND}$          | $\land$               | `&`             | Chỉ bằng $1$ khi cả hai bit tương ứng đều bằng $1$      |
| OR theo bit   | $\operatorname{OR}$           | $\lor$                | <code>\|</code> | Bằng $1$ khi có ít nhất một trong hai bit tương ứng là $1$ |
| XOR theo bit  | $\oplus$, $\operatorname{XOR}$ | $\oplus$              | `^`             | Chỉ bằng $1$ khi hai bit tương ứng khác nhau            |

???+ warning "Warning"
    Lưu ý phân biệt giữa phép toán bit và hàm Boolean.

Ví dụ:

-   $\operatorname{NOT} 01010111=10101000$,
-   $01010011 \operatorname{AND} 00110010=00010010$,
-   $01010011 \operatorname{OR}  00110010=01110011$,
-   $01010011 \operatorname{XOR} 00110010=01100001$.

Do khi thực hiện bốn phép toán bit trên, phép tính trên từng bit là độc lập nhau, nên bốn phép toán này kế thừa trực tiếp các tính chất của hàm Boolean tương ứng.

Để thuận tiện, khi đã biết độ dài dãy bit, ta cũng có thể thực hiện phép toán bit trực tiếp trên số nguyên, ví dụ:

$$
\begin{aligned}
    \operatorname{NOT} 5&=-6,\\
    \operatorname{NOT} (-5)&=4,\\
    5 \operatorname{AND} 6 &=4,\\
    5 \operatorname{OR} 6 &=7,\\
    5 \operatorname{XOR} 6 &=3.
\end{aligned}
$$

Giả sử $x,y\geq 0$, ta cũng có thể biểu diễn phép toán bit dưới dạng tổng:

$$
\begin{aligned}
    \operatorname{NOT} x&=\sum_{n=0}^{\lfloor\log_{2}x\rfloor}2^n\left(\left(\left\lfloor\frac{x}{2^n}\right\rfloor\bmod 2+1\right)\bmod 2\right)\\
    &=2^{\left\lfloor\log_{2}x\right\rfloor +1}-1-x\\
    x\operatorname{AND} y&=\sum_{n=0}^{\lfloor\log_{2}\max\{x,y\}\rfloor}2^n\left(\left\lfloor\frac{x}{2^n}\right\rfloor\bmod 2\right)\left(\left\lfloor{\frac{y}{2^n}}\right\rfloor\bmod 2\right)\\
    x\operatorname{OR} y&=\sum_{n=0}^{\lfloor\log_{2}\max\{x,y\}\rfloor}2^n\left(\left(\left\lfloor\frac{x}{2^n}\right\rfloor\bmod 2\right)+\left(\left\lfloor{\frac{y}{2^n}}\right\rfloor\bmod 2\right)-\left(\left\lfloor\frac{x}{2^n}\right\rfloor\bmod 2\right)\left(\left\lfloor{\frac{y}{2^n}}\right\rfloor\bmod 2\right)\right)\\
    x\operatorname{XOR} y&=\sum_{n=0}^{\lfloor\log_{2}\max\{x,y\}\rfloor}2^n\left(\left(\left(\left\lfloor\frac{x}{2^n}\right\rfloor\bmod 2\right)+\left(\left\lfloor{\frac{y}{2^n}}\right\rfloor\bmod 2\right)\right)\bmod 2\right)\\
    &=\sum_{n=0}^{\lfloor\log_{2}\max\{x,y\}\rfloor}2^n\left(\left(\left\lfloor\frac{x}{2^n}\right\rfloor +\left\lfloor\frac{y}{2^n}\right\rfloor\right)\bmod 2\right)
\end{aligned}
$$

Trong trường hợp không gây nhầm lẫn, phần dưới đây sẽ lược bỏ cụm từ "theo bit".

## Dịch bit

Xem thêm: [Toán tử bit trong C++](../lang/op.md#toán-tử-thao-tác-bit).

Dịch bit là một loại phép toán hai ngôi "dịch chuyển các bit của dãy bit sang trái hoặc sang phải", tham số thứ nhất là dãy bit, tham số thứ hai thường là một số nguyên không âm. Dịch sang trái gọi là **dịch trái**, dịch sang phải gọi là **dịch phải**. Tùy theo cách điền vào các vị trí trống sau khi dịch, phép dịch bit được chia thành **dịch số học** (arithmetic shift), **dịch logic** (logical shift), và **dịch vòng** (circular shift). Trong đó:

-   Dịch logic điền 0 vào các vị trí trống,
-   Dịch phải số học điền bit dấu vào các vị trí trống; dịch trái số học giống với dịch trái logic,
-   Dịch vòng điền các bit bị tràn vào các vị trí trống.

Ví dụ với dãy bit $8$ bit `10 01 01 10`:

| Thao tác                | Kết quả       |
| ----------------------- | ------------- |
| Dịch trái số học $2$ bit | `01 01 10 00` |
| Dịch phải số học $2$ bit | `11 10 01 01` |
| Dịch trái logic $2$ bit  | `01 01 10 00` |
| Dịch phải logic $2$ bit  | `00 10 01 01` |
| Dịch trái vòng $2$ bit   | `01 01 10 10` |
| Dịch phải vòng $2$ bit   | `10 10 01 01` |

Trong C++, ta dùng `a << b` để biểu diễn dịch trái và `a >> b` để biểu diễn dịch phải; quy tắc dịch bit cụ thể được áp dụng xem tại [Toán tử bit trong C++](../lang/op.md#toán-tử-thao-tác-bit).

Ta có thể cài đặt dịch vòng bằng đoạn mã sau:

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/bit/bit_1.cpp:core"
    ```

## Ứng dụng của thao tác bit

Thao tác bit thường có ba công dụng:

1.  Thực hiện hiệu quả một số phép toán, thay thế các cách làm kém hiệu quả khác. Xem [Tối ưu hóa trình biên dịch #Giảm độ mạnh phép toán](../lang/optimizations.md#giảm-độ-mạnh-phép-toán-strength-reduction).
2.  [Biểu diễn tập hợp](./binary-set.md) (thường dùng trong [Quy hoạch động trạng thái](../dp/state.md)).
3.  Bản thân đề bài yêu cầu thực hiện thao tác bit.

Lưu ý rằng việc dùng thao tác bit thay thế các phép toán khác thường không mang lại mức tối ưu quá lớn, mà ngược lại còn khiến mã nguồn trở nên phức tạp hơn, cần cân nhắc khi sử dụng.

### Ứng dụng liên quan đến lũy thừa của 2

Vì thao tác bit tác động lên biểu diễn nhị phân nên có thể suy ra nhiều ứng dụng liên quan đến lũy thừa nguyên của 2.

Nhân (chia) một số với lũy thừa nguyên không âm của 2:

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:mul"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:mul"
    ```

??? warning "Warning"
    Phép chia thông thường chúng ta viết là làm tròn về $0$, còn phép dịch phải ở đây là làm tròn xuống (chú ý sự khác biệt này), tức là khi số lớn hơn hoặc bằng $0$ thì hai cách tương đương, khi số nhỏ hơn $0$ sẽ có khác biệt, ví dụ: `-1 / 2` có giá trị là $0$, còn `-1 >> 1` có giá trị là $-1$.

### Lấy giá trị tuyệt đối

Trên một số máy tính, hiệu năng cao hơn `n > 0 ? n : -n`.

Ví dụ dùng `n >> 31` để lấy dấu của số nguyên có dấu 32 bit. Trong Python, công thức này áp dụng cho $-2^{31} \le n < 2^{31}$. Với số nguyên Python bất kỳ, dùng `abs(n)`. Trong C++, kết quả của $n = -2^{31}$ vượt phạm vi biểu diễn của `int` 32 bit.

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:abs"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:abs"
    ```

### Lấy giá trị lớn nhất/nhỏ nhất của hai số

Trên một số máy tính, hiệu năng cao hơn `a > b ? a : b`.

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:minmax"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:minmax"
    ```

### Kiểm tra hai số khác 0 có cùng dấu hay không

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:sgn"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:sgn"
    ```

### Hoán đổi hai số

???+ note "Phương pháp này có hạn chế"
    Cách này chỉ dùng được để hoán đổi hai số nguyên, phạm vi sử dụng hạn chế.
    
    Đối với thao tác hoán đổi trong trường hợp thông thường, nên gọi trực tiếp hàm `std::swap` trong thư viện `algorithm`.

```cpp
--8<-- "docs/math/code/bit/bit_2.cpp:swap"
```

### Thao tác với một bit nhị phân của một số

Lấy một bit nhị phân của một số:

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:get_bit"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:get_bit"
    ```

Đặt một bit nhị phân của một số thành $0$:

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:unset_bit"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:unset_bit"
    ```

Đặt một bit nhị phân của một số thành $1$:

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:set_bit"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:set_bit"
    ```

Đảo một bit nhị phân của một số:

=== "C++"
    ```cpp
    --8<-- "docs/math/code/bit/bit_2.cpp:flap_bit"
    ```

=== "Python"
    ```python
    --8<-- "docs/math/code/bit/bit_2.py:flap_bit"
    ```

Các thao tác này tương đương với việc xem một biến nguyên $32$ bit như một mảng boolean có độ dài $32$.

## Trọng số Hamming

Trọng số Hamming (Hamming weight) là số lượng ký hiệu khác ký hiệu không (zero-symbol, được định nghĩa trên bảng chữ cái sử dụng) trong một chuỗi ký hiệu. Đối với một số nhị phân, trọng số Hamming của nó chính là số lượng bit $1$ của nó (tức `popcount`).

Để tìm trọng số Hamming của một số, ta có thể dùng vòng lặp: liên tục bỏ đi bit cuối cùng trong biểu diễn nhị phân của số đó (tức dịch phải $1$ bit), duy trì một biến đáp án, và trong quá trình chia thì cập nhật đáp án dựa vào việc bit thấp nhất có bằng $1$ hay không.

Mã nguồn như sau:

```cpp
--8<-- "docs/math/code/bit/bit_2.cpp:popcnt1"
```

Để tìm trọng số Hamming của một số, ta cũng có thể dùng thao tác `lowbit`: liên tục trừ đi `lowbit`[^note1] của số đó cho đến khi số đó bằng $0$.

Mã nguồn như sau:

```cpp
--8<-- "docs/math/code/bit/bit_2.cpp:popcnt2"
```

### Xây dựng hoán vị có trọng số Hamming tăng dần

Trong [Quy hoạch động trạng thái](../dp/state.md), việc duyệt theo thứ tự tăng dần của `popcount` đôi khi giúp tránh duyệt trùng lặp trạng thái. Đây là một công dụng lớn của việc xây dựng dãy sắp xếp theo trọng số Hamming tăng dần.

Dưới đây ta sẽ tìm hiểu cụ thể cách xây dựng dãy sắp xếp có trọng số Hamming tăng dần trong thời gian $O(n)$.

Ta biết rằng số nguyên nhỏ nhất có trọng số Hamming bằng $n$ là $2^n-1$. Chỉ cần có thể tìm được số kế tiếp có cùng trọng số Hamming của một số nguyên trong thời gian hằng số, ta có thể duyệt trọng số Hamming, bắt đầu từ $2^n-1$ rồi liên tục tìm số tiếp theo, qua đó xây dựng được dãy số từ $0\sim n$ thỏa mãn yêu cầu trong thời gian $O(n)$.

Ý tưởng tìm số kế tiếp có cùng trọng số Hamming của một số $x$ như sau, lấy $(10110)_2$ làm ví dụ:

-   Dịch bit $1$ ngoài cùng bên phải của $(10110)_2$ sang trái; nếu không dịch được thì dịch bit $1$ bên trái nó, cứ thế tiếp tục, thu được $(11010)_2$.

-   Dịch toàn bộ các bit $1$ từ vị trí ban đầu của bit $1$ được dịch cuối cùng trong $(11010)_2$ cho đến bit thấp nhất về sát bên phải nhất. Ở đây bit $1$ được dịch cuối cùng ban đầu nằm ở vị trí thứ ba, nên ba bit cuối $010$ phải đổi thành $001$, thu được $(11001)_2$.

Quá trình này có thể được tối ưu bằng thao tác bit:

```cpp
--8<-- "docs/math/code/bit/bit_3.cpp:hamming1"
```

-   Ở bước đầu tiên, ta cộng số $x$ với `lowbit` của nó; trong biểu diễn nhị phân, việc này tương đương với thay thế đoạn bit $1$ liên tiếp ngoài cùng bên phải của $x$ bằng một bit $1$ ở bên trái đoạn đó. Như số nhị phân $(10110)_2$ vừa nêu, sau khi cộng với `lowbit` của nó sẽ thành $(11000)_2$. Thực chất bước này đã cho ta nửa đầu của đáp án.
-   Tiếp theo ta cần bổ sung các bit $1$ ở phía sau đáp án: `lowbit` của $t$ là vị trí mới của bit $1$ ngoài cùng bên trái trong đoạn bit $1$ liên tiếp ngoài cùng bên phải của $x$, còn `lowbit` của $x$ là vị trí ngoài cùng bên phải của đoạn bit $1$ liên tiếp ngoài cùng bên phải của $x$. Vẫn lấy $(10110)_2$ làm ví dụ, $t = (11000)_2$, $\operatorname{lowbit}(t) = (01000)_2$, $\operatorname{lowbit}(x)=(00010)_2$.
-   Phép chia tiếp theo là phần khó hiểu nhất trong thao tác bit này, nhưng cũng là phần then chốt nhất. Giả sử ở **số ban đầu**, bit $1$ cao nhất của đoạn bit $1$ liên tiếp ngoài cùng bên phải nằm ở vị trí thứ $r$ (đánh số từ $0$), bit $1$ thấp nhất nằm ở vị trí thứ $l$. Khi đó `lowbit` của $t$ bằng `1 << (r+1)`, `lowbit` của $x$ bằng `1 << l`, nên `(((t&-t)/(x&-x))>>1)` thu được là `(1<<(r+1))/(1<<l)/2 = (1<<r)/(1<<l) = 1<<(r-l)`. Trong biểu diễn nhị phân, đây là số $1$ theo sau bởi $r-l$ chữ số $0$; số chữ số $0$ đúng bằng số lượng bit $1$ liên tiếp trừ đi $1$. Lấy số vừa rồi làm ví dụ, $\frac{\operatorname{lowbit(t)/2}}{\operatorname{lowbit(x)}} = \frac{(00100)_2}{(00010)_2} = (00010)_2$. Lấy số này trừ đi $1$ sẽ được phần bit thấp cần bổ sung, thực hiện phép OR với $t$ là thu được đáp án.

Do đó, mã nguồn hoàn chỉnh để duyệt $0\sim n$ theo thứ tự trọng số Hamming tăng dần là:

```cpp
--8<-- "docs/math/code/bit/bit_3.cpp:hamming2_begin"
--8<-- "docs/math/code/bit/bit_3.cpp:hamming2_end"
```

Trong đó cần chú ý xét riêng trường hợp $0$, vì $0$ không có số kế tiếp có cùng trọng số Hamming.

## Lớp và hàm liên quan trong C++

### Hàm nội dựng (built-in) của GCC

GCC còn có một số hàm nội dựng dùng cho thao tác bit:

-   `int __builtin_ffs(int x)`: trả về vị trí của bit $1$ cuối cùng ở cuối biểu diễn nhị phân của $x$, đánh số vị trí bắt đầu từ $1$ (bit thấp nhất có chỉ số $1$). Khi $x$ bằng $0$ trả về $0$.
-   `int __builtin_clz(unsigned int x)`: trả về số lượng bit $0$ đứng đầu (leading zeros) trong biểu diễn nhị phân của $x$. Khi $x$ bằng $0$, kết quả không xác định (undefined).
-   `int __builtin_ctz(unsigned int x)`: trả về số lượng bit $0$ liên tiếp ở cuối (trailing zeros) trong biểu diễn nhị phân của $x$. Khi $x$ bằng $0$, kết quả không xác định (undefined).
-   `int __builtin_clrsb(int x)`: khi bit dấu của $x$ là $0$ thì trả về số lượng bit $0$ đứng đầu trong biểu diễn nhị phân của $x$ trừ đi $1$, ngược lại trả về số lượng bit $1$ đứng đầu trong biểu diễn nhị phân của $x$ trừ đi $1$.
-   `int __builtin_popcount(unsigned int x)`: trả về số lượng bit $1$ trong biểu diễn nhị phân của $x$.
-   `int __builtin_parity(unsigned int x)`: kiểm tra tính chẵn lẻ của số lượng bit $1$ trong biểu diễn nhị phân của $x$.

Tất cả các hàm này đều có thể thêm `l` hoặc `ll` vào cuối tên hàm (như `__builtin_popcountll`) để đổi kiểu tham số thành (`unsigned`) `long` hoặc (`unsigned`) `long long` (kiểu trả về vẫn là `int`).
Ví dụ, đôi khi ta muốn tính logarit cơ số 2 của một số; nếu không xét trường hợp đặc biệt `0`, giá trị này tương đương với số bit biểu diễn nhị phân của số đó `-1`, mà số bit biểu diễn nhị phân của một số nguyên `N` bit `n` có thể biểu diễn bằng `N - __builtin_clz(n)`, do đó `N - 1 - __builtin_clz(n)` có thể tính được logarit cơ số 2 của `n`.

Vì các hàm này là hàm nội dựng, được trình biên dịch tối ưu hóa cao độ nên tốc độ chạy rất nhanh (một số thậm chí chỉ cần một chỉ thị máy).

### Số lượng bit lớn hơn

Nếu dãy bit cần thao tác rất dài, có thể sử dụng [`std::bitset`](../lang/csl/bitset.md).

## Bài tập gợi ý

-   [Luogu P1225 黑白棋游戏](https://www.luogu.com.cn/problem/P1225)

## Tài liệu tham khảo và chú thích

1.  [Bit Twiddling Hacks (Thủ thuật phép toán bit)](https://graphics.stanford.edu/~seander/bithacks.html)
2.  [Bit Operation Builtins (Using the GNU Compiler Collection (GCC))](https://gcc.gnu.org/onlinedocs/gcc/Bit-Operation-Builtins.html)
3.  [Bitwise operation - Wikipedia](https://en.wikipedia.org/wiki/Bitwise_operation)

[^note1]: Bit $1$ đầu tiên tính từ thấp lên cao trong biểu diễn nhị phân của một số cùng với các bit $0$ đứng sau nó, ví dụ `lowbit` của $(1010)_2$ là $(0010)_2$, xem chi tiết tại [Cây chỉ số nhị phân (Fenwick Tree / BIT)](../ds/fenwick.md).
