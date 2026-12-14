author: StudyingFather, CCXXXI, Chrogeek, ChungZH, countercurrent-time, Early0v0, Enter-tainer, GavinZhengOI, Great-designer, H-J-Granger, henrytbtrue, HeRaNO, huayucaiji, iamtwz, Ir1d, ksyx, MegaOwIer, NachtgeistW, P-Y-Y, qwqAutomaton, shuzhouliu, shuzhouliu-bot, Siger Young, sshwy, SukkaW, Tiphereth-A, tsentau, WhenMelancholy, Xeonacid, Yukimaikoriya, Zhoier, zyj-111, qute-firefly-26710-zjyjoe-lg-592080

## Giới thiệu

Phép khử Gauss (Gaussian elimination) là thuật toán kinh điển để giải hệ phương trình tuyến tính, giữ vị trí và giá trị quan trọng trong toán học hiện đại, đồng thời là một phần trọng tâm trong giảng dạy đại số tuyến tính.

Phép khử Gauss sử dụng các phép biến đổi sơ cấp trên hàng để đưa ma trận mở rộng về dạng bậc thang theo hàng, sau đó dùng phép thế ngược để giải hệ phương trình. Phép khử Gauss–Jordan (Gauss–Jordan elimination) tiến thêm một bước nữa là đưa các phần tử chính (pivot) về $1$ và khử các phần tử khác $0$ còn lại trên cột chứa phần tử chính, đưa ma trận mở rộng về dạng bậc thang rút gọn theo hàng. Hai phương pháp này có liên hệ mật thiết với nhau, nhưng quá trình khử và dạng ma trận thu được cuối cùng là khác nhau.

Ngoài việc giải hệ phương trình tuyến tính, phép khử Gauss còn có thể dùng để tính định thức, tìm ma trận nghịch đảo, cũng như trong nhiều lĩnh vực khoa học máy tính và kỹ thuật khác.

## Phương pháp khử và tư tưởng phép khử Gauss

### Định nghĩa

Phương pháp khử là việc biểu diễn một ẩn của một phương trình trong hệ theo biểu thức đại số chứa ẩn khác rồi thế vào phương trình còn lại để khử đi một ẩn và tìm nghiệm; hoặc nhân một phương trình trong hệ với một hằng số nào đó rồi cộng vào phương trình khác nhằm mục đích khử đi một ẩn. Phương pháp khử chủ yếu được dùng để giải hệ phương trình bậc nhất hai ẩn.

### Giải thích

Ví dụ 1: Dùng phương pháp khử để giải hệ phương trình tuyến tính hai ẩn:

$$
\begin{cases}
4x+y&=100 \\
x-y&=100
\end{cases}
$$

Giải: Cộng hai phương trình trong hệ để khử $y$, ta được:

$$
5x = 200
$$

Giải ra ta được:

$$
x = 40
$$

Thay $x = 40$ vào phương trình thứ hai của hệ, ta được:

$$
y = -60
$$

### Cốt lõi lý thuyết của phương pháp khử

Cốt lõi lý thuyết của phương pháp khử gồm các tính chất sau:

-   Đổi chỗ hai phương trình, tập nghiệm không đổi;

-   Nhân một phương trình với một số khác không $k$, tập nghiệm không đổi;

-   Nhân một phương trình với một số $k$ rồi cộng vào phương trình khác, tập nghiệm không đổi.

### Tư tưởng khái niệm của phép khử Gauss

Nhà toán học người Đức Gauss đã phân tích phương pháp khử và rút ra các kết luận sau:

-   Trong phương pháp khử, thành phần tham gia tính toán và thay đổi là hệ số của các biến trong phương trình;

-   Các biến không tham gia tính toán và không thay đổi;

-   Có thể dùng vị trí của hệ số để biểu thị biến, từ đó lược bỏ việc viết các biến;

-   Việc giản lược và bỏ qua các biến trong quá trình tính toán không làm thay đổi nghiệm của hệ phương trình.

Phép khử Gauss vận dụng những tư tưởng này để đưa ma trận mở rộng của hệ phương trình về dạng bậc thang theo hàng thông qua các phép biến đổi sơ cấp trên hàng. Nếu xuất hiện một hàng có toàn bộ hệ số bằng $0$ nhưng hằng số tự do khác $0$, thì hệ phương trình vô nghiệm; ngược lại, ta có thể chọn các ẩn tự do và dùng phép thế ngược để tìm các ẩn còn lại, thu được nghiệm tổng quát của hệ phương trình. Nếu tiếp tục khử các phần tử khác $0$ phía trên phần tử chính và đưa các phần tử chính về $1$ để thu được dạng bậc thang rút gọn theo hàng, thì đó là phép khử Gauss–Jordan.

## Phương pháp khử Gauss–Jordan 5 bước

## Giải thích

Dưới đây chia quá trình dùng phép khử Gauss–Jordan để giải hệ phương trình tuyến tính có nghiệm thành năm bước:

1.  Đưa ma trận mở rộng về dạng bậc thang rút gọn theo hàng bằng các phép biến đổi sơ cấp trên hàng;

2.  Khôi phục lại hệ phương trình tuyến tính;

3.  Giải biến đầu tiên;

4.  Bổ sung các ẩn tự do;

5.  Biểu diễn nghiệm tổng quát của hệ phương trình dưới dạng cột.

Dưới đây là ví dụ minh họa cụ thể cách hoạt động của thuật toán này.

## Quá trình thực hiện

Ví dụ 2: Dùng năm bước của phép khử Gauss–Jordan để giải hệ phương trình tuyến tính:

$$
\begin{cases}
2x_1+5x_3+6x_4&=9 \\
x_3+x_4&=-4 \\
2x_3+2x_4&=-8
\end{cases}
$$

### Biến đổi sơ cấp trên hàng đưa ma trận mở rộng về dạng bậc thang rút gọn

Ma trận mở rộng là ma trận mới được tạo thành bằng cách ghép ma trận hệ số $A$ của hệ phương trình với cột hằng số $b$, tức là $(A | b)$. Sử dụng ma trận mở rộng cho phép lược bỏ tên biến và dùng vị trí của hệ số để biểu thị biến. Dưới đây dùng phép khử Gauss–Jordan để đưa ma trận mở rộng về dạng bậc thang rút gọn theo hàng. Trong ma trận mở rộng, dấu gạch đứng ngăn cách giữa ma trận hệ số và cột hằng số, đại diện cho dấu bằng.

$$
\left(\begin{matrix}
2 & 0 & 5 & 6 \\
0 & 0 & 1 & 1 \\
0 & 0 & 2 & 2
\end{matrix} \middle|
\begin{matrix}
9 \\
-4 \\
-8
\end{matrix} \right)
$$

$$
\xrightarrow{r_3-2r_2}
\left(\begin{matrix}
2 & 0 & 5 & 6 \\
0 & 0 & 1 & 1 \\
0 & 0 & 0 & 0
\end{matrix} \middle|
\begin{matrix}
9 \\
-4 \\
0
\end{matrix} \right)
$$

Đưa về dạng bậc thang theo hàng

$$
\xrightarrow{\frac{r_1}{2}}
\left(\begin{matrix}
1 & 0 & 2.5 & 3 \\
0 & 0 & 1 & 1 \\
0 & 0 & 0 & 0
\end{matrix} \middle|
\begin{matrix}
4.5 \\
-4 \\
0
\end{matrix} \right)
$$

$$
\xrightarrow{r_1-r_2 \times 2.5}
\left(\begin{matrix}
1 & 0 & 0 & 0.5 \\
0 & 0 & 1 & 1 \\
0 & 0 & 0 & 0
\end{matrix} \middle|
\begin{matrix}
14.5 \\
-4 \\
0
\end{matrix} \right)
$$

Đưa về dạng bậc thang rút gọn

### Khôi phục hệ phương trình tuyến tính

$$
\begin{cases}
x_1+0.5x_4 &= 14.5\\
x_3+x_4 &= -4 \\
\end{cases}
$$

???+ note "Giải thích"
    Khôi phục hệ phương trình tuyến tính tức là viết lại dạng bậc thang rút gọn thành hệ phương trình: bổ sung các biến tương ứng vào các vị trí hệ số và khôi phục dấu gạch đứng ở giữa thành dấu bằng.

### Giải biến đầu tiên

$$
\begin{cases}
x_1 = -0.5x_4+14.5\notag \\
x_3 = -x_4-4\notag
\end{cases}
$$

???+ note "Giải thích"
    Tức là biểu diễn biến đầu tiên của mỗi phương trình trong hệ sau khi khôi phục theo các đại lượng khác. Chẳng hạn như biến đầu tiên của hai phương trình trong hệ là $x_1$ và $x_3$.

### Bổ sung các ẩn tự do

$$
\begin{cases}
x_1 = -0.5x_4+14.5 \\
x_2 = x_2 \\
x_3 = -x_4-4 \\
x_4 = x_4
\end{cases}
$$

???+ note "Giải thích"
    Bước 3 đã giải được $x_1$ và $x_3$, chứng tỏ các biến còn lại là $x_2$ và $x_4$ không bị hệ phương trình ràng buộc, là các ẩn tự do và có thể nhận giá trị tùy ý. Do đó ở bước 3 ta bổ sung thêm $x_2 = x_2, x_4 = x_4$: ẩn tự do không chịu ràng buộc, chỉ có thể bằng chính nó.

### Biểu diễn nghiệm tổng quát của hệ phương trình dưới dạng cột

$$
\begin{aligned}
\begin{pmatrix} x_1 \\ x_2 \\ x_3 \\ x_4 \end{pmatrix} &=
\begin{pmatrix} 0 \\ 1 \\ 0 \\ 0 \end{pmatrix} x_2+
\begin{pmatrix} -0.5 \\ 0 \\ -1 \\ 1 \end{pmatrix} x_4 +
\begin{pmatrix} 14.5 \\ 0 \\ -4 \\ 0 \end{pmatrix} \\
&= \begin{pmatrix} 0 \\ 1 \\ 0 \\ 0 \end{pmatrix} C_1+
\begin{pmatrix} -0.5 \\ 0 \\ -1 \\ 1 \end{pmatrix} C_2 +
\begin{pmatrix} 14.5 \\ 0 \\ -4 \\ 0 \end{pmatrix}
\end{aligned}
$$

Trong đó $C_1$ và $C_2$ là các hằng số tùy ý.

???+ note "Giải thích"
    Tức là trên cơ sở bước 4, viết nghiệm thành tổ hợp các vectơ cột. Vì $x_2$ và $x_4$ là các ẩn tự do có thể nhận giá trị tùy ý, nên ở vế phải của nghiệm, ta ký hiệu chúng lần lượt là các hằng số tùy ý $C_1$ và $C_2$ để thu được nghiệm tổng quát của hệ phương trình.

## Tính định thức

### Giải thích

Định thức (Determinant) của ma trận vuông $N \times N$ có thể hiểu là thể tích có hướng của hình khối được tạo bởi tất cả các vectơ cột.

Ví dụ:

$$
\begin{vmatrix}
1 & 0 \\
0 & 1 \end{vmatrix} = 1
$$

$$
\begin{vmatrix}
1 & 2 \\
2 & 1 \end{vmatrix} = -3
$$

Định thức có công thức

$$
\operatorname{det}(A)=\sum_{\sigma \in S_{n}} \operatorname{sgn}(\sigma) \prod_{i=1}^{n} a_{i, \sigma(i)}
$$

Trong đó $S_n$ là tập hợp tất cả các hoán vị có độ dài $n$, $\sigma$ là một hoán vị; nếu số nghịch thế của $\sigma$ là số chẵn thì $\operatorname{sgn}(\sigma)=1$, ngược lại $\operatorname{sgn}(\sigma)=−1$.

Hiểu tính bất biến của định thức thông qua khái niệm thể tích là một cách rất đơn giản:

-   Chuyển vị ma trận, định thức không đổi;

-   Đổi chỗ hai hàng (hoặc hai cột) của ma trận, định thức đổi dấu;

-   Cộng hoặc trừ một hàng (cột) vào hàng (cột) khác của ma trận, định thức không đổi;

-   Nhân tất cả các phần tử của một hàng (cột) với số $k$, định thức tăng theo đúng tỷ lệ $k$.

Từ đó, áp dụng phép khử Gauss lên ma trận, chỉ thực hiện phép đổi chỗ hai hàng và cộng bội của một hàng vào hàng khác, ta có thể thu được một ma trận tam giác trên. Định thức của ma trận này được quyết định bởi tích các phần tử trên đường chéo chính, còn dấu của nó được xác định bởi số lần đổi chỗ hàng (nếu là số lẻ thì dấu của định thức bị đảo ngược). Do đó, ta có thể tính định thức bằng phép khử Gauss với độ phức tạp $O(n^3)$.

Lưu ý rằng nếu tại một thời điểm nào đó ta không tìm thấy phần tử khác $0$ nào trong cột hiện tại, thuật toán cần dừng lại và trả về 0.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/numerical/gauss/gauss_1.cpp:core"
    ```

## Tìm ma trận nghịch đảo

Với ma trận vuông $A$, nếu tồn tại ma trận vuông $A^{-1}$ sao cho $A \times A^{-1} = A^{-1} \times A = I$, thì ma trận $A$ được gọi là khả nghịch, và $A^{-1}$ được gọi là ma trận nghịch đảo của nó.

Cho ma trận vuông $A$ cấp $n$, phương pháp tìm ma trận nghịch đảo của nó như sau:

1.  Xây dựng ma trận $(A, I_n)$ kích thước $n \times 2n$;
2.  Dùng phép khử Gauss–Jordan đưa ma trận đó về dạng bậc thang rút gọn theo hàng $(I_n, A^{-1})$, ta sẽ thu được ma trận nghịch đảo $A^{-1}$ của $A$. Nếu nửa bên trái của dạng bậc thang rút gọn cuối cùng không phải là ma trận đơn vị $I_n$, thì ma trận $A$ không khả nghịch.

Chứng minh tính đúng đắn của phương pháp này đòi hỏi nhiều kiến thức đại số tuyến tính nên không trình bày ở đây vì giới hạn độ dài. Độc giả quan tâm có thể tự tìm hiểu thêm tài liệu liên quan.

## Phép khử Gauss mở rộng

Cho $A$ là ma trận $m \times n$ trên trường $\mathbb{F}$. Tương tự ý tưởng tìm ma trận nghịch đảo, xây dựng ma trận $(A \mid I_m)$ kích thước $m \times (m+n)$. Gọi kết quả khử Gauss của $A$ là $B$, ta có

$$
(A \mid I_m) \longrightarrow (B \mid X), \qquad B = XA.
$$

Khi đó ma trận vuông khả nghịch $X$ cấp $m$ ghi lại các phép biến đổi hàng trong quá trình khử. Một số tài liệu[^shoup] gọi đây là **phép khử Gauss mở rộng** (extended Gaussian elimination). Khi $A$ là ma trận vuông khả nghịch và $B = I_n$, ta có $X = A^{-1}$.

Đặt $r = \operatorname{rank}(A)$. Lúc này $r$ hàng đầu của $B$ khác $0$, còn $m-r$ hàng cuối toàn bằng $0$. Sử dụng $B$ và $X$, ta có thể đồng thời tìm được một cơ sở cho hạt nhân phải (right nullspace) và hạt nhân trái (left nullspace) của $A$.

**Hạt nhân phải** của $A$ là không gian nghiệm của hệ phương trình thuần nhất $Av = 0$, trong đó $v \in \mathbb{F}^n$ là vectơ cột. Vì $X$ khả nghịch nên $Av = 0$ tương đương với $Bv = 0$, do đó có thể trực tiếp suy ra một cơ sở của hạt nhân phải.

Gọi các cột chứa phần tử chính của $B$ lần lượt là $p_1, p_2, \ldots, p_r$, và các cột không chứa phần tử chính (tương ứng với các ẩn tự do) là $q_1, q_2, \ldots, q_{n-r}$. Với mỗi $1 \le j \le n-r$, đặt ẩn thứ $q_j$ bằng $1$ và các ẩn tự do còn lại bằng $0$, ta thu được một vectơ nghiệm $v^{(j)}$:

$$
v^{(j)}_{q_k} = \begin{cases}
1, & k = j, \\
0, & k \ne j,
\end{cases}
\qquad
v^{(j)}_{p_i} = -B_{i,q_j} \quad (1 \le i \le r).
$$

Các vectơ này độc lập tuyến tính và sinh ra toàn bộ hạt nhân phải, nên $v^{(1)}, \ldots, v^{(n-r)}$ tạo thành một cơ sở của hạt nhân phải, và số chiều của hạt nhân phải là $n-r$.[^mit-nullspace]

**Hạt nhân trái** của $A$ là không gian gồm các vectơ cột $u \in \mathbb{F}^m$ thỏa mãn $u^TA = 0$, cũng chính là hạt nhân phải của $A^T$. Ký hiệu hàng thứ $i$ của $X$ là $X_{i,*}$. Từ $B = XA$ suy ra với mọi $r < i \le m$ ta đều có

$$
X_{i,*} A = B_{i,*} = 0.
$$

Do đó, $m-r$ hàng cuối của $X$ sau khi chuyển vị đều thuộc hạt nhân trái của $A$. Hơn nữa, vì các hàng của $X$ độc lập tuyến tính và số chiều của hạt nhân trái là $m-r$, nên các hàng này sau khi chuyển vị tạo thành một cơ sở của hạt nhân trái[^shoup][^mit-left-nullspace].

Ngoài ra, nếu chỉ cần tìm hạt nhân trái thì chỉ cần đưa $A$ về dạng bậc thang theo hàng là đủ.

## Phép khử Gauss–Jordan giải hệ phương trình XOR

Hệ phương trình XOR là hệ phương trình có dạng

$$
\begin{cases}
a_{1,1}x_1 \oplus a_{1,2}x_2 \oplus \cdots \oplus a_{1,n}x_n &= b_1\\
a_{2,1}x_1 \oplus a_{2,2}x_2 \oplus \cdots \oplus a_{2,n}x_n &= b_2\\
\cdots &\cdots \\ a_{m,1}x_1 \oplus a_{m,2}x_2 \oplus \cdots \oplus a_{m,n}x_n &= b_m
\end{cases}
$$

trong đó $\oplus$ biểu thị phép «XOR theo bit» (tức `xor` hoặc toán tử `^` trong C++), và tất cả các hệ số/hằng số trong hệ (tức $a_{i,j}$ và $b_i$) đều bằng $0$ hoặc $1$.

Do phép «XOR» thỏa mãn tính chất giao hoán và kết hợp, ta có thể lần lượt khử từng bước theo phép khử Gauss để giải hệ. Đáng chú ý là khi khử cần dùng «khử bằng XOR» thay vì «khử bằng cộng trừ», và không cần thay đổi hệ số bằng phép nhân chia (vì các hệ số đều là $0$ và $1$).

Nhận thấy ma trận mở rộng của hệ phương trình XOR là ma trận nhị phân $01$ (ma trận chỉ chứa $0$ và $1$), nên ta có thể dùng `std::bitset` trong C++ để tối ưu, giảm độ phức tạp thời gian xuống còn $O(\dfrac{n^2m}{\omega})$, trong đó $n$ là số ẩn, $m$ là số phương trình, và $\omega$ thường bằng $32$ (tùy thuộc vào kiến trúc máy).

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/numerical/gauss/gauss_2.cpp:core"
    ```

## Bài tập luyện tập

-   [Codeforces - Pháp sư và tiền cược](http://codeforces.com/contest/167/problem/E)
-   [luogu - SDOI2010 Cuốn chiếu ngoài hành tinh](https://www.luogu.com.cn/problem/P2447)

## Tài liệu tham khảo và chú thích

[^shoup]: Victor Shoup.[A Computational Introduction to Number Theory and Algebra](https://www.shoup.net/ntb/ntb-v1.pdf). Cambridge University Press, 2005.

[^mit-nullspace]: MIT OpenCourseWare.[Solving Ax = 0: Pivot Variables, Special Solutions](https://ocw.mit.edu/courses/18-06sc-linear-algebra-fall-2011/dddb31dfe72d2e2e2fd09e74713b7775_MIT18_06SCF11_Ses1.7sum.pdf#page=2). 18.06SC Linear Algebra, Fall 2011.

[^mit-left-nullspace]: MIT OpenCourseWare.[The Four Fundamental Subspaces](https://ocw.mit.edu/courses/18-06sc-linear-algebra-fall-2011/62a9db9eeab190694d40afe4734068ca_MIT18_06SCF11_Ses1.10sum.pdf#page=2). 18.06SC Linear Algebra, Fall 2011.
