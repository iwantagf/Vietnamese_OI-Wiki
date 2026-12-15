???+ warning "Lưu ý"
    Nội dung được giới thiệu trong trang này không phải là [**Sắp xếp đếm (Counting sort)**](./counting-sort.md).

Trang này sẽ giới thiệu ngắn gọn về sắp xếp cơ số (Radix sort).

## Định nghĩa

Sắp xếp cơ số (Radix sort) là một thuật toán sắp xếp không dựa trên phép so sánh, ban đầu được sử dụng để giải quyết bài toán sắp xếp thẻ. Sắp xếp cơ số tách các phần tử cần sắp xếp thành $k$ khóa, lần lượt sắp xếp từng khóa một để hoàn thành việc sắp xếp toàn bộ các phần tử.

Nếu so sánh theo thứ tự từ khóa thứ $1$ đến khóa thứ $k$, thì thuật toán sắp xếp cơ số này được gọi là sắp xếp cơ số MSD (Most Significant Digit first);

Nếu so sánh theo thứ tự từ khóa thứ $k$ đến khóa thứ $1$, thì thuật toán sắp xếp cơ số này được gọi là sắp xếp cơ số LSD (Least Significant Digit first).

## So sánh các phần tử có $k$ khóa

Dưới đây ký hiệu $a_i$ là khóa thứ $i$ của phần tử $a$.

Giả sử phần tử có $k$ khóa, đối với hai phần tử $a$ và $b$, phương pháp so sánh mặc định là:

-   So sánh khóa thứ $1$ của hai phần tử là $a_1$ và $b_1$, nếu $a_1 < b_1$ thì $a < b$, nếu $a_1 > b_1$ thì $a > b$, nếu $a_1 = b_1$ thì chuyển sang bước tiếp theo.
-   So sánh khóa thứ $2$ của hai phần tử là $a_2$ và $b_2$, nếu $a_2 < b_2$ thì $a < b$, nếu $a_2 > b_2$ thì $a > b$, nếu $a_2 = b_2$ thì chuyển sang bước tiếp theo.
-   ……
-   So sánh khóa thứ $k$ của hai phần tử là $a_k$ và $b_k$, nếu $a_k < b_k$ thì $a < b$, nếu $a_k > b_k$ thì $a > b$, nếu $a_k = b_k$ thì $a = b$.

Ví dụ:

-   Nếu so sánh các số tự nhiên, căn lề các số tự nhiên theo hàng đơn vị rồi điền thêm chữ số $0$ ở các hàng cao hơn, thì chữ số thứ $i$ tính từ trái sang phải của một số có thể đóng vai trò là khóa thứ $i$.
-   Nếu so sánh các string theo thứ tự từ điển, thì ký tự thứ $i$ tính từ trái sang phải của một string có thể đóng vai trò là khóa thứ $i$.
-   Phương pháp so sánh mặc định của `std::pair` và `std::tuple` có sẵn trong C++ giống hệt như mô tả ở trên.

## Sắp xếp cơ số MSD

Dựa trên phương pháp so sánh các phần tử có $k$ khóa, ta có thể nghĩ đến việc: trước tiên so sánh khóa thứ $1$ của tất cả các phần tử để xác định quan hệ lớn nhỏ đại khái giữa các phần tử; sau đó đối với **các phần tử có cùng khóa thứ $1$**, lại tiếp tục so sánh khóa thứ $2$ của chúng…… cứ thế tiếp tục.

Vì việc so sánh được thực hiện theo thứ tự từ khóa thứ $1$ đến khóa thứ $k$, thuật toán sắp xếp rút ra từ ý tưởng trên được gọi là sắp xếp cơ số MSD (Most Significant Digit first).

### Quy trình thuật toán

Tách các phần tử cần sắp xếp thành $k$ khóa, trước tiên sắp xếp ổn định theo khóa thứ $1$, sau đó đối với mỗi nhóm **các phần tử có cùng khóa** lại sắp xếp ổn định theo khóa thứ $2$ (thực hiện đệ quy)…… cuối cùng đối với mỗi nhóm **các phần tử có cùng khóa** lại sắp xếp ổn định theo khóa thứ $k$.

Thông thường sắp xếp cơ số mặc định là ổn định, do đó sắp xếp cơ số MSD cũng chỉ xem xét sử dụng **thuật toán ổn định** (thường dùng sắp xếp đếm) để hoàn thành việc sắp xếp các khóa ở tầng trong.

Tính đúng đắn có thể tham khảo mục so sánh các phần tử có $k$ khóa ở trên.

### Mã tham khảo

#### Sắp xếp số tự nhiên

Dưới đây là sắp xếp cơ số MSD dạng đệ quy, xử lý tối đa `MAXN` số nguyên trong đoạn $[0,2^{32}-1]$. Giá trị ban đầu `digit=10`; khi thay đổi cơ số, cần sửa đồng bộ `RADIX` và `powRADIX`.

??? example "Mã tham khảo"
    ```cpp
    --8<-- "docs/basic/code/radix-sort/radix-sort_1.cpp:core"
    ```

#### Sắp xếp string { #sắp-xếp-xâu-ký-tự }

Dưới đây là sắp xếp cơ số MSD dạng đệ quy, sắp xếp các `std::string` chỉ chứa chữ cái tiếng Anh viết thường theo thứ tự từ điển:

??? example "Mã tham khảo"
    ```cpp
    --8<-- "docs/basic/code/radix-sort/radix-sort_2.cpp:core"
    ```

Do phép so sánh hai string rất dễ chạm tới độ phức tạp tuyến tính $O(n)$, nên trong bài toán sắp xếp string, sắp xếp cơ số MSD vượt trội hơn đa số các thuật toán sắp xếp dựa trên so sánh cả về độ phức tạp thời gian lẫn thời gian chạy thực tế.

### Mối quan hệ với sắp xếp theo thùng (Bucket sort)

Kiến thức tiên quyết: [Sắp xếp theo thùng](./bucket-sort.md)

Sắp xếp theo thùng cần các thuật toán sắp xếp khác để hoàn thành việc sắp xếp các phần tử bên trong mỗi thùng. Nhưng trên thực tế, hoàn toàn có thể tiếp tục thực hiện sắp xếp theo thùng đối với từng thùng cho đến khi số lượng phần tử trong thùng $\le 1$ ở một bước nào đó.

Do đó, một cách hiểu khác về sắp xếp cơ số MSD là: sắp xếp theo thùng được cài đặt bằng chính sắp xếp theo thùng.

Cũng từ đó, có thể đề xuất một phương pháp tối ưu hằng số thời gian cho sắp xếp cơ số MSD: nếu tại một bước nào đó số lượng phần tử của thùng $\le B$ ($B$ là hằng số tự chọn), thì thực hiện trực tiếp sắp xếp chèn (Insertion sort) rồi trả về, giúp giảm số lần gọi đệ quy.

## Sắp xếp cơ số LSD

Sắp xếp cơ số MSD so sánh theo thứ tự từ khóa thứ $1$ đến khóa thứ $k$, vì vậy cần nhờ đến đệ quy hoặc lặp để cài đặt, hằng số thời gian vẫn khá lớn, hơn nữa khi so sánh số tự nhiên vẫn có phần bất tiện.

Đảo ngược thao tác đệ quy lại, so sánh lần lượt từ khóa thứ $k$ đến khóa thứ $1$, ta sẽ thu được sắp xếp cơ số LSD (Least Significant Digit first) không cần đệ quy.

### Quy trình thuật toán

Tách mỗi phần tử cần sắp xếp thành $k$ khóa. Trước tiên sắp xếp ổn định **tất cả phần tử** theo khóa thứ $k$, tiếp theo sắp xếp ổn định **tất cả phần tử** theo khóa thứ $k-1$, rồi sắp xếp ổn định **tất cả phần tử** theo khóa thứ $k-2$…… cuối cùng sắp xếp ổn định **tất cả phần tử** theo khóa thứ $1$, thế là hoàn thành việc sắp xếp ổn định cho toàn bộ dãy.

![Một ví dụ về toàn bộ quy trình sắp xếp cơ số LSD](images/radix-sort-1.svg)

Sắp xếp cơ số LSD cũng cần dựa vào một **thuật toán ổn định** để hoàn thành việc sắp xếp theo khóa ở tầng trong. Tương tự, thường sử dụng sắp xếp đếm để thực hiện.

Tính đúng đắn của sắp xếp cơ số LSD có thể tham khảo [lời giải bài tập 8.3-3 trong *Introduction to Algorithms* (ấn bản thứ 3)](https://walkccc.github.io/CLRS/Chap08/8.3/#83-3) hoặc tham khảo phần giải thích dưới đây:

### Tính đúng đắn

Hãy xem lại phương pháp so sánh các phần tử có $k$ khóa:

-   Nếu muốn chỉ thông qua $a_1$ và $b_1$ để so sánh độ lớn của hai phần tử $a$ và $b$, thì cần biết trước kết luận thu được từ việc so sánh $a_2$ và $b_2$, nhằm xử lý trường hợp $a_1 = b_1$.
-   Mà để chỉ thông qua $a_2$ và $b_2$ so sánh được hai phần tử $a$ và $b$, thì cần biết trước kết luận thu được từ việc so sánh $a_3$ và $b_3$, nhằm xử lý trường hợp $a_2 = b_2$.
-   ……
-   Mà để chỉ thông qua $a_{k-1}$ và $b_{k-1}$ so sánh được hai phần tử $a$ và $b$, thì cần biết trước kết luận thu được từ việc so sánh $a_k$ và $b_k$, nhằm xử lý trường hợp $a_{k-1} = b_{k-1}$.
-   $a_k$ và $b_k$ có thể so sánh trực tiếp.

Bây giờ, đảo ngược thứ tự lại:

-   $a_k$ và $b_k$ có thể so sánh trực tiếp.
-   Sau khi biết được kết luận từ việc so sánh $a_k$ và $b_k$, ta có thể thu được kết luận của việc so sánh $a_{k-1}$ và $b_{k-1}$.
-   ……
-   Sau khi biết được kết luận từ việc so sánh $a_2$ và $b_2$, ta có thể thu được kết luận của việc so sánh $a_1$ và $b_1$.
-   Và sau khi biết được kết luận từ việc so sánh $a_1$ và $b_1$, cuối cùng ta thu được kết luận của việc so sánh $a$ và $b$.

Trong quá trình này, vừa so sánh từng khóa vừa sắp xếp lại thứ tự các phần tử, ta sẽ thu được sắp xếp cơ số LSD.

### Mã giả

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{An array } A \text{ consisting of }n\text{ elements, where each element has }k\text{ keys.}\\
2 & \textbf{Output. } \text{Array }A\text{ will be sorted in nondecreasing order stably.} \\
3 & \textbf{Method. }  \\
4 & \textbf{for }i\gets k\textbf{ down to }1\\
5 & \qquad\text{sort }A\text{ into nondecreasing order by the }i\text{-th key stably}
\end{array}
$$

### Mã tham khảo

Dưới đây là cài đặt sắp xếp các phần tử có $k$ khóa bằng sắp xếp cơ số LSD.

??? example "Mã tham khảo"
    ```cpp
    --8<-- "docs/basic/code/radix-sort/radix-sort_lsd.cpp:core"
    ```

Trên thực tế không nhất thiết phải duyệt ngược từ cuối về đầu mới là sắp xếp ổn định, chỉ cần thực hiện thao tác tương đương với `std::exclusive_scan` trên mảng `cnt` là được.

???+ note "Bài tập ví dụ [Luogu P1177 【Mẫu】Sắp xếp](https://www.luogu.com.cn/problem/P1177)"
    Cho $n$ số nguyên dương, in ra theo thứ tự tăng dần.
    
    ```cpp
    --8<-- "docs/basic/code/radix-sort/radix-sort_3.cpp"
    ```

## Tính chất

### Tính ổn định

Nếu thuật toán sắp xếp khóa ở tầng trong là ổn định, thì cả sắp xếp cơ số MSD và sắp xếp cơ số LSD đều là các thuật toán sắp xếp ổn định.

### Độ phức tạp thời gian

Thông thường, sắp xếp cơ số nhanh hơn các thuật toán sắp xếp dựa trên so sánh (chẳng hạn như sắp xếp nhanh - Quick sort). Tuy nhiên do cần thêm bộ nhớ phụ, nên khi bộ nhớ khan hiếm, các thuật toán tại chỗ (in-place, chẳng hạn như sắp xếp nhanh) có thể là lựa chọn tốt hơn.[^ref1]

Các cận thời gian dưới đây giả sử việc trích xuất một khóa đơn lẻ và di chuyển một phần tử (hoặc chỉ số của nó) đều tốn thời gian $O(1)$. Nói chung, nếu miền giá trị của mỗi khóa đều không lớn, ta có thể dùng [Sắp xếp đếm](./counting-sort.md) làm thuật toán sắp xếp tầng trong; độ phức tạp thời gian của LSD và MSD lần lượt là

$$
O\left(kn+\sum_{i=1}^k w_i\right),\qquad O\left(kn+\sum_{i=1}^k b_iw_i\right),
$$

trong đó $b_i$ là số thùng thực sự thực hiện sắp xếp đếm ở tầng thứ $i$, $w_i$ là kích thước miền giá trị của khóa thứ $i$. Nếu miền giá trị của khóa rất lớn, ta có thể trực tiếp dùng sắp xếp dựa trên so sánh $O(nk\log n)$ mà không cần dùng đến sắp xếp cơ số.

### Độ phức tạp không gian

Dưới đây thảo luận về không gian phụ trợ ngoài dữ liệu đầu vào, giả sử mỗi phần tử hoặc chỉ số của nó chiếm không gian $O(1)$. Khi sử dụng sắp xếp đếm, LSD có thể tái sử dụng mảng tạm có độ dài $n$ và mảng đếm, nên không gian phụ trợ là $O(n+\max_i w_i)$. MSD đệ quy nếu tái sử dụng mảng tạm nhưng giữ lại ranh giới các thùng ở mỗi tầng đệ quy, thì không gian phụ trợ là $O(n+\sum_{i=1}^k w_i)$. Khi kích thước miền giá trị của từng vị trí là cố định, cả hai lần lượt rút gọn thành $O(n)$ và $O(n+k)$. Ở đây $k$ là số lượng khóa.

## Tài liệu tham khảo và chú thích

[^ref1]: Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest, and Clifford Stein.*Introduction to Algorithms*(3rd ed.). MIT Press and McGraw-Hill, 2009. ISBN 978-0-262-03384-8. "8.3 Radix sort", pp. 199.
