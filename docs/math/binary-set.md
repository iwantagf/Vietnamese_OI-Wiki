Kiến thức tiền đề: [Phép toán bit](./bit.md#phép-toán-bit), [Số nguyên và dãy bit](./bit.md#số-nguyên-và-dãy-bit).

Biểu diễn nhị phân của một số có thể được xem như một tập hợp ($0$ biểu thị không nằm trong tập hợp, $1$ biểu thị nằm trong tập hợp). Ví dụ, tập hợp $\{1,3,4,8\}$ có thể được biểu diễn thành $(100011010)_2$. Do đó, các phép toán bit tương ứng cũng có thể được xem là các phép toán trên tập hợp.

| Phép toán | Biểu diễn tập hợp | Biểu diễn phép toán bit |
| --------- | :---------------: | :---------------------: |
| Giao      |    $a \cap b$     | $a \operatorname{AND} b$ |
| Hợp       |    $a \cup b$     | $a \operatorname{OR} b$  |
| Phần bù   |     $\bar{a}$     | $\operatorname{NOT} a$ (tập vũ trụ có tất cả các bit nhị phân là 1) |
| Hiệu      |  $a \setminus b$  | $a \operatorname{AND} \operatorname{NOT} b$ |
| Hiệu đối xứng | $a\triangle b$ | $a \operatorname{XOR} b$ |

Trước khi đi sâu vào thao tác duyệt tập con của một tập hợp, hãy xem các ví dụ ứng dụng liên quan đến phép toán bit.

### Modulo lũy thừa của 2

Lấy phần dư của một số cho lũy thừa bậc nguyên không âm của $2$ tương đương với việc lấy một số bit cuối cùng trong biểu diễn nhị phân của số đó, tức là tương đương với phép toán AND với $mod-1$.

=== "C++"
    ```cpp
    int modPowerOfTwo(int x, int mod) { return x & (mod - 1); }
    ```

=== "Python"
    ```python
    def modPowerOfTwo(x, mod):
        return x & (mod - 1)
    ```

Từ đó có thể thấy, lũy thừa bậc nguyên không âm của $2$ chia lấy dư cho chính nó sẽ cho kết quả là $0$, nghĩa là nếu $n$ là lũy thừa bậc nguyên không âm của $2$ thì kết quả phép toán AND giữa $n$ và $n-1$ bằng $0$.

Thực tế, với một số nguyên dương $n$, $n-1$ sẽ đặt bit $1$ thấp nhất của $n$ thành $0$ và đặt toàn bộ các bit đứng sau nó thành $1$. Do đó, phép toán AND giữa $n$ và $n-1$ tương đương với việc xóa bit $1$ thấp nhất của $n$.

Nhờ vậy, ta có thể kiểm tra xem một số có phải là lũy thừa bậc nguyên không âm của $2$ hay không. Khi và chỉ khi biểu diễn nhị phân của $n$ có đúng một bit $1$ thì $n$ là lũy thừa bậc nguyên không âm của $2$.

=== "C++"
    ```cpp
    bool isPowerOfTwo(int n) { return n > 0 && (n & (n - 1)) == 0; }
    ```

=== "Python"
    ```python
    def isPowerOfTwo(n):
        return n > 0 and (n & (n - 1)) == 0
    ```

### Duyệt tập con

Duyệt toàn bộ các tập con của một tập hợp được biểu diễn bằng số nhị phân tương đương với việc liệt kê tất cả các mặt nạ con (submask) của mặt nạ (mask) tương ứng với số nhị phân đó.

Mặt nạ là một chuỗi mã nhị phân, được dùng để thực hiện phép toán AND với mã nguồn nhằm thu được toán hạng mới sau khi đã che đi một số bit đầu vào của mã nguồn.

Mặt nạ có thể che chắn mã nguồn: bit $1$ trong mặt nạ có nghĩa là bit tương ứng của mã nguồn được giữ lại, còn bit $0$ trong mặt nạ có nghĩa là đặt bit tương ứng của mã nguồn thành $0$. Đổi một số bit $1$ của mặt nạ thành bit $0$ sẽ thu được mặt nạ con của mặt nạ đó; bản thân mặt nạ cũng là một mặt nạ con của chính nó.

Cho một mặt nạ $m$, để lặp hiệu quả qua tất cả các mặt nạ con $s$ của $m$, có thể cân nhắc cách cài đặt dựa trên kỹ thuật phép toán bit.

```cpp
// Duyệt các tập con khác rỗng của m theo thứ tự giảm dần
int s = m;
while (s > 0) {
  // s là một tập con khác rỗng của m
  s = (s - 1) & m;
}
```

Hoặc sử dụng câu lệnh `for` gọn hơn:

```cpp
// Duyệt các tập con khác rỗng của m theo thứ tự giảm dần
for (int s = m; s; s = (s - 1) & m)
// s là một tập con khác rỗng của m
```

Cả hai đoạn mã trên đều không xử lý mặt nạ con bằng $0$; để xử lý mặt nạ con bằng $0$, có thể dùng cách khác, ví dụ:

```cpp
// Duyệt các tập con của m theo thứ tự giảm dần
for (int s = m;; s = (s - 1) & m) {
  // s là một tập con của m
  if (s == 0) break;
}
```

Tiếp theo ta chứng minh rằng đoạn mã trên đã thăm tất cả các mặt nạ con của $m$, không trùng lặp và theo thứ tự giảm dần.

Giả sử ta có một bitmask hiện tại $s$ và muốn tiếp tục thăm bitmask kế tiếp. Việc trừ $1$ khỏi mặt nạ $s$ tương đương với việc xóa bit $1$ ngoài cùng bên phải trong mặt nạ $s$ và biến tất cả các bit bên phải nó thành $1$.

Để $s-1$ trở thành một mặt nạ con mới, cần xóa bỏ tất cả các bit $1$ dư thừa không có trong mặt nạ $m$, điều này có thể loại bỏ bằng phép toán bit `(s - 1) & m`.

Hai bước thao tác này tương đương với việc cắt tỉa mặt nạ $s-1$ để xác định giá trị lớn nhất có thể đạt được về mặt số học, tức là mặt nạ con kế tiếp sau $s$ theo thứ tự giảm dần.

Do đó, thuật toán này sinh ra tất cả các mặt nạ con của mặt nạ đó theo thứ tự giảm dần, với mỗi lần lặp chỉ thực hiện hai phép toán.

Trường hợp đặc biệt là $s=0$. Sau khi thực hiện $s-1$ sẽ thu được $-1$, trong đó mọi bit đều là $1$. Sau phép toán `(s - 1) & m` sẽ thu được $s$ mới bằng $m$. Vì vậy, nếu vòng lặp không kết thúc tại $s=0$, vòng lặp của thuật toán sẽ không thể dừng lại.

Ký hiệu $\text{popcount}(m)$ là số lượng bit $1$ trong biểu diễn nhị phân của $m$; bằng phương pháp này, ta có thể duyệt các tập con của tập $m$ trong độ phức tạp thời gian $O(2^{\text{popcount}(m)})$.

### Duyệt mặt nạ con của mọi mặt nạ

Trong các bài toán sử dụng Quy hoạch động trạng thái (Bitmask DP), đôi khi ta cần duyệt qua tất cả các mặt nạ con của mỗi mặt nạ:

```cpp
for (int m = 0; m < (1 << n); ++m)
  // Duyệt các tập con khác rỗng của m theo thứ tự giảm dần
  for (int s = m; s; s = (s - 1) & m)
// s là một tập con khác rỗng của m
```

Làm như vậy sẽ duyệt qua mọi tập con của từng tập con thuộc tập hợp kích thước $n$.

Tiếp theo ta chứng minh rằng độ phức tạp thời gian của thao tác này là $O(3^n)$, với $n$ là tổng số bit của mặt nạ, tức tổng số phần tử trong tập hợp.

Xét bit thứ $i$, tức phần tử thứ $i$ trong tập hợp, có ba trường hợp:

- Bằng $0$ trong mặt nạ $m$, do đó bằng $0$ trong mặt nạ con $s$, nghĩa là phần tử không nằm trong cả tập lớn lẫn tập nhỏ.
- Bằng $1$ trong $m$, nhưng bằng $0$ trong $s$, nghĩa là phần tử chỉ nằm trong tập lớn, không nằm trong tập nhỏ.
- Bằng $1$ trong cả $m$ và $s$, nghĩa là phần tử nằm trong cả tập lớn lẫn tập nhỏ.

Có tổng cộng $n$ bit, do đó có $3^n$ tổ hợp khác nhau.

Còn một cách chứng minh khác là:

Nếu mặt nạ $m$ có $k$ bit $1$, thì nó có $2^k$ mặt nạ con. Với một giá trị $k$ cho trước, có $\dbinom{n}{k}$ mặt nạ $m$ tương ứng, do đó tổng số tất cả các mặt nạ con là:

$$
\sum_{k=0}^n \dbinom{n}{k} 2^k
$$

Tổng trên bằng khai triển của $(1+2)^n$ theo định lý nhị thức, do đó có $3^n$ tổ hợp khác nhau.

### Tài liệu tham khảo

**Trang này được dịch chủ yếu từ bài viết [Перебор всех подмасок данной маски](http://e-maxx.ru/algo/all_submasks) và bản dịch tiếng Anh của nó [Submask Enumeration](https://cp-algorithms.com/algebra/all_submasks.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**

### Bài tập

- [Atcoder - Close Group](https://atcoder.jp/contests/abc187/tasks/abc187_f)
- [Codeforces - Nuclear Fusion](http://codeforces.com/problemset/problem/71/E)
- [Codeforces - Sandy and Nuts](http://codeforces.com/problemset/problem/599/E)
- [UVa 1439 - Exclusive Access 2](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=4185)
- [UVa 11825 - Hackers' Crackdown](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=2925)
