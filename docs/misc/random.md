## Tổng quan

Để sử dụng các kỹ thuật ngẫu nhiên hóa, điều kiện tiên quyết là phải có khả năng sinh số ngẫu nhiên một cách nhanh chóng. Bài viết này sẽ giới thiệu các phương pháp phổ biến để sinh số ngẫu nhiên.

### Số ngẫu nhiên và số giả ngẫu nhiên

Việc nói một số đơn lẻ là «số ngẫu nhiên» là vô nghĩa, vì vậy dưới đây chúng ta mặc định thảo luận về «dãy số ngẫu nhiên», ngay cả khi nhắc đến «số ngẫu nhiên», cũng là chỉ «một phần tử trong dãy số ngẫu nhiên».

Quá trình tính toán của các máy tính hiện nay đều mang tính tất định, do đó, chỉ dựa vào thuật toán để sinh ra một dãy số ngẫu nhiên thực sự **không thể dự đoán**, **không thể lặp lại** là điều không thể.

Tuy nhiên, trong đại đa số trường hợp, chúng ta không cần tính ngẫu nhiên mạnh đến vậy, mà chỉ cần dãy số được sinh ra mang các đặc trưng thống kê của một dãy số ngẫu nhiên (chẳng hạn như phân phối đều, độc lập với nhau, v.v.). Dãy số như vậy được gọi là dãy **số giả ngẫu nhiên**.

Ví dụ về ứng dụng của số ngẫu nhiên và số giả ngẫu nhiên trong đời sống thực tế và thuật toán:

-   Khi khảo sát lấy mẫu, thường chỉ cần sử dụng số giả ngẫu nhiên. Điều này là do vốn dĩ chúng ta chỉ quan tâm đến các đặc trưng thống kê.
-   Trong an ninh mạng thường phải dùng đến số ngẫu nhiên mạnh hơn (so với số giả ngẫu nhiên vừa nhắc đến). Nguyên nhân là kẻ tấn công có thể lợi dụng tính có thể dự đoán để khai thác lỗ hổng.
-   Các thuật toán ngẫu nhiên dùng trong OI/ICPC về cơ bản đều chỉ cần số giả ngẫu nhiên. Bởi vì các thuật toán này thường đưa số ngẫu nhiên vào để lồng ghép xác suất vào quá trình phân tích độ phức tạp, từ đó giảm độ phức tạp. Về bản chất, điều này vẫn chỉ tận dụng các đặc trưng thống kê của số ngẫu nhiên.
-   Một số thuật toán ngẫu nhiên (ví dụ [Thuật toán Moser](https://en.wikipedia.org/wiki/Algorithmic_Lov%C3%A1sz_local_lemma)) sử dụng các tính chất liên quan đến entropy của số ngẫu nhiên, do đó bắt buộc phải dùng số ngẫu nhiên thực sự.

## Các phương pháp sinh số ngẫu nhiên

### `rand`

Dùng để sinh số giả ngẫu nhiên, nhược điểm là khá chậm, khi sử dụng cần `#include<cstdlib>`.

Gọi hàm `rand()` sẽ trả về một số nguyên không âm ngẫu nhiên trong `[0,RAND_MAX]`, trong đó `RAND_MAX` là một macro trong thư viện chuẩn, trên hệ thống Linux `RAND_MAX` bằng $2^{31}-1$. Có thể dùng phép lấy dư (modulo) để giới hạn độ lớn của số được sinh ra.

Sử dụng `rand()` cần một hạt giống ngẫu nhiên (seed), có thể dùng hàm `srand(seed)` để đổi hạt giống ngẫu nhiên thành `seed`, tất nhiên không khởi tạo cũng được.

Cùng một chương trình chạy hai lần với cùng một `seed`, trên cùng một máy, cùng một trình biên dịch, kết quả sinh ngẫu nhiên sẽ giống hệt nhau.

Một lựa chọn là sử dụng thời gian hệ thống hiện tại làm hạt giống ngẫu nhiên: `srand(time(nullptr))`.

??? warning "Warning"
    Trên hệ thống `Windows`, phạm vi giá trị trả về của `rand()` là $\left[0,2^{15}\right)$ (tức `RAND_MAX` bằng $2^{15}-1$), khi cần sinh số không nhỏ hơn $2^{15}$, khuyến nghị dùng `(rand() << 15 | rand())` để sinh ra số ngẫu nhiên lớn hơn.

Về tính ngẫu nhiên của `rand()` và `rand()%n`:

-   Chuẩn C/C++ không quy định bất kỳ điều gì về chất lượng của các số ngẫu nhiên được sinh ra bởi `rand()`.
-   Cách cài đặt `rand()` của GCC đảm bảo các tính chất cơ bản như tính đồng đều của phân phối, nhưng có khuyết điểm rõ rệt như chu kỳ ở các bit thấp ngắn. (Ví dụ trên máy của tác giả, chu kỳ của dãy sinh bởi `rand()%2` dài khoảng $2\cdot 10^6$)
-   Ngay cả khi giả sử `rand()` là ngẫu nhiên đều, `rand()%n` cũng không thể đảm bảo tính đồng đều, vì số lần xuất hiện của mỗi số trong `[0,n)` trong `0%n,1%n,...,RAND_MAX%n` có thể không giống nhau. Để đảm bảo nghiêm ngặt tính đồng đều, có thể tham khảo [Daniel Lemire, Fast Random Integer Generation in an Interval](https://arxiv.org/abs/1805.10941).

### Bộ sinh số ngẫu nhiên định nghĩa sẵn

Định nghĩa một số thuật toán phổ biến đặc biệt. Nếu không có chú thích gì thêm, tất cả đều được định nghĩa trong tệp tiêu đề `<random>`.

??? warning "Warning"
    Các bộ sinh số ngẫu nhiên định nghĩa sẵn bắt đầu được sử dụng từ chuẩn C++11[^ref2].

#### Mersenne Twister

Mersenne Twister được Matsumoto và Nishimura đề xuất vào năm 1998[^ref3], được đặt tên như vậy vì một trong các cài đặt của nó là MT19937 có chu kỳ dài bằng số nguyên tố Mersenne $M_{19937} = 2^{19937} - 1$.

Bắt đầu từ C++11, lớp mẫu `std::mersenne_twister_engine` cài đặt bộ sinh số ngẫu nhiên dựa trên phương pháp trên. Vì cách sử dụng nó rất phức tạp, trên thực tế người ta thường dùng các chuyên biệt hóa (specialization) của lớp mẫu này: `std::mt19937` và `std::mt19937_64`. Ưu điểm của nó là chất lượng số ngẫu nhiên cao và tốc độ nhanh hơn `rand()` rất nhiều.

`mt19937` dựa trên Mersenne Twister 32-bit, được Matsumoto và Nishimura đề xuất năm 1998[^ref3], là một lớp bộ sinh số ngẫu nhiên có công dụng giống `rand()`, phạm vi số ngẫu nhiên giống phạm vi giá trị của kiểu `unsigned int`. Khi sử dụng chỉ cần dùng nó để định nghĩa một bộ sinh số ngẫu nhiên: `mt19937 myrand(seed)`, có thể bỏ qua `seed`, nếu không điền `seed` thì sẽ dùng hạt giống ngẫu nhiên mặc định. Nó nạp chồng `operator()`, khi cần sinh số ngẫu nhiên chỉ cần gọi `myrand()` là sẽ trả về một số ngẫu nhiên.

Một bộ sinh tương tự khác là `mt19937_64`, dựa trên Mersenne Twister 64-bit, được Matsumoto và Nishimura đề xuất năm 2000, cách sử dụng giống `mt19937`, nhưng phạm vi số ngẫu nhiên được mở rộng đến phạm vi giá trị của kiểu `unsigned long long`.

??? note "Mã minh họa"
    ```cpp
    --8<-- "docs/misc/code/random/random_1.cpp:core"
    ```

#### Bộ sinh số ngẫu nhiên đồng dư tuyến tính

Bộ sinh số ngẫu nhiên đồng dư tuyến tính (viết tắt là LCG) được Thomson và Rotenberg đề xuất năm 1958. Công thức tính của nó như sau, trong đó $A, C, M$ là các hằng số định nghĩa sẵn:

$$
s_i \equiv \begin{cases}
\operatorname{seed} & i = 0 \\
s_{i-1} \times A + C & i \ge 1
\end{cases}\pmod{M}
$$

Bắt đầu từ C++11, lớp mẫu `std::linear_congruential_engine` cài đặt bộ sinh số ngẫu nhiên dựa trên phương pháp trên, các tham số mẫu (template parameters) như sau:

```cpp
template <class UIntType, UIntType A, UIntType C, UIntType M>
class linear_congruential_engine;
```

Ở đây `UIntType` biểu thị kiểu của $s$, tiếp theo là ba hằng số.

Sau đó Lewis, Goodman và Miller vào năm 1969 đã đề xuất rằng khi lấy $A = 7^{5} = 16807$, $C = 0$, $M = 2^{31} - 1 = 2147483647$, thuật toán này có thể đạt được chu kỳ gần như lớn nhất dưới modulo đó là $2^{31} - 2$ (vì $16807$ là [căn nguyên thủy](../math/number-theory/primitive-root.md) theo modulo đó) và có các đặc trưng thống kê tương đối tốt.

Sau đó vào năm 1988, LCG với bộ tham số này được Park và Miller chọn làm «Tiêu chuẩn tối thiểu» (Minimal Standard), đơn giản vì nó cài đặt cực kỳ đơn giản, dễ hiểu, hiệu quả và có chất lượng tương đối tốt. Cuối cùng vào năm 1993, Park, Miller và Stockmeyer đã đổi tham số $A$ thành $48271$, trở thành «Tiêu chuẩn tối thiểu» mới hơn. Hai phiên bản «Tiêu chuẩn tối thiểu» này, dưới dạng chuyên biệt hóa của `linear_congruential_engine`, cũng đều được định nghĩa sẵn trong C++11, lần lượt là `minstd_rand0` và `minstd_rand`. Cụ thể:

-   Đối với `minstd_rand0`, kiểu của $s_i$ là `std::uint_fast32_t`, $A$ lấy $16807$, $C$ lấy $0$, $M$ lấy $2147483647$.

-   Đối với `minstd_rand`, kiểu của $s_i$ là `std::uint_fast32_t`, $A$ lấy $48271$, $C$ lấy $0$, $M$ lấy $2147483647$.

Cách sử dụng cũng rất đơn giản. Đầu tiên định nghĩa `std::minstd_rand myrand(seed);`, trong đó `seed` là hạt giống, nếu không điền mặc định là $1$. Sau đó gọi `myrand()` là có thể nhận được một số ngẫu nhiên.

Nếu cần tự định nghĩa bộ sinh số ngẫu nhiên dạng này và $A, C, M$ không phải là hằng số, thì cũng có thể cân nhắc tự viết cài đặt bằng tay. Phương pháp này có độ khó cài đặt thấp, nhưng độ dài chu kỳ của dãy ngẫu nhiên sinh ra khá ngắn (chu kỳ tối đa là $M$, nhưng trong phần lớn trường hợp đều ngắn hơn $M$).

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/misc/code/random/random_2.cpp"
    ```

### Bộ điều hợp động cơ số ngẫu nhiên

Trên cơ sở các bộ sinh số ngẫu nhiên định nghĩa sẵn, có thể đóng gói lại nó một lần nữa để thu được bộ sinh số ngẫu nhiên mới. Tên lớp cụ thể và cách sử dụng vui lòng xem danh sách tại [Sinh số giả ngẫu nhiên — Bộ điều hợp động cơ số ngẫu nhiên](https://zh.cppreference.com/cpp/numeric/random#.E9.9A.8F.E6.9C.BA.E6.95.B0.E5.BC.95.E6.93.8E.E9.80.82.E9.85.8D.E5.99.A8).

Đoạn mã dưới đây sử dụng `std::independent_bits_engine` để bao bọc đầu ra của `std::minstd_rand`.

```cpp
--8<-- "docs/misc/code/random/random_3.cpp"
```

### Bộ sinh số ngẫu nhiên số nguyên phân phối đều không tất định

`random_device` là một bộ sinh số ngẫu nhiên phân phối đều dựa trên phần cứng, có thể sinh số ngẫu nhiên tốc độ cao **trước khi bể entropy cạn kiệt**. Lớp này được định nghĩa trong C++11, cần tệp tiêu đề `random`. Do hiệu năng giảm mạnh sau khi bể entropy cạn kiệt, nên khuyến nghị dùng phương pháp này để sinh hạt giống cho các bộ giả ngẫu nhiên như `mt19937`, thay vì sinh trực tiếp.

`random_device` là bộ sinh bit ngẫu nhiên đều không tất định, mặc dù nếu không hỗ trợ sinh số ngẫu nhiên không tất định thì cho phép cài đặt sử dụng động cơ giả ngẫu nhiên. Hiện tại tác giả chưa nhận được báo cáo nào cho rằng máy chấm NOIP không hỗ trợ sinh số ngẫu nhiên phân phối đều dựa trên phần cứng. Nhưng để thận trọng, khuyến nghị sử dụng thuật toán này để sinh hạt giống ngẫu nhiên.

Mã tham khảo như sau.

```cpp
--8<-- "docs/misc/code/random/random_4.cpp"
```

Đầu ra có thể như sau.

```plain
0 : ********************
1 : *******************
2 : ********************
3 : ********************
4 : ********************
5 : *******************
6 : ********************
7 : ********************
8 : *******************
9 : ********************
```

### Phân phối số ngẫu nhiên

Phần này giới thiệu các bộ sinh số ngẫu nhiên yêu cầu số sinh ra phải tuân theo một phân phối nhất định, chẳng hạn như [phân phối đều rời rạc](https://en.wikipedia.org/wiki/Discrete_uniform_distribution), [phân phối Bernoulli](https://en.wikipedia.org/wiki/Bernoulli_distribution), [phân phối nhị thức](https://en.wikipedia.org/wiki/Binomial_distribution), [phân phối hình học](https://en.wikipedia.org/wiki/Geometric_distribution), [phân phối chuẩn (Gauss)](https://en.wikipedia.org/wiki/Normal_distribution).

Tên lớp cụ thể vui lòng xem danh sách tại [Sinh số giả ngẫu nhiên — Phân phối số ngẫu nhiên](https://zh.cppreference.com/w/cpp/numeric/random#.E9.9A.8F.E6.9C.BA.E6.95.B0.E5.88.86.E5.B8.83).

Chương trình dưới đây mô phỏng một con xúc xắc sáu mặt.

```cpp
--8<-- "docs/misc/code/random/random_5.cpp:header"
--8<-- "docs/misc/code/random/random_5.cpp:real-using"
--8<-- "docs/misc/code/random/random_5.cpp:fake-using"
--8<-- "docs/misc/code/random/random_5.cpp:main"
```

### Các phương pháp cài đặt khác

Đôi khi chúng ta cần tự cài đặt bộ sinh số ngẫu nhiên của riêng mình. Dưới đây là một số phương pháp sinh số ngẫu nhiên thường dùng.

#### Xorshift

Dòng bộ sinh số ngẫu nhiên Xorshift được George Marsaglia đề xuất vào năm 2003, chủ yếu dựa trên thao tác XOR một số với phép dịch bit của chính nó. Trong lập trình thi đấu, hai phiên bản thường dùng là `xorshift32` và `xorshift64`:

```cpp
--8<-- "docs/misc/code/random/random_6.cpp:core"
```

Cách sử dụng tương tự như phần lớn các bộ sinh số ngẫu nhiên đã giới thiệu ở trên: đầu tiên định nghĩa bộ sinh số ngẫu nhiên `xorshift32 rng32(seed)` hoặc `xorshift64 rng64(seed)`, trong đó `seed` là hạt giống, nếu không điền sẽ dùng hạt giống mặc định; sau đó gọi `rng32()` hoặc `rng64()` để nhận số ngẫu nhiên. Hai bộ sinh số ngẫu nhiên này khi hạt giống khác $0$ có chu kỳ lần lượt là $2^{32} - 1$ và $2^{64} - 1$; do cài đặt cực kỳ đơn giản nên thường được phát cùng với hạt giống cho thí sinh tự sinh dữ liệu phạm vi lớn nhằm giảm chi phí I/O.

#### SplitMix

Dòng bộ sinh số ngẫu nhiên SplitMix được Stelle, Lee và Flood đề xuất vào năm 2014 và được sử dụng trong lớp `java.util.SplittableRandom` của Java 8. Trong cộng đồng lập trình thi đấu, phiên bản thường dùng nhất là `splitmix64`:

```cpp
--8<-- "docs/misc/code/random/random_7.cpp:core"
```

Công dụng chính nhất của nó là băm (hash) lại một giá trị hash đã tính sẵn, nhằm chống việc bị người khác dùng dữ liệu cố tình thiết kế đánh sập bảng băm (anti-hash test) dẫn đến quá thời gian (TLE):

```cpp
--8<-- "docs/misc/code/random/random_8.cpp:core"
```

Nó cũng có thể dùng để sinh số ngẫu nhiên: đầu tiên định nghĩa `splitmix64 rng64(seed)`, trong đó `seed` là hạt giống, nếu không điền sẽ dùng hạt giống mặc định; sau đó gọi `rng64()` để nhận số ngẫu nhiên. Lúc này khá hiển nhiên rằng hàm này có chu kỳ $2^{64}$ (vì tất cả các số lớn đều là số lẻ nên $x$ có chu kỳ $2^{64}$, và mọi thao tác tiếp theo trên $z$ đều hoàn toàn khả nghịch). Điều này cũng có nghĩa là ngay cả khi bạn không nhớ nổi các tham số lớn ở trên, bạn cũng có thể viết đại vài số lẻ đủ lớn kết hợp với phép XOR và dịch phải để đạt hiệu quả tương tự.

#### Bộ sinh số ngẫu nhiên Fibonacci trễ

Sử dụng công thức sau để sinh dãy số ngẫu nhiên $\{R_i\}$ (với $0 < j < k$):

$$
R_i \equiv R_{i-j} \star R_{i-k} \bmod P
$$

Ở đây $P$ thường lấy lũy thừa của $2$ (thường dùng $2^{32}$ hoặc $2^{64}$), $\star$ biểu thị toán tử hai ngôi, có thể dùng phép cộng, phép trừ, phép nhân, hoặc phép XOR.

Phương pháp này so với bộ sinh số ngẫu nhiên đồng dư tuyến tính truyền thống thì có chu kỳ dài hơn, nhưng tính ngẫu nhiên chịu ảnh hưởng khá lớn từ điều kiện ban đầu.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/misc/code/random/random_9.cpp:core"
    ```

Đáng chú ý là trong C++11, `std::subtract_with_carry_engine` là một trong những cài đặt của loại bộ sinh số ngẫu nhiên này, còn `std::ranlux24_base` và `std::ranlux48_base` là các chuyên biệt hóa của lớp mẫu đó, `std::ranlux24` và `std::ranlux48` thì được tạo ra bằng cách bọc thêm một bộ điều hợp `std::discard_block_engine` lên trên chúng. Tuy nhiên hiện nay thường không còn khuyến nghị sử dụng chúng nữa.

## Thuật toán ngẫu nhiên

Dưới đây giới thiệu một số thuật toán ngẫu nhiên được định nghĩa trong chuẩn C++ phụ thuộc vào việc sinh số ngẫu nhiên.

### `random_shuffle`

`std::random_shuffle` được đưa vào từ C++98, dùng để xáo trộn ngẫu nhiên một dãy chỉ định. Khi sử dụng cần `#include<algorithm>`, phương pháp cài đặt thường dùng là [thuật toán Fisher-Yates](https://en.wikipedia.org/wiki/Fisher%E2%80%93Yates_shuffle).

Khi dùng chỉ cần truyền vào con trỏ hoặc iterator đầu và cuối của đoạn chỉ định (nửa khoảng đóng trái mở phải): `std::random_shuffle(first, last)` hoặc `std::random_shuffle(first, last, myrand)`.

Bộ sinh số ngẫu nhiên dùng bên trong mặc định là `rand()`. Tất nhiên cũng có thể truyền vào bộ sinh số ngẫu nhiên tự định nghĩa.

Về tính ngẫu nhiên của `random_shuffle`:

-   Trong chuẩn C++ yêu cầu `random_shuffle` phải chọn ngẫu nhiên với **xác suất bằng nhau** trong tất cả các hoán vị có thể, nhưng thư viện chuẩn mặc định libstdc++ của GCC[^note1] **không** thực hiện nghiêm ngặt điều này.
-   Một trong những nguyên nhân gây ra khuyết điểm về tính ngẫu nhiên của `random_shuffle` trong GCC là nó sử dụng cách viết như `rand()%n`. Như đã trình bày trước đó, số nguyên sinh ra theo cách này không ngẫu nhiên đều.
-   Nguyên nhân thứ hai là miền giá trị của `rand()` có giới hạn. Nếu độ dài đoạn truyền vào vượt quá `RAND_MAX`, sẽ tồn tại một số hoán vị **không thể nào** được sinh ra[^ref1].

??? warning "Warning"
    `random_shuffle` đã bị loại bỏ dần (deprecated) trong chuẩn C++14 và bị xóa khỏi chuẩn C++17.

### `shuffle`

`std::shuffle` được đưa vào từ C++11, công dụng giống `random_shuffle`. Khi sử dụng cần `#include<algorithm>`.

Điểm khác biệt là bắt buộc phải sử dụng bộ sinh số ngẫu nhiên tự định nghĩa: `std::shuffle(first, last, myrand)`.

Cài đặt `shuffle` của GCC[^note1] tuân thủ yêu cầu của chuẩn C++, tức là chọn ngẫu nhiên với xác suất bằng nhau trong tất cả các hoán vị có thể.

Dưới đây là một trình sinh test được viết bằng `rand()` và `random_shuffle()`. Dữ liệu được sinh ra là test nhỏ ngẫu nhiên cho bài [「ZJOI2012」Thảm họa](https://www.luogu.com.cn/problem/P2597).

```cpp
--8<-- "docs/misc/code/random/random_10.cpp:header"
--8<-- "docs/misc/code/random/random_10.cpp:real-using"
--8<-- "docs/misc/code/random/random_10.cpp:fake-using"
--8<-- "docs/misc/code/random/random_10.cpp:main"
```

Dưới đây là cùng trình sinh test đó được viết bằng `mt19937` và `shuffle()`.

```cpp
--8<-- "docs/misc/code/random/random_11.cpp:header"
--8<-- "docs/misc/code/random/random_11.cpp:real-using"
--8<-- "docs/misc/code/random/random_11.cpp:fake-using"
--8<-- "docs/misc/code/random/random_11.cpp:main"
```

Dưới đây là một cài đặt hoán vị ngẫu nhiên mười số nguyên dương đầu tiên.

```cpp
--8<-- "docs/misc/code/random/random_12.cpp:header"
--8<-- "docs/misc/code/random/random_12.cpp:real-using"
--8<-- "docs/misc/code/random/random_12.cpp:fake-using"
--8<-- "docs/misc/code/random/random_12.cpp:main"
```

### `sample`

`std::sample` được đưa vào từ C++17, dùng để chọn ngẫu nhiên $n$ phần tử từ một dãy; điểm khác biệt chính so với việc `shuffle` rồi lấy $n$ phần tử đầu tiên là các phần tử được chọn ra sau khi xuất vẫn giữ nguyên thứ tự tương đối. Phương pháp cài đặt thường dùng là [lấy mẫu hồ chứa (Reservoir Sampling)](https://en.wikipedia.org/wiki/Reservoir_sampling).

Cách sử dụng là `std::sample(first, last, dest, n, myrand)`, trong đó `[first, last)` biểu thị phạm vi cần lấy mẫu, `[dest, dest + n)` biểu thị nơi xuất kết quả, và `myrand` là bộ sinh số ngẫu nhiên được chỉ định.

Dưới đây là cài đặt rút ngẫu nhiên 4 chữ cái trong 11 chữ cái viết hoa.

```cpp
--8<-- "docs/misc/code/random/random_13.cpp:header"
--8<-- "docs/misc/code/random/random_13.cpp:real-using"
--8<-- "docs/misc/code/random/random_13.cpp:fake-using"
--8<-- "docs/misc/code/random/random_13.cpp:main"
```

## Tài liệu tham khảo và chú thích

[^ref1]: [Don't use rand(): a guide to random number generators in C++](https://codeforces.com/blog/entry/61587)

[^ref2]: [Sinh số giả ngẫu nhiên - cppreference.com](https://zh.cppreference.com/w/cpp/numeric/random#%E9%A2%84%E5%AE%9A%E4%B9%89%E9%9A%8F%E6%9C%BA%E6%95%B0%E7%94%9F%E6%88%90%E5%99%A8)

[^ref3]: [Mersenne Twister algorithm](https://en.wikipedia.org/wiki/Mersenne_Twister)

[^note1]: Số phiên bản là GCC 9.2.0
