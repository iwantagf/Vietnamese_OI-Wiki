author: CCXXXI, danni, Early0v0, Enter-tainer, frank-xjh, Henry-ZHR, infiWang, Ir1d, mingyEx, ouuan, sshwy, StudyingFather, Tiphereth-A, Yanjun-Zhao

Mã Gray (Gray code) là một hệ thống số nhị phân trong đó hai số liên tiếp chỉ khác nhau ở đúng một bit. Ví dụ, dãy mã Gray của các số nhị phân $3$ bit là:

$$
000,001,011,010,110,111,101,100
$$

Lưu ý rằng chỉ số của dãy bắt đầu từ $0$, tức là $G(0)=000,G(4)=110$.

Mã Gray được Frank Gray tại Bell Labs đề xuất vào những năm 1940 và được cấp bằng sáng chế vào năm 1953.

## Xây dựng mã Gray (Biến đổi thuận)

Có nhiều cách để xây dựng mã Gray. Trước tiên chúng ta sẽ giới thiệu cách xây dựng thủ công, sau đó đưa ra mã nguồn cài đặt và chứng minh tính đúng đắn.

### Xây dựng thủ công

Mã Gray $k$ bit có thể được xây dựng theo phương pháp sau. Chúng ta bắt đầu từ mã Gray toàn $0$ và thực hiện theo chiến lược dưới đây:

1.  Đảo bit thấp nhất để thu được mã Gray tiếp theo (ví dụ $000\to 001$);
2.  Đảo bit nằm ngay bên trái của bit $1$ ngoài cùng bên phải để thu được mã Gray tiếp theo (ví dụ $001\to 011$);

Thực hiện xen kẽ hai bước trên $2^{k-1}$ lần sẽ thu được dãy mã Gray $k$ bit.

### Xây dựng đối xứng gương

Để xây dựng nhanh mã Gray $k$ bit, ta có thể lấy đối xứng gương theo chiều dọc dãy mã Gray $k-1$ bit rồi thêm bit mới vào đầu, như hình minh họa dưới đây:

$$
\begin{matrix}
k=1\\
0\\ 1\\\\\\\\\\\\\\
\end{matrix}
\to \begin{matrix}\\
\color{Red}0\\\color{Red}1\\\color{Blue}1\\\color{Blue}0\\\\\\\\\\
\end{matrix}
\to \begin{matrix}
k=2\\
{\color{Red}0}0\\{\color{Red}0}1\\{\color{Blue}1}1\\{\color{Blue}1}0\\\\\\\\\\
\end{matrix}
\to \begin{matrix}\\
\color{Red}00\\\color{Red}01\\\color{Red}11\\\color{Red}10\\\color{Blue}10\\\color{Blue}11\\\color{Blue}01\\\color{Blue}00
\end{matrix}
\to \begin{matrix}
k=3\\
{\color{Red}0}00\\{\color{Red}0}01\\{\color{Red}0}11\\{\color{Red}0}10\\{\color{Blue}1}10\\{\color{Blue}1}11\\{\color{Blue}1}01\\{\color{Blue}1}00
\end{matrix}
$$

### Phương pháp tính trực tiếp

Hãy quan sát biểu diễn nhị phân của $n$ và $G(n)$. Có thể thấy rằng bit thứ $i$ của $G(n)$ bằng $1$ khi và chỉ khi trong biểu diễn nhị phân của $n$, bit thứ $i$ bằng $1$ và bit thứ $i+1$ bằng $0$, hoặc bit thứ $i$ bằng $0$ và bit thứ $i+1$ bằng $1$. Do đó, ta có thể biểu diễn phép biến đổi này bằng phép toán XOR, tức là:

$$
G(n)=n\oplus \left\lfloor\frac{n}{2}\right\rfloor
$$

```cpp
int g(int n) { return n ^ (n >> 1); }
```

### Chứng minh tính đúng đắn

Tiếp theo chúng ta sẽ chứng minh rằng trong dãy mã Gray được sinh ra theo công thức trên, hai mã Gray liên tiếp có biểu diễn nhị phân khác nhau ở đúng một bit.

Xét sự khác biệt giữa $n$ và $n+1$. Cộng $1$ vào $n$ tương đương với việc đảo toàn bộ các bit $1$ liên tiếp ở cuối biểu diễn nhị phân của $n$, sau đó đổi bit $0$ thấp nhất thành $1$. Ta biểu diễn các bit nhị phân của $n$ và $n+1$ như sau:

$$
\begin{aligned}
(n)_2 &= \cdots0\underbrace{11\cdots11}_{k\text{ bit}}\\
(n+1)_2 &= \cdots1\underbrace{00\cdots00}_{k\text{ bit}}
\end{aligned}
$$

Khi đó, khi tính $G(n)$ và $G(n+1)$, $k$ bit cuối cùng đều sẽ trở thành dạng $\displaystyle\underbrace{100\cdots00}_{k\text{ bit}}$, còn bit thứ $k+1$ là khác nhau, vì $n$ và $n+1$ giống nhau ở mọi bit ngoại trừ $k+1$ bit cuối. Do đó bit thứ $k+1$ sẽ cùng XOR với $1$ hoặc cùng XOR với $0$. Trong cả hai trường hợp, bit thứ $k+1$ đều khác nhau. Còn các bit nằm ngoài $k+1$ bit cuối cũng thực hiện cùng một phép XOR nên kết quả giống nhau.

Điều phải chứng minh.

## Khôi phục số ban đầu từ mã Gray (Biến đổi ngược)

Tiếp theo ta xét phép biến đổi ngược của mã Gray: cho trước một mã Gray $g$, yêu cầu tìm lại số ban đầu $n$. Ta duyệt từ bit cao nhất đến bit thấp nhất (bit thấp nhất có chỉ số $1$, tức hàng đơn vị; bit cao nhất có chỉ số $k$). Khi đó mối quan hệ giữa bit thứ $i$ của $n$ và bit thứ $i$ của $g$ (ký hiệu $g_i$) như sau:

$$
\begin{aligned}
n_k &= g_k \\
n_{k-1} &= g_{k-1} \oplus n_k &&= g_k \oplus g_{k-1} \\
n_{k-2} &= g_{k-2} \oplus n_{k-1} &&= g_k \oplus g_{k-1} \oplus g_{k-2} \\
n_{k-3} &= g_{k-3} \oplus n_{k-2} &&= g_k \oplus g_{k-1} \oplus g_{k-2} \oplus g_{k-3} \\
&\vdots\\
n_{k-i} &=\displaystyle\bigoplus_{j=0}^ig_{k-j}
\end{aligned}
$$

```cpp
int rev_g(int g) {
  int n = 0;
  for (; g; g >>= 1) n ^= g;
  return n;
}
```

## Ứng dụng thực tế

Mã Gray có một số ứng dụng rất hữu ích, trong đó có những ứng dụng khá bất ngờ:

-   Dãy mã Gray của các số nhị phân $k$ bit có thể được xem như một chu trình Hamilton đi qua các đỉnh của một siêu lập phương trong không gian $k$ chiều (hình vuông trong không gian $2$ chiều, đoạn thẳng đơn vị trong không gian $1$ chiều), trong đó mỗi bit của mã Gray biểu diễn tọa độ theo một chiều.

-   Mã Gray được sử dụng để giảm thiểu sai số truyền tín hiệu trong các bộ chuyển đổi tín hiệu số - tương tự (chẳng hạn như cảm biến), vì mỗi lần chuyển tiếp chỉ có một bit thay đổi.

-   Mã Gray có thể giải bài toán Tháp Hà Nội.

    Giả sử số lượng đĩa là $n$. Ta bắt đầu từ mã Gray $n$ bit toàn $0$ là $G(0)$ và lần lượt chuyển sang mã Gray tiếp theo ($G(i)$ chuyển sang $G(i+1)$). Bit thứ $i$ trong mã Gray hiện tại biểu diễn chiếc đĩa thứ $i$ theo thứ tự từ nhỏ đến lớn.

    Vì mỗi lần chỉ có một bit thay đổi nên khi bit thứ $i$ thay đổi, ta di chuyển chiếc đĩa thứ $i$. Khi di chuyển đĩa, ngoại trừ chiếc đĩa nhỏ nhất, các đĩa khác chỉ có duy nhất một lựa chọn vị trí đặt. Khi di chuyển chiếc đĩa đầu tiên (nhỏ nhất), luôn có hai lựa chọn vị trí đặt. Do đó chiến lược của chúng ta như sau:

    Nếu $n$ là số lẻ, lộ trình di chuyển của chiếc đĩa nhỏ nhất là $f\to t\to r\to f\to t\to r\to\cdots$, trong đó $f$ là cọc ban đầu, $t$ là cọc đích cuối cùng nơi ta đặt tất cả các đĩa, và $r$ là cọc trung gian.

    Nếu $n$ là số chẵn: $f \to r \to t \to f \to r \to t \to \cdots$

-   Mã Gray cũng được ứng dụng trong lý thuyết thuật toán di truyền.

## Bài tập

-   [CSP S2 2019 D1T1](https://www.luogu.com.cn/problem/P5657) Độ khó: easy

-   [SGU #249 Matrix](http://codeforces.com/problemsets/acmsguru/problem/99999/249) Độ khó: medium

> Một phần nội dung trang này được dịch từ bài viết [Код Грея](http://e-maxx.ru/algo/gray_code) và bản dịch tiếng Anh [Gray code](https://cp-algorithms.com/algebra/gray-code.html). Bản tiếng Nga phát hành theo giấy phép Public Domain + Leave a Link; bản tiếng Anh phát hành theo giấy phép CC-BY-SA 4.0.
