author: Link-cute, Xeonacid, ouuan, Alphnia, Lyccrius

## Giới thiệu

Trước khi học về hàng đợi đơn điệu (Monotonic Queue), hãy cùng xem một bài tập ví dụ.

???+ note "Bài tập ví dụ"
    [Sliding Window](http://poj.org/problem?id=2823)
    
    Đề bài yêu cầu cho một mảng độ dài $n$, hãy viết chương trình in ra giá trị lớn nhất và giá trị nhỏ nhất của mỗi $k$ số liên tiếp.

Ý tưởng vét cạn rất đơn giản: với mỗi đoạn dãy $i \sim i+k-1$, ta so sánh lần lượt để tìm giá trị lớn nhất (và giá trị nhỏ nhất), độ phức tạp thời gian là khoảng $O(n \times k)$.

Rõ ràng ở đây có rất nhiều phép tính lặp lại; ngoại trừ $k-1$ số ở đầu và $k-1$ số ở cuối, mỗi số đều phải thực hiện $k$ lần so sánh. Trong khi đó, $100\%$ dữ liệu của bài toán có $n \le 1000000$, nên khi $k$ hơi lớn một chút, thuật toán chắc chắn sẽ bị TLE.

Lúc này, thứ chúng ta sử dụng chính là hàng đợi đơn điệu.

## Định nghĩa

Đúng như tên gọi, trọng tâm của hàng đợi đơn điệu chia làm hai phần: "đơn điệu" và "hàng đợi".

"Đơn điệu" chỉ "quy luật" của các phần tử —— tăng dần (hoặc giảm dần).

"Hàng đợi" chỉ việc các phần tử chỉ có thể được thao tác từ đầu hàng đợi và cuối hàng đợi.

Ps. "Hàng đợi" trong hàng đợi đơn điệu có một số điểm khác biệt nhất định so với hàng đợi thông thường, điều này sẽ được đề cập sau.

## Phân tích bài tập ví dụ

### Giải thích

Với khái niệm "hàng đợi đơn điệu" ở trên, ta rất dễ nghĩ đến việc dùng hàng đợi đơn điệu để tối ưu.

Bài toán yêu cầu tìm giá trị lớn nhất (nhỏ nhất) trong mỗi $k$ số liên tiếp. Rõ ràng, khi một số bước vào phạm vi cần "tìm kiếm" giá trị lớn nhất, nếu số này lớn hơn các số đứng trước nó (vào hàng đợi trước), thì hiển nhiên các số đứng trước đó sẽ ra khỏi hàng đợi trước số này và không bao giờ có thể là giá trị lớn nhất nữa.

Nói cách khác —— khi thỏa mãn điều kiện trên, ta có thể "loại bỏ" (pop) các số đứng trước, rồi mới thực sự đẩy (push) số này vào cuối hàng đợi.

Điều này tương đương với việc duy trì một hàng đợi giảm dần, phù hợp với định nghĩa của hàng đợi đơn điệu và làm giảm số lần so sánh lặp lại. Không chỉ vậy, do hàng đợi được duy trì nằm trong phạm vi truy vấn và có tính giảm dần, phần tử ở đầu hàng đợi chắc chắn là giá trị lớn nhất trong vùng truy vấn đó, vì vậy khi in kết quả ta chỉ cần in ra phần tử đầu hàng đợi.

Rất dễ thấy rằng trong thuật toán như vậy, mỗi số chỉ cần vào hàng đợi và ra khỏi hàng đợi một lần, do đó độ phức tạp thời gian giảm xuống còn $O(n)$.

Ngoài ra, vì độ dài đoạn truy vấn là cố định, giá trị nằm ngoài khoảng truy vấn dù có lớn đến đâu cũng không được phép in ra, nên ta còn cần mảng site để ghi lại vị trí trong mảng gốc của phần tử thứ $i$ trong hàng đợi, nhằm loại bỏ các phần tử đầu hàng đợi đã vượt quá giới hạn.

### Quá trình

Ví dụ, khi chúng ta xây dựng một hàng đợi đơn điệu tăng dần, quá trình sẽ như sau:

Dãy ban đầu là:

```text
1 3 -1 -3 5 3 6 7
```

Vì chúng ta luôn phải duy trì hàng đợi để đảm bảo tính chất **tăng dần** của nó, nên các bước sau sẽ diễn ra: (giả sử $k = 3$)

| Thao tác                                                                | Trạng thái hàng đợi |
| ----------------------------------------------------------------------- | ------------------- |
| 1 vào hàng đợi                                                          | `{1}`               |
| 3 lớn hơn 1, 3 vào hàng đợi                                             | `{1 3}`             |
| -1 nhỏ hơn mọi phần tử trong hàng đợi, nên làm rỗng hàng đợi rồi -1 vào | `{-1}`              |
| -3 nhỏ hơn mọi phần tử trong hàng đợi, nên làm rỗng hàng đợi rồi -3 vào | `{-3}`              |
| 5 lớn hơn -3, vào thẳng hàng đợi                                        | `{-3 5}`            |
| 3 nhỏ hơn 5, 5 ra khỏi hàng đợi, 3 vào hàng đợi                         | `{-3 3}`            |
| -3 đã nằm ngoài cửa sổ, nên -3 ra khỏi hàng đợi; 6 lớn hơn 3, 6 vào     | `{3 6}`             |
| 7 lớn hơn 6, 7 vào hàng đợi                                             | `{3 6 7}`           |

???+ note "Mã nguồn tham khảo cho bài tập ví dụ"
    ```cpp
    --8<-- "docs/ds/code/monotonic-queue/monotonic-queue_1.cpp"
    ```

Ps. Một điểm khác biệt lớn giữa "hàng đợi" ở đây và hàng đợi thông thường là nó cho phép thao tác từ cuối hàng đợi; trong STL có cấu trúc dữ liệu tương tự là deque.

???+ note "Bài tập ví dụ 2 [Luogu P2698 Flowerpot S](https://www.luogu.com.cn/problem/P2698)"
    Cho tọa độ của $N$ giọt nước, trong đó $y$ biểu thị độ cao của giọt nước, $x$ biểu thị vị trí nó rơi xuống trục $x$. Mỗi giọt nước rơi với tốc độ 1 đơn vị độ dài mỗi giây. Bạn cần đặt chậu hoa tại một vị trí nào đó trên trục $x$, sao cho hiệu thời gian từ lúc giọt nước đầu tiên được chậu hứng cho đến lúc giọt nước cuối cùng được chậu hứng đạt ít nhất là $D$.
    Ta quy ước rằng chỉ cần giọt nước rơi xuống trục $x$ trùng với mép của chậu hoa thì vẫn được tính là đã hứng được. Cho tọa độ của $N$ giọt nước và giá trị $D$, hãy tính độ rộng nhỏ nhất $W$ của chậu hoa. $1\leq N \leq 100000 , 1 \leq D \leq 1000000, 0 \leq x,y\leq 10^6$

Sau khi sắp xếp tất cả các giọt nước theo tọa độ $x$, yêu cầu bài toán có thể được chuyển thành: tìm một đoạn có hiệu tọa độ $x$ nhỏ nhất sao cho hiệu giữa giá trị lớn nhất và giá trị nhỏ nhất của tọa độ $y$ trong đoạn đó đạt ít nhất là $D$. Bài toán này và bài tập ví dụ trước đều liên quan đến giá trị lớn nhất và nhỏ nhất trên đoạn, nhưng kích thước đoạn trong bài này không cố định, và bản thân kích thước đoạn chính là đáp án cần tìm.

Chúng ta vẫn có thể sử dụng hai hàng đợi đơn điệu — một tăng dần và một giảm dần — để duy trì giá trị lớn nhất và giá trị nhỏ nhất trong đoạn $[L,R]$ khi $R$ liên tục dịch chuyển sang phải. Tuy nhiên lúc này ta nhận thấy rằng, nếu $L$ cố định, thì giá trị lớn nhất trong $[L,R]$ chỉ có thể ngày càng lớn hơn, còn giá trị nhỏ nhất chỉ có thể ngày càng nhỏ hơn. Vì vậy, đặt $f(R) = \max[L,R]-\min[L,R]$, thì $f(R)$ là một hàm tăng theo $R$, suy ra $f(R)\geq D \implies f(r)\geq D,R\lt r \leq N$. Điều này cho thấy với mỗi $L$ cố định, vị trí $R$ đầu tiên về phía bên phải thỏa mãn điều kiện chính là đáp án tối ưu.

Do đó, quá trình giải là cố định $L$ trước, di chuyển $R$ từ trước ra sau, dùng hai hàng đợi đơn điệu để duy trì cực trị của $[L,R]$. Khi tìm được $R$ đầu tiên thỏa mãn điều kiện, ta cập nhật đáp án và cũng dịch chuyển $L$ sang phải. Khi $L$ dịch chuyển sang phải, cả hai hàng đợi đơn điệu đều cần kịp thời loại bỏ phần tử đầu hàng đợi. Như vậy, cho đến khi $R$ di chuyển đến cuối, mỗi phần tử vẫn chỉ vào và ra khỏi hàng đợi một lần, đảm bảo độ phức tạp thời gian $O(n)$.

???+ note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/ds/code/monotonic-queue/monotonic-queue_2.cpp"
    ```
