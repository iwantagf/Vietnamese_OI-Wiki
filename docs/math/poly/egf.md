author: sshwy, ComeIntoCalm

Hàm sinh mũ (exponential generating function, EGF) của dãy $a$ được định nghĩa là chuỗi lũy thừa hình thức:

$$
\hat{F}(x)=\sum_{n}a_n \frac{x^n}{n!}
$$

## Các phép toán cơ bản

Phép cộng và phép trừ của hàm sinh mũ giống với hàm sinh thường, tức là cộng các hệ số của những số hạng tương ứng.

Xét phép nhân của hàm sinh mũ. Với hai dãy $a, b$, đặt hàm sinh mũ của chúng lần lượt là $\hat{F}(x), \hat{G}(x)$, khi đó

$$
\begin{aligned}
\hat{F}(x)\hat{G}(x)
&=\sum_{i\ge 0}a_i\frac{x^i}{i!}\sum_{j\ge 0}b_j\frac{x^j}{j!}\\
&=\sum_{n\ge 0}x^{n}\sum_{i=0}^na_ib_{n-i}\frac{1}{i!(n-i)!}\\
&=\sum_{n\ge 0}\frac{x^{n}}{n!}\sum_{i=0}^n\binom{n}{i}a_ib_{n-i}
\end{aligned}
$$

Do đó $\hat{F}(x)\hat{G}(x)$ là hàm sinh mũ của dãy

$$
\left\langle \sum_{i=0}^n \binom{n}{i}a_ib_{n-i} \right\rangle
$$

.

## Dạng đóng

Tương tự, chúng ta cũng xét dạng đóng của hàm sinh mũ.

Hàm sinh mũ của dãy $\langle 1,1,1,\cdots\rangle$ là:

$$
\hat{F}(x) = \sum_{n \ge 0}\frac{x^n}{n!} = \mathrm{e}^x
$$

Bởi vì khi khai triển Taylor hàm $\mathrm{e}^x$ tại $x = 0$, ta thu được đúng dạng chuỗi vô hạn của nó.

Tương tự, hàm sinh mũ của cấp số nhân $\langle 1,p,p^2,\cdots\rangle$ là:

$$
\hat{F}(x) = \sum_{n\ge 0}\frac{p^nx^n}{n!}=\mathrm{e}^{px}
$$

## Hàm sinh mũ và hàm sinh thường

Làm thế nào để hiểu về hàm sinh mũ? Chúng ta định nghĩa hàm sinh mũ của dãy $a$ là:

$$
F(x)=\sum_{n\ge 0}a_n\frac{x^n}{n!}
$$

Nhưng thực tế $F(x)$ cũng chính là hàm sinh thường của dãy $\left\langle \dfrac{a_n}{n!} \right\rangle$.

Cả hai cách hiểu này đều hoàn toàn đúng đắn. Nói cách khác, các loại hàm sinh khác nhau chỉ là sự thay đổi trong cách tiếp cận và nhìn nhận bài toán.

## Ý nghĩa tổ hợp của $\exp$ đa thức trong EGF

Nếu bạn chưa học về $\exp$ đa thức thì hãy tạm bỏ qua phần này; đây là ý nghĩa được rút ra từ việc hiểu bản chất của $\exp$, và ở một góc độ nào đó nó giúp hiểu sâu hơn về EGF.

Trong EGF, hàm $f$ trong $f^n(x)$ mặc định là một EGF, vậy trước tiên hãy xét tích của hai EGF bất kỳ

$$
\hat{H}(x) = \hat{F}(x)\hat{G}(x) = \sum_{n\geq 0} \left[ \sum_{i = 0}^n\binom {n}{i}f_ig_{n-i} \right] \frac{x^n}{n!}
$$

Đối với $[x^k]\hat{H}(x)$ thu được từ tích của hai EGF, thực chất đó là một phép tích chập. Còn nếu xét $[x^k]\hat{H}(x)$ thu được từ tích của nhiều EGF, thực chất đó là tổng các hệ số của mọi trường hợp chọn một số hạng $x^{a_i}$ từ mỗi EGF sao cho $\sum_i a_i = k$.
Hiểu theo góc độ tập hợp thì đó là số cách chia $n$ phần tử có nhãn thành $k > 0$ tập hợp có nhãn.

> Nếu $k=0$ thì hệ số hiển nhiên là tích các hằng số của từng EGF ban đầu, nhưng một số yêu cầu trong $\exp$ đa thức dẫn đến việc số hạng tự do của $f(x)$ trong $\exp$ bắt buộc phải bằng $0$, nguyên nhân cụ thể sẽ được giải thích thêm ở bên dưới.

Trong định nghĩa hệ số đa thức (xem chi tiết tại phần ý nghĩa tổ hợp của hệ số đa thức trong mục Tổ hợp), các tập hợp mặc định là có thứ tự; nhưng trong $f^k(x)$ của $\exp(f(x))$, $k$ hàm $f(x)$ nhân với nhau có cùng một EGF, trong khi phép phân hoạch tập hợp hiển nhiên là không có thứ tự, do đó hệ số của nó cần phải nhân thêm $\dfrac{1}{k!}$.

Đặt $F_k(n)$ là số cách chia $n$ phần tử có nhãn thành $k$ tập hợp khác rỗng không có thứ tự (vì là $\exp$ nên có điều kiện khác rỗng), $f_i$ là số lượng cấu trúc tổ hợp xác định trên tập hữu hạn gồm $i$ phần tử khi $i$ phần tử tạo thành một tập hợp (chính là EGF ban đầu, số cách đếm cho một tập hợp phần tử này chỉ phụ thuộc vào kích thước của tập hợp đó), khi đó $F_k(n)$ là:

$$
F_k(n)=\frac{n!}{k!}\sum_{\sum_{i}^ka_i=n}\prod_{j=1}^{k}\frac{f_{a_j}}{a_j!}
$$

Đặt EGF của $f_n$ là $\hat{F}(x)$, tức là:

$$
\hat{F}(x) = \sum_{n \geq 0} f_n\frac{x^n}{n!}
$$

Đặt EGF của $F_k(n)$ là $G_k(x)$, ta có:

$$
\begin{aligned}
G_k(x)&=\sum_{n \geq 0} F_k(n)\frac{x^n}{n!}\\
&=\sum_{n \geq 0} x^n\frac{1}{k!}\sum_{\sum_i^k a_i=n}\prod_{j=1}^{k}\frac{f_{a_j}}{a_j!}\\
&=\frac{1}{k!}\sum_{n \geq 0}\sum_{\sum_i^k a_i=n}\prod_{j=1}^{k}\frac{f_{a_j}x^{a_j}}{a_j!}\\
&=\frac{1}{k!}\hat{F}^k(x)
\end{aligned}
$$

Với mọi $k \geq 0$:

$$
\sum_{k \geq 0}G_k(x) = \sum_{k \geq 0}\frac{\hat{F}^k(x)}{k!} = \exp{\hat{F}(x)}
$$

Ở trên là cách lập công thức trực tiếp từ góc độ tổ hợp, chúng ta cũng có thể chứng minh mối quan hệ giữa $\exp(f(x))$ và $f(x)$ thông qua truy hồi.

Tương tự, đặt $F_k(n)$ là số cách chia $n$ phần tử có nhãn thành $k$ tập hợp khác rỗng (không có nhãn), $g_i$ là số phương án bên trong một tập hợp gồm $i$ phần tử (ý nghĩa giống $f_i$ ở trên), và đặt $G(x)$ là EGF của $\{g_i\}$, $H_k(x)$ là EGF của $\{F_k(n)\}$.

Trong $n$ phần tử, lấy ra $i$ phần tử để tạo thành một tập hợp tách riêng thì có $g_i$ cách, $n-i$ phần tử còn lại tạo thành $k-1$ tập hợp có $F_{k-1}(n-i)$ cách; nhưng trong một phương án phân hoạch cuối cùng, mỗi tập hợp trong đó đều có thể được chọn làm tập hợp tách riêng, nên đã bị đếm lặp $k$ lần, do đó cần phải chia cho $k$.

$$
\begin{aligned}
H_k(x) &= \sum_{n\ge 0}\cfrac{x^n}{n!}F_k(n)\\
&=\sum_{n\ge 0}\cfrac{x^n}{n!}\sum_{i=1}^{n-k+1}\binom n {i} F_{k-1}(n-i)\times g_i\times \cfrac{1}{k}\\
&=\cfrac{1}{k}\sum_{n\ge 0}\cfrac{x^n}{n!}\sum_{i=0}^{n}\binom n {i}F_{k-1}(n-i)\times g_i\\
&=\cfrac{1}{k}\cdot  H_{k-1}(x)G(x)
\end{aligned}
$$

Cận trên $n-(k-1)\geq i$ được suy ra từ phép phân hoạch thành các tập hợp khác rỗng ($k-1$ tập hợp trước đó mỗi tập có ít nhất một phần tử), nhưng nếu đặt các giá trị $F_{k-1}(n-i)$ vượt quá cận trên này bằng $0$ thì sẽ không có ảnh hưởng gì.

Sau khi có công thức truy hồi, ta có thể khai triển đệ quy với điều kiện biên khi $k=1$ là $H_1(x)=G(x)$.

$$
\begin{aligned}
H_k(x) &= \cfrac{1}{k}\cdot   H_{k-1}(x)G(x)\\
&= \cfrac{1}{k}\cdot\cfrac{1}{k-1}\cdot   H_{k-2}(x)G^2(x)\\
&=\cdots \\
&= \cfrac{1}{k}\cdot\cfrac{1}{k-1} \cdots\cfrac{1}{2}\cdot H_{1}(x)G^{k-1}(x)\\
&= \cfrac{1}{k!}G^{k}(x)\\
\end{aligned}
$$

Tương tự ta có:

$$
\begin{aligned}
\sum_{k\ge 0}H_k(x)=\sum_{k\ge 0}\cfrac{G^k(x)}{k!}=\exp G(x)
\end{aligned}
$$

Hiển nhiên **định nghĩa phân hoạch thành các tập hợp khác rỗng** ($g_0=0$) là phù hợp với ý nghĩa vốn có của nó; nếu **bao gồm cả tập rỗng** ($g_0=1$), thì trong $[x^n]G^k$ tương ứng sẽ có đóng góp từ $[x^n]G^y, y>k$ (chọn số hạng tự do trong ít nhất một hàm $G$), gây ra việc đếm lặp và không thu được đại lượng cần tìm.

Xét từ góc độ công thức truy hồi, tích của nhiều EGF cũng có thể được xem như một tổ hợp tương tự như bài toán Knapsack (quá trình gộp hai nhóm đối tượng đếm).

Tóm lại, ý nghĩa của $\exp$ đa thức chính là: **có bao nhiêu họ tập hợp sinh bởi tập các phần tử có nhãn**, hay tổng số cách phân hoạch thành một số lượng bất kỳ các tập con khác rỗng.

## Hoán vị và hoán vị vòng tròn

Hàm sinh mũ của số lượng hoán vị độ dài $n$ là

$$
\hat{P}(x)=\sum_{n\ge 0}\frac{n!x^n}{n!}=\sum_{n\ge 0}x^n=\frac{1}{1-x}
$$

Hoán vị vòng tròn được định nghĩa là số cách xếp $1,2,\cdots,n$ thành một vòng tròn. Nghĩa là các cách xếp trước và sau khi xoay là tương đương nhau (nhưng phép lật thì không tương đương).

Số hoán vị vòng tròn của $n$ số hiển nhiên là $(n-1)!$. Do đó hàm sinh mũ của số hoán vị vòng tròn $n$ phần tử là

$$
\hat{Q}(x)=\sum_{n\ge 1}\frac{(n-1)!x^n}{n!}=\sum_{n\ge 1}\frac{x^n}{n}=-\ln(1-x)=\ln\left( \frac{1}{1-x} \right)
$$

Tức là $\exp \hat{Q}(x)=\hat{P}(x)$. Nhưng đây mới chỉ là phép suy diễn ở mặt toán học. Làm thế nào để chúng ta hiểu một cách trực quan rằng: $\exp$ của EGF số hoán vị vòng tròn chính là EGF của số hoán vị?

Một hoán vị được cấu thành từ một số chu trình hoán vị. Ví dụ $p=[4,3,2,5,1]$ có hai chu trình hoán vị:

![](./images/p1.svg)

(Nghĩa là ta nối một cạnh có hướng từ $p_i$ tới $i$)

Còn các chu trình hoán vị khác nhau sẽ tạo ra các hoán vị khác nhau. Ví dụ nếu đổi chu trình hoán vị thứ hai thành

![](./images/p2.svg)

Thì hoán vị tương ứng của nó chính là $[5,3,2,1,4]$.

Nghĩa là, số cách tạo hoán vị độ dài $n$ bằng số cách:

1.  Chia $1,2,\cdots,n$ thành một số tập hợp
2.  Mỗi tập hợp tạo thành một chu trình hoán vị

Mà số cách các phần tử trong một tập hợp tạo thành một chu trình hoán vị hiển nhiên chính là số hoán vị vòng tròn có kích thước bằng kích thước tập hợp đó. Do đó số hoán vị độ dài $n$ chính là: chia $1,2,\cdots,n$ thành một số tập hợp, rồi lấy tích số hoán vị vòng tròn của mỗi tập hợp.

Đây chính là cách hiểu trực quan của $\exp$ đa thức.

Mở rộng ra:

-   Nếu EGF của cây khung **có nhãn** trên $n$ đỉnh là $\hat{F}(x)$, thì EGF của rừng khung **có nhãn** trên $n$ đỉnh chính là $\exp \hat{F}(x)$ — hiểu một cách trực quan là chia $n$ đỉnh thành một số tập hợp, mỗi tập hợp tạo thành một cây khung rồi nhân số cách lại với nhau.
-   Nếu EGF của đồ thị vô hướng liên thông có nhãn trên $n$ đỉnh là $\hat{F}(x)$, thì EGF của đồ thị vô hướng có nhãn trên $n$ đỉnh chính là $\exp \hat{F}(x)$, đại lượng sau có thể tính được rất dễ dàng:

    $$
    \exp \hat{F}(x)=\sum_{n\ge 0}2^{\binom{n}{2}}\frac{x^n}{n!}
    $$

    Do đó để tính đại lượng đầu tiên, ta chỉ cần một lần lấy $\ln$ đa thức là đủ.

Tiếp theo chúng ta hãy xem một số ứng dụng của hàm sinh mũ.

## Ứng dụng

### Số hoán vị không điểm cố định (Derangement)

???+ note "Số hoán vị không điểm cố định (Derangement)"
    Định nghĩa một hoán vị không điểm cố định độ dài $n$ là một hoán vị thỏa mãn $p_i\ne i$.
    
    Tìm hàm sinh mũ của số hoán vị không điểm cố định.

Nhìn từ góc độ chu trình hoán vị, hoán vị không điểm cố định là hoán vị không chứa khuyên (tự vòng), tức là độ dài mọi chu trình hoán vị của nó đều lớn hơn $1$. Hàm sinh mũ của các chu trình hoán vị này là

$$
\sum_{n\ge 2}\frac{x^n}{n}=-\ln\left(1-x\right)-x
$$

Do đó hàm sinh mũ của số hoán vị không điểm cố định chính là $\exp(-\ln(1-x)-x)$.

### Điểm cố định

???+ note "[Điểm cố định](https://www.51nod.com/Html/Challenge/Problem.html#problemId=1728)"
    Đề bài: Đếm số ánh xạ $f:\{1,2,\cdots,n\}\to \{1,2,\cdots,n\}$ sao cho
    
    $$
    \underbrace{f\circ f\circ\cdots\circ f}_{k}=\underbrace{f\circ f\circ\cdots\circ f}_{k-1}
    $$
    
    $nk\le 2\times 10^6,1\le k\le 3$.

Xét việc nối cạnh có hướng từ $i$ tới $f(i)$. Điều kiện bài toán tương đương với việc từ một điểm $i$ bất kỳ, đi $k$ bước và đi $k-1$ bước sẽ đến cùng một đỉnh. Tức là chu trình của đồ thị giả cây (pseudotree) là khuyên (tự vòng) và độ sâu không vượt quá $k$ (nút gốc có độ sâu là $1$). Việc coi đồ thị giả cây này như một cây có gốc là hoàn toàn tương đương. Do đó bài toán của chúng ta quy về: đếm số rừng cây có gốc gồm $n$ đỉnh có nhãn với độ sâu không vượt quá $k$.

Xét cây có gốc gồm $n$ đỉnh có nhãn có độ sâu không vượt quá $k$, giả sử hàm sinh của nó là:

$$
\hat{F_k}(x)=\sum_{n\ge 0}f_{n,k}\frac{x^n}{n!}
$$

Xét cách tính $\hat{F_k}(x)$ bằng truy hồi. Một cây có gốc độ sâu không vượt quá $k$ thực chất là một số cây có gốc có độ sâu không vượt quá $k-1$, nối toàn bộ các nút gốc của chúng vào một nút chung. Do đó

$$
\hat{F_k}(x)=x\exp \hat{F}_{k-1}(x)
$$

Khi đó hàm sinh mũ của đáp án chính là $\exp \hat{F}_k(x)$. Ta chỉ cần tìm hệ số của số hạng thứ $n$ của nó.

### Lust

???+ note "[Lust](https://codeforces.com/contest/891/problem/E)"
    Cho bạn một dãy gồm $n$ số $a_1,a_2,\cdots,a_n$ và một biến $s$ có giá trị ban đầu là $0$. Yêu cầu bạn lặp lại thao tác sau $k$ lần:
    
    -   Chọn ngẫu nhiên với xác suất đều một số $x$ trong $1,2,\cdots,n$.
    -   Cộng thêm $\prod_{i\ne x}a_i$ vào $s$.
    -   Giảm $a_x$ đi $1$.
    
    Tính kỳ vọng của $s$ sau $k$ lần thao tác.
    
    $1\le n\le 5000,1\le k\le 10^9,0\le a_i\le 10^9$.

Giả sử sau $k$ lần thao tác, $a_i$ bị giảm đi $b_i$, khi đó thực tế

$$
s=\prod_{i=1}^n a_i-\prod_{i=1}^n(a_i- b_i)
$$

Do đó bài toán thực chất quy về tính kỳ vọng của $\prod_{i=1}^n (a_i- b_i)$ sau $k$ lần thao tác.

Ta có thể tính tổng của $\prod_{i=1}^n (a_i- b_i)$ trên mọi phương án, rồi cuối cùng chia cho $n^k$.

Mà trong dãy $k$ thao tác, số cách để $i$ xuất hiện đúng $b_i$ lần là

$$
\frac{k!}{b_1!b_2!\cdots b_n!}
$$

Điều này tương tự với hệ số của phép nhân các hàm sinh mũ.

Đặt hàm sinh mũ của $a_j$ là

$$
F_j(x)=\sum_{i\ge 0}(a_j-i)\frac{x^i}{i!}
$$

Khi đó đáp án chính là

$$
[x^k]\prod_{j=1}^nF_j(x)
$$

Để tính nhanh đáp án, chúng ta cần chuyển $F_j(x)$ về dạng đóng:

$$
\begin{aligned}
F_j(x)&=\sum_{i\ge 0}a_j\frac{x^i}{i!}-\sum_{i\ge 1}\frac{x^i}{(i-1)!}\\
&=a_j\mathrm{e}^x-x\mathrm{e}^x\\
&=(a_j-x)\mathrm{e}^x
\end{aligned}
$$

Từ đó ta thu được

$$
\prod_{j=1}^nF_j(x)=\mathrm{e}^{nx}\prod_{j=1}^n(a_j-x)
$$

Trong đó $\prod_{j=1}^n(a_j-x)$ là một đa thức bậc $n$, có thể tính trực tiếp bằng vét cạn. Giả sử khai triển của nó là $\sum_{i=0}^nc_ix^i$, khi đó

$$
\begin{aligned}
\prod_{j=1}^nF_j(x)
&=\left(\sum_{i\ge 0} \frac{n^ix^i}{i!}\right)\left(\sum_{i=0}^nc_ix^i\right)\\
&=\sum_{i\ge 0}\sum_{j=0}^i c_jx^j\frac{n^{i-j}x^{i-j}}{(i-j)!}\\
&=\sum_{i\ge 0}\frac{x^{i}}{i!}\sum_{j=0}^i n^{i-j}i^{\underline{j}}c_j
\end{aligned}
$$

Chỉ cần tính hệ số của số hạng $x^k$ trong đa thức này là được.
