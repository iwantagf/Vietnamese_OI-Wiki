author: linehk, persdre

Độ phức tạp thời gian và độ phức tạp không gian là hai tiêu chuẩn quan trọng để đánh giá hiệu quả của một thuật toán.

## Số lượng phép toán cơ bản

Tốc độ chạy của cùng một thuật toán trên các máy tính khác nhau sẽ có sự khác biệt, hơn nữa tốc độ chạy thực tế khó tính toán về mặt lý thuyết và việc đo đạc cũng khá phiền phức, vì vậy chúng ta thường xét số lượng phép toán cơ bản mà thuật toán cần, thay vì thời gian chạy thực tế.

Trên máy tính thông thường, các phép cộng, trừ, nhân, chia, truy cập biến (biến thuộc kiểu dữ liệu cơ bản, tương tự bên dưới), gán giá trị cho biến, v.v. đều có thể được coi là phép toán cơ bản.

Việc đếm hoặc ước lượng các phép toán cơ bản có thể được dùng làm chỉ số để đánh giá thời gian chạy của thuật toán.

## Độ phức tạp thời gian

### Định nghĩa

Để đánh giá thuật toán nhanh hay chậm, nhất định phải xét đến kích thước dữ liệu. Kích thước dữ liệu thường chỉ số lượng số được nhập vào, số đỉnh và số cạnh của đồ thị, v.v. Thông thường, kích thước dữ liệu càng lớn thì thời gian chạy của thuật toán càng dài. Trong lập trình thi đấu, khi đánh giá hiệu quả của thuật toán, điều quan trọng nhất không phải là xem nó chạy mất bao lâu ở một kích thước dữ liệu cụ thể, mà là xem xu hướng tăng của thời gian chạy theo kích thước dữ liệu, tức là **độ phức tạp thời gian**.

### Giới thiệu

Những lý do chính để xem xét xu hướng thay đổi của thời gian chạy theo kích thước dữ liệu gồm có:

1.  Máy tính hiện đại có thể xử lý hàng trăm triệu thậm chí nhiều hơn các phép toán cơ bản mỗi giây, do đó kích thước dữ liệu chúng ta xử lý thường rất lớn. Nếu thuật toán A mất thời gian $100n$ trên dữ liệu kích thước $n$ còn thuật toán B mất thời gian $n^2$ trên dữ liệu kích thước $n$, khi kích thước dữ liệu nhỏ hơn $100$ thì thuật toán B chạy nhanh hơn, nhưng trong một giây thuật toán A có thể xử lý dữ liệu kích thước hàng triệu, trong khi thuật toán B chỉ có thể xử lý dữ liệu kích thước hàng chục nghìn. Khi thời gian cho phép thuật toán thực thi dài hơn, ảnh hưởng của độ phức tạp thời gian lên kích thước dữ liệu có thể xử lý sẽ càng rõ rệt, lớn hơn nhiều so với ảnh hưởng của thời gian chạy ở cùng một kích thước dữ liệu;
2.  Chúng ta dùng số lượng phép toán cơ bản để biểu diễn thời gian chạy của thuật toán, mà thời gian thực tế của các phép toán cơ bản khác nhau là khác nhau, ví dụ thời gian của phép cộng, trừ nhỏ hơn nhiều so với phép chia. Tính độ phức tạp thời gian và bỏ qua sự khác biệt giữa các phép toán cơ bản khác nhau cũng như sự khác biệt giữa một phép toán cơ bản và mười phép toán cơ bản có thể loại bỏ ảnh hưởng từ sự khác nhau về thời gian chạy giữa các phép toán cơ bản.

Tất nhiên, thời gian chạy của thuật toán không hoàn toàn chỉ phụ thuộc vào kích thước đầu vào, mà còn liên quan đến nội dung đầu vào. Vì vậy, độ phức tạp thời gian lại được chia thành một số loại, ví dụ:

1.  Độ phức tạp thời gian trường hợp xấu nhất, tức là độ phức tạp thời gian tương ứng với đầu vào mất nhiều thời gian nhất ở mỗi kích thước đầu vào. Trong lập trình thi đấu, vì đầu vào có thể được cho bất kỳ trong phạm vi dữ liệu quy định, để đảm bảo thuật toán có thể vượt qua mọi dữ liệu trong một phạm vi nào đó, ta thường xét độ phức tạp thời gian trường hợp xấu nhất;
2.  Độ phức tạp thời gian trung bình (kỳ vọng), tức là độ phức tạp của giá trị trung bình thời gian chạy tương ứng với tất cả các đầu vào có thể có ở mỗi kích thước đầu vào (độ phức tạp của thời gian chạy kỳ vọng dưới một phân bố xác suất đầu vào cho trước; phân bố đều là một trường hợp đặc biệt phổ biến).

Cái gọi là "xu hướng tăng của thời gian chạy theo kích thước dữ liệu" là một khái niệm mơ hồ, cần nhờ đến **ký hiệu tiệm cận** được giới thiệu dưới đây để biểu diễn độ phức tạp thời gian một cách hình thức.

## Định nghĩa các ký hiệu tiệm cận

Ký hiệu tiệm cận là cách mô tả chuẩn mực bậc của hàm số. Nói một cách đơn giản, ký hiệu tiệm cận bỏ qua phần tăng chậm hơn và các hệ số của các số hạng trong hàm (trong phân tích liên quan đến độ phức tạp thời gian, hệ số thường được gọi là "hằng số"), giữ lại phần quan trọng thể hiện xu hướng tăng của hàm.

Một cách ghi nhớ đơn giản là: có dấu bằng (không nghiêm ngặt) dùng chữ hoa, không có dấu bằng (nghiêm ngặt) dùng chữ thường; bằng nhau là $\Theta$, nhỏ hơn là $O$, lớn hơn là $\Omega$. Chữ $O$ lớn và $o$ nhỏ vốn là chữ cái Hy Lạp Omicron; do hình dạng giống nhau, cũng có thể hiểu là chữ $O$ hoa và $o$ thường trong bảng chữ cái Latin.

Trong tiếng Anh, tiền tố "-micro-" và "-mega-" thường dùng để chỉ $10^{-6}$ (một phần triệu) và $10^6$ (một triệu), cũng mang nghĩa "nhỏ" và "lớn". Nhỏ và lớn cũng là ý nghĩa thường được biểu thị bởi hai chữ cái Hy Lạp Omicron và Omega.

### Ký hiệu Θ lớn

Đối với các hàm $f(n)$ và $g(n)$, $f(n)=\Theta(g(n))$ khi và chỉ khi $\exists c_1,c_2,n_0>0$ sao cho $\forall n \ge n_0, 0\le c_1\cdot g(n)\le f(n) \le c_2\cdot g(n)$.

Nói cách khác, nếu hàm $f(n)=\Theta(g(n))$, thì chúng ta có thể tìm được hai số dương $c_1, c_2$ sao cho $f(n)$ bị kẹp giữa $c_1\cdot g(n)$ và $c_2\cdot g(n)$.

Ví dụ, $3n^2+5n-3=\Theta(n^2)$, ở đây $c_1, c_2, n_0$ có thể lần lượt là $2, 4, 100$; $n\sqrt {n} + n{\log^5 n} + m{\log m} +nm=\Theta(n\sqrt {n} + m{\log m} + nm)$, điều này là do $\log^5 n=o(\sqrt n)$, nên tồn tại $n_0$ đủ lớn sao cho các số hạng bị lược bỏ không vượt quá $n\sqrt n$.

### Ký hiệu O lớn

Ký hiệu $\Theta$ đồng thời cho chúng ta cả cận trên và cận dưới của một hàm; nếu chỉ biết cận trên tiệm cận của một hàm mà không biết cận dưới tiệm cận của nó, có thể sử dụng ký hiệu $O$. $f(n)=O(g(n))$ khi và chỉ khi $\exists c,n_0>0$ sao cho $\forall n \ge n_0,0\le f(n)\le c\cdot g(n)$.

Khi nghiên cứu độ phức tạp thời gian, người ta thường sử dụng ký hiệu $O$, bởi vì điều chúng ta quan tâm thường là cận trên thời gian chạy của chương trình chứ không quan tâm đến cận dưới thời gian chạy của nó.

Lưu ý rằng "cận trên" và "cận dưới" ở đây nói về xu hướng biến thiên của hàm số, không phải của thuật toán. Cận trên thời gian chạy của thuật toán tương ứng với "độ phức tạp thời gian trường hợp xấu nhất" chứ không phải ký hiệu $O$ lớn. Vì vậy, dùng ký hiệu $\Theta$ để biểu diễn độ phức tạp thời gian trường hợp xấu nhất là hoàn toàn khả thi, thậm chí có thể nói $\Theta$ chính xác hơn $O$. Lý do chính để sử dụng ký hiệu $O$ là: thứ nhất, đôi khi chúng ta chỉ có thể chứng minh được cận trên của độ phức tạp thời gian mà không chứng minh được cận dưới (trường hợp này thường xuất hiện ở các thuật toán và phép phân tích độ phức tạp phức tạp hơn); thứ hai, chữ $O$ tiện nhập trên máy tính hơn.

### Ký hiệu Ω lớn

Tương tự, chúng ta sử dụng ký hiệu $\Omega$ để mô tả cận dưới tiệm cận của một hàm. $f(n)=\Omega(g(n))$ khi và chỉ khi $\exists c,n_0>0$ sao cho $\forall n \ge n_0,0\le c\cdot g(n)\le f(n)$.

### Ký hiệu o nhỏ

Nếu ký hiệu $O$ tương đương với dấu nhỏ hơn hoặc bằng ($\le$), thì ký hiệu $o$ tương đương với dấu nhỏ hơn ($<$).

Ký hiệu $o$ nhỏ được sử dụng rộng rãi trong giải tích toán học; khai triển Taylor của hàm tại một điểm có phần dư Peano, sử dụng ký hiệu $o$ nhỏ để biểu thị nhỏ hơn nghiêm ngặt, từ đó thực hiện phân tích tiệm cận các vô cùng bé tương đương.

$f(n)=o(g(n))$ khi và chỉ khi với mọi số dương $c$ cho trước, $\exists n_0$ sao cho $\forall n \ge n_0,0\le f(n)< c\cdot g(n)$.

### Ký hiệu ω nhỏ

Nếu ký hiệu $\Omega$ tương đương với dấu lớn hơn hoặc bằng ($\ge$), thì ký hiệu $\omega$ tương đương với dấu lớn hơn ($>$).

$f(n)=\omega(g(n))$ khi và chỉ khi với mọi số dương $c$ cho trước, $\exists n_0$ sao cho $\forall n \ge n_0,0\le c\cdot g(n)< f(n)$.

![](images/order.svg)

### Tính chất thường gặp

-   $f(n) = \Theta(g(n))\iff f(n)=O(g(n))\land f(n)=\Omega(g(n))$.
-   $f_1(n) + f_2(n) = O(\max(f_1(n), f_2(n)))$.
-   $f_1(n) \times f_2(n) = O(f_1(n) \times f_2(n))$.
-   $\forall a>1, \log_a{n} = O(\log_2 n)$. Từ công thức đổi cơ số có thể thấy, khi cơ số là một số thực cố định $a>1$, các hàm logarit đều có cùng tốc độ tăng, do đó cơ số của logarit trong độ phức tạp thời gian tiệm cận thường được lược bỏ không viết.

## Ví dụ tính độ phức tạp thời gian đơn giản

### Vòng lặp `for`

=== "C++"
    ```cpp
    int n, m;
    std::cin >> n >> m;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        for (int k = 0; k < m; ++k) {
          std::cout << "hello world\n";
        }
      }
    }
    ```

=== "Python"
    ```python
    n = int(input())
    m = int(input())
    for i in range(0, n):
        for j in range(0, n):
            for k in range(0, m):
                print("hello world")
    ```

=== "Java"
    ```java
    int n, m;
    n = input.nextInt();
    m = input.nextInt();
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < m; ++k) {
                System.out.println("hello world");
            }
        }
    }
    ```

Nếu lấy độ lớn của hai giá trị nhập vào $n$ và $m$ làm kích thước dữ liệu, thì độ phức tạp thời gian của đoạn mã trên là $\Theta(n^2m)$.

### DFS

Khi thực hiện [DFS](../graph/dfs.md) trên một [đồ thị liên thông](../graph/concept.md#tính-liên-thông) gồm $n$ đỉnh $m$ cạnh được lưu trữ bằng danh sách kề, vì mỗi nút và mỗi cạnh đều chỉ được thăm một số lần hằng số, độ phức tạp là $\Theta(n+m)$.

## Đại lượng nào là hằng số

Làm thế nào để xác định một số phép toán có ảnh hưởng đến độ phức tạp thời gian hay không? Ví dụ:

=== "C++"
    ```cpp
    constexpr int N = 100000;
    for (int i = 0; i < N; ++i) {
      std::cout << "hello world\n";
    }
    ```

=== "Python"
    ```python
    N = 100000
    for i in range(0, N):
        print("hello world")
    ```

=== "Java"
    ```java
    final int N = 100000;
    for (int i = 0; i < N; ++i) {
        System.out.println("hello world");
    }
    ```

Nếu không coi độ lớn của $N$ là kích thước đầu vào, thì độ phức tạp thời gian của đoạn mã này chính là $O(1)$.

Khi tính độ phức tạp thời gian, việc xác định rõ biến nào được coi là kích thước đầu vào là rất quan trọng, còn mọi đại lượng không liên quan đến kích thước đầu vào đều được coi là hằng số, khi tính độ phức tạp có thể xử lý như $1$.

Lưu ý rằng, trong thảo luận lý thuyết về độ phức tạp thời gian, "thuật toán có thể giải quyết bài toán ở mọi kích thước" là một giả định cơ bản (tất nhiên, trong thực tế, do thời gian và không gian lưu trữ có hạn nên không thể giải quyết bài toán có kích thước quá lớn). Do đó, việc có thể giải quyết bài toán có kích thước dữ liệu hữu hạn trong thời gian hằng số (ví dụ, tính toán trước đáp án cho mọi đầu vào có thể trong phạm vi dữ liệu) không thể làm cho độ phức tạp thời gian của một thuật toán trở thành $O(1)$.

## Định lý Master

Dùng Định lý Master (Master theorem) có thể nhanh chóng tìm được độ phức tạp của thuật toán đệ quy. Giả sử $a\ge1$, $b>1$ là các hằng số, $f$ không âm, $T(1)=\Theta(1)$. Để đơn giản hóa việc thảo luận, dưới đây giả sử thêm $n=b^L$, trong đó $L$ là số nguyên không âm. Hệ thức truy hồi của nó như sau:

$$
T(n) = a T\left(\frac{n}{b}\right)+f(n),\qquad \forall n=b^L,\ L\ge1.
$$

Khi đó

$$
T(n) = \begin{cases}
    \Theta(n^{\log_b a}), & f(n) = O(n^{\log_b (a)-\epsilon}),\epsilon > 0, \\
    \Theta(f(n)), & f(n) = \Omega(n^{\log_b (a)+\epsilon}),\epsilon\ge 0, \\
    \Theta(n^{\log_b a}\log^{k+1} n), & f(n)=\Theta(n^{\log_b a}\log^k n),k\ge 0.
    \end{cases}
$$

Cần lưu ý rằng, trường hợp thứ hai ở đây còn cần thỏa mãn điều kiện chính quy (regularity condition), tức là tồn tại hằng số $0<c<1$ sao cho với $n$ đủ lớn thì $a f(n/b) \leq c f(n)$.

Ý tưởng chứng minh là chia bài toán kích thước $n$ thành $a$ bài toán kích thước $n/b$, sau đó lần lượt gộp lại cho đến khi gộp lên tầng cao nhất. Mỗi lần gộp các bài toán con đều cần tiêu tốn thời gian $f(n)$.

??? note "Chứng minh"
    Dựa theo ý tưởng chứng minh đã nêu ở trên, quá trình chứng minh cụ thể như sau:
    
    Đối với tầng thứ $0$ (tầng cao nhất), việc gộp các bài toán con cần tiêu tốn thời gian $f(n)$.
    
    Đối với tầng thứ $1$ (các bài toán con được chia ra ở lần đầu tiên), có tổng cộng $a$ bài toán con, mỗi bài toán con khi gộp cần tiêu tốn thời gian $f\left(\dfrac{n}{b}\right)$, nên việc gộp tổng cộng phải tiêu tốn thời gian $a f\left(\dfrac{n}{b}\right)$.
    
    Truy hồi qua từng tầng, có thể vẽ được cây đệ quy như sau:
    
    ![](./images/master-theorem-proof.svg)
    
    Cây này kết thúc ở tầng thứ $L=\log_b n$, có tổng cộng $a^L=n^{\log_b a}$ lá. Các tầng không phải lá được đánh số $0,\ldots,L-1$, từ đó $T(n) = \Theta(n^{\log_b a}) + g(n)$, trong đó $g(n) = \sum_{j = 0}^{L-1} a^{j} f(n / b^{j})$.
    
    Đối với trường hợp thứ nhất: $f(n) = O(n^{\log_b a-\epsilon})$, do đó $g(n) = O(n^{\log_b a})$.
    
    Đối với trường hợp thứ hai, trước hết chi phí tại nút gốc là $T(n)=\Omega(f(n))$. Theo điều kiện chính quy, khi kích thước bài toán con vẫn còn đủ lớn, tổng chi phí của tầng thứ $j$ tối đa là $c^j f(n)$, tổng chi phí của các tầng này là $O(f(n))$. Tổng chi phí của các tầng hằng số ở đáy còn lại và các lá là $O(n^{\log_b a})=O(f(n))$, do đó $T(n)=\Theta(f(n))$.
    
    Đối với trường hợp thứ ba, đặt $p=\log_b a$. Với các bài toán con có kích thước đủ lớn, tổng chi phí của tầng thứ $j$ là $\Theta(n^p(L-j)^k)$, trong đó $k\ge0$ là hằng số cố định. Lấy $r_0\ge1$ cố định sao cho $b^{r_0}$ đạt được kích thước đó; từ $\sum_{r=r_0}^L r^k=\Theta(L^{k+1})$ suy ra tổng chi phí của các tầng này là $\Theta(n^p\log^{k+1}n)$. Tổng chi phí của các tầng hằng số ở đáy còn lại và các lá là $O(n^p)$, cộng lại ta được kết luận.

Dưới đây là một vài ví dụ để minh họa cách sử dụng Định lý Master.

1.  $T(n) = 2T\left(\dfrac{n}{2}\right) + 1$, khi đó $a=2, b=2, {\log_2 2} = 1$, vậy $\epsilon$ có thể lấy giá trị trong $(0, 1]$, từ đó thỏa mãn trường hợp thứ nhất, nên $T(n) = \Theta(n)$;

2.  $T(n) = T\left(\dfrac{n}{2}\right) + n$, khi đó $a=1, b=2, {\log_2 1} = 0$, vậy $\epsilon$ có thể lấy giá trị trong $(0, 1]$, từ đó thỏa mãn trường hợp thứ hai, nên $T(n) = \Theta(n)$;

3.  $T(n) = T\left(\dfrac{n}{2}\right) + {\log n}$, khi đó $a=1, b=2, {\log_2 1}=0$, vậy $k$ có thể lấy giá trị $1$, từ đó thỏa mãn trường hợp thứ ba, nên $T(n) = \Theta(\log^2 n)$;

4.  $T(n) = T\left(\dfrac{n}{2}\right) + 1$, khi đó $a=1, b=2, {\log_2 1} = 0$, vậy $k$ có thể lấy giá trị $0$, từ đó thỏa mãn trường hợp thứ ba, nên $T(n) = \Theta(\log n)$.

## Độ phức tạp khấu hao

Xem chi tiết tại [Độ phức tạp khấu hao](./amortized-analysis.md).

## Độ phức tạp không gian

Tương tự, xu hướng thay đổi của không gian mà thuật toán sử dụng theo kích thước đầu vào có thể được đo lường bằng **độ phức tạp không gian**.

## Độ phức tạp tính toán

Bài viết này chủ yếu giới thiệu về độ phức tạp từ góc độ phân tích thuật toán; xem thảo luận sâu hơn tại [Độ phức tạp tính toán](../misc/cc-basic.md).
