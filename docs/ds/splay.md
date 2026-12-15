Trang này sẽ giới thiệu ngắn gọn cách sử dụng cây Splay để duy trì cây tìm kiếm nhị phân.

## Định nghĩa

**Cây Splay** (Splay Tree) là một loại cây tìm kiếm nhị phân tự cân bằng. Thông qua **thao tác splay**, nó liên tục xoay một nút nào đó lên làm nút gốc, sao cho toàn bộ cây vẫn thỏa mãn tính chất của cây tìm kiếm nhị phân, giúp thực hiện các thao tác chèn, tìm kiếm và xóa trong thời gian khấu hao $O(\log n)$.[^degen]

Cây Splay được phát minh bởi Daniel Sleator và Robert Tarjan vào năm 1985.

## Cấu trúc cơ bản và các thao tác

Phần này trình bày cấu trúc cơ bản và các thao tác cốt lõi của cây Splay, trong đó quan trọng nhất là thao tác splay.

Cây Splay là một cây tìm kiếm nhị phân, nghĩa là mọi nút trong cây đều thỏa mãn tính chất: giá trị của mọi nút thuộc cây con trái $<$ giá trị của nút hiện tại $<$ giá trị của mọi nút thuộc cây con phải.

### Thông tin cần lưu trữ

Bài viết này sử dụng mảng để mô phỏng con trỏ nhằm cài đặt cây Splay, cần duy trì các thông tin sau:

|       rt       |         id        |  fa\[i] |      ch\[i]\[0/1]      |     val\[i]     |            cnt\[i]           |       sz\[i]       |
| :------------: | :---------------: | :-----: | :--------------------: | :-------------: | :--------------------------: | :----------------: |
| Chỉ số nút gốc | Số nút đã sử dụng | Nút cha | Chỉ số con trái / phải | Giá trị của nút | Số lần xuất hiện của giá trị | Kích thước cây con |

Khi khởi tạo, chỉ cần đặt tất cả thông tin về $0$.

### Các thao tác bổ trợ

Đầu tiên là một số thao tác bổ trợ đơn giản:

-   `dir(x)`: xác định xem nút $x$ là con trái hay con phải của nút cha;
-   `push_up(x)`: sau khi thay đổi vị trí nút, cập nhật thông tin của nút $x$ dựa trên thông tin của các nút con.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:aux"
    ```

### Thao tác xoay

Để giữ cho cây Splay cân bằng, cần thực hiện thao tác xoay. Tác dụng của phép xoay là đưa một nút nào đó lên cao hơn một bậc.

Phép xoay cần đảm bảo:

-   Thứ tự duyệt trung thứ tự (in-order traversal) của toàn bộ cây Splay không đổi (không được phá vỡ tính chất của cây tìm kiếm nhị phân);
-   Thông tin được lưu trữ tại các nút bị ảnh hưởng vẫn chính xác và hợp lệ;
-   `rt` phải trỏ tới nút gốc mới sau khi xoay.

Trong cây Splay có hai loại xoay: xoay trái và xoay phải.

![](./images/splay-rotate.svg)

Quan sát hình vẽ ta thấy, nếu muốn đưa nút $x$ (nút $1$ khi xoay trái và nút $2$ khi xoay phải) lên trên thông qua phép xoay, thì hướng xoay được xác định duy nhất dựa vào việc nút đó là con trái hay con phải của nút cha. Do đó, khi cài đặt thao tác xoay, chỉ cần truyền vào nút $x$ cần đưa lên.

Phân tích chi tiết các bước xoay: (giả sử nút cần đưa lên là $x$, lấy xoay phải làm ví dụ)

1.  Đầu tiên, ghi lại nút cha $y$ của $x$, nút cha $z$ của $y$ (có thể rỗng), và ghi lại xem $x$ là con trái hay con phải của $y$;
2.  Theo thứ tự từ dưới lên trên trong cây sau khi xoay, lần lượt cập nhật con trái của $y$ thành con phải của $x$, con phải của $x$ thành $y$, và nếu $z$ khác rỗng thì cập nhật nút con tương ứng của $z$ thành $x$;
3.  Theo cùng thứ tự đó, lần lượt cập nhật nút cha của con trái hiện tại của $y$ (nếu tồn tại) thành $y$, nút cha của $y$ thành $x$, và nút cha của $x$ thành $z$;
4.  Cập nhật thông tin các nút từ dưới lên trên.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:rotate"
    ```

Khi cài đặt tất cả các hàm, cần chú ý không làm thay đổi thông tin của nút $0$.

### Thao tác splay

Cây Splay yêu cầu sau mỗi lần truy cập vào một nút $x$, phải bắt buộc xoay nó lên làm nút gốc. Thao tác này được gọi là thao tác splay (thao tác trải).

Giả sử nút vừa truy cập là $x$. Thực hiện thao tác splay tức là thực hiện một chuỗi các **bước splay** trên $x$. Sau mỗi bước splay đối với $x$, khoảng cách từ $x$ đến nút gốc sẽ gần hơn. Gọi $p$ là nút cha của $x$. Có ba loại bước splay:

1.  **zig**: Thực hiện khi $p$ là nút gốc. Cây Splay sẽ xoay theo cạnh nối giữa $x$ và $p$. **zig** được dùng để xử lý tính chẵn lẻ của độ sâu, và chỉ được thực hiện như bước cuối cùng của thao tác splay khi độ sâu ban đầu của $x$ là số lẻ.

    ![splay-zig](./images/splay-zig.svg)

    Tức là xoay phải hoặc xoay trái trực tiếp nút $x$ (Hình 1, 2).

    ![Hình 1](./images/splay-rotate1.svg)![Hình 2](./images/splay-rotate2.svg)

2.  **zig-zig**: Thực hiện khi $p$ không phải là nút gốc, đồng thời $x$ và $p$ cùng là con phải hoặc cùng là con trái. Hình minh họa bên dưới thể hiện trường hợp $x$ và $p$ đều là con trái. Cây Splay đầu tiên xoay theo cạnh nối $p$ với nút cha $g$ của nó, sau đó xoay theo cạnh nối $x$ và $p$.

    ![splay-zig-zig](./images/splay-zig-zig.svg)

    Tức là đầu tiên xoay phải hoặc xoay trái $p$, sau đó xoay phải hoặc xoay trái $x$ (Hình 3, 4).

    ![Hình 3](./images/splay-rotate3.svg)![Hình 4](./images/splay-rotate4.svg)

3.  **zig-zag**: Thực hiện khi $p$ không phải là nút gốc, đồng thời $x$ và $p$ có một nút là con phải và nút kia là con trái. Cây Splay đầu tiên xoay theo cạnh giữa $p$ và $x$, sau đó xoay theo cạnh mới tạo thành giữa $x$ và $g$ sau phép xoay vừa rồi.

    ![splay-zig-zag](./images/splay-zig-zag.svg)

    Tức là xoay trái $x$ rồi xoay phải $x$, hoặc xoay phải $x$ rồi xoay trái $x$ (Hình 5, 6).

    ![Hình 5](./images/splay-rotate5.svg)![Hình 6](./images/splay-rotate6.svg)

???+ tip "Tip"
    Bạn đọc hãy tự mô phỏng $6$ trường hợp xoay trên để hiểu rõ tư tưởng cơ bản của thao tác splay.

So sánh ba bước splay cho thấy, để phân biệt khi nào dùng thao tác nào, mấu chốt là kiểm tra xem $x$ có phải là con của nút gốc hay không, và liệu $x$ cùng nút cha của nó có nằm cùng phía với nút cha tương ứng của chúng hay không.

Cách cài đặt được cung cấp dưới đây cho phép chỉ định một nút gốc $z$ bất kỳ, và đưa một nút $x$ bất kỳ trong cây con của nó lên vị trí của $z$:

1.  Đầu tiên ghi lại nút cha $w$ của nút gốc $z$, nhờ đó có thể dùng `fa[x] == w` để kiểm tra xem $x$ đã nằm ở vị trí nút gốc hay chưa;
2.  Ghi lại nút cha hiện tại $y$ của $x$; nếu $y$ giống $w$, điều đó có nghĩa là $x$ đã lên tới nút gốc;
3.  Ngược lại, dùng `fa[y] == w` để kiểm tra xem $y$ có phải là nút gốc không. Nếu đúng, thực hiện trực tiếp thao tác zig để xoay $x$; nếu không, dùng `dir(x) == dir(y)` để xác định dùng zig-zig hay zig-zag: trường hợp đầu xoay $y$ trước rồi xoay $x$, trường hợp sau xoay trực tiếp $x$ hai lần.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:splay"
    ```

Thao tác splay là thao tác cốt lõi của cây Splay, đồng thời là bước then chốt giúp đảm bảo độ phức tạp thời gian của nó. Hãy luôn đảm bảo rằng sau mỗi lần đi xuống truy cập một nút, đều thực hiện một thao tác splay.

Ngoài ra, thao tác splay sẽ cập nhật thông tin của tất cả các nút trên đường đi từ nút hiện tại $x$ đến nút gốc $z$ theo thứ tự từ dưới lên. Chính nhờ điều này, ta có thể sửa đổi một nút không phải nút gốc, rồi thông qua thao tác splay đưa nó lên gốc để hoàn tất việc cập nhật thông tin cho toàn bộ cây.

### Độ phức tạp thời gian

Độ phức tạp khi thực hiện $m$ thao tác splay trên một cây Splay kích thước $n$ là $O((m+n)\log n)$, độ phức tạp khấu hao cho mỗi lần là $O(\log n)$.

??? note "Chứng minh độ phức tạp dựa trên phân tích thế năng"
    Để làm điều này, ta chỉ cần phân tích độ phức tạp của ba thao tác **zig**, **zig-zig** và **zig-zag**. Ta sử dụng **phương pháp phân tích thế năng** để suy ra độ phức tạp khấu hao của thao tác dựa trên sự thay đổi thế năng. Giả sử ta thực hiện $m$ thao tác splay trên một cây Splay gồm $n$ nút, ta có thể phân tích như sau:
    
    **Định nghĩa**:
    
    1.  **Thế năng của một nút**: $w(x) = \log(\text{size}(x))$, trong đó $\text{size}(x)$ biểu thị kích thước cây con có gốc tại nút $x$.
    2.  **Thế năng của toàn bộ cây**: $\varphi = \sum w(x)$, tức là tổng thế năng của tất cả các nút trong cây; thế năng ban đầu thỏa mãn $\varphi_0 \leq n \log n$.
    3.  **Chi phí khấu hao của thao tác thứ $i$**: $c_i = t_i + \varphi_i - \varphi_{i-1}$, trong đó $t_i$ là chi phí thực tế của thao tác, còn $\varphi_i$ và $\varphi_{i-1}$ lần lượt là thế năng sau và trước thao tác.
    
    **Tính chất**:
    
    1.  Nếu $p$ là nút cha của $x$, thì $w(p) \geq w(x)$, tức là thế năng của nút cha không nhỏ hơn thế năng của nút con.
    
    2.  Vì kích thước cây con của nút gốc không đổi trước và sau thao tác, nên thế năng của nút gốc không đổi trong suốt quá trình thực hiện thao tác.
    
    3.  Nếu $\text{size}(p)\ge\text{size}(x)+\text{size}(y)$, thì $2w(p) - w(x) - w(y) \geq 2$.
    
    ??? note "Chứng minh tính chất 3"
        Theo bất đẳng thức AM-GM, ta có
        
        $$
        \begin{aligned}
        2w(p) - w(x) - w(y) 
        &= \log\dfrac{\text{size}(p)^2}{\text{size}(x)\cdot\text{size}(y)} \\
        &\ge \log\dfrac{\left(\text{size}(x)+\text{size}(y)\right)^2}{\text{size}(x)\cdot\text{size}(y)} \\
        &\ge \log 4 \\
        &= 2.
        \end{aligned}
        $$
    
    Tiếp theo, ta lần lượt phân tích thế năng cho các thao tác **zig**, **zig-zig** và **zig-zag**. Gọi thế năng của nút $x$ trước và sau thao tác lần lượt là $w(x)$ và $w'(x)$. Ký hiệu các nút giống với [phần trên](#thao-tác-splay).
    
    **zig**: Theo tính chất 1 và 2, ta có $w(p) = w'(x)$ và $w'(x) \geq w'(p)$. Do đó, chi phí khấu hao là
    
    $$
    \begin{aligned}
    c_i &= 1 + w'(x) + w'(p) - w(x) - w(p)\\
    &= 1 + w'(p) - w(x)\\
    &\leq 1 + w'(x) - w(x).
    \end{aligned}
    $$
    
    **zig-zig**: Theo tính chất 1 và 2, ta có $w(g) = w'(x)$, đồng thời $w'(x) \geq w'(p)$ và $w(x) \leq w(p)$. Vì
    
    $$
    \begin{aligned}
    \text{size}'(x) 
    &= 3 + \text{size}(A) + \text{size}(B) + \text{size}(C) + \text{size}(D) \\
    &> (1 + \text{size}(A) + \text{size}(B)) + (1 + \text{size}(C) + \text{size}(D)) \\
    &= \text{size}(x) + \text{size}'(g),
    \end{aligned}
    $$
    
    theo tính chất 3 ta thu được
    
    $$
    2 w'(x) - w(x) - w'(g) \geq 2.
    $$
    
    Do đó, chi phí khấu hao là
    
    $$
    \begin{aligned}
    c_i &= 2 + w'(x) + w'(p) + w'(g) - w(x) - w(p) - w(g) \\
    &= 2 + w'(p) + w'(g) - w(x) - w(p) \\
    &\le (2 w'(x) - w(x) - w'(g)) + w'(p) + w'(g) - w(x) - w(p) \\
    &= 2(w'(x)-w(x)) + w'(p) - w(p) \\
    &\le 3(w'(x)-w(x)).
    \end{aligned}
    $$
    
    **zig-zag**: Theo tính chất 1 và 2, ta có $w(g) = w'(x)$ và $w(p) \geq w(x)$. Vì $\text{size}'(x)>\text{size}'(p)+\text{size}'(g)$, theo tính chất 3 ta thu được
    
    $$
    2 \cdot w'(x) - w'(g) - w'(p) \geq 2.
    $$
    
    Do đó, chi phí khấu hao là
    
    $$
    \begin{aligned}
    c_i &= 2 + w'(x) + w'(p) + w'(g) - w(x) - w(p) - w(g) \\
    &= 2 + w'(p) + w'(g) - w(x) - w(p) \\
    &\le (2w'(x) - w'(g) - w'(p)) + w'(p) + w'(g) - w(x) - w(p) \\
    &= 2w'(x) - w(x) - w(p) \\
    &\le 2(w'(x) - w(x)).
    \end{aligned}
    $$
    
    **Một thao tác splay đơn lẻ**:
    
    Đặt $w^{(j)}(x)=(w^{(j-1)})'(x)$ và $w^{(0)}(x)=w(x)$. Giả sử một thao tác splay bao gồm tổng cộng $k$ bước splay, cuối cùng đưa nút $x_{1}$ lên nút gốc. Quá trình này chắc chắn trải qua một số lần thao tác **zig-zig** và **zig-zag**, cùng với tối đa một lần thao tác **zig**. Chi phí khấu hao của hai loại đầu đều không vượt quá $3(w'(x)-w(x))$, còn chi phí khấu hao của bước cuối cùng không vượt quá $3(w'(x) - w(x))+1$, vì vậy tổng chi phí khấu hao không vượt quá
    
    $$
    3(w^{(k)}(x_1) - w^{(0)}(x_1)) + 1 \le 3\log n + 1.
    $$
    
    Do đó, độ phức tạp khấu hao của một thao tác splay là $O(\log n)$. Từ đó, độ phức tạp thời gian của các thao tác dựa trên splay như chèn, truy vấn, xóa cũng có độ phức tạp khấu hao là $O(\log n)$.
    
    **Kết luận**:
    
    Sau khi thực hiện $m$ thao tác splay, chi phí thực tế là
    
    $$
    \begin{aligned}
    \sum_{i=1}^m t_i &= \sum_{i=1}^m \left(c_i + \varphi_{i-1} - \varphi_i \right) \\
    &= \sum_{i=1}^m c_i + \varphi_0 - \varphi_m \\
    &\le m(3\log n+1) + n\log n.
    \end{aligned}
    $$
    
    Vì vậy, độ phức tạp thời gian thực tế của $m$ thao tác splay là $O((m+n)\log n)$.

??? info "Tại sao thao tác tái cân bằng của cây Splay lại đạt được độ phức tạp khấu hao $O(\log n)$?"
    Ý tưởng tái cân bằng ngây thơ là lặp đi lặp lại thao tác xoay lên nút để đưa nó lên cao dần cho đến khi trở thành nút gốc. Vấn đề của ý tưởng ngây thơ này là đối với cây dạng chuỗi (mọi nút con đều là con trái hoặc đều là con phải), nó tương đương với việc thực hiện liên tiếp thao tác **zig**, dẫn đến hằng số $1$ trong độ phức tạp khấu hao của thao tác **zig** bị tích lũy liên tục, khiến độ phức tạp khấu hao cuối cùng lên tới mức $O(n)$. Thiết kế thao tác tái cân bằng của cây Splay đã tránh được sự tích lũy hằng số trong trường hợp **zig** liên tiếp, giúp trong một lần splay hoàn chỉnh chỉ thực hiện tối đa một thao tác **zig** đơn lẻ, từ đó tối ưu hóa được độ phức tạp thời gian.

## Các thao tác trên cây cân bằng

Phần này trình bày phương pháp cài đặt các thao tác phổ biến của cây cân bằng dựa trên cây Splay. Trong đó, quan trọng hơn cả là tìm kiếm phần tử theo giá trị hoặc theo thứ hạng (rank); chúng có thể tìm ra một phần tử cụ thể và đưa nó lên nút gốc để tiện xử lý về sau.

Làm ví dụ, phần này sẽ thảo luận về cách cài đặt bài toán mẫu [Cây cân bằng phổ thông (普通平衡树)](https://loj.ac/problem/104).

### Tìm kiếm theo giá trị

Là một cây tìm kiếm nhị phân, ta có thể tìm được nút tương ứng thông qua giá trị $v$, chỉ cần so sánh giá trị $v$ cần tìm với giá trị của nút hiện tại, và sau khi tìm thấy thì đưa phần tử đó lên nút gốc.

Nếu trong cây không có nút tương ứng, ta ghi lại nút cuối cùng được truy cập (tức $y$ trong phần cài đặt), và đưa $y$ lên nút gốc. Lúc này, giá trị lưu tại nút $y$ chắc chắn là giá trị lớn nhất trong số các phần tử nhỏ hơn $v$ (tức phần tử đứng trước của $v$), hoặc là giá trị nhỏ nhất trong số các phần tử lớn hơn $v$ (tức phần tử đứng sau của $v$). Điều này là do quá trình tìm kiếm đảm bảo cây con trái luôn lưu các giá trị nhỏ hơn $v$, còn cây con phải luôn lưu các giá trị lớn hơn $v$.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:find"
    ```

Cách cài đặt này cho phép chỉ định một nút $z$ bất kỳ làm nút gốc và tìm kiếm theo giá trị trong cây con của nó.

### Truy cập theo thứ hạng

Vì lưu trữ thông tin kích thước cây con, cây Splay cũng có thể truy cập phần tử theo thứ hạng, tức là tìm phần tử nhỏ thứ $k$ trong cây.

Gọi $k$ là thứ hạng còn lại, các bước cụ thể như sau:

-   Nếu cây con trái khác rỗng và thứ hạng còn lại $k$ không lớn hơn kích thước cây con trái, thì tìm tiếp ở cây con trái;
-   Ngược lại, nếu $k$ không lớn hơn tổng của kích thước cây con trái và số lần xuất hiện giá trị của nút gốc, thì nút gốc chính là nút cần tìm;
-   Ngược lại, giảm $k$ đi tổng của kích thước cây con trái và số lần xuất hiện giá trị của nút gốc, rồi tiếp tục tìm ở cây con phải;
-   Đưa phần tử cuối cùng tìm được lên nút gốc.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:loc"
    ```

Cách cài đặt này yêu cầu đảm bảo thứ hạng $k$ không vượt quá kích thước cây tại gốc $z$.

Thao tác $4$ trong bài toán mẫu yêu cầu trả về giá trị theo thứ hạng, chỉ cần gọi trực tiếp phương thức này và trả về giá trị là được.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:find-kth"
    ```

### Thao tác gộp

Đôi khi ta cần gộp hai cây Splay lại với nhau.

Giả sử nút gốc của hai cây lần lượt là $x$ và $y$. Để đảm bảo kết quả vẫn là một cây tìm kiếm nhị phân, cần yêu cầu giá trị lớn nhất trong cây $x$ nhỏ hơn giá trị nhỏ nhất trong cây $y$. Điều kiện này thường luôn được thỏa mãn, vì hai cây thường được tách ra từ một cây con lớn hơn.

Thao tác gộp thực hiện như sau:

-   Nếu một trong hai hoặc cả hai cây $x$ và $y$ đều rỗng, trả về trực tiếp nút gốc của cây không rỗng hoặc cây rỗng;
-   Ngược lại, thông qua `loc(y, 1)` đưa giá trị nhỏ nhất trong cây $y$ lên làm gốc $y$, sau đó gán con trái của nó (lúc này chắc chắn rỗng) thành $x$, cập nhật thông tin nút và trả về nút $y$.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:merge"
    ```

Thao tác tách tương tự. Do đó, cây Splay có thể mô phỏng ý tưởng của [treap không xoay](./treap.md#treap-không-xoay) để thực hiện nhiều thao tác khác nhau, bao gồm cả các thao tác trên đoạn. [Phần sau](#thao-tác-trên-dãy) sẽ giới thiệu phương pháp xử lý các thao tác trên đoạn mang đậm phong cách cây Splay hơn.

### Thao tác chèn

Thao tác chèn phức tạp hơn một chút, các bước cụ thể như sau: (giả sử giá trị cần chèn là $v$)

-   Tương tự quá trình tìm kiếm theo giá trị, dựa theo $v$ đi xuống tìm nút đang lưu $v$ hoặc một nút rỗng, trong quá trình đó ghi lại nút cha $y$;
-   Nếu đã tồn tại nút $x$ lưu $v$, cập nhật trực tiếp thông tin, ngược lại tạo mới nút $x$;
-   Thực hiện thao tác splay để đưa nút cuối cùng $x$ lên nút gốc.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:insert"
    ```

Cách cài đặt này cho phép chèn trực tiếp giá trị vào cây rỗng. Nếu không muốn xử lý cây rỗng, có thể chèn trước các nút giả (dummy node) vào cây.

### Thao tác xóa

Thao tác xóa cũng là một thao tác tương đối phức tạp. Các bước cụ thể như sau: (giả sử giá trị cần xóa là $v$)

-   Đầu tiên tìm kiếm nút lưu giá trị $v$ và đưa lên nút gốc;
-   Nếu không tồn tại nút lưu giá trị đó, thoát trực tiếp; (bước trước đã thực hiện thao tác splay rồi)
-   Ngược lại, cập nhật thông tin nút;
-   Nếu số lần xuất hiện giá trị tại nút gốc giảm về $0$, ta xóa nút đó đi bằng cách gộp cây con trái và cây con phải làm nút gốc mới; lưu ý trước khi gộp cần cập nhật nút cha của gốc hai cây con thành rỗng.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:remove"
    ```

### Truy vấn thứ hạng

Truy cập trực tiếp nút theo giá trị $v$ (và đưa lên nút gốc), sau đó trả về thứ hạng tương ứng.

Lưu ý, khi $v$ không tồn tại, quan hệ lớn nhỏ giữa nút gốc mà phương thức `find(rt, v)` trả về và $v$ là không xác định, cần xét riêng từng trường hợp.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:find-rank"
    ```

### Truy vấn phần tử đứng trước

Phần tử đứng trước (tiền nhiệm) được định nghĩa là số lớn nhất nhỏ hơn $v$. Các bước cụ thể như sau:

-   Truy cập nút theo giá trị $v$ (và đưa lên nút gốc);
-   Nếu giá trị tại nút gốc nhỏ hơn $v$, thì nó chắc chắn là số lớn nhất thỏa mãn, trả về trực tiếp;
-   Ngược lại, tìm giá trị lớn nhất trong cây con trái và đưa lên nút gốc.

Bước cuối cùng tương đương với việc gọi trực tiếp `loc(ch[rt][0], sz[ch[rt][0]])`, chỉ là lược bỏ đi các bước kiểm tra không cần thiết.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:find-prev"
    ```

Cách cài đặt này cho phép trường hợp không tồn tại phần tử đứng trước, khi đó trả về $-1$.

### Truy vấn phần tử đứng sau

Phần tử đứng sau (kế nhiệm) được định nghĩa là số nhỏ nhất lớn hơn $v$. Phương pháp truy vấn tương tự như phần tử đứng trước, chỉ thay việc tìm giá trị lớn nhất ở cây con trái bằng giá trị nhỏ nhất ở cây con phải, tức gọi `loc(ch[rt][1], 1)`.

???+ example "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:find-next"
    ```

### Cài đặt tham khảo

Cuối phần này, xin đưa ra cài đặt tham khảo cho bài toán mẫu [Cây cân bằng phổ thông (普通平衡树)](https://loj.ac/problem/104).

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-1.cpp:full-text"
    ```

## Thao tác trên dãy

Cây Splay cũng có thể được áp dụng trên dãy số để duy trì thông tin trên đoạn. So với Segment Tree, cây Splay có hằng số lớn hơn, nhưng lại hỗ trợ các thao tác trên dãy phức tạp hơn như đảo ngược đoạn, v.v. Như đã đề cập ở trên, cây Splay cũng hỗ trợ thao tác tách và gộp nên có thể mô phỏng [treap không xoay](./treap.md#treap-không-xoay) để thực hiện các thao tác trên đoạn, phần này xin không đi sâu thêm. Mục này chủ yếu trình bày phương pháp cài đặt thao tác trên đoạn dựa trên thao tác splay.

Cây Splay được dựng từ một dãy số có các tính chất sau:

-   Thứ tự duyệt trung thứ tự của cây Splay tương ứng với việc duyệt dãy ban đầu từ trái sang phải;
-   Một nút trên cây Splay đại diện cho một phần tử của dãy ban đầu;
-   Một cây con trên cây Splay đại diện cho một đoạn liên tiếp của dãy ban đầu.

Nhờ có thao tác splay, ta có thể trích xuất nhanh chóng cây con Splay đại diện cho một đoạn bất kỳ.

Làm ví dụ, phần này sẽ thảo luận về cách cài đặt bài toán mẫu [Cây cân bằng văn nghệ (文艺平衡树)](https://loj.ac/problem/105).

### Dựng cây từ dãy

Trước khi thực hiện thao tác, cần dựng sẵn cây Splay dựa trên dãy đã cho. Theo đặc tính của cây Splay, ta chỉ cần dựng thẳng một chuỗi chỉ toàn con trái là được. Độ phức tạp thời gian là $O(n)$.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-2.cpp:build"
    ```

Thao tác splay ở cuối cùng đã cập nhật thông tin nút từ dưới lên trên. Để thuận tiện cho các thao tác trên đoạn ở phần sau, hai bên trái và phải của dãy đã được thêm hai nút lính canh (sentinel node).

### Đảo ngược đoạn

Lấy thao tác đảo ngược đoạn làm ví dụ để hiểu rõ phương pháp thao tác trên đoạn: (giả sử đoạn cần xử lý là $[L,R]$)

-   Đầu tiên đưa nút $L-1$ lên làm nút gốc, sau đó trong cây con phải của nó, đưa nút $R+1$ lên làm gốc của cây con phải;
-   Lúc này, gọi $x$ là con trái của con phải của nút gốc, khi đó cây con có gốc tại $x$ sẽ tương ứng chính xác với đoạn $[L,R]$;
-   Thực hiện thao tác đối với đoạn $[L,R]$ tại nút $x$ và đánh dấu lazy tag;
-   Đẩy lazy tag tại $x$ xuống một lần, sau đó dùng thao tác splay đưa $x$ lên nút gốc.

Thao tác cần thiết ở bước đầu tiên chính là thao tác "Truy cập theo thứ hạng" trong phần thao tác cây cân bằng ở trên, vì chỉ số của phần tử chính là thứ hạng của nó. Do liên quan đến việc quản lý lazy tag, cách cài đặt của nó hơi khác một chút so với phần trên.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-2.cpp:reverse"
    ```

Thao tác splay ở bước cuối cùng không phải để đảm bảo độ phức tạp đúng, mà là để cập nhật thông tin nút. Vì thao tác splay có động đến con trái và con phải của nút $x$, nên cần đẩy lazy tag tại nút $x$ xuống một lần trước. Tất nhiên, chỉ riêng đối với thao tác đảo ngược đoạn, việc đảo ngược một đoạn con không gây ảnh hưởng đến các nút tổ tiên, nên lược bỏ bước này cũng vẫn đúng. Cài đặt ở đây giữ lại hai dòng đó là nhằm minh họa phương pháp thao tác trong trường hợp tổng quát.

### Quản lý lazy tag { #quản-lý-nhãn-lười }

Đầu tiên, cần các hàm bổ trợ `lazy_reverse(x)` và `push_down(x)`. Hàm đầu dùng để hoán đổi nút con trái/phải và cập nhật lazy tag; hàm sau dùng để đẩy lazy tag xuống dưới.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-2.cpp:push-down"
    ```

Sau đó, chỉ cần đẩy lazy tag xuống mỗi khi đi xuống qua một nút. Thao tác mà bài toán mẫu yêu cầu khá đơn giản, chỉ có thao tác tìm kiếm theo thứ hạng (tức `loc`) có liên quan đến việc đi xuống truy cập nút. Lưu ý rằng cần đẩy lazy tag xuống **trước** mỗi lần hàm truy cập vào một nút mới.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-2.cpp:push-down-lazy"
    ```

Khi đi xuống truy cập nút ta đã gỡ bỏ toàn bộ lazy tag dọc đường đi, nên khi thao tác splay đưa nút lên sẽ không cần xử lý lazy tag nữa. Tuy nhiên, nút vừa thực hiện thao tác trên đoạn cần được xử lý cẩn thận: nó cũng nằm trên đường đi splay, nhưng có thể đang tồn tại lazy tag chưa được đẩy xuống, cần đẩy xuống trước rồi mới thực hiện thao tác splay, đúng như đã trình bày ở trên.

### Cài đặt tham khảo

Cuối phần này, xin đưa ra cài đặt tham khảo cho bài toán mẫu [Cây cân bằng văn nghệ (文艺平衡树)](https://loj.ac/problem/105).

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/splay/splay-2.cpp:full-text"
    ```

## Bài tập

Những bài tập sau đây đều là cây Splay thuần túy duy trì cây tìm kiếm nhị phân:

-   [【Mẫu】Cây cân bằng phổ thông (普通平衡树)](https://loj.ac/problem/104)
-   [【Mẫu】Cây cân bằng văn nghệ (文艺平衡树)](https://loj.ac/problem/105)
-   [「HNOI2002」Thống kê doanh thu (营业额统计)](https://loj.ac/problem/10143)
-   [「HNOI2004」Trại nhận nuôi thú cưng (宠物收养所)](https://loj.ac/problem/10144)

Cây Splay còn xuất hiện trong các bài toán ứng dụng phức tạp hơn:

-   [「Cerc2007」robotic sort](https://www.luogu.com.cn/problem/P4402)
-   [「HNOI2011」Sửa ngoặc / 「JSOI2011」Dãy ngoặc (括号修复/括号序列)](https://www.luogu.com.cn/problem/P3215)
-   [Cây cân bằng nâng cao (Cây lồng cây) / 二逼平衡树（树套树）](https://loj.ac/problem/106)
-   [BZOJ 2827 Thiên sơn điểu phi tuyệt (千山鸟飞绝)](https://hydro.ac/p/bzoj-P2827)
-   [「Lydsy1706 Monthly Contest」Truy vấn phần tử nhỏ thứ K (K 小值查询)](https://hydro.ac/p/bzoj-P4923)
-   [POJ3580 SuperMemo](http://poj.org/problem?id=3580)

## Tài liệu tham khảo và chú thích

Một phần nội dung bài viết này được tham khảo từ blog thuật toán algocode, xin trân trọng cảm ơn!

[^degen]: Cây Splay chỉ đảm bảo độ phức tạp khấu hao là $O(\log n)$. Nó không duy trì điều kiện cân bằng như cây AVL hay cây đỏ-đen, thậm chí có thể suy biến thành một chuỗi sau một loạt thao tác. Do đó, độ phức tạp trong trường hợp tệ nhất cho một thao tác đơn lẻ là $O(n)$.
