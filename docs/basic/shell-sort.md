Trang này sẽ giới thiệu ngắn gọn về sắp xếp Shell.

## Định nghĩa

Sắp xếp Shell (Shell sort), còn được gọi là sắp xếp giảm dần khoảng cách (diminishing increment sort), là một phiên bản cải tiến của [Sắp xếp chèn](./insertion-sort.md). Sắp xếp Shell được đặt theo tên của người phát minh ra nó là Donald Shell.

## Quy trình

Khi sắp xếp, ta so sánh và di chuyển các phần tử không kề nhau:

1.  Chia dãy cần sắp xếp thành một số dãy con (các phần tử trong mỗi dãy con có khoảng cách bằng nhau trong mảng ban đầu);
2.  Thực hiện sắp xếp chèn trên các dãy con này;
3.  Giảm khoảng cách giữa các phần tử trong mỗi dãy con, lặp lại quá trình trên cho đến khi khoảng cách giảm xuống còn $1$.

Để thuận tiện cho việc phân tích, dưới đây là mã giả cho một lần sắp xếp chèn với khoảng cách $h$, ký hiệu là $\text{InsertionSort}(h)$. Chỉ số của mảng $A$ chạy từ $1$ đến $n$, $v$ lưu giá trị hiện tại cần chèn; sắp xếp Shell gọi quy trình này theo thứ tự khoảng cách từ lớn đến nhỏ.

$$
\begin{array}{ll}
1 & \textbf{for } j\gets h+1 \textbf{ to } n\\
2 & \qquad v\gets A_j\\
3 & \qquad i\gets j-h\\
4 & \qquad \textbf{while } i\ge 1 \textbf{ and } A_i>v\\
5 & \qquad\qquad A_{i+h}\gets A_i\\
6 & \qquad\qquad i\gets i-h\\
7 & \qquad A_{i+h}\gets v
\end{array}
$$

## Tính chất

### Tính ổn định

Sắp xếp Shell là một thuật toán sắp xếp không ổn định.

### Độ phức tạp thời gian

Thời gian tốt nhất của sắp xếp Shell phụ thuộc vào dãy khoảng cách và việc có thoát sớm hay không; cài đặt $3h+1$ không có thoát sớm được trình bày bên dưới có độ phức tạp tốt nhất là $\Theta(n\log n)$.

Độ phức tạp thời gian trung bình và độ phức tạp thời gian tệ nhất của sắp xếp Shell phụ thuộc vào việc lựa chọn dãy khoảng cách. Giả sử dãy khoảng cách là $H$, dưới đây là hai cách chọn $H$ kinh điển, cả hai cách chọn này đều giúp giảm độ phức tạp của thuật toán sắp xếp xuống mức $o(n^2)$.

???+ note "Mệnh đề 1"
    Nếu dãy khoảng cách là $H= \{ 2^k-1\mid k=1,2,\ldots,\lfloor\log_2 n\rfloor \}$ (từ lớn đến nhỏ), thì độ phức tạp thời gian của thuật toán sắp xếp Shell là $O(n^{3/2})$.

???+ note "Mệnh đề 2"
    Nếu dãy khoảng cách là $H= \{ k=2^p\cdot 3^q\mid p,q\in \mathbb N,k\le n \}$ (từ lớn đến nhỏ), thì độ phức tạp thời gian của thuật toán sắp xếp Shell là $O(n\log^2 n)$.

Để chứng minh hai mệnh đề này, trước tiên chúng ta đưa ra một định lý quan trọng và chứng minh nó; định lý này phản ánh đặc trưng quan trọng nhất của sắp xếp Shell.

???+ note "Định lý 1"
    Chỉ cần chương trình đã thực hiện một lần $\text{InsertionSort}(h)$, thì bất kể sau đó hàm $\text{InsertionSort}$ được gọi như thế nào và mảng $A$ biến đổi ra sao, mỗi dãy con sau đây đều luôn giữ được tính có thứ tự:
    
    $$
    \begin{array}{c}
    A_1,A_{1+h},A_{1+2h},\ldots \\
    A_2,A_{2+h},A_{2+2h},\ldots \\
    \vdots \\
    A_h,A_{h+h},A_{h+2h},\ldots
    \end{array}
    $$

Tiếp theo chúng ta sẽ chứng minh Định lý 1.

Trước tiên ta chứng minh Bổ đề 1.

???+ note "Bổ đề 1"
    Với các số nguyên không âm $n,m$, số nguyên dương $l$ và hai mảng $X(x_1,x_2,\ldots,x_{n+l}),Y(y_1,y_2,\ldots,y_{m+l})$ thỏa mãn điều kiện sau:
    
    $$
    y_1 \le x_{n+1},y_2 \le x_{n+2},\ldots,y_l \le x_{n+l}
    $$
    
    thì sau khi sắp xếp tăng dần riêng từng mảng trong hai mảng này, điều kiện trên vẫn đúng.

??? note "Chứng minh Bổ đề 1"
    Giả sử mảng $X$ sau khi sắp xếp là mảng $X'(x'_1,\ldots,x'_{n+l})$, mảng $Y$ sau khi sắp xếp là mảng $Y'(y'_1,\ldots,y'_{m+l})$.
    
    Với mọi $1\le i\le l$, trong $X$ có tối đa $l-i$ phần tử lớn hơn hẳn $x'_{n+i}$. Do đó trong $l$ phần tử được chọn $\{x_{n+1},\ldots,x_{n+l}\}$, có ít nhất $i$ phần tử không lớn hơn $x'_{n+i}$. Ký hiệu chúng là $x_{n+k_1},\ldots,x_{n+k_i}$, kết hợp với bất đẳng thức ghép cặp ban đầu ta có:
    
    $$
    y_{k_1}\le x_{n+k_1}\le x'_{n+i},y_{k_2}\le x_{n+k_2}\le x'_{n+i},\ldots,y_{k_i}\le x_{n+k_i}\le x'_{n+i}
    $$
    
    Vậy $x'_{n+i}$ lớn hơn hoặc bằng ít nhất $i$ phần tử trong $Y$, tức là trong $Y'$, nên hiển nhiên có $y'_i\le x'_{n+i}\,(1\le i\le l)$.

Quay lại chứng minh mệnh đề ban đầu. Giả sử độ dài mảng là $N$, ta chỉ cần chứng minh $\text{InsertionSort}(k)$ sẽ bảo toàn tính $h$-có thứ tự đã có, sau đó quy nạp theo số lần gọi là được. Ở đây $h,k$ là các số nguyên dương bất kỳ. Nếu $h\ge N$, không có cặp phần tử nào cách nhau $h$ cần kiểm tra, kết luận hiển nhiên đúng. Dưới đây xét $h<N$.

Ký hiệu mảng trước và sau khi gọi lần lượt là $A$ và $A'$. Trước khi gọi ta có $A_i\le A_{i+h}$, với $1\le i\le N-h$. Với mỗi $1\le w\le\min(k,N-h)$, theo phép chia có dư ta viết

$$
w+h=v+tk,\qquad 1\le v\le k,\quad t\ge0.
$$

Xét hai dãy con đầy đủ bắt đầu từ chỉ số $w$ và $v$, với khoảng cách là $k$:

$$
Y=(A_w,A_{w+k},A_{w+2k},\ldots),\qquad
X=(A_v,A_{v+k},A_{v+2k},\ldots).
$$

Giả sử có tất cả $l$ số nguyên không âm $j$ thỏa mãn $w+h+jk\le N$. Khi đó độ dài của $X$ là $t+l$, độ dài của $Y$ ít nhất là $l$; nhờ tính $h$-có thứ tự ban đầu, $l$ phần tử đầu của $Y$ và $l$ phần tử cuối của $X$ thỏa mãn

$$
y_{j+1}=A_{w+jk}\le A_{w+h+jk}=x_{t+j+1},\qquad 0\le j<l.
$$

$\text{InsertionSort}(k)$ thực hiện sắp xếp tăng dần chính xác từng dãy con đầy đủ như vậy. Theo Bổ đề 1, quan hệ tương ứng sau khi sắp xếp vẫn giữ nguyên, tức là

$$
A'_{w+jk}\le A'_{w+h+jk},\qquad 0\le j<l.
$$

Ngay cả khi $v=w$ khiến hai dãy con thực chất trùng nhau, bổ đề trên vẫn áp dụng được. Mọi chỉ số $1\le i\le N-h$ đều viết được duy nhất dưới dạng $i=w+jk$, với $1\le w\le k$, $j\ge0$, và chắc chắn có $w\le N-h$. Do đó lập luận trên bao phủ toàn bộ $i$, thu được $A'_i\le A'_{i+h}$, tức tính $h$-có thứ tự được bảo toàn, Định lý 1 được chứng minh.

Định lý này chỉ ra chìa khóa giúp sắp xếp Shell tối ưu được độ phức tạp với một tập $H$ nhất định, bởi trong suốt quá trình thực hiện, nó luôn duy trì được tính có thứ tự của các dãy con trước đó, từ đó làm giảm đáng kể số lần dịch chuyển của con trỏ $i$ trong các lần gọi sau.

Tiếp theo chúng ta chứng minh riêng một bổ đề số học. Định lý này rất nổi tiếng trong giới OI nhờ bài toán [Nỗi băn khoăn của Tiểu Khải](https://www.luogu.com.cn/problem/P3951). Còn trong chứng minh độ phức tạp của sắp xếp Shell, nó cũng giúp mở rộng đáng kể Định lý $1$.

???+ note "Bổ đề 2"
    Nếu $a,b\ge2$ đều là các số nguyên và nguyên tố cùng nhau, thì số nguyên dương lớn nhất không nằm trong tập hợp $\{ax+by\mid x,y\in \mathbb N \}$ là $ab-a-b$.

??? note "Chứng minh Bổ đề 2"
    Chứng minh theo hai bước:
    
    -   Trước tiên chứng minh phương trình $ax+by=ab-a-b$ không có nghiệm với $x,y$ đều là số nguyên không âm:
    
        Nếu bỏ ràng buộc số nguyên không âm, ta dễ dàng thu được hai nghiệm $(b-1,-1),(-1,a-1)$.
    
        Thông qua dạng nghiệm tổng quát $x=x_0+tb,y=y_0-ta$, dễ thấy hai nghiệm trên là "liền kề" nhau (vì $b-1-b=-1$).
    
        Khi $t$ tăng, $x$ tăng và $y$ giảm, nên nếu phương trình có nghiệm nguyên không âm, nghiệm đó tất yếu phải nằm kẹp giữa hai nghiệm này, nhưng hai nghiệm này "liền kề" nhau và ở giữa không còn nghiệm nào khác.
    
        Do đó không thể có nghiệm nguyên không âm.
    -   Tiếp theo chứng minh với mọi số nguyên $c > ab-a-b$, phương trình $ax+by=c$ có nghiệm nguyên không âm:
    
        Ta chọn một nghiệm $(x_0,y_0)$ thỏa mãn $0\le x_0 < b$ (theo biểu thức nghiệm tổng quát thì luôn làm được điều này).
    
        Khi đó ta có:
    
        $$
        by_0=c-ax_0\ge c-a(b-1)>ab-a-b-ab+a=-b
        $$
    
        Suy ra $b(y_0+1) > 0$, lại vì $b>0$ nên $y_0+1>0$, suy ra $y_0\ge 0$.
    
        Vậy $(x_0,y_0)$ là một nghiệm nguyên không âm.
    
    Tổng hợp lại, ta có điều phải chứng minh.

Còn định lý dưới đây cho thấy Bổ đề $2$ mở rộng Định lý $1$ như thế nào.

???+ note "Định lý 2"
    Cho các số nguyên dương $h_{t+1}>h_t>h_{t-1}$. Nếu $\gcd(h_{t+1},h_t)=1$, thì sau khi chương trình thực hiện xong $\text{InsertionSort}(h_{t+1})$ và $\text{InsertionSort}(h_t)$, độ phức tạp thời gian của việc thực hiện $\text{InsertionSort}(h_{t-1})$ là $O\left(\dfrac{nh_{t+1}h_t}{h_{t-1}} \right)$, và với mỗi $j$, số lần dịch chuyển của $i$ ở mức $O\left(\dfrac{h_{t+1}h_t}{h_{t-1}} \right)$.

??? note "Chứng minh Định lý 2"
    Dưới đây $A$ ký hiệu mảng trước khi gọi $\text{InsertionSort}(h_{t-1})$. Cố định chỉ số $j$ của vòng lặp ngoài, giá trị cần chèn là $v=A_j$.
    
    Với phần $j\le h_{t+1}h_t$, số lần dịch chuyển của $i$ hiển nhiên ở mức $O\left(\dfrac{h_{t+1}h_t}{h_{t-1}} \right)$.
    
    Do đó dưới đây giả sử $j>h_{t+1}h_t$.
    
    Với mọi số nguyên dương $k$ thỏa mãn $1\le k\le j-h_{t+1}h_t$, nhận thấy: $h_{t+1}h_t-h_{t+1}-h_t<h_{t+1}h_t\le j-k\le j-1$.
    
    Lại vì $\gcd(h_{t+1},h_t)=1$, nên theo Bổ đề $2$, tồn tại các số nguyên không âm $a,b$ sao cho: $ah_{t+1}+bh_t=j-k$.
    
    Tức là:
    
    $$
    k=j-ah_{t+1}-bh_t
    $$
    
    Theo Định lý $1$, ta có:
    
    $$
    A_{j-bh_t}\le A_{j-(b-1)h_t}\le \ldots\le A_{j-h_t}\le A_j
    $$
    
    và
    
    $$
    A_{j-bh_t-ah_{t+1}}\le A_{j-bh_t-(a-1)h_{t+1}}\le \ldots\le A_{j-bh_t-h_{t+1}}\le A_{j-bh_t}
    $$
    
    Kết hợp các bất đẳng thức trên ta có: $A_k=A_{j-ah_{t+1}-bh_t}\le A_j$.
    
    Vì vậy với mọi $1\le k\le j-h_{t+1}h_t$, ta đều có $A_k\le A_j$.
    
    Trong tiền tố đã xử lý của dãy con chứa $v$, chỉ có các phần tử có chỉ số ban đầu nằm trong $(j-h_{t+1}h_t,j)$ mới có thể lớn hơn $v$; số phần tử như vậy tối đa là $\left\lceil\dfrac{h_{t+1}h_t}{h_{t-1}}\right\rceil$. Các lần chèn trước đó chỉ sắp xếp phần tiền tố của dãy con này, do đó trong đoạn mã giả trên, mỗi lần $i$ giảm đi $h_{t-1}$, sau khi vượt qua các phần tử này sẽ gặp một phần tử không lớn hơn $v$ hoặc vượt quá đầu trái của mảng, từ đó thoát khỏi vòng lặp while. Số lần dịch chuyển là $O\left(\dfrac{h_{t+1}h_t}{h_{t-1}} \right)$.
    
    Sau khi chứng minh xong độ phức tạp dịch chuyển cho mỗi $j$, ta thu được tổng độ phức tạp thời gian:
    
    $$
    \sum_{j=h_{t-1}+1}^n{O\left(\frac{h_{t+1}h_t}{h_{t-1}} \right)}=O\left(\frac{nh_{t+1}h_t}{h_{t-1}}\right)
    $$
    
    Điều phải chứng minh.

Quan sát chứng minh Định lý $2$ ta thấy: Định lý 1 có thể thực hiện "tổ hợp tuyến tính", tức là nếu $A$ có thứ tự theo khoảng cách $h$ và cũng có thứ tự theo khoảng cách $k$, thì với tổ hợp tuyến tính có hệ số không âm của $h$ và $k$, nó vẫn có thứ tự. Và "tính tuyến tính" này chính là do Bổ đề $2$ đảm bảo.

Với hai định lý này, chúng ta có thể chứng minh Mệnh đề $1$ và $2$.

??? note "Chứng minh Mệnh đề 1"
    Viết $H$ dưới dạng dãy:
    
    $$
    H(h_1=1,h_2=3,h_3=7,\ldots,h_{\lfloor \log_2 n\rfloor}=2^{\lfloor \log_2 n\rfloor}-1)
    $$
    
    Thứ tự thực thi của Shell-Sort là: $\text{InsertionSort}(h_{\lfloor \log_2 n\rfloor}),\text{InsertionSort}(h_{\lfloor \log_2 n\rfloor-1}),\ldots,\text{InsertionSort}(h_2),\text{InsertionSort}(h_1)$.
    
    Dưới đây xét $n\ge4$, chia làm hai phần để phân tích độ phức tạp:
    
    -   Với các số hạng $h_t$ đứng đầu thỏa mãn $h_t\ge \sqrt{n}$, hiển nhiên độ phức tạp thời gian của $\text{InsertionSort}(h_t)$ là $O\left(\dfrac{n^2}{h_t} \right)$.
    
        Chọn $k=\min\{t:h_t\ge\sqrt n\}$, khi đó $h_k=\Theta(\sqrt n)$, ta có:
    
        $$
        O\left(\frac{n^2}{h_k} \right)=O(n^{3/2})
        $$
    
        Còn với các $h_i$ có $i> k$, vì có $2h_i< h_{i+1}$, nên suy ra:
    
        $$
        O\left(\frac{n^2}{h_i} \right)=O(n^{3/2}/2^{i-k})\,(i>k)
        $$
    
        Do đó tổng độ phức tạp thời gian cho phần lớn hơn hoặc bằng $\sqrt n$ là:
    
        $$
        \sum_{i=k}^{\lfloor \log_2 n\rfloor}{O(n^{3/2}/2^{i-k})}=O(n^{3/2})
        $$
    -   Với các số hạng còn lại ở phía sau thỏa mãn $h_t< \sqrt{n}$, độ phức tạp của hai số hạng đầu vẫn là $O(n^{3/2})$, còn với các số hạng $h_t$ tiếp theo, theo Định lý $2$ ta có độ phức tạp thời gian là:
    
        $$
        O\left(\frac{nh_{t+2}h_{t+1}}{h_t} \right)=O\left(\frac{nh_{t+2}\cdot h_{t+2}/2}{h_{t+2}/4} \right)=O(nh_{t+2})
        $$
    
        Tiếp tục sử dụng tính chất $2h_i < h_{i+1}$ ta có tổng độ phức tạp thời gian của phần này là (trong công thức dưới đây $k$ giữ nguyên ý nghĩa như ở trường hợp trên):
    
        $$
        2O(n^{3/2})+\sum_{i=1}^{k-3}{O(nh_{i+1})}=O(n^{3/2})+\sum_{i=1}^{k-3}{O(nh_{k-1}/2^{k-i-3})}=O(n^{3/2})+O(nh_{k-1})=O(n^{3/2})
        $$
    
    Tổng hợp lại, tổng độ phức tạp thời gian là $O(n^{3/2})$.

??? note "Chứng minh Mệnh đề 2"
    Nhận thấy $2\cdot 3-2-3=1$. Theo Định lý $2$, sau khi thực hiện $\text{InsertionSort}(2)$ và $\text{InsertionSort}(3)$, trong các phần tử đứng trước mỗi phần tử, chỉ có phần tử liền kề ngay trước nó mới có thể lớn hơn nó. Do đó, khi thực hiện tiếp $\text{InsertionSort}(1)$, mỗi lần chèn chỉ dịch chuyển con trỏ $i$ về trước tối đa một lần, điều kiện của vòng lặp while kiểm tra tối đa hai lần, tổng độ phức tạp thời gian là $O(n)$.
    
    Tiến xa hơn nữa: nếu đã thực hiện $\text{InsertionSort}(4)$ và $\text{InsertionSort}(6)$, ta xét dãy con gồm tất cả các phần tử có chỉ số lẻ và dãy con gồm tất cả các phần tử có chỉ số chẵn. Điều này tương đương với việc thực hiện $\text{InsertionSort}(2)$ và $\text{InsertionSort}(3)$ riêng rẽ trên hai dãy con này. Như vậy tương tự, lúc này thực hiện tiếp $\text{InsertionSort}(2)$ sẽ tương đương với việc thực hiện $\text{InsertionSort}(1)$ riêng rẽ trên hai dãy con, cũng chỉ cần độ phức tạp ở mức tổng độ dài hai dãy, tức là $O(n)$ để đưa mảng về trạng thái có thứ tự theo khoảng cách $2$.
    
    Quy nạp liên tục, ta thu được: nếu đã thực hiện $\text{InsertionSort}(2h)$ và $\text{InsertionSort}(3h)$, thì độ phức tạp khi thực hiện $\text{InsertionSort}(h)$ cũng chỉ là $O(n)$.
    
    Tiếp theo chia làm hai phần để phân tích độ phức tạp:
    
    -   Với phần $h_t>n/3$, độ phức tạp khi thực hiện mỗi $\text{InsertionSort}(h_t)$ là $O(n^2/h_t)$.
    
        Mà $n^2/h_t<3n$, nên độ phức tạp cho một lần sắp xếp chèn là $O(n)$.
    
        Trong khi đó số lượng phần tử ở phần này ở mức $O(\log^2 n)$, nên độ phức tạp thời gian của phần này là $O(n\log^2 n)$.
    -   Với phần $h_t\le n/3$, vì $3h_t\le n$, nên trước đó đã thực hiện $\text{InsertionSort}(2h_t)$ và $\text{InsertionSort}(3h_t)$, suy ra độ phức tạp thời gian khi thực hiện $\text{InsertionSort}(h_t)$ là $O(n)$.
    
        Tương tự, số lượng phần tử ở phần này cũng ở mức $O(\log^2 n)$, nên độ phức tạp thời gian của phần này là $O(n\log^2 n)$.
    
    Tổng hợp lại, tổng độ phức tạp thời gian là $O(n\log^2 n)$.

### Độ phức tạp không gian

Độ phức tạp không gian của sắp xếp Shell là $O(1)$.

## Cài đặt

=== "C++[^ref1]"
    ```cpp
    template <typename T>
    void shell_sort(T array[], int length) {
      int h = 1;
      while (h < length / 3) {
        h = 3 * h + 1;
      }
      while (h >= 1) {
        for (int i = h; i < length; i++) {
          for (int j = i; j >= h && array[j] < array[j - h]; j -= h) {
            std::swap(array[j], array[j - h]);
          }
        }
        h = h / 3;
      }
    }
    ```

=== "Python"
    ```python
    def shell_sort(array, length):
        h = 1
        while h < length / 3:
            h = int(3 * h + 1)
        while h >= 1:
            for i in range(h, length):
                j = i
                while j >= h and array[j] < array[j - h]:
                    array[j], array[j - h] = array[j - h], array[j]
                    j -= h
            h = int(h / 3)
    ```

## Tài liệu tham khảo và chú thích

[^ref1]: [Shell sort - Wikipedia](https://zh.wikipedia.org/wiki/%E5%B8%8C%E5%B0%94%E6%8E%92%E5%BA%8F)
