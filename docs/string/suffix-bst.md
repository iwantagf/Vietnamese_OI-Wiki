## Định nghĩa

Thứ tự lớn nhỏ giữa các hậu tố được định nghĩa theo thứ tự từ điển. Cây cân bằng hậu tố (Suffix BST) là một cây cân bằng duy trì thứ tự của các hậu tố này, tức là cây cân bằng hậu tố của string $T$ là tập hợp có thứ tự của tất cả các hậu tố của $T$. Một nút trên cây cân bằng hậu tố tương ứng với một hậu tố của string ban đầu.

Đặc biệt, phép duyệt theo thứ tự giữa (in-order traversal) của cây cân bằng hậu tố chính là Suffix Array.

## Quá trình xây dựng

Để xây dựng cây cân bằng hậu tố cho string $T$ có độ dài $n$, ta xét việc thêm các hậu tố của nó vào cây cân bằng hậu tố theo thứ tự ngược lại.

Gọi tập hợp được duy trì bởi cây cân bằng hậu tố là $X$, hậu tố hiện tại vừa thêm là $S$, khi đó việc thêm hậu tố tiếp theo chính là thêm $\texttt{c}S$ vào $X$ (cũng có thể hiểu là string được cây cân bằng hậu tố duy trì là $S$, ở bước tiếp theo thêm một ký tự $\texttt{c}$ vào trước $S$). Thao tác này chính là chèn một nút vào cây cân bằng.

Ở đây sử dụng cây cân bằng có chiều cao kỳ vọng là $O(\log n)$, ví dụ như Scapegoat Tree hoặc Treap, v.v.

### Cách 1

Khi chèn, so sánh trực tiếp (vét cạn) quan hệ lớn nhỏ giữa hai hậu tố để quyết định sẽ thêm vào cây con nào. Như vậy, mỗi lần chèn so sánh tối đa $O(\log n)$ lần, độ phức tạp thời gian của mỗi lần so sánh tối đa là $O(n)$, tổng cộng là $O(n\log n)$.

Tổng cộng sẽ chèn $n$ lần, nên độ phức tạp thời gian của cách làm này có cận trên là $O(n^2 \log n)$.

### Cách 2

Nhận thấy điểm khác biệt giữa $\texttt{c}S$ và $S$ chỉ nằm ở ký tự $\texttt{c}$, và $S$ đã thuộc $X$ rồi, ta có thể tận dụng điều này để tối ưu thao tác chèn.

Giả sử hiện tại cần so sánh kích thước giữa hai string $\texttt{c}S$ và $A$, với $A, S \in X$. Mỗi lần so sánh, trước tiên so sánh ký tự đầu tiên của hai string. Nếu ký tự đầu khác nhau, quan hệ lớn nhỏ giữa hai string đã được xác định; nếu ký tự đầu bằng nhau, ta chỉ cần xét quan hệ lớn nhỏ của hai string sau khi bỏ đi ký tự đầu tiên. Mà cả hai string sau khi bỏ ký tự đầu đều đã thuộc $X$, lúc này có thể nhờ thao tác tìm thứ hạng (rank) trong $O(\log n)$ của cây cân bằng để hoàn thành phần so sánh tiếp theo. Như vậy, mỗi thao tác chèn tốn tối đa $O(\log^2 n)$.

Tổng cộng sẽ chèn $n$ lần, nên độ phức tạp thời gian của cách làm này có cận trên là $O(n \log^2 n)$.

### Cách 3

Dựa theo Cách 2, nếu có thể xác định quan hệ lớn nhỏ giữa hai nút trong cây cân bằng trong $O(1)$, thì ta có thể hoàn thành việc xây dựng cây cân bằng hậu tố trong thời gian $O(n \log n)$.

Gọi $val_i$ biểu thị giá trị của nút $i$. Nếu khi dựng cây cân bằng, mỗi nút duy trì thêm một nhãn $tag_i$ sao cho $tag_i > tag_j \iff val_i > val_j$, thì ta có thể dựa vào giá trị của $tag_i$ để xác định quan hệ lớn nhỏ giữa hai nút trong cây cân bằng trong $O(1)$.

Ta có thể cho mỗi nút trong cây cân bằng tương ứng với một khoảng số thực, cho nút gốc tương ứng với $(0, 1)$. Đối với nút $i$, gọi khoảng số thực tương ứng của nó là $(l, r)$, khi đó $tag_i = \frac{l + r}{2}$, cây con trái của nó tương ứng với khoảng số thực $(l, tag_i)$, cây con phải tương ứng với khoảng số thực $(tag_i, r)$. Dễ dàng chứng minh $tag_i$ thỏa mãn yêu cầu trên.

Do sử dụng cây cân bằng có chiều cao kỳ vọng là $O(\log n)$, độ chính xác được đảm bảo ở một mức độ nhất định. Khi cài đặt thực tế cũng có thể dùng một khoảng lớn hơn để làm, ví dụ cho gốc tương ứng với $(0, 10^{18})$.

### Cách 4

Thực ra có thể xây dựng Suffix Array trước, sau đó dựa vào Suffix Array để xây dựng cây cân bằng hậu tố. Nút thắt độ phức tạp của cách làm này nằm ở độ phức tạp xây dựng Suffix Array hoặc độ phức tạp chèn $n$ phần tử cùng lúc của cây cân bằng được sử dụng.

## Thao tác xóa

Giả sử hậu tố vừa thêm hiện tại là $\texttt{c}S$, hậu tố được thêm ngay trước đó là $S$. Cây cân bằng hậu tố còn hỗ trợ thao tác xóa hậu tố $\texttt{c}S$ (cũng có thể hiểu là string được cây cân bằng hậu tố duy trì là $\texttt{c}S$, xóa bỏ ký tự $\texttt{c}$ ở đầu).

Tương tự thao tác chèn, nhờ thao tác xóa nút của cây cân bằng có thể hoàn thành việc xóa $\texttt{c}S$.

## Ưu điểm của cây cân bằng hậu tố

-   Ý tưởng của cây cân bằng hậu tố khá rõ ràng, dễ hiểu hơn so với các cấu trúc hậu tố như SAM, chỉ cần biết viết cây cân bằng là viết được.
-   Độ phức tạp của cây cân bằng hậu tố không phụ thuộc vào kích thước bảng chữ cái.
-   Cây cân bằng hậu tố hỗ trợ xóa một ký tự ở đầu string.
-   Nếu sử dụng cây cân bằng hỗ trợ tính persistent, thì cây cân bằng hậu tố cũng có thể hỗ trợ truy cập các phiên bản cũ.

## Bài tập ví dụ

### [P3809 \[Mẫu\] Sắp xếp hậu tố](https://www.luogu.com.cn/problem/P3809)

Bài tập mẫu về Suffix Array, sau khi dựng xong cây cân bằng hậu tố, duyệt theo thứ tự giữa sẽ thu được Suffix Array.

??? note "Code tham khảo phiên bản SGT"
    ```cpp
    --8<-- "docs/string/code/suffix-bst/suffix-bst_1.cpp"
    ```

### [P6164 \[Mẫu\] Cây cân bằng hậu tố](https://www.luogu.com.cn/problem/P6164)

???+ note "Đề bài"
    Cho string ban đầu $s$ và $q$ thao tác:
    
    1.  Chèn một số ký tự vào sau string hiện tại.
    2.  Xóa một số ký tự ở sau string hiện tại.
    3.  Hỏi string $t$ xuất hiện bao nhiêu lần dưới dạng substring liên tiếp trong string hiện tại?
    
    Đề bài **bắt buộc trực tuyến**, độ dài thay đổi cũng như độ dài ban đầu của string $\le 8 \times 10^5$, $q \le 10^5$, tổng độ dài các truy vấn $\le 3 \times 10^6$.

Đối với thao tác 1 và thao tác 2, do cây cân bằng hậu tố thuận tiện cho việc duy trì chèn đầu và xóa đầu, ta có thể chuyển việc chèn cuối và xóa cuối thành chèn đầu và xóa đầu. Ở đây nếu duy trì cây cân bằng hậu tố của string đảo ngược của $s$, thay vì cây cân bằng hậu tố của $s$, thì có thể hoàn thành phép chuyển đổi trên. Thao tác thêm và xóa của cây cân bằng đều là $O(\log n)$, nên độ phức tạp thời gian để thêm hoặc xóa một ký tự là $O(\log n)$. Gọi tổng số ký tự được thêm và xóa là $N$, khi đó tổng độ phức tạp thời gian của phần này là $O(N \log n)$.

Đối với thao tác 3, số lần xuất hiện của $t$ bằng số lượng hậu tố nhận $t$ làm tiền tố, mà số lượng hậu tố nhận $t$ làm tiền tố bằng thứ hạng của phần tử kế tiếp (successor) trừ đi thứ hạng của phần tử đứng trước (predecessor) của nó. Thêm một ký tự cực đại vào sau $t$ có thể tạo ra một phần tử kế tiếp của $t$. Giảm ký tự cuối cùng của $t$ đi 1 có thể tạo ra một phần tử đứng trước của $t$.

Bây giờ cần truy vấn thứ hạng của một string $t$ trong cây cân bằng hậu tố, do không thể đảm bảo $t$ từng xuất hiện trong cây cân bằng hậu tố, nên mỗi lần chỉ có thể so sánh trực tiếp kích thước hai string. Độ phức tạp thời gian của mỗi lần so sánh là $O(|t|)$, mỗi lần truy vấn so sánh tối đa $O(\log n)$ lần, nên độ phức tạp của mỗi lần truy vấn là $O(|t|\log n)$. Gọi tổng độ dài của tất cả các string truy vấn là $L$, khi đó tổng độ phức tạp thời gian của phần này là $O(L \log n)$.

??? note "Code tham khảo phiên bản SGT"
    ```cpp
    --8<-- "docs/string/code/suffix-bst/suffix-bst_2.cpp"
    ```

## Tài liệu tham khảo

-   Trần Lập Kiệt -《Ứng dụng của cây cân bằng trọng lượng và cây cân bằng hậu tố trong kỳ thi Tin học Olympic》(重量平衡树和后缀平衡树在信息学奥赛中的应用)
