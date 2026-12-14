author: DanJoshua, opsiff, yzy-1, yingqi-z20

## Định nghĩa

Do đã bỏ định nghĩa về **nguồn và đích (source-sink)**, ta cần định nghĩa lại **lát cắt (cut)**.

(Thực ra định nghĩa về lát cắt trong phần luồng trên mạng không khớp với Wikipedia, chỉ là do thông thường các lát cắt hay gặp đều là “bài toán lát cắt cực tiểu có nguồn và đích”, nên khái niệm này dần trở thành quy ước mặc định.)

### Lát cắt

Tập hợp các cạnh mà khi loại bỏ toàn bộ chúng sẽ làm cho đồ thị luồng trên mạng không còn liên thông (tức là tách thành hai đồ thị con) được gọi là một lát cắt của đồ thị.

Tức là: trong đồ thị vô hướng $G = (V, E)$, giả sử $C$ là tập hợp một số cung trong đồ thị $G$; nếu việc xóa toàn bộ các cung trong $C$ khỏi $G$ làm cho đồ thị $G$ không còn là đồ thị liên thông, thì $C$ được gọi là một lát cắt của đồ thị $G$.

### Bài toán lát cắt cực tiểu có nguồn và đích

Giống với định nghĩa trong [Lát cắt cực tiểu](./flow/min-cut.md).

### Bài toán lát cắt cực tiểu không có nguồn và đích

Là lát cắt có tổng trọng số các cung chứa trong nó nhỏ nhất. Còn được gọi là lát cắt cực tiểu toàn cục (global minimum cut).

Hiển nhiên, độ phức tạp nếu chạy trực tiếp luồng trên mạng là không khả thi.

***

## Thuật toán Stoer–Wagner

### Giới thiệu

Thuật toán Stoer–Wagner được *Mechthild Stoer* và *Frank Wagner* đề xuất vào năm 1995, là một thuật toán sử dụng **đệ quy** để giải quyết bài toán lát cắt cực tiểu toàn cục trên **đồ thị vô hướng có trọng số dương**.

### Tính chất

Độ phức tạp của thuật toán là $O(|V||E| + |V|^{2}\log|V|)$, nhìn chung có thể xấp xỉ thành $O(|V|^3)$.

Việc cài đặt thuật toán dựa trên sự thật cơ bản sau: giả sử có hai đỉnh bất kỳ $S, T$ trong đồ thị $G$. Khi đó, với một lát cắt $C$ bất kỳ của đồ thị $G$, hoặc $S, T$ nằm trong cùng một thành phần liên thông, hoặc $C$ là một lát cắt ${S-T}$.

### Quy trình

1.  Chọn hai đỉnh $s, t$ bất kỳ trong đồ thị $G$, coi hai đỉnh này là nguồn và đích để tìm lát cắt cực tiểu $s-t$ của đồ thị $G$ (được định nghĩa là *cut of phase*), rồi cập nhật đáp án hiện tại.
2.  “Gộp” hai đỉnh $s, t$; nếu $|V|$ trong đồ thị $G$ lớn hơn $1$, quay lại bước 1.
3.  Xuất ra giá trị nhỏ nhất trong tất cả các *cut of phase*.

Gộp hai đỉnh $s, t$: xóa cạnh nối $(s, t)$ giữa $s$ và $t$; với mọi đỉnh $k$ bất kỳ trong $G \setminus \{s, t\}$, xóa cạnh $(t, k)$ và cộng trọng số cạnh $d(t, k)$ của nó vào $d(s, k)$.

Giải thích: nếu $s, t$ nằm trong cùng một thành phần liên thông, với một đỉnh $k$ trong $G \setminus \{s, t\}$, giả sử $(k, s) \in C_{\min}$, thì $(k, t) \in C_{\min}$ cũng nhất định phải đúng; nếu không, vì $s, t$ liên thông và $k, t$ liên thông, suy ra $s, k$ nằm trong cùng một thành phần liên thông, khi đó $C = C_{\min} \setminus \{(t, k)\}$ sẽ tối ưu hơn $C_{\min}$. Ngược lại cũng đúng. Vì vậy có thể xem $s, t$ như cùng một đỉnh.

Bước 1 xét trường hợp $s,t$ không nằm trong cùng một thành phần liên thông, bước 2 xét trường hợp còn lại. Do mỗi lần thực hiện bước 2 đều làm $|V|$ giảm đi $1$, thuật toán sẽ kết thúc sau $|V| - 1$ lần thực hiện.

### Cách tìm lát cắt cực tiểu S-T

(Hiển nhiên không phải bằng luồng trên mạng.)

Giả sử sau một số lần gộp, đồ thị hiện tại là $G'=(V', E')$, ta thực hiện bước 1.

Ta xây dựng một tập hợp $A$, ban đầu đặt $A = \varnothing$.

Mỗi lần ta chọn trong tất cả các đỉnh thuộc $V'$ đỉnh thỏa mãn $i \notin A$ và có hàm trọng số $w(A, i)$ lớn nhất để thêm vào tập $A$, cho đến khi $|A| = |V'|$.

Trong đó hàm trọng số được định nghĩa là:

$w(A, i) = \sum_{j \in A} d(i, j)$

(nếu $(i, j) \notin E'$ thì $d(i, j) = 0$).

Dễ thấy thứ tự tất cả các đỉnh được thêm vào $A$ là cố định. Gọi $\operatorname{ord}(i)$ là đỉnh thứ $i$ được thêm vào $A$, đặt $t = \operatorname{ord}(|V'|)$, $s = \operatorname{ord}(|V'|-1)$; $\operatorname{pos}(v)$ biểu thị kích thước $|A|$ sau khi $v$ được thêm vào $A$, tức là thứ tự $v$ được thêm vào.

Khi đó, lát cắt cực tiểu từ $s$ đến $t$ chính là $w(A, t)$ tại thời điểm $t$ được thêm vào $A$.

### Chứng minh

Định nghĩa một đỉnh $v$ được kích hoạt (active) khi và chỉ khi tại thời điểm $v$ được thêm vào $A$, đỉnh cuối cùng $u$ trong $A$ lúc đó được thêm vào tập hợp sớm hơn $v$, và trong đồ thị $G'' = (V', E'\setminus C)$, $u$ và $v$ không nằm trong cùng một thành phần liên thông.

![Stoer-Wagner1](./images/stoer-wagner-1.svg)

Như hình vẽ, vùng màu xanh dương và vùng màu vàng là hai thành phần liên thông khác nhau, các số trong dấu ngoặc vuông là thứ tự thêm vào $A$. Các đỉnh màu xám là đỉnh được kích hoạt, còn các đỉnh màu trắng là đỉnh không được kích hoạt.

Định nghĩa $A_v = \{u \mid \operatorname{pos}(u) < \operatorname{pos}(v)\}$, tức là tập các đỉnh được thêm vào $A$ trước hẳn $v$; gọi $E_v$ là tập cạnh của đồ thị con cảm sinh từ $E'$ (trên tập đỉnh $A_v \cup\{v\}$). (Chú ý có bao gồm đỉnh $v$.)

Định nghĩa lát cắt cảm sinh $C_v$ là $C \cap E_v$, với $w(C_v) = \sum_{(i,j) \in C_v} d(i, j)$.

???+ note "Lemma 1"
    Với mọi đỉnh $v$ được kích hoạt, $w(A_v, v) \le w(C_v)$.
    
    Chứng minh: sử dụng quy nạp toán học.
    
    Với đỉnh đầu tiên được kích hoạt $v_0$, theo định nghĩa ta có $w(A_{v_0}, v_0) = w(C_{v_0})$.
    
    Với hai đỉnh được kích hoạt sau đó là $u, v$, giả sử $\operatorname{pos}(v) < \operatorname{pos}(u)$, khi đó ta có:
    
    $w(A_u, u) = w(A_v, u) + w(A_u - A_v, u)$
    
    Lại có:
    
    $w(A_v, u) \le w(A_v, v)$ và $w(A_v, v) \le w(C_v)$, kết hợp lại thu được:
    
    $w(A_u, u) \le w(C_v) + w(A_u - A_v, u)$
    
    Vì $w(A_u - A_v, u)$ có đóng góp vào $w(C_u)$ nhưng không đóng góp vào $w(C_v)$, trong trường hợp mọi cạnh đều có trọng số dương, có thể suy ra:
    
    $w(A_u,u) \le w(C_u)$
    
    Theo nguyên lý quy nạp, điều phải chứng minh đúng.

Do $\operatorname{pos}(s) = \operatorname{pos}(t)-1$, và $s, t$ không nằm trong cùng một thành phần liên thông, nên $t$ sẽ được kích hoạt; từ đó suy ra $w(A_t, t) \le w(C_t) = w(C)$.

??? note "[P5632 【Bản mẫu】Thuật toán Stoer–Wagner](https://www.luogu.com.cn/problem/P5632)"
    ```cpp
    --8<-- "docs/graph/code/stoer-wagner/stoer-wagner_1.cpp"
    ```

***

### Phân tích độ phức tạp và tối ưu hóa

Độ phức tạp của thao tác *contract* là $O(|E| + |V|\log|V|)$.

Thực hiện tổng cộng $O(|V|)$ lần *contract*, tổng độ phức tạp là $O(|E||V| + |V|^2\log|V|)$.

Theo kinh nghiệm từ [Đường đi ngắn nhất](./shortest-path.md), nút thắt cổ chai của thuật toán nằm ở việc tìm đỉnh có trọng số lớn nhất.

Trong một lần *contract*, cần tìm đỉnh của heap $|V|$ lần và tăng trọng số $|E|$ lần.

Fibonacci Heap có thể đảm nhận việc tìm đỉnh của heap trong $O(\log|V|)$ và tăng trọng số trong $O(1)$, giúp độ phức tạp lý thuyết đạt $O(|E| + |V|\log|V|)$; tuy nhiên do hằng số của Fibonacci Heap quá lớn và lượng code dài, giá trị ứng dụng thực tế tương đối thấp.

(Trong thử nghiệm thực tế, kể cả khi bật O2 vẫn phải phụ thuộc vào dao động của hệ thống chấm mới có thể vượt qua.)
