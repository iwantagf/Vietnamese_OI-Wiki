Trang này sẽ giới thiệu ngắn gọn về khái niệm, cài đặt và ứng dụng của đồ thị Euler.

## Định nghĩa

Trong bài viết này, chúng ta chỉ xét đồ thị hữu hạn.

Trong lý thuyết đồ thị, **đường đi Euler (Eulerian path)** là đường đi qua mỗi cạnh của đồ thị đúng một lần, còn **chu trình Euler (Eulerian circuit)** là chu trình đi qua mỗi cạnh của đồ thị đúng một lần.
Nếu một đồ thị tồn tại chu trình Euler thì đồ thị đó được gọi là **đồ thị Euler (Eulerian graph)**; nếu một đồ thị không tồn tại chu trình Euler nhưng tồn tại đường đi Euler thì đồ thị đó được gọi là **đồ thị nửa Euler (semi-Eulerian graph)**.

??? warning "Warning"
    Mặc dù định nghĩa ở đây dùng từ "đường đi" (path), nhưng nói một cách chặt chẽ thì khái niệm được sử dụng ở đây phải là "vết" (trail). Đường đi Euler và chu trình Euler chỉ được phép sử dụng mỗi cạnh đúng một lần, nhưng không giới hạn số lần đi qua các đỉnh.

## Tính chất

Dưới đây chúng ta giả sử đồ thị $G$ đang xét không tồn tại đỉnh cô lập. Giả sử này không làm mất tính tổng quát, vì đối với đồ thị $G$ có chứa đỉnh cô lập, các tính chất dưới đây vẫn đúng với đồ thị $G'$ thu được sau khi xóa các đỉnh cô lập khỏi $G$.

Đối với đồ thị liên thông $G$, ba tính chất sau đây là tương đương lẫn nhau:

1.  $G$ là đồ thị Euler;
2.  Bậc của tất cả các đỉnh trong $G$ đều là số chẵn (đối với đồ thị có hướng, bậc vào bằng bậc ra ở mỗi đỉnh);
3.  $G$ có thể phân tách thành hợp của một số chu trình không chung cạnh.

Dưới đây ta chứng minh tính tương đương.

Nếu một đồ thị $G$ là đồ thị Euler, thì bậc của tất cả các đỉnh trong $G$ đều là số chẵn: xét việc bắt đầu từ một đỉnh bất kỳ và đi một vòng dọc theo chu trình Euler, khi đó bậc của mỗi đỉnh $v$ bằng số lần rời khỏi đỉnh $v$ cộng với số lần đi đến đỉnh $v$. Lại do quỹ đạo di chuyển là một chu trình, nên đối với mỗi đỉnh $v$, số lần rời khỏi đỉnh đó bằng số lần đi đến đỉnh đó. Điều này có nghĩa là bậc của mỗi đỉnh đều có dạng $2k$, tức là số chẵn.
Đặc biệt, đối với đồ thị có hướng, theo cùng quá trình chứng minh tương tự, bậc vào của mỗi đỉnh bằng bậc ra.

Nếu tất cả các đỉnh trong đồ thị $G$ đều có bậc chẵn (hoặc bậc vào bằng bậc ra), thì nó có thể phân tách thành hợp rời rạc của một số chu trình không chung cạnh: xét việc bắt đầu từ một đỉnh $u$ bất kỳ, chọn một cạnh đi ra $(u, v)$ bất kỳ, đi tới đỉnh kề $v$ tương ứng và xóa cạnh $(u, v)$, cho đến khi quay trở lại đỉnh xuất phát ban đầu $u$. Có thể chứng minh quá trình này chắc chắn sẽ quay về $u$: mỗi khi đi tới một đỉnh mới $v \neq u$, theo tính chất trước, bậc còn lại của đỉnh này là số lẻ, nghĩa là chắc chắn tồn tại một cạnh đi ra, nên quá trình này sẽ không dừng lại tại đỉnh $v$. (Nói cách khác, quá trình này sẽ và chỉ dừng lại khi quay về đỉnh $u$.) Lại do số cạnh trong đồ thị $G$ là hữu hạn, quá trình này chắc chắn sẽ dừng sau một số bước hữu hạn, nên cuối cùng tất yếu quay về được $u$ và thu được một chu trình. Lưu ý rằng trong chứng minh trên chúng ta chỉ sử dụng tính chất bậc của các đỉnh đều chẵn, và sau khi tìm và xóa một chu trình thì phần đồ thị còn lại vẫn thỏa mãn tính chất đó, nên ta có thể lặp lại quá trình này liên tục cho đến khi đồ thị còn lại là đồ thị rỗng, từ đó tách $G$ thành các chu trình không chung cạnh.
Hơn nữa, mỗi chu trình đều có thể tách tại các đỉnh được đi qua nhiều lần thành hợp rời rạc của các chu trình đơn (vòng đơn), do đó các chu trình trong tính chất trên cũng có thể thay bằng chu trình đơn.

Nếu một đồ thị liên thông $G$ có thể phân tách thành hợp rời rạc của một số chu trình không chung cạnh, thì $G$ là đồ thị Euler: đối với một tập hợp các chu trình không chung cạnh, mỗi lần chọn ra hai chu trình có đỉnh chung và hợp nhất chúng thành một chu trình, lặp lại quá trình này cho đến khi không còn hai chu trình nào có đỉnh chung.
Có thể chứng minh khi quá trình này kết thúc thì chỉ còn lại duy nhất một chu trình. Với hai chu trình không chung cạnh bất kỳ $P_1, P_2$, nếu $P_1$ và $P_2$ có đỉnh chung thì có thể hợp nhất trực tiếp tại đỉnh chung đó; ngược lại, lấy tùy ý điểm $v_1$ trên $P_1$ và điểm $v_2$ trên $P_2$, theo tính liên thông của $G$, tồn tại đường đi $e_1, e_2, \ldots, e_k$ nối $v_1$ và $v_2$, trong đó mỗi cạnh $e_i$ đều thuộc một chu trình $C_i$, và $P_1$ với $C_1$, $C_i$ với $C_{i+1}$, $C_k$ với $P_2$ đều có đỉnh chung (hoặc $C_i = C_{i+1}$, trường hợp này không ảnh hưởng đến chứng minh). Trong trường hợp này, $P_1$ và $P_2$ có thể hợp nhất thông qua $C_1, \ldots, C_k$. Nói cách khác, hai chu trình bất kỳ đều có thể hợp nhất, chu trình cuối cùng còn lại tất yếu là duy nhất, và tập cạnh tạo nên chu trình đó là hợp của tất cả các chu trình không chung cạnh tức $E(G)$, chu trình này là chu trình Euler trên $G$, và $G$ là đồ thị Euler.

Các tính chất trên đồng thời cũng tạo thành điều kiện nhận biết đồ thị Euler. Nói cụ thể hơn, một đồ thị là đồ thị Euler khi và chỉ khi các đỉnh có bậc khác 0 liên thông (mạnh) với nhau, và bậc của các đỉnh đều là số chẵn (hoặc bậc vào bằng bậc ra).

Đối với đồ thị nửa Euler, tính chất của nó tương tự đồ thị Euler: một đồ thị nửa Euler có đúng hai đỉnh bậc lẻ, và hai đỉnh này chính là hai đầu mút của đường đi Euler. Bằng cách nối hai đỉnh này lại với nhau, ta có thể chuyển đồ thị nửa Euler thành đồ thị Euler. Bằng cách xóa một cạnh bất kỳ trong đồ thị Euler, ta thu được một đồ thị nửa Euler.
Từ đó có thể suy ra tiêu chuẩn nhận biết đồ thị nửa Euler: một đồ thị là đồ thị nửa Euler khi và chỉ khi các đỉnh có bậc khác 0 liên thông (yếu) với nhau, và có đúng hai đỉnh bậc lẻ. Đối với đồ thị có hướng, điều kiện thứ hai là tồn tại đúng hai đỉnh $u, v$ thỏa mãn $\deg^+(u) - \deg^-(u) = 1, \deg^+(v) - \deg^-(v) = -1$, và các đỉnh còn lại có bậc vào bằng bậc ra.

## Xây dựng chu trình Euler / đường đi Euler

Ở đây chúng ta giới thiệu thuật toán Hierholzer phổ biến nhất; tư tưởng cốt lõi của thuật toán là sử dụng điểm thứ ba trong các tính chất của đồ thị Euler ở trên, tức là đồ thị Euler có thể phân tách thành hợp của một số chu trình không chung cạnh.
Có thể nhận thấy, trong phần chứng minh ở trên thực chất đã đề cập đến thao tác hoàn chỉnh và khả thi để hợp nhất các chu trình không chung cạnh thành chu trình Euler, và khi sử dụng cấu trúc dữ liệu phù hợp để lưu trữ (như dùng cấu trúc dạng danh sách liên kết để lưu chu trình) thì việc cài đặt không hề khó.

Quy trình cụ thể của thuật toán là trước tiên tìm một chu trình trong đồ thị làm chu trình hiện tại, mỗi lần chọn một đỉnh trên chu trình hiện tại có bậc còn lại khác 0, xuất phát từ đỉnh đó tìm một chu trình đơn mới, và hợp nhất chu trình đơn này vào chu trình hiện tại, lặp lại quá trình này cho đến khi mọi đỉnh trong chu trình hiện tại đều không còn bậc dư, khi đó chu trình hiện tại chính là chu trình Euler.

Thuật toán này cũng áp dụng được cho đồ thị có hướng. Đối với đồ thị nửa Euler, có thể tìm một đường đi nối hai đỉnh bậc lẻ trong đồ thị làm đường đi hiện tại, mỗi lần chọn một đỉnh có bậc khác 0 để tìm chu trình đơn và hợp nhất nó vào đường đi hiện tại, cuối cùng thu được đường đi Euler.

### Cài đặt

Mã giả của thuật toán Hierholzer như sau:

$$
\begin{array}{ll}
1 &  \textbf{Input. } \text{The edges of the graph } e , \text{ where each element in } e \text{ is } (u, v) \\
2 &  \textbf{Output. } \text{The vertices of the Euler Road of the input graph}.\\
3 &  \textbf{Method. } \\
4 &  \textbf{Function } \text{Hierholzer } (v) \\
5 &  \qquad circle \gets \text{Find a Circle in } e \text{ beginning with } v \\
6 &  \qquad \textbf{if } circle=\varnothing \\
7 &  \qquad\qquad \textbf{return } v \\
8 &  \qquad e \gets e-circle \\
9 &  \qquad \textbf{for} \text{ each } v \in circle \\
10&  \qquad\qquad v \gets \text{Hierholzer}(v) \\
11&  \qquad \textbf{return } circle \\
12&  \textbf{Endfunction}\\
13&  \textbf{return } \text{Hierholzer}(\text{any vertex})
\end{array}
$$

### Phân tích độ phức tạp thời gian

Độ phức tạp thời gian của thuật toán Hierholzer là $O(|E| + |V|)$.

Lưu ý rằng trong phân tích tính đúng đắn ở trên, quá trình tìm chu trình đơn trên đồ thị Euler hoặc đồ thị nửa Euler (hoặc đường đi ban đầu của đồ thị nửa Euler) là **không cần quay lui**, chỉ cần đi dọc theo các cạnh còn lại thì chắc chắn sẽ tìm thấy chu trình hoặc đường đi cần tìm, và **mỗi cạnh chỉ được thăm đúng một lần**.
Để tận dụng tính chất này, khi cài đặt nên dùng cấu trúc tương tự danh sách liên kết để lưu các cạnh trong đồ thị, như danh sách kề hoặc forward star (chain forward star), để có thể xóa ngay mỗi cạnh sau khi thăm. Nếu lưu bằng ma trận kề thông thường, mỗi lần tìm cạnh tốn $O(|V|)$, tổng độ phức tạp sẽ là $O(|V||E|)$.

???+ note "Note"
    Thực tế, độ phức tạp chính xác của thuật toán này phải là $O(|E|)$ chứ không phải $O(|V| + |E|)$, bởi vì cách cài đặt của thuật toán có thể thực hiện theo hướng phụ thuộc vào cạnh chứ không phụ thuộc vào đỉnh, thông qua việc duy trì một danh sách liên kết tổng các cạnh còn lại để tìm chu trình tiếp theo.

Nếu cần xuất ra đường đi Euler hoặc chu trình Euler có thứ tự từ điển nhỏ nhất, thì cần sắp xếp các cạnh, độ phức tạp thời gian là $\Theta(|E|\log |E|)$ hoặc $\Theta(|E|)$ (khi dùng Counting Sort hoặc Radix Sort).

### Ứng dụng

Đồ thị Euler có hướng có thể dùng trong giải mã máy tính.

Giả sử có $m$ chữ cái, ta muốn tạo một đĩa tròn có $m^n$ hình quạt, trên mỗi hình quạt đặt một chữ cái, sao cho cứ $n$ vị trí liên tiếp trên đĩa tròn tương ứng với một string ký hiệu độ dài $n$. Sau khi quay một vòng ($m^n$ lần), ta thu được $m^n$ string ký hiệu khác nhau độ dài $n$ tạo bởi $m$ chữ cái.

![](images/euler1.svg)

Xây dựng đồ thị Euler có hướng như sau:

Đặt $S = \{a_1, a_2, \cdots, a_m\}$, xây dựng $D=\langle V, E\rangle$ như sau:

$V = \{a_{i_1}a_{i_2}\cdots a_{i_{n-1}} |a_i \in S, 1 \leq i \leq n - 1 \}$

$E = \{a_{j_1}a_{j_2}\cdots a_{j_n}|a_j \in S, 1 \leq j \leq n\}$

Quy định quan hệ liên thuộc giữa đỉnh và cạnh trong $D$ như sau:

Đỉnh $a_{i_1}a_{i_2}\cdots a_{i_{n-1}}$ có $m$ cạnh đi ra: $a_{i_1}a_{i_2}\cdots a_{i_{n-1}}a_r, r=1, 2, \cdots, m$.

Cạnh $a_{j_1}a_{j_2}\cdots a_{j_n}$ đi vào đỉnh $a_{j_2}a_{j_3}\cdots a_{j_{n}}$.

![](images/euler2.svg)

Đồ thị $D$ như vậy là liên thông, và mỗi đỉnh có bậc vào bằng bậc ra (đều bằng $m$), nên $D$ là đồ thị Euler có hướng.

Tìm một chu trình Euler $C$ bất kỳ trong $D$, lấy chữ cái cuối cùng của mỗi cạnh trong $C$, xếp thành vòng tròn theo thứ tự các cạnh trong $C$ để đặt lên đĩa tròn là được.

## Bài tập ví dụ

???+ note "[Luogu P2731 骑马修栅栏 (Cưỡi ngựa sửa hàng rào)](https://www.luogu.com.cn/problem/P2731)"
    Cho một đồ thị vô hướng có 500 đỉnh, hãy tìm một đường đi Euler hoặc chu trình Euler của đồ thị này. Nếu có nhiều nghiệm, hãy xuất ra nghiệm nhỏ nhất.
    
    Trong bài này, đường đi Euler hoặc chu trình Euler không bắt buộc phải đi qua tất cả các đỉnh.
    
    Số lượng cạnh $m$ thỏa mãn $1\leq m \leq 1024$.

??? note "Ý tưởng giải"
    Bài này là ứng dụng trực tiếp của thuật toán Hierholzer.
    
    Để lưu đáp án có thể dùng `std::stack<int>`, bởi vì nếu phần tìm được không phải là chu trình thì bắt buộc phải đặt phần đó ở cuối cùng.
    
    Lưu ý, không thể dùng ma trận kề để lưu đồ thị, nếu không độ phức tạp thời gian sẽ suy biến thành $\Theta(nm)$. Do cần sắp xếp các cạnh, khuyến nghị dùng forward star hoặc `std::vector` để lưu đồ thị. Code mẫu sử dụng `std::vector`.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/graph/code/euler/euler_1.cpp"
    ```

## Bài tập luyện tập

-   [SGU 101 Domino](https://codeforces.com/problemsets/acmsguru/problem/99999/101)

-   [POJ 1780 Code](http://poj.org/problem?id=1780)

-   [Luogu P1127 词链 (Chuỗi từ)](https://www.luogu.com.cn/problem/P1127)

-   [Luogu P1333 瑞瑞的木棍 (Que gỗ của Ruirui)](https://www.luogu.com.cn/problem/P1333)

-   [Luogu P1341 无序字母对 (Cặp chữ cái không thứ tự)](https://www.luogu.com.cn/problem/P1341)

-   [Luogu P6066 \[USACO05JAN\]Watchcow S](https://www.luogu.com.cn/problem/P6066)

-   [Luogu P6628 \[省选联考 2020 B 卷\] 丁香之路 (Đường Đinh Hương)](https://www.luogu.com.cn/problem/P6628)

-   [Luogu P3520 \[POI 2011\] SMI-Garbage](https://www.luogu.com.cn/problem/P3520)
