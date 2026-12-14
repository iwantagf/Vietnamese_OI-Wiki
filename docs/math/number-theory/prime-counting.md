author: Peanut-Tang, Early0v0, Vxlimo, GHLinZhengyu, 1196131597, c-forrest

Bài viết này giới thiệu các thuật toán dưới tuyến tính (sublinear) cho bài toán đếm số nguyên tố. Bài toán đếm số nguyên tố là tính số lượng các số nguyên tố không vượt quá $n$, ký hiệu là $\pi(n)$. Với $n\sim 10^8$, ta có thể tính bằng [sàng nguyên tố](./sieve.md) trong thời gian $\tilde O(n)$. Tuy nhiên, khi $n \sim 10^{10}$ hoặc lớn hơn, các thuật toán dựa trên tư tưởng duyệt như sàng nguyên tố sẽ khó áp dụng. Đối với trường hợp này, bài viết giới thiệu một loạt thuật toán tương đối dễ cài đặt, với độ phức tạp thời gian chủ yếu nằm trong khoảng từ $\tilde O(n^{2/3})$ đến $\tilde O(n^{3/4})$.

Bài toán đếm số nguyên tố là một trường hợp đặc biệt của bài toán tính tổng tiền tố lũy thừa số nguyên tố. Thuật toán Lucy được giới thiệu trong bài viết này có thể tổng quát hóa trực tiếp sang tổng tiền tố lũy thừa số nguyên tố, và sự tổng quát hóa này cấu thành một phần của các thuật toán tính tổng hàm nhân tính như [sàng Min\_25](./min-25.md).

???+ tip "Tip"
    Bài viết này cung cấp nhiều thuật toán đếm số nguyên tố. Để đảm bảo tính dễ đọc, không có quá nhiều tối ưu hằng số được thực hiện. Các thuật toán này có sự khác biệt về hiệu năng thời gian, không gian và độ khó cài đặt; bạn đọc có thể lựa chọn thuật toán phù hợp theo nhu cầu của mình. Với dữ liệu trong phạm vi $10^{11}\sim 10^{13}$, thuật toán ở mục [Quy tắc cắt tỉa Lehmer](#quy-tắc-cắt-tỉa-lehmer) thường đã đủ hiệu quả và tương đối dễ cài đặt; [Thuật toán Lucy sau tối ưu](#tối-ưu-sâu-hơn) cài đặt hơi phức tạp hơn nhưng có hiệu năng thời gian và không gian cực kỳ xuất sắc. Với phạm vi dữ liệu nhỏ hơn, [Thuật toán Lucy nguyên bản](#thuật-toán-lucy) dễ cài đặt nhất và có ứng dụng rộng rãi hơn trong việc tính tổng hàm nhân tính.

## Khái niệm và ký hiệu cơ bản

Bài viết này sử dụng các ký hiệu sau:

-   $\mathbf P$ là tập hợp các số nguyên tố (dương), và $p_a$ là số nguyên tố nhỏ thứ $a$ (chỉ số bắt đầu từ $1$). Để thuận tiện trình bày, đặt thêm $p_0=1$. Trong bài viết này, các chữ cái $p$ và $q$ luôn biểu thị số nguyên tố.
-   $\operatorname{lpf}(n)$ biểu thị ước nguyên tố nhỏ nhất của $n$. Đặt thêm $\operatorname{lpf}(1)=+\infty$.
-   $D(x) = \{\lfloor x/i\rfloor : i = 1,2,\dots,\lfloor x\rfloor\}$. Tính chất của nó xem chi tiết tại mục [Tính chất của chia khối số học](./sqrt-decomposition.md#tính-chất).
-   $\pi(x)$ là số lượng số nguyên tố không vượt quá $x$.
-   $\varphi(x,a)=\#\{n \in\mathbf N_+ : n \le x,~ (p\mid n \implies p > p_a)\}$ là số lượng các số nguyên dương không vượt quá $x$ mà mọi thừa số nguyên tố của chúng đều lớn hơn $p_a$.
-   $P_k(x,a)=\#\{n\in\mathbf N_+ : n \le x,~ n = q_1q_2\cdots q_k,~ \forall i(q_i > p_a)\}$ là số lượng các số nguyên dương không vượt quá $x$ có số lượng thừa số nguyên tố (tính cả bội) đúng bằng $k$ và mọi thừa số nguyên tố đều lớn hơn $p_a$.
-   $S(x,a)$ là số lượng các số nguyên lớn hơn $1$ và không vượt quá $x$ còn lại sau khi sàng bằng $a$ số nguyên tố đầu tiên trong sàng Eratosthenes.

Các hàm này có những tính chất đơn giản sau:

-   $\varphi(x,0) = \lfloor x\rfloor$.
-   $S(x,a) = \varphi(x,a) + \min\{\pi(x),a\} - 1$.
-   $\varphi(x,a) = \sum_{k=0}^{\infty} P_k(x,a)$.
-   $P_0(x,a) = 1$.
-   $P_1(x,a) = \pi(x) - \min\{\pi(x),a\}$.
-   Với $x < p_{a+1}^k$, ta có $P_k(x,a) = 0$.

Những tính chất này đều có thể suy ra dễ dàng từ định nghĩa của chúng.

## Thuật toán Meissel–Lehmer

Thay biểu thức của $P_0$ và $P_1$ vào khai triển của $\varphi$, biến đổi đơn giản ta thu được

$$
\pi(x) = \varphi(x,a) + a - 1 - P_2(x,a) - P_3(x,a) - \cdots.
$$

Điều này có nghĩa là $\pi(x)$ có thể được tính thông qua giá trị của $\varphi(x,a)$, với sai số được cho bởi một chuỗi các số hạng $P_k$. Khi giá trị của $a$ tăng lên, số lượng các số hạng sai số cũng giảm dần. Đặc biệt, với $a = \pi(\sqrt{x})$, ta có $P_2(x,a)=P_3(x,a)=\cdots=0$, tức là

$$
\pi(x) = \varphi(x,\pi(\sqrt{x})) + \pi(\sqrt{x}) - 1.
$$

Với $\pi(x^{1/3}) \le a < \pi(\sqrt{x})$, số hạng $P_2(x,a)$ khác 0, nhưng các số hạng tiếp theo vẫn bằng 0, tức là

$$
\pi(x) = \varphi(x,a) + a - 1 - P_2(x,a).
$$

Tương tự, với $\pi(x^{1/4}) \le a < \pi(x^{1/3})$, cả hai số hạng $P_2(x,a)$ và $P_3(x,a)$ đều khác 0, và cứ thế tiếp tục. Tóm lại, bằng cách sử dụng các hệ thức chuyển đổi này, ta có thể đưa việc tính $\pi(x)$ về việc tính $\varphi(x,a)$ và các số hạng $P_k(x,a)$. Mọi thuật toán dựa trên các hệ thức chuyển đổi này đều có thể gọi là thuật toán Meissel–Lehmer.

Đối với $\varphi(x,a)$, ta có hệ thức truy hồi sau:

$$
\varphi(x,a) = \varphi(x,a - 1) - \varphi\left(\dfrac{x}{p_a},a-1\right).
$$

Một cách tự nhiên, điều kiện biên được cho bởi $\varphi(x,0) = \lfloor x\rfloor$.

???+ example "Ví dụ"
    Lấy $x=30,a=2$ làm ví dụ ($p_a=3$), một bước truy hồi được minh họa như hình dưới đây:
    
    ![](images/phi-recurrence.svg)
    
    Trong hình, các ô màu xanh lục biểu thị các số nguyên có mọi thừa số nguyên tố đều lớn hơn $p_a=3$ ($1$ không có thừa số nguyên tố, cũng được tính vào đây); gộp cả màu xanh lục và màu cam biểu thị các số nguyên có mọi thừa số nguyên tố đều lớn hơn $2$. Số lượng của nhóm trước là $\varphi(x,a)=\varphi(30,2)=10$, số lượng của nhóm sau là $\varphi(x,a-1)=\varphi(30,1)=15$.
    
    Hiệu của hai nhóm chính là phần màu cam: chia hết cho $3$ và không chứa ước nguyên tố nhỏ hơn $3$. Do đó, các số màu cam đều có dạng $n=3k$. Vì mọi thừa số nguyên tố của $k$ cũng là thừa số nguyên tố của $n$, nên $k$ cũng không chứa ước nguyên tố nhỏ hơn $3$, tức là bản thân $k$ cũng rơi vào vùng màu xanh lục hoặc màu cam; hơn nữa từ $3k\le 30$ suy ra $k\le\lfloor x/p_a\rfloor=10$. Ngược lại cũng vậy: các thừa số nguyên tố của $n=3k$ chẳng qua là $3$ và các thừa số nguyên tố của $k$, nên chỉ cần $k\le 10$ và không chứa ước nguyên tố nhỏ hơn $3$ thì $n$ sẽ rơi vào phần màu cam. Do đó, giữa chúng có một tương ứng một-một.
    
    Bảng được cố ý xếp thành $30/3=10$ cột, nên hàng đầu tiên chính xác là $1,\dots,10$. Các số $k$ như vậy chính là các ô màu xanh lục và màu cam trong khung nét đứt, tổng cộng có $\varphi(x/p_a,a-1)=\varphi(30/3,1)=5$ số; ở góc trên bên phải mỗi ô màu cam, $3\times k$ chỉ ra giá trị $k$ tương ứng với nó. Do đó
    
    $$
    \varphi(x,a) = \varphi(x,a-1) - \varphi\left(\left\lfloor\dfrac{x}{p_a}\right\rfloor,a-1\right).
    $$
    
    Tức là, $\varphi(30,2)=\varphi(30,1)-\varphi(30/3,1)=15-5=10$.

Khi sử dụng hệ thức này để tính đệ quy, cây đệ quy thu được là một cây nhị phân. Khai triển hoàn toàn, ta thu được

$$
\varphi(x,a) = \sum_{n\mid p_1p_2\cdots p_a} \mu(n)\left\lfloor\dfrac{x}{n}\right\rfloor.
$$

Từ đó, số lượng nút lá của cây nhị phân này bằng số lượng các số $p_a$-trơn không chứa ước chính phương (tức là các số nguyên không chứa thừa số nguyên tố lớn hơn $p_a$) không vượt quá $x$, và số lượng này là $\Theta(x)$[^smooth]. Điều này có nghĩa là nếu tính đệ quy trực tiếp, độ phức tạp vẫn là $\Omega(x)$. Để tính nhanh, cần phải cắt tỉa (pruning) cây nhị phân này một cách thích hợp. Sự khác biệt chính giữa các thuật toán Meissel–Lehmer khác nhau nằm ở phương pháp cắt tỉa. Trong tài liệu chuyên ngành, chúng được gọi là **quy tắc cắt tỉa** (truncation rule). Tiếp theo, mục này sẽ tập trung giới thiệu một vài quy tắc cắt tỉa đơn giản.

Cuối cùng là xử lý $P_k(x,a)$. Lấy $P_2(x,a)$ làm ví dụ, ta có

$$
\begin{aligned}
P_2(x,a) &= \sum_{i,j:~p_a < p_i\le p_j\le x/p_i} 1 = \sum_{i = a+1}^{\pi(\sqrt{x})}\sum_{j=i}^{\pi(x/p_i)} 1 \\
&= \sum_{i = a+1}^{\pi(\sqrt{x})}\left(\pi\left(\dfrac{x}{p_i}\right) - i + 1\right)\\
&= \sum_{i = a+1}^{\pi(\sqrt{x})}\pi\left(\dfrac{x}{p_i}\right)-\dfrac{1}{2}\left(\pi(\sqrt{x})+a-1\right)\left(\pi(\sqrt{x}) - a\right).
\end{aligned}
$$

Điều này có nghĩa là việc tính $P_2(x,a)$ có thể được đưa về tính một số giá trị $\pi(x/p)$. Với $k>2$, vẫn tồn tại các công thức tổng tương tự, nhưng số lớp của tổng sẽ nhiều lên, nên dần trở nên không thực tế. Các thuật toán phổ biến thường chọn $a\ge\pi(x^{1/3})$ để tránh phải tính thêm các số hạng $P_k$. Khi tính toán thực tế, thường cân nhắc sử dụng sàng nguyên tố để tiền xử lý các giá trị $\pi(x/p)$ của phần này.

Các nhà toán học từ rất sớm đã suy nghĩ về bài toán tính trực tiếp $\pi(x)$ mà không phụ thuộc vào duyệt. Legendre đã đưa ra biểu thức trên tại $a=\pi(\sqrt{x})$, nhưng khai triển hoàn toàn $\varphi(x,a)$ thu được quá nhiều số hạng, không thể dùng để tính toán thực tế. Năm 1870, Meissel đề xuất rằng có thể tính tại $a=\pi(x^{1/3})$, giảm số lượng số hạng trong khai triển $\varphi(x,a)$ mà sai số vẫn dễ tính. Năm 1959, Lehmer tiếp tục cải tiến và đơn giản hóa quy trình này. Năm 1985, quy tắc cắt tỉa do Lagarias, Miller và Odlyzko đề xuất lần đầu tiên đã cải thiện ý tưởng này xuống độ phức tạp dưới tuyến tính, đạt được độ phức tạp thời gian $\tilde O(x^{2/3})$ và độ phức tạp không gian $\tilde O(x^{1/3})$. Sau đó, Deléglise và Rivat (1996), Gourdon (2001) và Staple (2015)... đã thực hiện thêm nhiều tối ưu hóa theo hướng này, giảm hơn nữa số mũ của $\log x$ trong độ phức tạp. Cần lưu ý rằng các thuật toán này để duy trì độ phức tạp không gian tốt nhằm xử lý các bài toán cỡ $x\sim 10^{26}$ thường khá rắc rối. Mục này sẽ đơn giản hóa đáng kể các chi tiết đó, chỉ giới thiệu một số ý tưởng tối ưu đơn giản. Điều này sẽ hy sinh một phần độ phức tạp thời gian và không gian, nhưng mã nguồn tương đối dễ cài đặt. Bạn đọc quan tâm đến cách xử lý trong các bài báo gốc có thể tham khảo tài liệu ở cuối bài để tự tìm hiểu.

Ngoài ra, bên cạnh phương pháp duyệt và phương pháp tổ hợp được giới thiệu trong bài này, việc tính $\pi(x)$ còn có thể sử dụng phương pháp giải tích để đạt độ phức tạp thời gian $\tilde O(\sqrt{x})$. Tuy nhiên, chúng không thể áp dụng trong lập trình thi đấu nên bài viết này không giới thiệu.

### Quy tắc cắt tỉa Lehmer

Lehmer (1959) đã đề xuất một quy tắc cắt tỉa. Đối với hai trường hợp sau, không khai triển $\varphi(u,b)$ nữa:

1.  Khi $u < p_b$;
2.  Khi $b = c$, trong đó $c$ là một số nguyên dương nhỏ được chọn trước.

Với trường hợp thứ nhất, theo thảo luận ở trên, chắc chắn có $\varphi(u,b)=1$, không cần tính. Với trường hợp thứ hai, cần tính thêm giá trị của $\varphi(u,c)$. Theo định nghĩa, ta có

$$
\varphi(u,c) = \sum_{n=1}^{u} \prod_{b=1}^{c} [p_b \nmid n].
$$

Vì quan hệ chia hết cho $p_b$ có chu kỳ $p_b$, nên số hạng tổng $\prod_{b=1}^{c} [p_b \nmid n]$ có chu kỳ $p_c\# = \prod_{b=1}^{c}p_b$. Lợi dụng tính tuần hoàn, ta có

$$
\varphi(u,c) = \left\lfloor\dfrac{u}{p_c\#}\right\rfloor \varphi(p_c\#, c) + \varphi(u \bmod p_c\#, c).
$$

Do đó, chỉ cần dùng hệ thức truy hồi để tiền xử lý mọi giá trị $\varphi(n,c)$ với $n=0,1,2,\dots,p_c\#$ là có thể truy vấn nhanh giá trị của $\varphi(u,c)$ trong trường hợp thứ hai.

Cần lưu ý rằng mặc dù hai quy tắc cắt tỉa này thực sự nâng cao hiệu quả tính toán, nhưng độ phức tạp tiệm cận của thuật toán không được cải thiện đáng kể. Lagarias, Miller, và Odlyzko (1985) đã chứng minh rằng trong thuật toán Lehmer, số lượng nút lá của cây đệ quy là $\Omega\left(\dfrac{x}{\log^4 x}\right)$, do đó độ phức tạp thời gian vẫn là $\tilde\Theta(x)$.

Tất nhiên, quy tắc cắt tỉa thứ nhất do Lehmer đề xuất có thể được cải tiến một chút:

$$
\varphi(u,b) = \begin{cases}
1,  & u \le p_b,\\
\pi(u) - b + 1, & p_b < u \le p_b^2,\\
\pi(u) -\dfrac{1}{2}\left(\pi(\sqrt{u})+b-2\right)\left(\pi(\sqrt{u}) - b+1\right) + \sum\limits_{i = b+1}^{\pi(\sqrt{u})}\pi\left(\dfrac{u}{p_i}\right), & p_b^2 < u \le p_b^3.
\end{cases}
$$

Hai trường hợp sau sử dụng các hệ thức đã suy ra ở trên. Cải tiến này tiếp tục cắt giảm quy mô của cây đệ quy, nhưng lại phát sinh thêm nhiều số hạng $\pi(u/p)$ cần tính. Vì $u/p$ có thể đạt tới $x/p_{c+1}$, để giảm các phép cắt tỉa không hiệu quả, có thể đặt một cận trên $V$ cho $u$ để kích hoạt quy tắc này, tiền xử lý trước các giá trị $\pi(u)$ trên $[1,V]$; còn khi $u > V$, vẫn thực hiện đệ quy bình thường.

Dưới đây là cài đặt cho quy tắc cắt tỉa Lehmer sau cải tiến:

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/lehmer.cpp:core"
    ```

Mặc dù độ phức tạp lý thuyết của cài đặt này khó chứng minh[^sgtlaugh], nhưng ưu điểm là hằng số rất nhỏ và cài đặt đơn giản, hiệu năng chạy thực tế của mã nguồn rất cao. Giá trị các hằng số như $c,V,N$ trong mã có thể được điều chỉnh tùy theo nhu cầu thực tế.

### Quy tắc cắt tỉa LMO

Lagarias, Miller, và Odlyzko (1985) đã đề xuất một quy tắc cắt tỉa khác. Chọn $y$ thỏa mãn $x^{1/3} \le y \le x^{2/5}$, lấy $a=\pi(y)$. Khi đó, đối với hai trường hợp sau, không khai triển $\varphi(x/n,b)$ nữa:

1.  Khi $b=c$ và $n\le y$, trong đó $c$ là một số tự nhiên nhỏ được chọn trước;
2.  Khi $n > y$.

LMO gọi trường hợp thứ nhất là nút lá thông thường (ordinary leaves), và gọi trường hợp thứ hai là nút lá đặc biệt (special leaves).

Ưu điểm của quy tắc cắt tỉa này là dễ dàng đếm số lượng nút lá. Nhận thấy rằng các nút lá khác nhau chắc chắn có giá trị $n$ khác nhau. Nút lá thông thường luôn thỏa mãn $n \le y$, nên số lượng là $O(y)$. Nút lá đặc biệt luôn thỏa mãn $n > y$ và $\dfrac{n}{\operatorname{lpf}(n)} \le y$. Từ đó, có thể chia các nút lá đặc biệt thành hai loại: $\operatorname{lpf}(n) < \sqrt{y}$ và $\operatorname{lpf}(n) \ge \sqrt{y}$. Trong loại nút thứ nhất, chắc chắn có $\operatorname{lpf}(n) < \sqrt{y}$, nên số lượng giá trị $\operatorname{lpf}(n)$ không vượt quá $\pi(\sqrt{y})$, còn $\dfrac{n}{\operatorname{lpf}(n)} \le y$ cũng chỉ có tối đa $y$ lựa chọn, vì vậy số lượng khả dĩ của $n$ — tức là tổng số nút thuộc loại này — cũng không vượt quá $y\pi(\sqrt{y})$. Trong loại nút thứ hai, chắc chắn có $n=pq$ với $\sqrt{y} \le p < q \le y$, do đó số lượng nút như vậy tối đa là $\dfrac{1}{2}\pi(y)^2$. Tổng hợp cả hai trường hợp, tổng số nút lá đặc biệt là $O\left(\dfrac{y^2}{\log^2x}\right)$.

Đối với nút lá thông thường, có thể sử dụng phương pháp tiền xử lý giống như đã mô tả ở trên. Đối với nút lá đặc biệt, để tính giá trị của $\varphi(x/n,b)$, theo định nghĩa có thể hiểu nó là "số lượng các số nguyên dương không vượt quá $x/n$ có ước nguyên tố nhỏ nhất lớn hơn hẳn $p_b$". (Lưu ý rằng ở trên đã đặt $\operatorname{lpf}(1) = +\infty$.) Sau khi chuyển đổi như vậy, có thể gom tất cả các truy vấn tại nút lá đặc biệt để xử lý ngoại tuyến (offline), tiền xử lý giá trị $\operatorname{lpf}$ của các số nguyên trong $[1,x/y]$ rồi sắp xếp, sau đó dùng cây chỉ số nhị phân (Fenwick Tree) để cập nhật và truy vấn. Xét cả việc sắp xếp các truy vấn ngoại tuyến và thao tác trên cây chỉ số nhị phân, độ phức tạp thời gian của cách làm này là

$$
O\left(\dfrac{y^2}{\log^2x}\log \dfrac{y^2}{\log^2x} + \left(\dfrac{x}{y} + \dfrac{y^2}{\log^2x}\right)\log\pi\left(\dfrac{x}{y}\right)\right) = O\left(\dfrac{x}{y}\log x + \dfrac{y^2}{\log x}\right).
$$

Ngoài việc tính $\varphi(x,a)$ hơi đặc biệt, việc tính các phần còn lại tương tự như mục trước. Chỉ cần tiền xử lý các giá trị $\pi(u)$ trong $[1,x/y]$, rồi dùng hệ thức ở trên để tính $P_2(x,a)$; với trường hợp $c > 0$, còn cần tiền xử lý các giá trị $\varphi(u,c)$. Lưu ý rằng để đáp ứng nhu cầu truy vấn ngoại tuyến, trong quá trình tìm kiếm đệ quy các nút lá, còn cần ghi lại dấu đứng trước mỗi nút lá, tức là giá trị $\mu(n)$, để thống kê đóng góp. Từ đó, ta thu được thuật toán hoàn chỉnh.

Độ phức tạp thời gian và không gian của thuật toán này đều là $\tilde O(x^{2/3})$. Nếu chọn $c = 0$, thì độ phức tạp của các phần khác có thể bỏ qua, tổng độ phức tạp của thuật toán này đạt giá trị nhỏ nhất $O(x^{2/3}\log^{1/3}x)$ tại $y = x^{1/3}\log^{2/3}x$. Lúc này, độ phức tạp không gian của thuật toán là $O(x^{2/3}\log^{-2/3}x)$. Nếu $c$ lấy một số nguyên dương nhỏ, thì cần cân bằng giữa chi phí thời gian-không gian của bước tiền xử lý và sự cải thiện hằng số cho các truy vấn sau đó, nhưng độ phức tạp tổng thể sẽ không thay đổi.

Dưới đây là cài đặt tham khảo của thuật toán này khi $c=0$:

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/lmo-offline.cpp:core"
    ```

Cách làm ngoại tuyến này có độ phức tạp không gian khá cao, khó xử lý các bài toán cỡ $10^{13}$. Điểm nghẽn nằm ở chỗ khi tiền xử lý cần lưu trữ thông tin $\operatorname{lpf}$ trong $[1,x/y]$. Thực tế, thông tin này chỉ dùng cho các truy vấn ngoại tuyến sau đó và chỉ cần truy cập tuần tự một lần, nên hoàn toàn có thể sử dụng [sàng phân đoạn](./sieve.md#sàng-phân-khối) để tính ngay khi truy vấn.

Thực tế, bài báo gốc đã cung cấp một cách cài đặt hoàn toàn dựa trên sàng phân đoạn. Việc tính cả $P_2(x,a)$ và $\varphi(x,a)$ đều được thực hiện trong sàng phân đoạn, qua đó thu được thuật toán có độ phức tạp thời gian $\tilde O(x^{2/3})$ và độ phức tạp không gian $\tilde O(x^{1/3})$. Điều này đòi hỏi phải có cách duyệt trực tiếp tất cả các nút lá, và cải tạo thuật toán ngoại tuyến thành thuật toán trực tuyến (online). Tiếp theo, chúng ta sẽ giới thiệu một cách cài đặt đơn giản.

Cốt lõi của cài đặt là sàng phân đoạn: sau khi tiền xử lý các số nguyên tố trong $[1,y]$, chia $[1,x/y]$ thành các khối có độ dài $y$, và áp dụng sàng cho từng khối. Khi xử lý mỗi khối, đều cần ghi lại giá trị của $\pi(u)$ và $\varphi(u,b)$ tại các phần tử trong khối đó. Vì các giá trị này đều là phép đếm, rất dễ duy trì trong quá trình chia khối. Sau đó, cần tìm xem những truy vấn nào rơi vào phạm vi xử lý của khối đó. Trong thuật toán đã mô tả ở phần trước của mục này, đặt $y=\tilde O(x^{1/3})$ và $c=0$. Lúc này, hàm đếm số nguyên tố $\pi(x)$ có biểu thức như sau:

$$
\begin{aligned}
\pi(x) &= \dfrac{1}{2}\left(\pi(\sqrt{x})+a-2\right)\left(\pi(\sqrt{x}) - a + 1\right) - \sum_{y < p\le\sqrt{x}}\pi\left(\dfrac{x}{p}\right) \\
&\quad +\sum_{n\le y}\mu(n)\varphi\left(\dfrac{x}{n},0\right) + \sum_{n > y,~{n}/{\operatorname{lpf}(n)}\le y,~\operatorname{lpf}(n)\le y}\mu(n)\varphi\left(\dfrac{x}{n},\pi(\operatorname{lpf}(n))-1\right).
\end{aligned}
$$

Số hạng thứ nhất chỉ cần giá trị $\pi(\sqrt{x})$, có thể tính khi sàng phân đoạn xử lý đến phần tử đó. Số hạng thứ hai cần duyệt các số nguyên tố $p$ sao cho $x/p$ nằm trong khối đang xử lý; sau khi giải ra khoảng chứa $p$, có thể dùng sàng phân đoạn để lấy dãy số nguyên tố tương ứng. Vì khoảng chứa $p$ không chứa phần tử lớn hơn $\sqrt{x}$, sàng phân đoạn bên trong này chỉ cần sử dụng các số nguyên tố trong phạm vi $[1,x^{1/4}]$. Số hạng thứ ba chỉ cần duyệt các phần tử trong $[1,y]$. Số hạng thứ tư cần duyệt các số nguyên tố trong $[1,y]$ làm $\operatorname{lpf}(n)$, từ đó xác định phạm vi giá trị của $\dfrac{n}{\operatorname{lpf}(n)}$, rồi duyệt các phần tử trong đó thỏa mãn thừa số nguyên tố không nhỏ hơn $\operatorname{lpf}(n)$[^lmo-segsieve], là có thể tính được giá trị của phần nút lá này. Khi tính đóng góp của phần khối hiện tại, có thể sử dụng cây chỉ số nhị phân (Fenwick Tree) để duy trì. Như vậy, trong khi đảm bảo độ phức tạp không gian là $\tilde O(x^{1/3})$, vẫn có thể đạt được độ phức tạp thời gian $\tilde O(x^{2/3})$. Tất nhiên, cách cài đặt của nó sẽ rắc rối hơn so với thuật toán ngoại tuyến.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/lmo-online.cpp:core"
    ```

Bài báo gốc và các bài báo tiếp theo đã phân loại và thảo luận thêm nhiều về các nút lá đặc biệt, tối ưu hóa sâu hơn độ phức tạp thời gian và không gian. Tuy nhiên, cài đặt được đưa ra trong mục này đã đủ đáp ứng nhu cầu thi đấu, nên sẽ không thảo luận những ý tưởng tối ưu phức tạp hơn của thuật toán Meissel–Lehmer.

## Thuật toán Lucy

Khi áp dụng thuật toán Meissel–Lehmer, một trong những vấn đề cốt lõi cần giải quyết là quy mô cây đệ quy của $\varphi(x,a)$ quá lớn. Nguyên nhân là điều kiện dừng của hệ thức truy hồi $\varphi(x,a)$ chỉ xuất hiện tại $a=0$. Hãy xem xét thay thế $\varphi(x,a)$ bằng $S(x,a)$. Lợi ích của nó nằm ở chỗ nếu $p_a^2 > x$, thì khi dùng số nguyên tố $p_a$ để sàng trong sàng Eratosthenes, sẽ không sàng bỏ bất kỳ hợp số nào (vì chúng chắc chắn có ước nguyên tố nhỏ hơn), tức là $S(x,a)=S(x,a-1)$. Điều này tạo khả năng dừng sớm cho cây đệ quy. Với trường hợp $p_a^2\le x$, ta có $a\le\pi(x)$, nên $S(x,a) = \varphi(x,a)+a-1$. Lại có $a-1\le\pi(x/p_a)$, nên có thể thay thế tất cả các số hạng trong hệ thức truy hồi của $\varphi(x,a)$ bằng $S(\cdot,\cdot)$ tương ứng, từ đó thu được hệ thức truy hồi của $S(x,a)$. Tổng hợp cả hai trường hợp, hệ thức truy hồi của $S(x,a)$ có thể viết là

$$
S(x,a) = S(x,a-1) - [p_a^2 \le x]\left(S\left(\dfrac{x}{p_a},a-1\right)-(a-1)\right).
$$

Điều kiện biên là $S(x,0)=\lfloor x\rfloor -1$. Cuối cùng, từ hệ thức

$$
\pi(x) = S(x,\pi(\sqrt{x})),
$$

ta có thể thu được trực tiếp giá trị của hàm đếm số nguyên tố $\pi(x)$.

???+ example "Ví dụ"
    Vẫn là trường hợp $x=30,a=2$, hệ thức truy hồi của $S(x,a)$ được minh họa như hình dưới đây:
    
    ![](images/s-recurrence.svg)
    
    Khoảng ban đầu của sàng Eratosthenes là $[2,x] = [2,30]$, do đó ô $1$ được vẽ màu trắng, không tham gia đếm. Các ô màu xám là các hợp số đã bị sàng bỏ trước đó, các ô màu cam là các hợp số bị sàng bỏ ở lượt này bằng số nguyên tố $p_a=3$; trong các ô còn lại, màu tím nhạt biểu thị các số nguyên tố trước đó, màu tím đậm biểu thị số nguyên tố hiện tại $3$, còn màu xanh lục biểu thị các số nguyên chưa bị sàng bỏ (có thể là số nguyên tố, cũng có thể là hợp số, như $25$). Khi đó $S(x,a-1)=S(30,1)=15$ là tổng số ô ba màu cam, tím, xanh lục; $S(x,a)=S(30,2)=11$ là tổng số ô tím, xanh lục; hiệu của hai giá trị chính là $4$ ô màu cam đó.
    
    Tương tự trường hợp $\varphi(x,a)$, các số này vẫn có dạng $3k$, và từ $3k\le 30$ biết được $k$ rơi vào đoạn $[2,\lfloor x/p_a\rfloor] = [2,10]$ trong khung nét đứt ($k=1$ không nằm trong đó, đó chính là lý do bản thân số $3$ được giữ lại và không biến thành màu cam). Điểm khác biệt là $k$ hiện chỉ duyệt qua $3,5,7,9$ (đã được đánh dấu ở góc trên bên phải mỗi ô màu cam): $k$ bắt buộc phải là số sống sót sau lượt sàng trước (nếu không thì $3k$ đã bị sàng bỏ cùng với $k$ từ lâu), tức là các số $2,3,5,7,9$ trong khung, tổng cộng $S(x/p_a,a-1)=S(10,1)=5$ số; trong đó còn phải loại bỏ các số nguyên tố nhỏ hơn $p_a$ — chúng chính là $a-1$ số nguyên tố đầu tiên, ở đây chỉ có một số là $k=2$ — vì $3\times 2=6$ đã bị $2$ sàng bỏ từ sớm. Do đó
    
    $$
    S(x,a) = S(x,a-1) - \left(S\left(\left\lfloor\dfrac{x}{p_a}\right\rfloor, a-1\right) - (a-1)\right).
    $$
    
    Tức là $S(30,2)=S(30,1)-\bigl(S(10,1)-(2-1)\bigr)=15-(5-1)=11$.

Hệ thức truy hồi này rất dễ tính bằng quy hoạch động (DP). Vì $S(x,a)=S(\lfloor x\rfloor,a)$, nên phép chia trong hệ thức truy hồi đều có thể coi là phép chia lấy phần nguyên. Theo [tính chất của chia khối số học](./sqrt-decomposition.md#tính-chất), giá trị ở chiều thứ nhất trong quy hoạch động chắc chắn nằm trong tập hợp $D(x)$, chỉ có $\Theta(\sqrt{x})$ giá trị. Hơn nữa, do hệ thức truy hồi khá đặc biệt, có thể dùng một mảng có độ dài $|D(x)|$ để lưu các giá trị $S(\cdot,a)$; với mỗi $a$, duyệt các phần tử trong $D(x)$ từ lớn đến nhỏ, dùng hệ thức truy hồi để cập nhật mảng, cho đến khi phần tử nhỏ hơn hẳn $p_a^2$. Chỉ cần $\pi(\sqrt{x})$ lần cập nhật là có thể thu được kết quả cuối cùng.

Độ phức tạp không gian của thuật toán rõ ràng là $O(x^{1/2})$. Về độ phức tạp thời gian, độ phức tạp của phần tiền xử lý là $O(x^{1/2})$, còn độ phức tạp của phần quy hoạch động được cho bởi

$$
I = \sum_{a=1}^{\pi(\sqrt{x})}|\{u\in D(x) : u \ge p_a^2\}|.
$$

Nó có thể được chia thành hai phần để ước lượng. Với $a\in[1,\pi(x^{1/4})]$, vì số hạng tổng sẽ không vượt quá $|D(x)|$, nên tổng của phần này không vượt quá $\pi(x^{1/4})|D(x)|$, tức là $O(x^{3/4}\log^{-1}x)$. Với $a\in(\pi(x^{1/4}),\pi(\sqrt{x})]$, ta có $p_a^2 > \sqrt{x}$; từ cấu trúc của tập $D(x)$ biết được số lượng các phần tử này chính xác là $\lfloor x/p_a^2\rfloor$. Từ đó, kết hợp thêm định lý số nguyên tố $p_a\sim a\log a$, ta thu được

$$
\sum_{a=\pi(x^{1/4})+1}^{\pi(\sqrt{x})}\dfrac{x}{p_a^2} \in O\left(\int_{\pi(x^{1/4})}^{+\infty}\dfrac{x}{a^2\log^2a}da\right) = O\left(\dfrac{x^{3/4}}{\log x}\right).
$$

Cộng hai phần lại cho thấy độ phức tạp thời gian tổng thể của thuật toán là $O(x^{3/4}\log^{-1}x)$.

Khi cài đặt cụ thể, có thể gộp bước tiền xử lý các số nguyên tố không vượt quá $\sqrt{x}$ vào trong quá trình quy hoạch động. Chỉ cần duyệt tất cả các số nguyên $u$ trong đoạn $[2,\sqrt{x}]$ từ nhỏ đến lớn, và kiểm tra điều kiện $S(u,\pi(u-1)) \neq S(u-1,\pi(u-1))$ là có thể tìm thấy mọi số nguyên tố trong đoạn; khi điều kiện thỏa mãn, cần thực hiện chuyển trạng thái quy hoạch động. Lý do là khi duyệt đến $u$, đã chuyển sang trạng thái $S(\cdot,\pi(u-1))$, khi đó $\pi(u) = S(u,\pi(u-1))$ và $\pi(u-1) = S(u-1,\pi(u-1))$, điều kiện trên thỏa mãn chắc chắn có nghĩa là $u$ là số nguyên tố. Ngoài ra, giá trị $a-1$ trong phương trình chuyển trạng thái cũng có thể được lấy từ $S(u-1,\pi(u-1))$, không cần duy trì riêng. Từ đó, ta thu được cài đặt sau:

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/lucy.cpp:core"
    ```

Thuật toán này cài đặt đơn giản, tuy độ phức tạp thời gian hơi kém hơn nhưng do hằng số rất nhỏ nên thể hiện xuất sắc với quy mô dữ liệu nhỏ hơn. Quan trọng hơn nữa, vì $\pi(x)=S(x,a)$ đúng với mọi $a\ge \pi(\sqrt{x})$, nên như một sản phẩm phụ, thuật toán thực chất đã thu được giá trị của $\pi(\cdot)$ tại mọi phần tử trong tập $D(x)$. Đặc tính này đặc biệt quan trọng trong bài toán tính tổng hàm nhân tính, phần sau sẽ thảo luận về sự tổng quát hóa và ứng dụng của nó.

### Tối ưu bằng cây chỉ số nhị phân (Fenwick Tree)

Sử dụng cây chỉ số nhị phân (Fenwick Tree / BIT), có thể dễ dàng giảm độ phức tạp thời gian của thuật toán Lucy từ $\tilde O(x^{3/4})$ xuống $\tilde O(x^{2/3})$.

Để làm vậy, chọn số thực $y\in (\sqrt{x},x]$. Trạng thái hiện tại $S(\cdot,a)$ được chia làm hai phần để duy trì: phần lớn hơn $y$ vẫn tính đệ quy theo hệ thức truy hồi ở trên; phần không lớn hơn $y$ thì được duy trì bằng sàng Eratosthenes, sử dụng cây chỉ số nhị phân để cập nhật và truy vấn giá trị $S(\cdot,a)$ hiện tại.

Độ phức tạp không gian của thuật toán hiển nhiên là $O(y)$. Để tính độ phức tạp thời gian của thuật toán, cần xét ba phần sau: phần sàng Eratosthenes, mỗi lần sàng được một hợp số cần cập nhật cây chỉ số nhị phân một lần, tổng cộng có $O(y)$ hợp số, tổng chi phí thời gian là $O(y\log y)$; với $p_a^2 \le y$, phép chuyển trạng thái của lượt tương ứng cần thực hiện $O(x/y)$ lần, mỗi lần chuyển trạng thái thao tác truy vấn mất $O(\log y)$, tổng cộng $O(\pi(\sqrt{y}))$ lượt, tổng chi phí thời gian là

$$
O\left(\pi(\sqrt{y})\dfrac{x}{y}\log y\right) = O\left(\dfrac{x}{\sqrt{y}}\right);
$$

cuối cùng, với $p_a^2 > y$, phép chuyển trạng thái của lượt tương ứng cần thực hiện $O(x/p_a^2)$ lần, sử dụng phương pháp ở tiểu mục trước ta có tổng chi phí thời gian là

$$
O\left(\sum_{a=\pi(\sqrt{y})+1}^{\pi(\sqrt{x})}\dfrac{x}{p_a^2}\log y\right) = O\left(\dfrac{x}{\sqrt{y}}\right).
$$

Cộng ba phần lại, đặt $y = x^{2/3}\log^{-2/3}x$, ta thu được độ phức tạp thời gian tổng thể là $O(x^{2/3}\log^{1/3}x)$. Lúc này, độ phức tạp không gian cũng là $\tilde O(x^{2/3})$.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/lucy-fenwick.cpp:core"
    ```

Cần lưu ý rằng mặc dù độ phức tạp thời gian lý thuyết thực sự giảm xuống, nhưng tổn thất hằng số do đưa cây chỉ số nhị phân vào khiến hiệu năng chạy của thuật toán ngược lại bị giảm đi ở quy mô dữ liệu nhỏ, còn ở quy mô dữ liệu lớn thì mức chiếm dụng không gian xấu đi đáng kể lại hạn chế việc sử dụng thuật toán. Vì vậy, tính thực tiễn của tối ưu này không cao.

### Tối ưu sâu hơn

Mặc dù cây chỉ số nhị phân đã tối ưu thành công thuật toán Lucy xuống $\tilde O(x^{2/3})$, nhưng hiệu năng chạy thực tế vẫn chưa cao. Để có được thuật toán hiệu quả, có thể tiếp tục thực hiện các tối ưu sau cho thuật toán Lucy: (đặt $z < w < y < x$, và đều là các lũy thừa của $x$)

1.  Trong thuật toán Lucy tối ưu bằng cây chỉ số nhị phân, chi phí thời gian của phần sàng Eratosthenes là $O(y\log y)$. Thực tế, trong vài lượt chuyển trạng thái đầu tiên, số lượng hợp số bị sàng bỏ rất lớn, không cần thiết phải dùng cây chỉ số nhị phân để duy trì. Do đó, có thể chọn $z < y$. Khi $p_a \le z$, chỉ sử dụng phương trình chuyển trạng thái; khi $p_a > z$, mới đưa cây chỉ số nhị phân vào để duy trì phần không vượt quá $y$ của $S(\cdot,a)$. Vì khi đưa cây chỉ số nhị phân vào, tất cả các số nguyên có ước nguyên tố không lớn hơn $z$ đã bị sàng bỏ, nên trong các số còn lại — thường gọi là số $z$-thô ($z$-rough numbers) — chỉ có $O\left(\dfrac{y}{\log z}\right)$ số không vượt quá $y$[^rough]. Từ đó, có thể giảm chi phí thời gian của phần sàng xuống $O(y)$. Chi phí thời gian phát sinh thêm cho những lượt chuyển trạng thái đầu tiên này là $O(x^{1/2}z/\log x)$.

2.  Thuật toán Lucy mô tả ở trên cuối cùng đều thu được giá trị $\pi(\cdot)$ tại mọi phần tử trong $D(x)$. Nếu chỉ muốn lấy giá trị của $\pi(x)$, rất nhiều phép chuyển trạng thái là không cần thiết. Ví dụ, nếu muốn tính giá trị của $S(x,a)$, chỉ cần biết giá trị của $S(x,a-1)$ và $S\left(\dfrac{x}{p_a},a-1\right)$; còn để tính hai số hạng này, lại chỉ cần biết giá trị của

    $$
    S(x,a-2),~ S\left(\dfrac{x}{p_a},a-2\right),~ S\left(\dfrac{x}{p_{a-1}},a-2\right),~ S\left(\dfrac{x}{p_ap_{a-1}},a-2\right).
    $$

    Từ đó quy nạp ra rằng khi tiến hành đến lượt chuyển trạng thái thứ $i$, trong trạng thái $S\left(\dfrac{x}{n},i\right)$ cần biết giá trị thì $n$ chắc chắn là số $p_i$-thô. Vì tập các số $p_i$-thô đóng với phép nhân, nên chỉ cần trong mỗi lần chuyển trạng thái đều xử lý được tất cả các số $p_i$-thô (làm nút chia), là có thể đảm bảo khi kết thúc chuyển trạng thái, giá trị nút tại mọi số $p_i$-thô đều chính xác.

    Tất nhiên, tập hợp các số $p_i$-thô có thể được duy trì động trong quá trình sàng[^lucy-rough]; hoặc cũng có thể dùng lại tập các số $z$-thô ở trên để thay thế cho mọi số $p_i$-thô. Cách làm thứ hai thoạt nhìn có vẻ làm thêm một số việc thừa, nhưng cả hai đều giúp độ phức tạp của phần chuyển trạng thái quy hoạch động giảm bớt một thừa số $\log x$, chỉ khác nhau ở hằng số.

3.  Tương tự phần sàng, phần chuyển trạng thái cũng tồn tại vấn đề cây chỉ số nhị phân làm phát sinh thêm $\log x$. Để giảm số lần truy vấn cây chỉ số nhị phân, có thể lưu phần không còn được cập nhật nữa trong cây chỉ số nhị phân vào một mảng tĩnh. Cụ thể, khi chuyển trạng thái quy hoạch động tiến hành đến lượt thứ $i$, giá trị của $S(u,i)$ tại $u < p_i^2$ sẽ không thay đổi nữa, nên có thể truy vấn chúng ra và lưu lại.

    Dưới đây ta tính toán mức cải thiện độ phức tạp mà cách làm này mang lại. Để đưa vào ảnh hưởng của các tối ưu khác, ở đây đặt phép chuyển trạng thái có sàng bằng cây chỉ số nhị phân chỉ dùng để xử lý phần $z < p_i \le w$, và giả sử $y \ge w^2$ để đảm bảo phép đếm dưới đây là chặt. Vì $u$ cần chuyển trạng thái chắc chắn có dạng $\lfloor x/j\rfloor$, nên chỉ cần đếm theo $j$ tương ứng là được. Để thuận tiện tính toán, bỏ qua thảo luận ở biên của các bất đẳng thức. Vì $u > y$, chắc chắn có $j < x / y$. Nếu $jp_i < x / y$, thì sẽ không đụng đến cây chỉ số nhị phân; nếu $x / y < jp_i < \min\{x/p_i^2,p_ix/y\}$, chỉ có thể truy vấn trên cây chỉ số nhị phân; nếu $\min\{x/p_i^3,x/y\} < j < x/y$, có thể truy vấn trong mảng tĩnh hoặc cây chỉ số nhị phân. Tổng số đếm của phần thứ nhất là

    $$
    \sum_{z < p_i < w}\dfrac{x}{yp_i} = \dfrac{x}{y}\log\dfrac{\log w}{\log z} \in O\left(\dfrac{x}{y}\right).
    $$

    Tổng số đếm của phần thứ hai là

    $$
    \sum_{z < p_i < y^{1/3}}\dfrac{x}{y}\left(1-\dfrac{1}{p_i}\right) + \sum_{y^{1/3} < p_i < w}\left(\dfrac{x}{p_i^3} - \dfrac{x}{yp_i}\right) \le \dfrac{x}{y}\pi(y^{1/3}) + \dfrac{x}{y^{2/3}\log y} \in O\left(\dfrac{x}{y^{2/3}\log y}\right).
    $$

    Tổng số đếm của phần thứ ba là

    $$
    \sum_{y^{1/3} < p_i < w}\left(\dfrac{x}{y}-\dfrac{x}{p_i^3}\right) \le \pi(w)\dfrac{x}{y} \in O\left(\dfrac{xw}{y\log w}\right).
    $$

    Số đếm của phần thứ nhất nhỏ hơn nhiều so với hai phần còn lại, có thể bỏ qua. Khi $w^2 \le y \ll w^3$, tổng số đếm của phần thứ ba lớn hơn nhiều so với phần thứ hai. Chỉ trong trường hợp này, việc dùng mảng tĩnh lưu trữ giá trị của phần này mới làm giảm tổng độ phức tạp thời gian của phần chuyển trạng thái đi một thừa số $\log x$; nếu không, thao tác truy vấn của phần thứ hai sẽ trở thành điểm nghẽn. Tóm lại, sau khi đưa tối ưu này vào, tổng độ phức tạp thời gian của phần chuyển trạng thái quy hoạch động là

    $$
    O\left(\max\left\{\dfrac{x}{y^{2/3}},\dfrac{xw}{y\log x}\right\}\right).
    $$

    Nhận thấy rằng vì sự phân bố của các số thô nhìn chung là đồng đều, nên hiệu quả của tối ưu thứ hai (tức là tối ưu số thô trong phần chuyển trạng thái) và tối ưu này là độc lập với nhau. Nếu áp dụng đồng thời tối ưu số thô, độ phức tạp thu được ở đây có thể giảm thêm một thừa số $\log x$ nữa.

4.  Phép chuyển trạng thái có thể dừng sớm, chỉ cập nhật đến phần $p_a\le w$, còn phần còn lại giải quyết bằng tư tưởng của thuật toán Meissel–Lehmer. Khác với thuật toán Meissel–Lehmer phụ thuộc vào $\varphi(x,a)$, trong $S(x,a)$ đã lưu sẵn các giá trị $\pi(x)$ cần thiết cho đến tận $x \le p_a^2$, không cần tiền xử lý thêm. Tuy nhiên, khi kết hợp sử dụng với các phương pháp tối ưu ở trên, cần chú ý ảnh hưởng của tối ưu số thô trong phần quy hoạch động (tức tối ưu 2), tránh dùng phải giá trị chưa được cập nhật đúng. Cách làm này đều cải thiện cả độ phức tạp thời gian và không gian của thuật toán, nhưng mức độ cải thiện cụ thể phụ thuộc rất nhiều vào cách cài đặt các phần còn lại, nên ở đây không phân tích tổng quát. Phần dưới sẽ phân tích cụ thể phần này trong cài đặt tham khảo.

Kết hợp bốn tối ưu nhỏ này lại với nhau. Chọn tùy ý $w \le x^{1/3}$, với $z < w$ và $w^2 \le y < w^3$, tổng độ phức tạp thời gian của phần sàng và phần chuyển trạng thái là

$$
O\left(y + \dfrac{z\sqrt{x}}{\log x} + \dfrac{xw}{y\log x}\right).
$$

Do đó, khi $y=x^{5/8}\log^{-1}x$ và $z=w^{1/2}$, tổng độ phức tạp thời gian đạt $O\left(\dfrac{\sqrt{xw}}{\log x}\right)$. Trong đó, việc chọn $z$ lớn nhất có thể miễn là không làm tăng độ phức tạp tổng thể là nhằm giảm mật độ của các số $z$-thô, hạ thấp hằng số của thuật toán.

Nếu thuật toán dừng sớm tại $w=x^{1/3}$, độ phức tạp thời gian và không gian của thuật toán đều ít nhất[^complex-third] là $O(x^{2/3}\log^{-1}x)$. Dưới đây sẽ chỉ ra rằng nếu cho thuật toán dừng tại $w=x^{1/4}$, sẽ thu được độ phức tạp thời gian và không gian thấp hơn.

Đặt $w=x^{1/4}$. Vì dừng sớm tại $a=\pi(x^{1/4})$, để thu được $\pi(x)$, cần sử dụng hệ thức:

$$
\pi(x) = S(x,a) - P_2(x,a) - P_3(x,a).
$$

Từ phân tích ở trên, ta biết được

$$
P_2(x,a) = \sum_{i=a+1}^{\pi(\sqrt{x})}\pi\left(\dfrac{x}{p_i}\right) - \dfrac{1}{2}(\pi(\sqrt{x})+a-1)(\pi(\sqrt{x})-a).
$$

Vì đã sàng đến $p_a$, nên $\pi(\sqrt{x})$ có thể lấy từ $S(\cdot,a)$. Tuy nhiên, vì $x/p_i\in[\sqrt{x},x^{3/4})$, nên $\pi(\cdot)$ trong biểu thức tổng vẫn không khớp với $S(\cdot,a)$. Do đó, khai triển tiếp, ta có

$$
\sum_{i=a+1}^{\pi(\sqrt{x})}\pi\left(\dfrac{x}{p_i}\right) = \sum_{i=a+1}^{\pi(\sqrt{x})}S\left(\dfrac{x}{p_i},a\right) - \sum_{i=a+1}^{\pi(\sqrt{x})}P_2\left(\dfrac{x}{p_i},a\right).
$$

Thay ngược vào công thức trước, ta thu được

$$
\begin{aligned}
\pi(x) &= S(x,a) + \dfrac{1}{2}(\pi(\sqrt{x})+a-1)(\pi(\sqrt{x})-a) \\
&\quad - \sum_{i=a+1}^{\pi(\sqrt{x})}S\left(\dfrac{x}{p_i},a\right) + \underbrace{ \sum_{i=a+1}^{\pi(\sqrt{x})}P_2\left(\dfrac{x}{p_i},a\right) - P_3(x,a) }_{\Delta(x)}.
\end{aligned}
$$

Để tính $\Delta(x)$, hãy xét ý nghĩa tổ hợp của nó. Từ định nghĩa của $P_2(x,a)$ và $P_3(x,a)$, ta có

$$
\begin{aligned}
\sum_{i=a+1}^{\pi(\sqrt{x})}P_2\left(\dfrac{x}{p_i},a\right) &= \#\{p_ip_jp_k \le x : a < i,~ a < j \le k\},\\
P_3(x,a) &= \#\{p_ip_jp_k \le x : a < i \le j \le k\}.
\end{aligned}
$$

Lấy hiệu hai tập hợp, ta thu được

$$
\Delta(x) = \#\{p_ip_jp_k \le x : a < j,~ j < i,~ j \le k\}.
$$

Để đếm, vẫn xét việc duyệt ước nguyên tố nhỏ nhất $p_j$ (vì cận trên duyệt của nó là nhỏ nhất); với $j$ cố định, các chỉ số còn lại phải thỏa mãn $i > j$ và $k \ge j$; do đó, tách riêng trường hợp đặc biệt $k=j$, các trường hợp còn lại sẽ có $i,k > j$, lợi dụng tính đối xứng có thể đơn giản hóa hơn nữa, thu được biểu thức sau:

$$
\Delta(x) = \underbrace{\sum_{j=a+1}^{\pi(x^{1/3})}\left(\pi\left(\dfrac{x}{p_j^2}\right) - j\right)}_{i > j = k} + \underbrace{2\sum_{j=a+1}^{\pi(x^{1/3})}\left(\sum_{i=j+1}^{\pi(\sqrt{x/p_j})}\left(\pi\left(\dfrac{x}{p_ip_j}\right) - i\right) \right)}_{i > k > j \text{ or }k > i > j } + \underbrace{\sum_{j=a+1}^{\pi(x^{1/3})}\left(\pi\left(\sqrt{\dfrac{x}{p_j}}\right) - j\right)}_{i=k > j}.
$$

Rút gọn lại biểu thức tổng, ta thu được

$$
\Delta(x) = \sum_{j=a+1}^{\pi(x^{1/3})}\left(\pi\left(\dfrac{x}{p_j^2}\right) - j + 2 \sum_{i=j+1}^{\pi(\sqrt{x/p_j})}\pi\left(\dfrac{x}{p_ip_j}\right) - \left( \pi\left(\sqrt{\dfrac{x}{p_j}}\right) ^ 2 - j^2 \right) \right).
$$

Sử dụng biểu thức này, độ phức tạp để tính $\Delta(x)$ là (cách ước lượng tham khảo phần độ phức tạp thuật toán Lucy ở trên)

$$
O\left(\sum_{x^{1/4} < p \le x^{1/3}}\pi\left(\sqrt{\dfrac{x}{p}}\right)\right) = O\left(\dfrac{x^{2/3}}{\log^2 x}\right).
$$

Đây cũng chính là độ phức tạp của phần tính toán cuối cùng. Kiểm tra đơn giản có thể thấy rằng mọi số hạng $\pi(x/n)$ liên quan khi tính $\Delta(x)$ đều có $x/n\le\sqrt{x} < y$, nên chúng đều có thể lấy trực tiếp từ $S(\cdot,a)$ được lưu bởi cây chỉ số nhị phân (cần lưu trước vào mảng tĩnh để tránh phát sinh thêm truy vấn $O(\log x)$).

Kết hợp lại với phân tích ở trên, khi $z=x^{1/8},~w=x^{1/4},~y=x^{5/8}\log^{-1}x$, tổng độ phức tạp thời gian của phần sàng và phần quy hoạch động là $O(x^{5/8}\log^{-1}x)$, nên độ phức tạp thời gian tổng thể của thuật toán là $O(x^{2/3}\log^{-2}x)$. Độ phức tạp không gian chính là độ dài của cây chỉ số nhị phân $O(y)=O(x^{5/8}\log^{-1}x)$.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/lucy-opt.cpp:core"
    ```

Trong phạm vi dữ liệu thường gặp ở lập trình thi đấu ($10^{10}\sim 10^{14}$), chi phí thời gian và không gian của cài đặt này đều khá xuất sắc. Cần lưu ý rằng mặc dù trong phân tích độ phức tạp lý thuyết, phần cuối cùng là điểm nghẽn độ phức tạp, nhưng do thừa số logarit trong độ phức tạp của nó nhỏ hơn và hằng số tốt hơn, nên trong phạm vi dữ liệu nói trên, điểm nghẽn thực tế trong hiệu năng thuật toán vẫn là phần sàng và phần quy hoạch động. Đây cũng chính là lý do việc tối ưu độ phức tạp cho chúng là không thể thiếu.

## Tổng quát hóa: Tổng tiền tố lũy thừa số nguyên tố

Tổng quát hơn, xét bài toán sau:

$$
F_{\text{prime}}(x) = \sum_{p\in\mathbf P,~p\le x}f(p).
$$

Nói cách khác, tính tổng giá trị của hàm số học $f(\cdot)$ tại các số nguyên tố không vượt quá $x$. Hàm đếm số nguyên tố $\pi(x)$ là trường hợp đặc biệt khi $f\equiv 1$.

Giả sử hàm số học $f$ thỏa mãn các điều kiện sau:

1.  $f$ là hàm nhân tính hoàn toàn, tức là $f(mn)=f(m)f(n)$ đúng với mọi số nguyên dương $m,n$;
2.  Tổng tiền tố $F(x)=\sum_{n \le x}f(n)$ dễ tính.

Các hàm số học thường gặp thỏa mãn những điều kiện này bao gồm hàm lũy thừa và [đặc trưng Dirichlet](https://en.wikipedia.org/wiki/Dirichlet_character) (chẳng hạn [ký hiệu Legendre](./quad-residue.md#ký-hiệu-legendre)). Tất nhiên, nếu một hàm nào đó có thể biểu diễn thành tổ hợp tuyến tính của một số hàm thỏa mãn các điều kiện này, thì tổng tiền tố của nó tại các số nguyên tố cũng có thể tính được. Do đó, phương pháp của mục này có thể xử lý trường hợp $f$ là đa thức hoặc $f$ là hàm tuần hoàn[^periodic]. Một phương pháp xử lý hàm tuần hoàn gọn nhẹ hơn xem chi tiết ở phần bài tập ví dụ phía sau.

Dưới các điều kiện này, có thể tổng quát hóa hệ thức truy hồi ở trên. Định nghĩa $S(x,a)$ là tổng giá trị của $f(\cdot)$ tại các số nguyên còn lại trong đoạn $[2,x]$ sau khi sàng bỏ $a$ số nguyên tố đầu tiên, tức là

$$
S(x,a) = \sum_{1 < n \le x,~ (n\in\mathbf P) \lor (\operatorname{lpf}(n) > p_a)} f(n).
$$

Lúc này, có thể viết lại hệ thức truy hồi về $S(x,a)$ ở trên như sau:

$$
S(x,a) = S(x,a-1) - [p_a^2 \le x]f(p_a)\left(S\left(\dfrac{x}{p_a},a-1\right)-S(p_{a}-1,a-1)\right).
$$

Điều kiện biên là $S(x,0) = F(x) - 1$. Nội dung mà công thức này biểu đạt tương tự như phần trước: trong sàng Eratosthenes, các hợp số bị sàng bỏ bằng $p_a$ chắc chắn là tích của $p_a$ với một số nguyên nào đó chưa bị $a-1$ số nguyên tố đầu tiên sàng bỏ. Tuy nhiên, trong toàn bộ các số nguyên chưa bị $a-1$ số nguyên tố đầu tiên sàng bỏ còn bao gồm cả $a-1$ số nguyên tố đầu tiên, chúng cần được loại bỏ riêng. Vì vậy, để thu được tổng giá trị hàm tại các hợp số này, lợi dụng **tính nhân tính hoàn toàn**, có thể rút thừa số $f(p_a)$ ra ngoài, và tổng còn lại chính là $S(x/p_a,a-1)$ trừ đi đóng góp của $(a-1)$ số nguyên tố đầu tiên là $S(p_a-1,a-1)$. Lưu ý rằng số hạng bị trừ này cũng có thể viết là $S(p_{a-1},a-1)$, chúng bằng nhau.

Sử dụng hệ thức truy hồi này, có thể tính giá trị $F_{\text{prime}}(x)$ trong thời gian $O(x^{3/4}\log^{-1}x)$ thông qua thuật toán Lucy, với độ phức tạp không gian chỉ là $O(x^{1/2})$. Sử dụng cây chỉ số nhị phân có thể giảm độ phức tạp thời gian xuống $\tilde O(x^{2/3})$, nhưng không thực sự hữu dụng.

??? example "Bài mẫu [Luogu P5493 质数前缀统计](https://www.luogu.com.cn/problem/P5493) — Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/prime-power-sum.cpp"
    ```

Về nguyên tắc, đối với thuật toán Lucy đã tổng quát hóa, nên tiền xử lý các số nguyên tố thay vì gộp vào quy hoạch động. Lý do là tiêu chuẩn $S(u,\pi(u-1))\neq S(u-1,\pi(u-1))$ chưa chắc đã đúng với hàm $f$ tổng quát. Ngoài ra, mặc dù mục này chỉ thảo luận sự tổng quát hóa của thuật toán Lucy, các thuật toán khác cũng có thể tổng quát hóa tương tự; nhưng thuật toán Lucy có thể tính ra giá trị $F_\text{prime}$ tại mọi giá trị trong $D(x)$, hữu ích hơn cho việc tính tổng hàm nhân tính sau này, nên mục này chỉ giới thiệu sự tổng quát hóa của nó.

## Bài tập ví dụ

???+ example "[Codeforces 665 F. Four Divisors](https://codeforces.com/problemset/problem/665/F)"
    Cho $n$, tìm số lượng các số nguyên trong đoạn $[1,n]$ có đúng $4$ ước số. Trong đó, $1\le n\le 10^{11}$.

??? note "Lời giải"
    Các số nguyên có đúng $4$ ước số chắc chắn có dạng $p^3$ hoặc $pq$, trong đó $p,q$ đều là số nguyên tố và $p < q$. Trong đoạn $[1,n]$, các số nguyên có dạng $p^3$ có tổng cộng $\pi(n^{1/3})$ số; các số nguyên có dạng $pq$ có tổng cộng
    
    $$
    \sum_{p < \sqrt{n}}\left(\pi\left(\dfrac{n}{p}\right)-\pi(p)\right)
    $$
    
    số. Vì các hàm đếm số nguyên tố xuất hiện trong biểu thức trên đều có thể tính thông qua các giá trị trong tập $D(n)$, nên chỉ cần chạy thuật toán Lucy một lần là có thể giải quyết xong. Độ phức tạp thời gian là $O(n^{3/4}\log^{-1}n)$, độ phức tạp không gian là $O(n^{1/2})$.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/prime-count-1.cpp"
    ```

???+ example "[LOJ 6028.「from CommonAnts」质数计数 II](https://loj.ac/p/6028)"
    Cho $n,m$, tìm số lượng số nguyên tố trong đoạn $[1,n]$ đồng dư với $0,1,2,\dots,m-1$ theo modulo $m$. Trong đó, $1\le n\le 3\times 10^{10}$, $1 < m\le 12$ và $n > m$.

??? note "Lời giải"
    Với mọi số dư $r=0,1,2,\dots,m-1$, hàm $[n\bmod m = r]$ hiển nhiên là hàm tuần hoàn. Phần trên đã giải thích rằng việc lấy tổng trên các đặc trưng Dirichlet có thể xử lý loại bài toán này, nhưng quá rắc rối và liên quan đến tính toán số phức. Do đó, bài toán này sử dụng một phương pháp khác để giải quyết.
    
    Xét việc thêm một chiều vào phương trình chuyển trạng thái của thuật toán Lucy. Gọi $S(n,r,a)$ là số lượng các số nguyên đồng dư $r$ modulo $m$ còn lại trong các số nguyên thuộc $[2,n]$ sau khi sàng xong bằng $a$ số nguyên tố đầu tiên. Tương tự như nội dung chính, có thể thu được hệ thức truy hồi sau:
    
    $$
    S(n,t,a) = S(n,t,a-1) - [p_a^2 \le n]\sum_{0\le r<m,~rp_a\equiv t\pmod m}\left(S\left(\dfrac{n}{p_a},r,a-1\right)-S(p_{a}-1,r,a-1)\right).
    $$
    
    Trong công thức truy hồi, tham số thứ hai của hàm sử dụng phép nhân thay vì phép chia là vì có xét đến khả năng tồn tại $p_a\mid m$. Điều kiện biên là $S(n,r,0) = \left\lfloor\dfrac{n-r}{m}\right\rfloor + [r> 1]$. Dựa vào đó, có thể giải quyết bằng quy hoạch động. Độ phức tạp thời gian là $O(mn^{3/4}\log^{-1}n)$, độ phức tạp không gian là $O(mn^{1/2})$.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime-counting/prime-count-2.cpp"
    ```

## Bài tập luyện tập

-   [Counting Primes - Library Checker](https://judge.yosupo.jp/problem/counting_primes)
-   [P7884【模板】Meissel-Lehmer](https://www.luogu.com.cn/problem/P7884)
-   [SPOJ NTHPRIME - Nth Prime](https://www.spoj.com/problems/NTHPRIME/)
-   [SPOJ SUMPRIM1 - Sum of primes](https://www.spoj.com/problems/SUMPRIM1/)
-   [SPOJ BBAD - Breaking Math](https://www.spoj.com/problems/BBAD/)
-   [SPOJ APS2 - Amazing Prime Sequence (hard)](https://www.spoj.com/problems/APS2/)
-   [SPOJ DIVFACT4 - Divisors of factorial (extreme)](https://www.spoj.com/problems/DIVFACT4/)

## Tài liệu tham khảo và chú thích

-   [Meissel–Lehmer algorithm - Wikipedia](https://en.wikipedia.org/wiki/Meissel%E2%80%93Lehmer_algorithm)
-   [Lucy's Algorithm + Fenwick Trees - griff's math blog!](https://gbroxey.github.io/blog/2023/04/09/lucy-fenwick.html)
-   [Counting primes in $\tilde O(n^{2/3})$ by Maksim1744 - Codeforces](https://codeforces.com/blog/entry/91632)
-   [题解 P7884【模板】Meissel–Lehmer 算法 by 渐变色 - 洛谷](https://www.luogu.com.cn/article/q4d4jl20)
-   Lehmer, Derrick H. "On the exact number of primes less than a given limit." Illinois Journal of Mathematics 3, no. 3 (1959): 381-388.
-   Lagarias, Jeffrey C., Victor S. Miller, and Andrew M. Odlyzko. "Computing $\pi(x)$: the Meissel-Lehmer method." Mathematics of Computation 44.170 (1985): 537-560.
-   [Deléglise, Marc, and Joël Rivat. "Computing 𝜋 (𝑥): the Meissel, Lehmer, Lagarias, Miller, Odlyzko method." Mathematics of Computation 65.213 (1996): 235-245.](https://dl.acm.org/doi/abs/10.1090/s0025-5718-96-00674-6)
-   [Staple, Douglas B. "The combinatorial algorithm for computing $\pi(x)$." arXiv preprint arXiv:1503.01839 (2015).](https://arxiv.org/pdf/1503.01839)

[^lucy-rough]: Cách cài đặt duy trì động có thể tham khảo [mục mẹo tối ưu trong bài blog của griff](https://gbroxey.github.io/blog/2023/04/09/lucy-fenwick.html#trick-for-further-optimization).

[^periodic]: Mọi hàm số học có chu kỳ $m$ và chỉ nhận giá trị khác 0 tại các số nguyên nguyên tố cùng nhau với $m$, đều có thể biểu diễn thành tổ hợp tuyến tính của một số đặc trưng Dirichlet theo modulo $m$. Vì khi tính tổng tiền tố tại các số nguyên tố chỉ liên quan đến hữu hạn các số nguyên không nguyên tố cùng nhau với $m$, nên luôn có thể điều chỉnh hàm tuần hoàn ban đầu một cách thích hợp để nó nhận giá trị 0 tại các số nguyên này, qua đó biểu diễn nó thành tổ hợp tuyến tính của các đặc trưng Dirichlet theo modulo $m$.

[^rough]: Xem [Buchstab function - Wikipedia](https://en.wikipedia.org/wiki/Buchstab_function#Applications).

[^complex-third]: Qua phân tích đơn giản có thể thấy độ phức tạp thời gian và không gian của thuật toán thực chất chính xác là $O(x^{2/3}\log^{-1}x)$.

[^sgtlaugh]: Mặc dù tác giả gốc ghi chú trong mã nguồn rằng độ phức tạp xấp xỉ $O(x^{2/3})$, nhưng qua đo đạc thực tế, với $V$ cố định, độ phức tạp xấp xỉ $\Theta(x)$. Ngay cả khi điều chỉnh kích thước $V$ phù hợp theo quy mô bài toán, độ phức tạp ít nhất cũng là $\Omega(x^{0.8})$.

[^smooth]: Xem [Smooth number - Wikipedia](https://en.wikipedia.org/wiki/Smooth_number#Distribution).

[^lmo-segsieve]: Tổng số $n$ được duyệt ở bước này thực tế nhiều hơn số lượng nút lá đặc biệt, nhưng không ảnh hưởng đến độ phức tạp tổng thể. Chứng minh chi tiết xem trong bài báo gốc.
