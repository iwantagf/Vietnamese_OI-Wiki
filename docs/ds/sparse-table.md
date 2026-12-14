## Định nghĩa

![Minh họa Sparse Table](images/st.svg)

Sparse Table (còn gọi là bảng ST hoặc bảng thưa) là một cấu trúc dữ liệu dùng để giải quyết **bài toán có tính chất đóng góp trùng lặp**.

???+ note "Bài toán có tính chất đóng góp trùng lặp là gì?"
    **Bài toán có tính chất đóng góp trùng lặp** là bài toán với phép toán $\operatorname{opt}$ thỏa mãn $x\operatorname{opt} x=x$; khi đó truy vấn trên đoạn tương ứng là một bài toán có tính chất đóng góp trùng lặp. Ví dụ, phép lấy giá trị lớn nhất có $\max(x,x)=x$, phép gcd có $\operatorname{gcd}(x,x)=x$, nên RMQ và GCD trên đoạn đều là các bài toán có tính chất đóng góp trùng lặp. Ngược lại, tổng trên đoạn không có tính chất này: nếu các đoạn tiền xử lý dùng để tính tổng trên đoạn bị chồng lấn lên nhau, phần giao nhau sẽ bị tính hai lần, điều mà chúng ta không mong muốn. Ngoài ra, $\operatorname{opt}$ còn phải thỏa mãn tính chất kết hợp thì mới có thể sử dụng Sparse Table để giải.

???+ note "RMQ là gì?"
    RMQ là viết tắt của cụm từ tiếng Anh Range Maximum/Minimum Query, biểu thị truy vấn giá trị lớn nhất (nhỏ nhất) trên đoạn. Có nhiều phương pháp để giải bài toán RMQ, bạn có thể tham khảo [Chuyên đề RMQ](../topic/rmq.md).

## Giới thiệu

???+ example "[Luogu P3865【Mẫu】Sparse Table & Bài toán RMQ](https://www.luogu.com.cn/problem/P3865)"
    Cho $n$ ($1\le n\le 10^5$) số nguyên và $m$ ($1\le m\le 2\times 10^6$) truy vấn; với mỗi truy vấn, bạn cần trả lời giá trị lớn nhất trong đoạn $[l,r]$.

Xét cách làm vét cạn. Mỗi lần đều duyệt qua đoạn $[l,r]$ một lượt để tìm giá trị lớn nhất.

Rõ ràng, thuật toán này sẽ bị quá thời gian (TLE).

## Sparse Table

Sparse Table dựa trên tư tưởng [Nâng nhị phân (Binary Lifting)](../basic/binary-lifting.md), có thể đạt độ phức tạp $\Theta(n\log n)$ cho tiền xử lý và $\Theta(1)$ để trả lời mỗi truy vấn. Tuy nhiên, nó không hỗ trợ thao tác cập nhật.

Dựa trên tư tưởng nâng nhị phân, ta xét cách tìm giá trị lớn nhất trên đoạn. Có thể thấy rằng nếu đi theo quy trình nâng nhị phân thông thường, mỗi lần nhảy $2^i$ bước, thì độ phức tạp khi truy vấn vẫn là $\Theta(\log n)$, không hề tối ưu hơn Cây phân đoạn (Segment Tree), mà bước tiền xử lý lại còn chậm hơn Cây phân đoạn.

Ta nhận thấy $\max(x,x)=x$, tức là giá trị lớn nhất trên đoạn là một bài toán có tính chất «đóng góp trùng lặp». Ngay cả khi các đoạn tiền xử lý dùng để tính kết quả có phần chồng lấn lên nhau, miễn là hợp của các đoạn đó chính là đoạn cần tìm, thì kết quả cuối cùng tính ra vẫn chính xác.

Mô phỏng bằng tay cho thấy ta có thể dùng tối đa hai đoạn đã tiền xử lý để phủ kín đoạn truy vấn, nghĩa là độ phức tạp thời gian khi truy vấn có thể giảm xuống $\Theta(1)$, rất hiệu quả khi xử lý các bài toán có số lượng lớn truy vấn.

Cách cài đặt cụ thể như sau:

Gọi $f(i,j)$ là giá trị lớn nhất của đoạn $[i,i+2^j-1]$.

Rõ ràng $f(i,0)=a_i$.

Theo công thức định nghĩa, chiều thứ hai tương đương với việc «nhảy $2^j-1$ bước» trong nâng nhị phân; dựa theo tư tưởng nâng nhị phân, ta viết được công thức chuyển trạng thái: $f(i,j)=\max(f(i,j-1),f(i+2^{j-1},j-1))$.

![](./images/st-preprocess-lift.svg)

Trên đây là phần tiền xử lý. Còn đối với truy vấn, có thể cài đặt đơn giản như sau:

Với mỗi truy vấn $[l,r]$, ta chia nó thành hai phần: $[l,l+2^s-1]$ và $[r-2^s+1,r]$, trong đó $s=\left\lfloor\log_2(r-l+1)\right\rfloor$. Giá trị lớn nhất của kết quả hai phần chính là câu trả lời.

![Quá trình truy vấn của Sparse Table](./images/st-query.svg)

Theo lập luận ở trên về «bài toán có tính chất đóng góp trùng lặp», vì giá trị lớn nhất là «bài toán có tính chất đóng góp trùng lặp», nên sự chồng lấn sẽ không ảnh hưởng đến giá trị lớn nhất trên đoạn. Hơn nữa, vì hai đoạn này phủ hoàn toàn $[l,r]$, nên tính đúng đắn của đáp án được đảm bảo.

???+ example "[Luogu P3865【Mẫu】Sparse Table & Bài toán RMQ](https://www.luogu.com.cn/problem/P3865) Cài đặt tham khảo"
    === "Phong cách C"
        ```cpp
        --8<-- "docs/ds/code/sparse-table/sparse-table_1.cpp"
        ```
    
    === "Phong cách C++"
        ```cpp
        --8<-- "docs/ds/code/sparse-table/sparse-table_2.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/sparse-table/sparse-table_1.py"
        ```

## Lưu ý

1.  Dữ liệu đầu vào và đầu ra thường rất lớn, khuyến khích bật tối ưu hóa nhập xuất.

2.  Khi tiền xử lý Sparse Table, thường cần tạo một mảng có một chiều kích thước $\log n$ và chiều kia kích thước $n$; lúc này nên ưu tiên đặt chiều kích thước $\log n$ làm chiều thứ nhất để tăng tính cục bộ của bộ nhớ đệm (cache locality).

3.  Việc dùng [std::log](https://en.cppreference.com/w/cpp/numeric/math/log) để tính lại giá trị hàm logarit mỗi lần là không đáng, khuyến khích sử dụng các hàm nội tại như `__builtin_clz` hoặc `__lg` để tính. Nếu không thể dùng các hàm nội tại này, cũng có thể tiền xử lý giá trị hàm logarit. Cách tiền xử lý như sau:

$$
\begin{cases}
\texttt{Logn}[1] \gets 0, \\
\texttt{Logn}\left[i\right] \gets \texttt{Logn}\left[\frac{i}{2}\right] + 1.
\end{cases}
$$

## Sparse Table duy trì các thông tin khác

Ngoài RMQ, còn có những «bài toán có tính chất đóng góp trùng lặp» khác. Ví dụ như «AND theo bit trên đoạn», «OR theo bit trên đoạn», «GCD trên đoạn», Sparse Table đều có thể giải quyết hiệu quả.

Cần lưu ý rằng đối với «GCD trên đoạn», độ phức tạp truy vấn của Sparse Table không tốt hơn Cây phân đoạn (gọi miền giá trị là $w$, độ phức tạp truy vấn của Sparse Table là $\Theta(\log w)$, còn Cây phân đoạn là $\Theta(\log n+\log w)$, và miền giá trị thường lớn hơn $n$), nhưng độ phức tạp tiền xử lý của Sparse Table cũng không tệ hơn Cây phân đoạn, trong khi độ phức tạp cài đặt của Sparse Table lại đơn giản hơn Cây phân đoạn rất nhiều.

Nếu phân tích kỹ, «bài toán có tính chất đóng góp trùng lặp» nhìn chung đều mang một thành phần nào đó tương tự RMQ. Ví dụ «AND theo bit trên đoạn» chính là lấy giá trị nhỏ nhất ở mỗi bit, còn «GCD trên đoạn» chính là lấy giá trị nhỏ nhất của số mũ của mỗi thừa số nguyên tố.

## Tổng kết

Sparse Table có thể duy trì tốt các thông tin trên đoạn có tính chất «đóng góp trùng lặp» (đồng thời phải thỏa mãn tính kết hợp), độ phức tạp thời gian thấp, lượng mã nguồn rất nhỏ so với các thuật toán khác. Tuy nhiên, thông tin mà Sparse Table có thể duy trì rất hạn chế, không dễ mở rộng, và không hỗ trợ thao tác cập nhật.

## Bài tập

-   [「SCOI2007」Lượng mưa](https://loj.ac/p/2279)

-   [\[USACO07JAN\] Đội hình cân bằng Balanced Lineup](https://www.luogu.com.cn/problem/P2880)

## Phụ lục: Phân tích độ phức tạp thời gian của Sparse Table khi tính GCD trên đoạn

Khi thuật toán chạy, có thể phải trải qua $\Theta(\log n)$ lần lặp. Mỗi lần lặp đều có thể gọi đệ quy hàm GCD; gọi miền giá trị là $w$, độ phức tạp thời gian của hàm GCD tối đa là $O(\log w)$, nên tổng độ phức tạp thời gian thoạt nhìn có vẻ là $O(n\log n\log w)$.

Tuy nhiên, trong quá trình tính GCD, mỗi lần đệ quy (ngoại trừ lần đệ quy cuối cùng) đều làm cho một số nào đó trong dãy giảm đi ít nhất một nửa, mà số lần một số trong dãy có thể giảm đi một nửa tối đa là $\log_2 (w^n)=\Theta(n\log w)$, do đó phần đệ quy của GCD chỉ chạy tối đa $O(n\log w)$ lần. Cộng thêm $\Theta(n\log n)$ của phần vòng lặp (cũng như tầng đệ quy cuối cùng), độ phức tạp thời gian cuối cùng sẽ là $O(n(\log w+\log n))$; vì có thể dựng được bộ test khiến độ phức tạp thời gian đạt $\Omega(n(\log w+\log n))$, nên độ phức tạp thời gian cuối cùng chính là $\Theta(n(\log w+\log n))$.

Còn độ phức tạp thời gian của phần truy vấn rất dễ phân tích: xét trường hợp tệ nhất, tức là mỗi truy vấn đều hỏi cặp số tệ nhất, độ phức tạp thời gian là $\Theta(\log w)$. Vì vậy, độ phức tạp thời gian của Sparse Table khi duy trì «GCD trên đoạn» là $\Theta(n(\log n+\log w))$ cho tiền xử lý và $\Theta(\log w)$ cho mỗi lần truy vấn.

Thao tác tương ứng của Cây phân đoạn là $\Theta(n\log w)$ cho tiền xử lý và $\Theta(\log n+\log w)$ cho mỗi lần truy vấn.

Đây chưa phải là một chứng minh toán học chặt chẽ; chứng minh chặt chẽ hơn được đính kèm bên dưới:

??? note "Chứng minh chặt chẽ hơn"
    Để hiểu đoạn này, bạn có thể cần kiến thức về «Phương pháp phân tích thế năng» trong [Độ phức tạp thời gian](../basic/complexity.md).
    
    Trước tiên phân tích độ phức tạp thời gian của phần tiền xử lý:
    
    Đặt «dãy số đang xét» là dãy số ở tầng vòng lặp hiện tại khi tiền xử lý Sparse Table. Ví dụ, dãy số ở tầng thứ $0$ chính là dãy số ban đầu, dãy số ở tầng thứ nhất là dãy số sau khi dãy ở tầng thứ $0$ trải qua một lần lặp, tức `st[1..n][1]`, ta ký hiệu nó là $A$.
    
    Hàm thế năng được định nghĩa là logarit cơ số $2$ của tích tất cả các số trong «dãy số đang xét». Tức là: $\Phi(A)=\log_2\left(\prod\limits_{i=1}^n A_i\right)$.
    
    Trong một lần lặp, thời gian tiêu tốn tương đương với tổng thời gian của vòng lặp và thời gian của GCD. Trong đó, thời gian GCD tiêu tốn có lúc dài lúc ngắn. Ngắn nhất có thể chỉ có hai hoặc thậm chí một lần đệ quy, còn dài nhất có thể có $O(\log w)$ lần đệ quy. Tuy nhiên, trong quá trình tính GCD, ngoại trừ tầng đầu tiên và tầng cuối cùng, mỗi lần đệ quy đều làm cho một kết quả nào đó trong «dãy số đang xét» giảm đi ít nhất một nửa. Tức là $\Phi(A)$ sẽ giảm đi ít nhất $1$, nên có thể dùng hàm thế năng để khấu hao thời gian sử dụng ở tầng đệ quy đó.
    
    Đồng thời, giá trị ban đầu của $\Phi(A)$ tối đa là $\log_2 (w^n)=\Theta(n\log w)$, và $\Phi(A)$ không tăng. Vì vậy, độ phức tạp thời gian phần tiền xử lý của Sparse Table là $O(n(\log w+\log n))$.
