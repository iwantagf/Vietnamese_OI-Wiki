Trang này sẽ giới thiệu về Timsort (Sắp xếp Tim), một thuật toán sắp xếp lai ghép và ổn định.

## Giới thiệu

Timsort được thiết kế vào năm 2002 bởi Tim Peters, một nhà phát triển lõi của Python, và được áp dụng trong ngôn ngữ Python. Thuật toán kết hợp ưu điểm của sắp xếp chèn và sắp xếp trộn, tận dụng tính có thứ tự sẵn có của tập dữ liệu để tối ưu hóa quá trình sắp xếp, đặc biệt phù hợp khi xử lý các tập dữ liệu chứa nhiều dãy con đã được sắp xếp một phần. CPython bắt đầu sử dụng Timsort từ phiên bản 2.3, sau đó từ phiên bản 3.11 đã thay thế chiến lược thứ tự trộn của nó bằng Powersort[^powersort]. Timsort cũng được ứng dụng rộng rãi trong các môi trường lập trình khác, chẳng hạn như Java SE 7 sử dụng nó để sắp xếp mảng các đối tượng không phải kiểu nguyên thủy.

Trang này giới thiệu Timsort truyền thống và lấy quy tắc trộn đã được sửa lỗi duy trì bất biến ngăn xếp trong CPython 3.6.5 làm chuẩn[^merge-policy].

## Các bước thực hiện

Ý tưởng cốt lõi của Timsort là nhận diện và tận dụng tính có thứ tự sẵn có của tập dữ liệu để nâng cao hiệu suất sắp xếp, gồm các bước chính sau:

1.  **Nhận diện Run**: Quét mảng cần sắp xếp để nhận diện các dãy con liên tiếp đã có thứ tự (gọi là Run);
2.  **Mở rộng Run**: Nếu độ dài của Run được nhận diện nhỏ hơn `MIN_RUN`, sử dụng sắp xếp chèn để mở rộng nó;
3.  **Trộn Run**: Timsort duy trì một ngăn xếp đặc biệt và áp dụng chiến lược trộn nhất định để hợp nhất các Run hiện có trong ngăn xếp thành các dãy có thứ tự lớn hơn.

### Nhận diện Run

Đầu tiên, Timsort sẽ quét mảng từ trái sang phải để nhận diện các dãy liên tiếp có thứ tự, những dãy có thứ tự này được gọi là Run:

-   **Run tăng dần**: Nếu phần tử sau lớn hơn hoặc bằng phần tử trước, tiếp tục mở rộng Run.
-   **Run giảm dần**: Nếu phần tử sau nhỏ hơn phần tử trước, tiếp tục mở rộng Run, sau đó đảo ngược Run đó thành tăng dần.

### Mở rộng Run

Để nâng cao hiệu suất sắp xếp cho dữ liệu kích thước nhỏ, Timsort đưa ra độ dài tối thiểu của một Run là `MIN_RUN`. Giá trị này thường được tính toán động dựa trên độ dài mảng cần sắp xếp, thông thường nằm trong khoảng từ $32$ đến $64$.

-   Nếu độ dài Run nhận diện được lớn hơn hoặc bằng `MIN_RUN`, không cần thao tác bổ sung mà đẩy thẳng Run vào ngăn xếp.
-   Nếu độ dài Run nhận diện được nhỏ hơn `MIN_RUN`, sử dụng sắp xếp chèn nhị phân để chèn các phần tử tiếp theo vào Run cho đến khi độ dài của Run đạt `MIN_RUN`, rồi đẩy nó vào ngăn xếp.

### Trộn Run

Timsort dùng **ngăn xếp** để quản lý quá trình trộn. Ngăn xếp lưu trữ các Run có thứ tự đã được nhận diện, thuật toán hợp nhất các Run này theo quy tắc nhất định nhằm duy trì tính cân bằng và tính ổn định của dãy.

#### Quy tắc trộn

Timsort là một thuật toán sắp xếp ổn định, tức là các phần tử có giá trị bằng nhau vẫn giữ nguyên thứ tự tương đối ban đầu sau khi sắp xếp. Để đảm bảo điều này, khi trộn, Timsort chỉ hợp nhất các Run liền kề, liên tiếp nhau chứ không trực tiếp hợp nhất các Run không liền kề. Bởi vì giữa các Run không liền kề có thể tồn tại các phần tử bằng nhau, việc hợp nhất trực tiếp rất dễ làm xáo trộn thứ tự tương đối của chúng.

Đồng thời, để kiểm soát tính cân bằng khi hợp nhất và số lượng Run chờ hợp nhất, Timsort yêu cầu mỗi nhóm ba Run liền kề nhau trong ngăn xếp đều phải thỏa mãn các bất biến sau. Ký hiệu ba Run theo hướng từ đỉnh ngăn xếp xuống đáy ngăn xếp lần lượt là X, Y và Z:

-   **Điều kiện một**: `len(Z) > len(Y) + len(X)`
-   **Điều kiện hai**: `len(Y) > len(X)`

Khi trong ngăn xếp chỉ có hai Run cũng yêu cầu `len(Y) > len(X)`. Sau mỗi lần đẩy một Run mới vào, `mergeCollapse` sẽ kiểm tra tối đa bốn Run ở đỉnh ngăn xếp, ký hiệu từ đỉnh ngăn xếp xuống dưới lần lượt là X, Y, Z, W, và quyết định có hợp nhất hay không theo thứ tự sau[^merge-policy]:

1.  Nếu `len(Z) <= len(Y) + len(X)` hoặc `len(W) <= len(Z) + len(Y)`, thì hợp nhất Y với Run ngắn hơn trong hai Run X, Z; khi X và Z có độ dài bằng nhau thì chọn X;
2.  Ngược lại, nếu `len(Y) <= len(X)`, thì hợp nhất Y với X;
3.  Ngược lại, dừng lượt hợp nhất này và tiếp tục nhận diện Run tiếp theo.

Chỉ kiểm tra các điều kiện mà mọi Run liên quan đều tồn tại; sau mỗi lần hợp nhất lại xác định lại X, Y, Z, W và lặp lại quá trình trên. Hình dưới đây minh họa sự thay đổi của ngăn xếp khi hợp nhất X và Y.

![Merge Rules](./images/tim-sort-1.svg)

???+ note "Tại sao cần kiểm tra Run thứ tư?"
    Nếu chỉ kiểm tra ba Run ở đỉnh ngăn xếp, sau khi hợp nhất có thể bỏ sót việc bất biến bị vi phạm ở sâu hơn trong ngăn xếp. Ví dụ, đẩy lần lượt các Run có độ dài $240,160,50,40,60$ (từ đáy lên đỉnh ngăn xếp), quy tắc cũ sẽ hợp nhất $50$ và $40$, thu được $240,160,90,60$. Lúc này đỉnh ngăn xếp thỏa mãn $160>90+60$ và $90>60$, nhưng ở sâu hơn lại có $240\le160+90$.
    
    Khiếm khuyết này sẽ làm mất hiệu lực của đảm bảo dung lượng ngăn xếp cố định được suy ra từ bất biến toàn ngăn xếp. CPython đã sửa điều kiện kiểm tra này vào năm 2015[^merge-fix].

#### Tối ưu hóa trộn

Để nâng cao hiệu suất và giảm chi phí không gian khi trộn các Run có độ dài khác nhau, trước khi trộn Timsort sẽ định vị chính xác phạm vi phần tử cần xử lý thông qua tìm kiếm nhị phân, chỉ trộn phần cần di chuyển, cụ thể như sau:

1.  **Xác định điểm chèn**: Sử dụng tìm kiếm nhị phân để tìm vị trí chèn của phần tử đầu tiên trong Run thứ hai vào Run thứ nhất, cũng như vị trí chèn của phần tử cuối cùng trong Run thứ nhất vào Run thứ hai. Nhờ vậy, có thể thu hẹp phạm vi cần trộn, chỉ xử lý các phần tử cần di chuyển;

2.  **Bộ đệm tạm thời**: Thuật toán hợp nhất tại chỗ truyền thống có hiệu suất quá thấp và đòi hỏi di chuyển một lượng lớn phần tử. Để giảm chi phí này, Timsort sử dụng một bộ đệm tạm thời, sao chép Run có độ dài nhỏ hơn vào bộ đệm, sau đó từng bước sao chép các phần tử từ bộ đệm trở lại mảng ban đầu.

Ví dụ, giả sử có hai Run A và B lần lượt là:

-   Run A:$[1, 2, 3, 6, 10]$
-   Run B:$[4, 5, 7, 9, 12, 14, 17]$

Thông qua tìm kiếm nhị phân, có thể xác định:

-   Phần tử $4$ cần được chèn vào vị trí thứ tư của Run A.
-   Phần tử $10$ cần được chèn vào vị trí thứ năm của Run B.

Do đó, $3$ phần tử đầu của Run A và $3$ phần tử cuối của Run B đã nằm đúng vị trí và không cần xử lý. Chỉ cần trộn $[6, 10]$ của Run A với $[4, 5, 7, 9]$ của Run B, quá trình trộn được minh họa như hình dưới đây:

![Timsort Merge](./images/tim-sort-2.apng)

#### Chế độ tăng tốc

Để nâng cao hơn nữa hiệu suất trộn, Timsort đưa ra **Chế độ tăng tốc (Galloping Mode)**. Khi trộn thông thường, thuật toán sẽ so sánh lần lượt từng phần tử của hai Run và đưa phần tử nhỏ hơn vào mảng kết quả. Tuy nhiên, nếu một bên Run có rất nhiều phần tử liên tiếp nhỏ hơn phần tử hiện tại của bên kia, việc so sánh từng phần tử một sẽ gây ra chi phí không cần thiết.

Để giải quyết vấn đề này, Timsort đặt ra một ngưỡng `Min_Gallop` (giá trị mặc định là $7$). Khi số lần thắng liên tiếp trong phép so sánh của các phần tử ở một bên Run đạt đến `Min_Gallop`, thuật toán sẽ chuyển sang chế độ tăng tốc để nhanh chóng định vị vị trí phần tử, với các bước cụ thể như sau:

1.  **Tìm kiếm theo lũy thừa**: Bắt đầu từ vị trí hiện tại, thuật toán tìm kiếm trong một bên Run với bước nhảy tăng theo lũy thừa $(1, 2, 4, 8, \dots)$ cho đến khi tìm được một khoảng sao cho phần tử mục tiêu nằm trong khoảng đó;
2.  **Tìm kiếm nhị phân**: Khi đã xác định được khoảng chứa phần tử mục tiêu, thuật toán sẽ sử dụng tìm kiếm nhị phân trong khoảng đó để định vị chính xác vị trí của phần tử mục tiêu.

Bằng cách này, Timsort có thể bỏ qua một lượng lớn phép so sánh không cần thiết, xử lý nhanh các phần tử liên tiếp nhỏ hơn (hoặc lớn hơn) ở một bên Run và di chuyển hàng loạt chúng vào kết quả hợp nhất.

Tuy nhiên, chế độ tăng tốc không phải lúc nào cũng hiệu quả hơn trong mọi trường hợp. Với một số phân bố dữ liệu nhất định, chế độ tăng tốc có thể dẫn đến số lần so sánh nhiều hơn. Vì vậy, Timsort áp dụng chiến lược điều chỉnh động:

-   **Điều chỉnh ngưỡng**: Duy trì một tham số `Min_Gallop` có thể thay đổi. Khi chế độ tăng tốc hoạt động tốt (tức là liên tiếp nhiều lần chọn phần tử từ cùng một Run), giảm `Min_Gallop` đi $1$ để khuyến khích tiếp tục sử dụng chế độ tăng tốc; khi chế độ tăng tốc kém hiệu quả (thường xuyên chuyển đổi qua lại giữa hai Run), tăng `Min_Gallop` lên $1$ để giảm tần suất sử dụng chế độ tăng tốc.

Thông qua việc điều chỉnh động giá trị `Min_Gallop`, thuật toán có thể đạt được sự cân bằng giữa chế độ trộn thông thường và chế độ tăng tốc tùy theo dữ liệu thực tế. Đối với dữ liệu có thứ tự một phần hoặc có thứ tự cao, chế độ tăng tốc có thể cải thiện đáng kể hiệu suất, đưa hiệu năng của Timsort tiệm cận $O(n)$; còn đối với dữ liệu ngẫu nhiên, thuật toán sẽ dần thiên về sử dụng trộn thông thường, qua đó đảm bảo độ phức tạp thời gian $O(n \log n)$.

## Độ phức tạp

Độ phức tạp thời gian của Timsort phụ thuộc vào tính có thứ tự của dữ liệu:

-   **Trường hợp tốt nhất**: $O(n)$
    -   Khi dữ liệu đã có thứ tự hoặc gần như có thứ tự, độ dài Run mà thuật toán nhận diện được tiến gần tới $n$, số lần trộn giảm đi và độ phức tạp tiệm cận $O(n)$.
-   **Trường hợp xấu nhất**: $O(n \log n)$
    -   Nếu có $r$ Run, cuối cùng sẽ cần $r-1$ lần hợp nhất hai đường; không thể viết số lần hợp nhất là $O(\log n)$.

Việc nhận diện Run tốn $O(n)$, mở rộng các Run ngắn với `MIN_RUN` bị chặn trên cũng tốn tổng cộng $O(n)$. Chi phí trộn là tổng độ dài của hai Run trong mỗi lần hợp nhất, tương đương với tổng số lần mỗi phần tử tham gia hợp nhất. Cận trên của tổng này phụ thuộc vào quy tắc hợp nhất cụ thể; đối với quy tắc hợp nhất của Python 3.6.5 TimSort được phân tích trong tài liệu[^complexity], phân tích khấu hao cho kết quả $O(n+n\log r)$, từ đó trường hợp xấu nhất là $O(n\log n)$.

Timsort cần thêm khoảng $O(n)$ không gian để lưu trữ ngăn xếp và bộ đệm tạm thời, do đó tổng độ phức tạp không gian là $O(n)$.

## Cài đặt

???+ note "Cài đặt mã giả"
    $$
    \begin{array}{ll}
    1 & \textit{nRemaining} \gets \text{độ dài mảng} \\
    2 & \textit{minRun} \gets \text{chọn giá trị MinRun phù hợp}(\textit{nRemaining}) \\
    3 & \textit{startIndex} \gets 0 \\
    4 & \textbf{while } \textit{nRemaining} > 0 \ \textbf{do} \\
    5 & \qquad \textit{runLength} \gets \text{nhận diện Run }(\textit{array}, \textit{startIndex}, \textit{nRemaining}) \\
    6 & \qquad \textbf{if } \textit{runLength} < \textit{minRun} \ \textbf{then} \\
    7 & \qquad \qquad \textit{extendLength} \gets \min(\textit{minRun}, \textit{nRemaining}) \\
    8 & \qquad \qquad \text{dùng sắp xếp chèn mở rộng đoạn } [\textit{startIndex}, \textit{startIndex} + \textit{extendLength} - 1]\\
    9 & \qquad \qquad \textit{runLength} \gets \textit{extendLength} \\
    10 & \qquad \textbf{end if} \\
    11 & \qquad \text{đẩy Run } (\textit{startIndex}, \textit{runLength}) \text{ vào ngăn xếp} \\
    12 & \qquad \textbf{gọi } \text{mergeCollapse(ngăn xếp)} \ \text{để kiểm tra và trộn các Run trong ngăn xếp} \\
    13 & \qquad \textit{startIndex} \gets \textit{startIndex} + \textit{runLength} \ \text{cập nhật vị trí bắt đầu} \\
    14 & \qquad \textit{nRemaining} \gets \textit{nRemaining} - \textit{runLength} \ \text{cập nhật độ dài còn lại} \\
    15 & \textbf{end while} \\
    16 & \textbf{gọi } \text{mergeForceCollapse(ngăn xếp)} \ \text{để thực hiện trộn lần cuối tất cả các Run trong ngăn xếp} \\
    \end{array}
    $$

## Tài liệu tham khảo và chú thích

1.  [Timsort](https://en.wikipedia.org/wiki/Timsort)
2.  [Ghi chú thiết kế của Tim Peters (CPython 3.6.5, điều kiện trộn lấy theo mã nguồn phiên bản tương ứng)](https://github.com/python/cpython/blob/v3.6.5/Objects/listsort.txt)
3.  [Cài đặt bằng Java](https://cs.android.com/android/platform/superproject/main/+/main:libcore/ojluni/src/main/java/java/util/TimSort.java)
4.  [Cài đặt bằng ngôn ngữ C (CPython 3.6.5)](https://github.com/python/cpython/blob/v3.6.5/Objects/listobject.c)

[^complexity]: [On the Worst-Case Complexity of TimSort](https://drops.dagstuhl.de/opus/volltexte/2018/9467/pdf/LIPIcs-ESA-2018-4.pdf).

[^powersort]: [CPython: Commit áp dụng chiến lược thứ tự trộn Powersort](https://github.com/python/cpython/commit/5cb4c672d855033592f0e05162f887def236c00a); [Mô tả chiến lược trộn của CPython 3.11](https://github.com/python/cpython/blob/v3.11.0/Objects/listsort.txt#L329-L347).

[^merge-policy]: [CPython 3.6.5: `merge_collapse`](https://github.com/python/cpython/blob/v3.6.5/Objects/listobject.c#L1816-L1849).

[^merge-fix]: [CPython Issue 23515: Bad logic in timsort's merge\_collapse](https://bugs.python.org/issue23515).
