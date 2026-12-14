Kiến thức tiên quyết: [Độ phức tạp thời gian](./complexity.md)

Trang này sẽ giới thiệu các kiến thức cơ bản về độ phức tạp khấu hao.

## Giới thiệu

Phân tích khấu hao (Amortized Analysis) là một kỹ thuật dùng để phân tích hiệu năng của thuật toán và cấu trúc dữ liệu động. Nó không chỉ quan tâm đến chi phí của một thao tác đơn lẻ, mà còn đánh giá chi phí trung bình của một chuỗi các thao tác, từ đó đưa ra đánh giá chính xác hơn về hiệu năng tổng thể. Phân tích khấu hao không liên quan đến xác suất, và chỉ có thể đảm bảo thời gian trung bình tiêu tốn cho mỗi thao tác đối với hiệu năng trong trường hợp xấu nhất, chứ không thể khẳng định hiệu năng trung bình của hệ thống. Trong trường hợp xấu nhất, phân tích khấu hao đảm bảo chi phí trung bình của toàn bộ các thao tác luôn nằm trong phạm vi hợp lý bằng cách phân bổ chi phí của các thao tác tốn kém sang các thao tác có chi phí thấp.

Phân tích khấu hao thường sử dụng ba phương pháp phân tích chính: phân tích gộp, phương pháp kế toán và phương pháp thế năng. Mỗi phương pháp có trọng tâm riêng và phù hợp với các kịch bản khác nhau, nhưng mục tiêu chung của chúng là tối ưu hóa hiệu năng tổng thể của cấu trúc dữ liệu trong trường hợp xấu nhất bằng cách cân bằng chi phí thao tác.

## Nội dung

Xét một mảng có thể mở rộng kích thước, chẳng hạn như `vector` trong C++, với dung lượng ban đầu là $m = 1$. Mỗi khi chèn một phần tử mới, nếu mảng đã đầy, cần phải nhân đôi kích thước mảng, sau đó sao chép các phần tử từ mảng cũ sang mảng mới, và cuối cùng chèn phần tử mới vào.

Tiếp theo, lấy thao tác chèn của mảng động làm ví dụ, chúng ta sẽ phân tích chi phí khấu hao của nó thông qua ba phương pháp: phân tích gộp, phương pháp kế toán và phương pháp thế năng.

### Phân tích gộp

Phân tích gộp (Aggregate Analysis) tính tổng chi phí của một chuỗi các thao tác và chia đều cho mỗi thao tác, từ đó thu được độ phức tạp thời gian khấu hao của mỗi thao tác.

Lấy mảng động làm ví dụ, trước tiên có thể xác định hai mức chi phí chính của thao tác chèn:

-   Nếu mảng chưa đầy, chi phí của thao tác chèn là $O(1)$.
-   Nếu mảng đã đầy, thao tác chèn cần mở rộng mảng, chi phí sao chép các phần tử sau khi mở rộng là $O(m)$, trong đó $m$ là kích thước hiện tại của mảng.

Do đó, để tính tổng chi phí của $n$ thao tác chèn, có thể tách thành hai phần để tính:

1.  **Chi phí của thao tác chèn**: Chi phí trực tiếp cho mỗi lần chèn một phần tử mới là thời gian hằng số $O(1)$, với $n$ thao tác, tổng chi phí là $O(n)$;
2.  **Chi phí mở rộng mảng**: Mỗi lần mở rộng liên quan đến việc sao chép các phần tử từ mảng cũ sang mảng mới. Các thao tác này xảy ra khi kích thước mảng là lũy thừa của $2$. Tổng số phần tử được sao chép khi mở rộng là tổng của tất cả các lũy thừa bậc hai nhỏ hơn hẳn $n$. Khi $n\ge1$, tổng chi phí sao chép là $\sum_{i=0}^{\lceil\log_2 n\rceil - 1}2^i=2^{\lceil\log_2 n\rceil}-1<2n$, tổng chi phí là $O(n)$.

Vì vậy, tổng chi phí chèn của mảng này là $O(n)$, khấu hao cho mỗi thao tác là $O(1)$. Ngay cả trong trường hợp xấu nhất, chi phí trung bình của mỗi thao tác chèn vẫn là thời gian hằng số.

### Phương pháp kế toán

Phương pháp kế toán (Accounting Method) gán trước một chi phí khấu hao cố định cho mỗi thao tác, đảm bảo tổng chi phí của tất cả các thao tác không vượt quá tổng chi phí đã được phân bổ trước này. Phương pháp kế toán tương tự như một cơ chế **trả trước chi phí**, trong đó các thao tác có chi phí thấp hơn sẽ tích lũy một phần chi phí để chi trả cho các thao tác có chi phí cao trong tương lai.

Lấy mảng động làm ví dụ, có thể gán một chi phí khấu hao cố định cho mỗi thao tác chèn để đảm bảo rằng khi cần mở rộng mảng thì đã dự trữ đủ chi phí.

1.  **Phân bổ chi phí**:
    -   Giả sử chi phí thực tế của mỗi thao tác chèn là $1$, chi phí khấu hao được đặt là $3$.
    -   Trong đó $1$ dùng cho thao tác chèn hiện tại, $2$ dùng cho thao tác mở rộng mảng có thể xảy ra trong tương lai.

2.  **Sử dụng chi phí**:
    -   Khi mảng đã đầy, cần mở rộng mảng, chi phí thực tế là $O(m)$, trong đó $m$ là kích thước hiện tại của mảng.
    -   Giả sử số lượng phần tử của mảng trước khi mở rộng là $n$, vì $n/2$ phần tử ở nửa sau của mảng ban đầu đã tích lũy trước tổng cộng $n$ đơn vị chi phí khấu hao khi được chèn vào, nên vừa đủ để chi trả cho chi phí của thao tác mở rộng mảng.

Dưới đây là một ví dụ cụ thể:

```text
Trạng thái ban đầu:
arr    = [1, 2, 3, 4]  // Mảng ban đầu
amount = [2, 2, 2, 2]  // Chi phí tích lũy trước của mỗi phần tử

// Đợt mở rộng thứ nhất: mảng đã đầy, cần mở rộng
arr    = [1, 2, 3, 4, null, null, null, null]  // Mảng sau khi mở rộng
amount = [2, 2, 0, 0, 0, 0, 0, 0]  // Chi phí của 3, 4 dùng để trả cho việc mở rộng

// Tiếp tục chèn phần tử mới cho đến khi đầy lại
arr    = [1, 2, 3, 4, 5, 6, 7, 8]  // Tiếp tục điền vào mảng
amount = [2, 2, 0, 0, 2, 2, 2, 2]  // Các phần tử mới chèn cũng tích lũy trước chi phí

// Đợt mở rộng thứ hai: mảng đầy lại, cần không gian lớn hơn
arr    = [1, 2, 3, 4, 5, 6, 7, 8, null, null, null, null, null, null, null, null]  // Mảng sau khi mở rộng
amount = [2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]  // Chi phí của 5, 6, 7, 8 dùng để trả cho việc mở rộng
```

Quá trình trên cho thấy chi phí khấu hao được tích lũy ở mỗi thao tác chèn đủ để chi trả cho các thao tác mở rộng mảng trong tương lai, qua đó đảm bảo chi phí khấu hao của mỗi thao tác được duy trì ở mức $O(1)$.

### Phương pháp thế năng

Phương pháp thế năng (Potential Method) định nghĩa một hàm thế năng (thường ký hiệu là $\Phi$) để đo lường **năng lượng tiềm ẩn** của cấu trúc dữ liệu, tức là nguồn tài nguyên dự trữ trong trạng thái của hệ thống có thể được dùng để chi trả cho các thao tác tốn kém trong tương lai. Sự thay đổi của thế năng được dùng để cân bằng tổng chi phí của chuỗi thao tác, từ đó đảm bảo chi phí khấu hao của toàn bộ thuật toán nằm trong phạm vi hợp lý.

#### Nguyên lý

Trước hết, định nghĩa **trạng thái** $S$ là trạng thái của cấu trúc dữ liệu tại một thời điểm nào đó; trạng thái này có thể bao gồm số lượng phần tử, dung lượng, con trỏ và các thông tin khác, trong đó định nghĩa trạng thái ban đầu là $S_0$, tức trạng thái khi chưa thực hiện bất kỳ thao tác nào.

Tiếp theo, định nghĩa hàm thế năng $\Phi(S)$ dùng để đo thế năng của trạng thái cấu trúc dữ liệu $S$. Giả sử trạng thái ban đầu là $S_0$, thì thế năng của mọi trạng thái có thể đạt tới $S$ đều phải thỏa mãn $\Phi(S) \geq \Phi(S_0)$[^clemson][^uci][^stanford]; một số tài liệu yêu cầu thêm $\Phi(S_0)=0$[^cornell], nhưng thực tế điều này là không cần thiết.

Đối với mỗi thao tác, chi phí khấu hao $\hat{c}$ của nó được định nghĩa là:

$$
\hat{c} = c + \Phi(S') - \Phi(S)
$$

Trong đó $c$ là chi phí thực tế của thao tác, $S$ và $S'$ lần lượt biểu thị trạng thái của cấu trúc dữ liệu trước và sau thao tác. Công thức này cho thấy chi phí khấu hao bằng chi phí thực tế cộng với sự thay đổi của thế năng. Nếu thao tác làm tăng thế năng (tức $\Phi(S') > \Phi(S)$), thì chi phí khấu hao tăng lên; nếu thao tác tiêu hao thế năng (tức $\Phi(S') < \Phi(S)$), thì chi phí khấu hao giảm xuống.

Chúng ta có thể dùng hàm thế năng để phân tích tổng chi phí của một chuỗi thao tác. Giả sử $S_1, S_2, \dots, S_m$ là chuỗi trạng thái được tạo ra sau $m$ thao tác bắt đầu từ trạng thái ban đầu $S_0$, $c_i$ là chi phí thực tế của thao tác thứ $i$, khi đó chi phí khấu hao $p_i$ của thao tác thứ $i$ là:

$$
p_i = c_i + \Phi(S_i) - \Phi(S_{i-1})
$$

Do đó, tổng chi phí thời gian của $m$ thao tác là:

$$
\sum_{i=1}^m c_i = \sum_{i=1}^m p_i + \Phi(S_0) - \Phi(S_m)
$$

Vì $\Phi(S) \geq \Phi(S_0)$, cận trên của tổng chi phí thời gian là:

$$
\sum_{i=1}^m p_i \geq \sum_{i=1}^m c_i
$$

Vì vậy, nếu $p_i = O(T(n))$, thì $O(T(n))$ là một cận trên của độ phức tạp khấu hao.

#### Ví dụ: Phân tích mở rộng mảng động

Lấy thao tác chèn của mảng động `vector` làm ví dụ, ký hiệu trạng thái ban đầu là $h_0$, định nghĩa hàm thế năng $\Phi(h)$ như sau:

$$
\Phi(h) = 2n - m
$$

Trong đó, $n$ là số lượng phần tử trong mảng, $m$ là dung lượng hiện tại của mảng. Sự thay đổi của hàm thế năng này phản ánh sự tăng giảm của chi phí dự trữ dùng để chi trả cho việc mở rộng mảng trong tương lai. Ở trạng thái ban đầu của mảng rỗng có dung lượng là $1$, $\Phi(h_0)=-1$; trong các trạng thái khác rỗng có thể đạt tới khi chỉ chèn và nhân đôi khi đầy, ta có $m\leq 2n$, do đó $\Phi(h)\geq 0>\Phi(h_0)$.

1.  **Thao tác chèn (không cần mở rộng)**:
    -   **Chi phí thao tác**: $O(1)$, vì chỉ cần chèn một phần tử.
    -   **Thay đổi thế năng**: Sau khi chèn, số lượng phần tử tăng thêm 1, thế năng tăng thêm $2$.
        -   $\Phi(h') - \Phi(h) = 2(n + 1) - m - (2n - m) = 2$.
    -   **Chi phí khấu hao**: $1 + 2 = 3$.

2.  **Thao tác chèn (kích hoạt mở rộng)**:
    -   Giả sử dung lượng hiện tại $m = n$, khi chèn một phần tử mới sẽ kích hoạt mở rộng, dung lượng mới trở thành $2n$.
    -   **Chi phí thao tác**: $O(n)$, vì cần sao chép toàn bộ phần tử sang mảng mới và chèn phần tử mới vào.
    -   **Thay đổi thế năng**: Sau khi mở rộng và chèn, sự thay đổi thế năng là $2-n$, chỉ giảm khi $n>2$.
        -   $\Phi(h') - \Phi(h) = 2(n + 1) - 2n - (2n - n) = 2 - n$.
    -   **Chi phí khấu hao**: $n + 1 + (2 - n) = 3$.

Qua phân tích trên có thể thấy, mặc dù chi phí thực tế của thao tác mở rộng khá cao, nhưng nhờ thiết kế của hàm thế năng, chi phí khấu hao tổng thể vẫn được duy trì ở mức hằng số $O(1)$.

## Ví dụ mở rộng: Các thao tác trên ngăn xếp

Các thao tác trên ngăn xếp là một trong những kịch bản ứng dụng kinh điển của phân tích khấu hao. Giả sử bắt đầu từ ngăn xếp rỗng, `pop` chỉ dùng cho ngăn xếp khác rỗng, ngăn xếp `S` hỗ trợ ba thao tác sau:

| Thao tác         | Mô tả                                  | Chi phí thực tế $c_i$       |
| ---------------- | -------------------------------------- | --------------------------- |
| `S.push(x)`      | Đẩy phần tử $x$ vào ngăn xếp           | $1$                         |
| `S.pop()`        | Lấy phần tử ở đỉnh ngăn xếp ra         | $1$                         |
| `S.multi-pop(k)` | Lấy tối đa $k$ phần tử ở đỉnh ngăn xếp | $O(\min(\lvert S\rvert,k))$ |

Chúng ta sẽ dùng ba phương pháp phân tích gộp, phương pháp kế toán và phương pháp thế năng để phân tích chi phí khấu hao của các thao tác ngăn xếp này.

### Phương pháp phân tích gộp

Phân tích gộp sẽ tính tổng chi phí của tất cả các thao tác và chia đều cho mỗi thao tác, từ đó thu được chi phí khấu hao.

1.  Đối với $n_{\text{push}}$ lần thao tác `push(x)`, chi phí mỗi lần là $O(1)$, do đó tổng chi phí là $O(n_{\text{push}})$;
2.  Đối với $n_{\text{pop}}$ lần thao tác `pop()`, chi phí mỗi lần là $O(1)$, tổng chi phí là $O(n_{\text{pop}})$;
3.  Đối với $n_{\text{multi-pop}}$ lần thao tác `multi-pop(k)`, mặc dù chi phí thực tế mỗi lần là $O(\min(\lvert S \rvert, k))$, nhưng số lượng phần tử được lấy ra bởi các thao tác này không thể vượt quá số lượng phần tử đã được `push(x)` trước đó, do đó tổng chi phí vẫn bị ràng buộc bởi $n_{\text{push}}$.

Tổng số lần thao tác là $n=n_{\text{push}}+n_{\text{pop}}+n_{\text{multi-pop}}$, và $n_{\text{push}}\le n$. Mỗi phần tử được đẩy vào và lấy ra khỏi ngăn xếp tối đa một lần, nên tổng chi phí tính theo phần tử là $O(n_{\text{push}})=O(n)$; ngay cả khi tính thêm chi phí kiểm tra hằng số cho mỗi lần gọi, tổng chi phí vẫn là $O(n)$, khấu hao là $O(1)$.

### Phương pháp kế toán

Phương pháp kế toán dự trữ một phần chi phí cho mỗi thao tác `push(x)` để chi trả cho các thao tác `pop()` hoặc `multi-pop(k)` có thể xảy ra trong tương lai.

1.  **`S.push(x)`**: Giả sử chi phí khấu hao của mỗi thao tác `push(x)` là $2$, trong đó $1$ đơn vị dùng cho thao tác hiện tại, $1$ đơn vị còn lại được lưu trữ làm chi phí dự phòng để chi trả cho thao tác `pop()` hoặc `multi-pop(k)` trong tương lai;
2.  **`S.pop()`**: Chi phí thực tế là $1$, nhưng vì thao tác `push(x)` trước đó đã tích lũy sẵn cho nó $1$ đơn vị chi phí, nên chi phí khấu hao là $0$;
3.  **`S.multi-pop(k)`**: Chi phí thực tế của mỗi phần tử được lấy ra là $1$, có thể được chi trả bằng chi phí đã tích lũy trước đó từ thao tác `push(x)` của phần tử đó, do đó chi phí khấu hao là $0$.

Qua phân tích trên, chi phí tích lũy trước từ thao tác đẩy vào đủ để chi trả cho thao tác lấy phần tử đó ra trong tương lai, do đó chi phí khấu hao của mỗi thao tác là $O(1)$.

### Phương pháp thế năng

Phương pháp thế năng định nghĩa một hàm thế năng để đo lường trạng thái của ngăn xếp và sử dụng sự thay đổi của thế năng để cân bằng chi phí thao tác.

1.  **Hàm thế năng**: Đặt $\Phi(h)$ là số lượng phần tử trong ngăn xếp, tức là $\Phi(h) = \lvert S \rvert$. Mỗi phần tử đóng góp $1$ đơn vị thế năng;
2.  **`S.push(x)`**: Mỗi thao tác `push(x)` làm tăng số lượng phần tử trong ngăn xếp, thế năng tăng thêm $1$, do đó chi phí khấu hao là $1 + 1 = 2$;
3.  **`S.pop()`**: Mỗi thao tác `pop()` làm giảm số lượng phần tử trong ngăn xếp, thế năng giảm đi $1$, do đó chi phí khấu hao là $1 - 1 = 0$;
4.  **`S.multi-pop(k)`**: Đặt $t=\min(\lvert S\rvert,k)$, `multi-pop(k)` thực tế lấy ra $t$ phần tử, thế năng giảm đi $t$, chi phí khấu hao tính theo phần tử là $t-t=0$; nếu tính cả chi phí gọi hàm thì là $O(1)$.

Thông qua thiết kế hàm thế năng trên, chi phí khấu hao của thao tác `push(x)` là $2$, còn chi phí khấu hao của các thao tác `pop()` và `multi-pop(k)` đều là $0$. Do đó, chi phí khấu hao của tất cả các thao tác ngăn xếp đều là $O(1)$.

## Tài liệu tham khảo và chú thích

-   [Amortized Analysis - Wikipedia](https://en.wikipedia.org/wiki/Amortized_analysis)

[^clemson]: [Clemson University - Amortized Analysis + Splay Trees](https://people.computing.clemson.edu/~srimani/8380_F22/Course_Materials_Web/5_F22_Amortized%20Analysis%2BSplay%20Trees.pdf#page=8)

[^uci]: [UC Irvine - Amortized Analysis](https://ics.uci.edu/~goodrich/teach/cs263/notes/02-Amortized.pdf#page=5)

[^stanford]: [Stanford CS166 - Amortized Analysis](https://web.stanford.edu/class/archive/cs/cs166/cs166.1206/lectures/07/Small07.pdf#page=69)

[^cornell]: [Cornell CS 3110 - Lecture 20: Amortized Analysis](https://www.cs.cornell.edu/courses/cs3110/2011sp/Lectures/lec20-amortized/amortized.htm)
