author: hsfzLZH1, cesonic, AtomAlpaca, caijianhong, Persdre, aofall, CoelacanthusHex, Marcythm, shuzhouliu, Tiphereth-A

## Giới thiệu

**Weight Balanced Leafy Tree**, sau đây gọi tắt là **WBLT**, là một loại cây cân bằng (balanced tree). So với các loại cây cân bằng khác, nó có ưu điểm chủ yếu là cài đặt đơn giản và hằng số nhỏ. Nó hỗ trợ các thao tác trên đoạn và có thể bền bỉ hóa (persistent).

Weight Balanced Leafy Tree, đúng như tên gọi, là sự kết hợp giữa Weight Balanced Tree và Leafy Tree.

Mỗi nút của Weight Balanced Tree lưu trữ kích thước của cây con dưới nút đó, đồng thời duy trì quan hệ kích thước giữa cây con trái và cây con phải trong một phạm vi nhất định để đảm bảo chiều cao của cây.

Thông tin gốc được duy trì bởi Leafy Tree chỉ được lưu trữ trên **các nút lá** của cây, còn các nút không phải lá chỉ dùng để duy trì thông tin của các nút con và giữ hình dạng của cấu trúc dữ liệu. Cây phân đoạn (Segment Tree) quen thuộc với chúng ta chính là một loại Leafy Tree.

![](images/leafy-tree-1.svg)

Cây được đề cập trong bài viết này đều chỉ Leafy Tree nhị phân, tức là số nút con của mỗi nút chỉ có thể là $0$ hoặc $2$. Trong bài viết này, $n$ chỉ số lượng nút lá của cây. Một cây có $n$ nút lá thì tổng số nút là $2n-1$, do đó không gian bộ nhớ mà WBLT chiếm dụng là $\Theta(n)$.

## Cấu trúc cơ bản và duy trì cân bằng

Phần này giới thiệu cấu trúc cơ bản của WBLT, định nghĩa khái niệm $\alpha$‑cân bằng của cây, và giải thích cách dùng phép xoay hoặc phép gộp để duy trì sự cân bằng của cây.

### Thông tin nút

Để cài đặt một WBLT cơ bản, chỉ cần lưu các thông tin sau cho mỗi nút:

-   `lc[x]`, `rc[x]`: nút con trái, phải;
-   `sz[x]`: số lượng nút lá trong cây con có gốc là $x$.

Khi sử dụng WBLT để cài đặt cây cân bằng, còn cần lưu thông tin liên quan đến giá trị khóa (key) tại mỗi nút:

-   `val[x]`: giá trị khóa tại nút $x$.

Vì chỉ có các nút lá mới thực sự lưu trữ giá trị khóa, nên thông tin lưu ở các nút khác được hợp nhất từ các nút con của chúng để thuận tiện cho việc truy vấn sau này.

Ví dụ, một cách hợp nhất thường dùng là lưu giá trị khóa lớn hơn trong hai nút con vào nút hiện tại. Như vậy, mỗi nút lưu giá trị khóa lớn nhất của tất cả các nút lá trong cây con có gốc là nó. Dựa trên điều này, phương pháp cập nhật thông tin nút như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:push-up"
    ```

Tất nhiên, nếu cần, cũng có thể cài đặt hàm `push_down(x)` tương ứng.

### Các hàm bổ trợ

Ngoài việc duy trì thông tin nút cơ bản, WBLT thường còn cần cài đặt các hàm bổ trợ sau để quản lý bộ nhớ:

-   `new_node()`: tạo nút mới;
-   `del_node(x)`: xóa nút $x$;
-   `new_leaf(v)`: tạo nút lá mới có giá trị khóa là $v$;
-   `join(x, y)`: nối cây con, tức là lấy $x$, $y$ làm nút con trái, phải tương ứng để tạo nút mới $z$;
-   `cut(x)`: tách cây con, tức là lấy hai nút con của nút $x$ và xóa nút $x$.

Nếu việc cài đặt WBLT phụ thuộc nhiều vào tách và nối cây con, nó sẽ tạo ra khá nhiều nút mới và giải phóng một lượng tương đương nút cũ. Nếu không thu hồi kịp thời các nút cũ không còn dùng, không gian bộ nhớ sẽ không còn tuyến tính nữa. Dưới đây là cài đặt bằng mảng cho các hàm bổ trợ này:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:helper"
    ```

Sau khi đóng gói xong các hàm bổ trợ này, cài đặt bằng mảng và cài đặt bằng con trỏ sẽ không còn khác biệt trong các hàm tiếp theo.

### Khái niệm cân bằng

Đối với một cây, ta có thể định nghĩa **độ cân bằng** của nó tại một nút không phải lá $x$ là

$$
\rho(x) = \dfrac{\min\{w(T_{\operatorname{left}(x)}),w(T_{\operatorname{right}(x)})\}}{w(T_x)}.
$$

Trong đó, $T_x$ biểu thị cây con có gốc là $x$, $w(\cdot)$ biểu thị trọng số của cây con (số lượng nút lá của nó), còn $\operatorname{left}(x)$ và $\operatorname{right}(x)$ lần lượt biểu thị nút con trái và phải của $x$. Đặc biệt, tại nút lá quy định $\rho(x)=1/2$.

Với $\alpha\in(0,1/2]$, nếu tại một nút $x$ nào đó có độ cân bằng $\rho(x)\ge\alpha$, thì nút đó được gọi là **$\alpha$‑cân bằng**. Nếu mọi nút của cây đều $\alpha$‑cân bằng, thì cây được gọi là **$\alpha$‑cân bằng**. Tập hợp các cây như vậy được ký hiệu là $BB[\alpha]$. Một cây là **$\alpha$‑cân bằng** khi và chỉ khi nó là một nút lá, hoặc gốc của nó $\alpha$‑cân bằng và cả cây con trái lẫn cây con phải của nó đều $\alpha$‑cân bằng.

Một lợi ích hiển nhiên khi cây là $\alpha$‑cân bằng là chiều cao của nó là $O(\log n)$. Điều này là do mỗi bước di chuyển từ nút lá lên phía gốc, số lượng nút lá trong cây con tăng lên ít nhất $1/(1-\alpha)$ lần so với ban đầu, nên chỉ có thể di chuyển $O(\log_{\frac{1}{1-\alpha}}n) = O(\log n)$ lần. Điều này đảm bảo trong cây $\alpha$‑cân bằng, độ phức tạp của một lần truy vấn luôn chặt chẽ là $O(\log n)$, và hằng số của thuật toán tỷ lệ nghịch với $\log(1/(1-\alpha))$ (cơ số $2$). Khi $\alpha$ nằm trong khoảng hợp lý được nêu dưới đây, hằng số này xấp xỉ $2\sim 3.5$.

WBLT thường dùng phép xoay hoặc phép gộp để duy trì cân bằng. Với cả hai cách cài đặt WBLT, độ phức tạp cho một thao tác chèn, xóa đơn lẻ đều chặt chẽ là $O(\log n)$. Tuy nhiên, khác với [Treap](./treap.md) có độ ưu tiên cố định, cấu trúc của WBLT không có tính duy nhất, do đó cấu trúc cây thu được khi duy trì bằng hai cách là không giống nhau, mặc dù điều này không ảnh hưởng đến việc sử dụng chúng. Tất nhiên, việc duy trì cân bằng cũng có thể áp dụng chiến lược tương tự [Scapegoat Tree](./sgt.md), dùng tái cấu trúc để đạt độ phức tạp khấu hao (amortized) $O(\log n)$, nhưng như vậy sẽ làm mất đi các ưu điểm như khả năng bền bỉ hóa và thao tác trên đoạn của WBLT, nên không được khuyến khích.

Dưới đây lần lượt giới thiệu phương pháp duy trì cân bằng thông qua phép xoay và phép gộp, đồng thời cài đặt các hàm duy trì cân bằng và thao tác gộp tương ứng. Sau khi đóng gói xong các hàm này, hai cách duy trì cân bằng cây sẽ không còn khác biệt trong phần cài đặt cây cân bằng cụ thể sau đó. Hơn nữa, dù dùng cách nào, độ phức tạp thời gian của một thao tác duy trì cân bằng đơn lẻ đều là $O(1)$, và độ phức tạp của một lần gộp cây $T_1$ và cây $T_2$ đều là $O\left(\left|\log\dfrac{w(T_1)}{w(T_2)}\right|\right)$.

???+ info "Ký hiệu lược bỏ trọng số"
    Để duy trì cân bằng của cây, chỉ cần giữ lại thông tin trọng số của các cây con. Vì vậy, để tiện trình bày, hai phần thảo luận về duy trì cân bằng dưới đây sẽ dùng chung ký hiệu cho cây và trọng số của nó. Chẳng hạn, trọng số của cây con $x$ cũng được ký hiệu bằng $x$, thay vì $w(x)$. Tương tự, cây thu được khi gộp cây con $x$ và $y$ cũng được biểu thị bằng trọng số của nó, viết trực tiếp là cây $x+y$.

### Duy trì thông qua phép xoay

Thao tác xoay của WBLT hoàn toàn giống với [thao tác xoay của Treap](./treap.md#xoay-rotate), có thể áp dụng chiến lược xoay hoàn toàn nhất quán với Treap. Tất nhiên, bản thân phép xoay cũng có thể được xem là quá trình phân phối lại trọng số các cây con, nên cũng có thể thực hiện bằng cách tách và nối cây con. Kết quả của hai cách cài đặt là hoàn toàn giống nhau, nhưng cách cài đặt thứ hai thuận tiện hơn cho việc bền bỉ hóa WBLT.

???+ example "Code tham khảo"
    === "Không dùng phép nối"
        ```cpp
        --8<-- "docs/ds/code/wblt/wblt-1.cpp:rotate-not-by-joining"
        ```
    
    === "Dùng phép nối"
        ```cpp
        --8<-- "docs/ds/code/wblt/wblt-1.cpp:rotate-by-joining"
        ```

Giả sử sau một thao tác chỉnh sửa cây nào đó, ta đang khôi phục cân bằng của cây theo hướng từ dưới lên. Hiện tại, hai cây con trái phải $x$ và $y$ không còn cân bằng với nhau, nhưng bản thân chúng đều cân bằng. Không mất tính tổng quát, giả sử cây con phải $y$ quá nhẹ, tức là $y<\alpha(x+y)$. Lúc này, hình dạng của cây như hình cây bên trái trong hình vẽ.

![](images/wblt-balance.svg)

Một chiến lược duy trì cân bằng đơn giản là xoay $x$ lên vị trí nút gốc, khi đó nút con phải ban đầu $w$ của nó sẽ cùng với $y$ trở thành cây con phải của cây mới, còn nút con trái ban đầu $z$ của nó trở thành cây con trái của cây mới. Điều này tương đương với việc chuyển trọng số của $w$ ở phía bên trái cây ban đầu sang phía bên phải. Nếu trọng số của $w$ phù hợp, thao tác như vậy có thể khôi phục cân bằng của cây. Cây thu được như vậy chính là cây bên phải trong hình vẽ.

Tuy nhiên, nếu bản thân $w$ quá nặng, thao tác như vậy có thể đã chuyển quá nhiều trọng số sang cây con phải, dẫn đến cây con trái ở cây mới quá nhẹ, tức là $z<\alpha(x+y)$. Đối với trường hợp này, vì trọng số của cả cây con $z$ và cây con $y$ đều quá nhỏ, chỉ có thể xét tách $w$ thành hai cây con, lần lượt nối với $z$ và $y$ để trở thành hai cây con của cây mới. Điều này tương đương với việc trước tiên xoay nút $w$ lên vị trí nút $x$, rồi xoay nó lên vị trí nút gốc. Tương tự, có thể kỳ vọng cây thu được theo cách này đạt được cân bằng, hình dạng như cây ở giữa trong hình vẽ.

Hai chiến lược xoay này lần lượt được gọi là xoay đơn (single rotation) và xoay kép (double rotation). Việc lựa chọn chiến lược xoay đơn hay xoay kép chủ yếu phụ thuộc vào tỷ trọng của cây con $w$ so với cây con $x$, tức là tồn tại ngưỡng $\beta$ sao cho:

-   Khi $w\le\beta x$, nên chọn chiến lược xoay đơn;
-   Khi $w>\beta x$, nên chọn chiến lược xoay kép.

Điểm khó nằm ở việc chọn ngưỡng $\beta$, điều này đòi hỏi một số tính toán cụ thể. Blum và Mehlhorn đã chứng minh rằng, với các tham số[^wrong-range]

$$
\alpha\in\left(\dfrac{2}{11},1-\dfrac{\sqrt{2}}{2}\right]\approx(0.182,0.292],~\beta=\frac{1}{2-\alpha},
$$

có thể duy trì sự cân bằng của WBLT bị mất cân bằng do một lần chèn hoặc xóa đơn lẻ thông qua chiến lược kết hợp xoay đơn và xoay kép nêu trên.

??? note "Chứng minh"
    Cần chứng minh rằng nếu cây bị mất cân bằng sau một lần chèn hoặc xóa đơn lẻ, thì có thể khôi phục cân bằng của nó bằng chiến lược trên. Kết hợp với hình minh họa ở trên, đặt
    
    $$
    \rho_1 = \dfrac{y}{x+y}, ~\rho_2 = \dfrac{w}{x}, ~\rho_3 = \dfrac{v}{w}.
    $$
    
    Khi đó, ta có $\rho_1<\alpha\le\rho_2,\rho_3\le 1-\alpha$. Ở đây còn có một điều kiện ẩn về miền giá trị của $\rho_1$:
    
    -   Nếu mất cân bằng do chèn một phần tử gây ra, thì phải có
    
        $$
        \dfrac{y}{x-1+y} \ge \alpha \implies \rho_1 \ge \dfrac{\alpha y}{y+\alpha} \ge \dfrac{\alpha}{1+\alpha}.
        $$
    -   Nếu mất cân bằng do xóa một phần tử gây ra, thì phải có
    
        $$
        \dfrac{y+1}{x+y+1} \ge \alpha \implies \rho_1 \ge \dfrac{\alpha y}{y+1-\alpha} \ge \dfrac{\alpha}{2-\alpha}.
        $$
    
    Vì với $0<\alpha<1/2$, luôn có $\alpha/(2-\alpha)<\alpha/(1+\alpha)$, nên việc xóa phần tử sẽ gây ra mất cân bằng nghiêm trọng hơn so với thêm phần tử, đặc biệt là đối với trường hợp kích thước cây rất nhỏ.
    
    Tiếp theo, thao tác khôi phục cân bằng chia làm hai trường hợp:
    
    ??? note "Trường hợp 1: $w$ không quá nặng, tức là khi $\rho_2\le\beta$, xoay đơn"
        Trước hết, $z$ và $w+y$ cân bằng. Điều này là vì
        
        $$
        \left(1-\dfrac{\alpha}{2-\alpha}\right)\alpha+\dfrac{\alpha}{2-\alpha} \le \dfrac{w+y}{x+y} = (1-\rho_1)\rho_2+\rho_1 < (1-\alpha)\dfrac{1}{2-\alpha}+\alpha.
        $$
        
        Biểu thức vế trái luôn lớn hơn $\alpha$ khi $\alpha\in(0,1)$, còn biểu thức vế phải luôn không lớn hơn $(1-\alpha)$ khi $\alpha\in(0,1-\sqrt{2}/2]$.
        
        Thứ hai, $w$ và $y$ cân bằng. Tương tự, xét
        
        $$
        \dfrac{y}{w+y} = \dfrac{\rho_1}{(1-\rho_1)\rho_2+\rho_1}.
        $$
        
        Một mặt, với mọi $\alpha\in(0,(3-\sqrt{5})/2)$, ta có
        
        $$
        \dfrac{y}{w+y} < \dfrac{\alpha}{(1-\alpha)\alpha+\alpha} < 1-\alpha.
        $$
        
        Mặt khác, với mọi $\alpha\in(0,1/3)$, ngoại trừ trường hợp xóa phần tử và $y=1$, đều có
        
        $$
        \rho_1 \ge \min\left\{\dfrac{\alpha}{1+\alpha},\dfrac{2\alpha}{3-\alpha}\right\} = \dfrac{2\alpha}{3-\alpha},
        $$
        
        do đó, ta có
        
        $$
        \dfrac{y}{w+y} \ge \dfrac{\dfrac{2\alpha}{3-\alpha}}{\left(1-\dfrac{2\alpha}{3-\alpha}\right)\dfrac{1}{2-\alpha}+\dfrac{2\alpha}{3-\alpha}} > \alpha.
        $$
        
        Cuối cùng, xét trường hợp còn lại, tức là khi xóa phần tử và $y=1$. Trường hợp dễ mất cân bằng nhất xảy ra khi $x=\lfloor 2/\alpha\rfloor-2$ và $w=\lfloor\beta x\rfloor$. Cây có thể khôi phục cân bằng khi và chỉ khi
        
        $$
        \dfrac{1}{1+\lfloor\beta x\rfloor}\ge\alpha \iff \lfloor\beta x\rfloor\le\dfrac{1}{\alpha}-1 \iff \beta x < \dfrac{1}{\alpha} \iff x < \dfrac{2}{\alpha}-1.
        $$
        
        Và điều này luôn đúng. Điều này hoàn tất chứng minh cho trường hợp này. Lưu ý rằng chứng minh của trường hợp cuối cùng sử dụng tính chất trọng số luôn là số nguyên, nên không thể gộp chung vào phần thảo luận trước đó.
    
    ??? note "Trường hợp 2: $w$ quá nặng, tức là khi $\rho_2>\beta$, xoay kép"
        Trước hết, $z+u$ và $v+y$ cân bằng. Điều này là vì
        
        $$
        \dfrac{\alpha}{2-\alpha}+\left(1-\dfrac{\alpha}{2-\alpha}\right)\dfrac{1}{2-\alpha}\alpha < \dfrac{v+y}{x+y} = \rho_1+(1-\rho_1)\rho_2\rho_3 <\alpha+(1-\alpha)^3
        $$
        
        Biểu thức vế trái luôn lớn hơn $\alpha$ khi $\alpha\in(0,1)$, biểu thức vế phải luôn nhỏ hơn $(1-\alpha)$ khi $\alpha\in(0,(3-\sqrt{5})/2)$.
        
        Sau đó, $z$ và $u$ cân bằng. Điều này là vì với $\alpha\in(0,1)$, luôn đúng rằng
        
        $$
        \alpha=\dfrac{\dfrac{1}{2-\alpha}\alpha}{1-\dfrac{1}{2-\alpha}(1-\alpha)}<\dfrac{u}{z+u} = \dfrac{\rho_2(1-\rho_3)}{1-\rho_2\rho_3} <\dfrac{(1-\alpha)^2}{1-(1-\alpha)\alpha} < 1-\alpha.
        $$
        
        Cuối cùng, $v$ và $y$ cân bằng. Tương tự các trường hợp khác, xét
        
        $$
        \dfrac{y}{v+y} = \dfrac{\rho_1}{\rho_1+(1-\rho_1)\rho_2\rho_3}.
        $$
        
        Một mặt, với mọi $\alpha\in(0,1-\sqrt{2}/2]$, đều có
        
        $$
        \dfrac{y}{v+y} < \dfrac{\alpha}{\alpha+(1-\alpha)\dfrac{1}{2-\alpha}\alpha} \le 1-\alpha.
        $$
        
        Mặt khác,
        
        $$
        \dfrac{y}{v+y} \ge \dfrac{\rho_1}{\rho_1+(1-\rho_1)(1-\alpha)^2}.
        $$
        
        Biểu thức vế phải không nhỏ hơn $\alpha$ khi và chỉ khi
        
        $$
        \rho_1 \ge \dfrac{\alpha(1-\alpha)}{1+\alpha(1-\alpha)}.
        $$
        
        Nếu mất cân bằng do chèn gây ra, thì $\rho_1\ge \alpha/(1+\alpha)$, hiển nhiên đúng. Ngược lại, tình huống phức tạp hơn một chút:
        
        -   Khi $y\ge 3$, $\rho_1\ge 3\alpha/(4-\alpha)$, và $3\alpha/(4-\alpha)\ge\alpha(1-\alpha)/(1+\alpha(1-\alpha))$ đúng với mọi $\alpha\in[1-\sqrt{3}/2,1)$;
        -   Khi $y=2$, trường hợp dễ mất cân bằng nhất xảy ra khi $x=\lfloor 3/\alpha\rfloor-3$, $w=\lfloor(1-\alpha)x\rfloor$ và $v=\lfloor(1-\alpha)w\rfloor$, lúc này $y/(v+y)\ge\alpha$ đúng với mọi $\alpha\in(3/22,1)$;
        -   Khi $y=1$, trường hợp dễ mất cân bằng nhất xảy ra khi $x=\lfloor 2/\alpha\rfloor-2$, $w=\lfloor(1-\alpha)x\rfloor$ và $v=\lfloor(1-\alpha)w\rfloor$, lúc này $y/(v+y)\ge\alpha$ đúng với mọi $\alpha\in(2/11,1)$.
        
        Phần thảo luận cho hai trường hợp cuối cũng sử dụng tính chất trọng số của mọi nút đều là số nguyên.
    
    Tổng hợp cả hai trường hợp, khi $\alpha\in(2/11,1-\sqrt{2}/2]$, chiến lược kết hợp xoay đơn và xoay kép nói trên có thể đảm bảo sự cân bằng của cây.
    
    Từ phân tích trên có thể thấy, trường hợp khó giữ cân bằng nhất xảy ra khi xóa nút khỏi một cây có kích thước nhỏ. Ngoài $\beta=1/(2-\alpha)$, để chứng minh tính đúng đắn của các lựa chọn tham số khác, cũng có thể lặp lại quá trình trên, chỉ cần điều chỉnh tương ứng một số bất đẳng thức được sử dụng.

Sau đó, Hirai và Yamamoto đã xác định hoàn chỉnh toàn bộ phạm vi khả thi của $(\alpha,\beta)$ thông qua chứng minh bằng máy, kết quả là một hình hai chiều khá phức tạp:

![](images/wblt-param-range.svg)

Trong bài báo của mình, họ khuyến nghị sử dụng chiến lược sau để duy trì cân bằng:

-   Khi $x>3y$, đánh giá là mất cân bằng;
-   Khi $w\le 2z$, chọn chiến lược xoay đơn, ngược lại chọn chiến lược xoay kép.

Lý do là đây là chiến lược duy nhất trong phạm vi tham số khả thi có thể biểu diễn bằng số nguyên đơn giản, qua đó tránh được tổn thất hiệu năng do phép toán dấu phẩy động gây ra. Chiến lược họ khuyến nghị tương đương với việc chọn $(\alpha,\beta)=(1/4,2/3)$. Trong thực tế, có thể chọn tham số phù hợp tùy theo tình huống cụ thể.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:too-heavy"
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:balance"
    ```

Sau khi cài đặt chiến lược duy trì cân bằng, thuật toán gộp hai cây trở nên rất đơn giản. Vẫn giả sử $x>y$, chiến lược gộp như sau:

-   Nếu cây con phải $y$ rỗng, trả về trực tiếp cây con trái $x$;
-   Nếu hai cây con trái phải $x$ và $y$ đã cân bằng, tức là $y\ge\alpha(x+y)$, nối trực tiếp hai cây con;
-   Ngược lại, gộp cây con phải $w$ của $x$ với $y$, nối cây con trái $z$ với kết quả gộp đó, và điều chỉnh cân bằng của cây mới.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:merge-by-balancing"
    ```

Có thể chứng minh rằng cách làm này giữ được cân bằng cho cây sau khi gộp, và độ phức tạp của thao tác này là $O(|\log(x/y)|)$.

??? note "Chứng minh tính cân bằng và độ phức tạp"
    Chỉ cần xét trường hợp $y$ quá nhẹ, tức là $y<\alpha(x+y)$. Lúc này, gộp $w$ và $y$ trước, sau đó nối $z$ và $w+y$. Cần chứng minh rằng chỉ cần điều chỉnh cân bằng tại gốc cây là có thể đảm bảo cân bằng cho cả cây. Giả sử cây con trái và phải của cây $w+y$ lần lượt là $c$ và $d$, và cây con trái và phải của $c$ lần lượt là $a$ và $b$. Việc điều chỉnh cân bằng tại gốc cây có thể chia làm ba trường hợp:
    
    ??? note "Trường hợp 1: $z$ và $w+y$ đã cân bằng, không cần điều chỉnh thêm, tức là $z\ge\alpha(x+y)$"
        Theo định nghĩa cân bằng, các cây con $z$ và $w+y$ đều cân bằng, và chúng cũng cân bằng với nhau, nên toàn bộ cây cũng cân bằng.
    
    ??? note "Trường hợp 2: $z$ quá nhẹ và $c$ không quá nặng, có thể khôi phục cân bằng bằng xoay đơn, tức là $z<\alpha(x+y)$ và $c\le\beta(w+y)$"
        Lúc này, vì $z$ và $w$ cân bằng, nhưng $y$ quá nhẹ so với $x = z+w$, nên trọng số của cây con $z$ thỏa mãn
        
        $$
        \alpha(1-\alpha)(x+y) <  \alpha(z+w) \le z \le \alpha(x+y) .
        $$
        
        Còn trọng số của $c$ thì thỏa mãn
        
        $$
        \alpha(w+y) \le c \le \beta(w+y).
        $$
        
        Từ đó, $z$ và $c$ cân bằng với nhau chỉ cần
        
        $$
        \dfrac{\alpha}{1-\alpha}<\dfrac{1-\alpha}{\alpha}\alpha<\dfrac{c}{z}=\dfrac{w+y}{z}\dfrac{c}{w+y} < \dfrac{1-\alpha(1-\alpha)}{\alpha(1-\alpha)}\beta\le\dfrac{1-\alpha}{\alpha},
        $$
        
        điều này đòi hỏi
        
        $$
        \beta\le \dfrac{(1-\alpha)^2}{1-\alpha(1-\alpha)}.
        $$
        
        Và $z+c$ cùng $d$ cân bằng với nhau chỉ cần
        
        $$
        \alpha\le (1-\beta)(1-\alpha)\le \dfrac{d}{w+y}\dfrac{w+y}{x+y}  = \dfrac{d}{x+y} < \dfrac{d}{c+d} \le 1-\alpha,
        $$
        
        điều này đòi hỏi
        
        $$
        \beta \le \dfrac{1-2\alpha}{1-\alpha}.
        $$
    
    ??? note "Trường hợp 3: $z$ quá nhẹ và $c$ quá nặng, có thể khôi phục cân bằng bằng xoay kép, tức là $z<\alpha(x+y)$ và $c>\beta(w+y)$"
        Tương tự trường hợp 2, ta có
        
        $$
        \begin{aligned}
        \alpha(1-\alpha)(x+y) < z &\le \alpha(x+y),\\
        \beta(w+y)<c &\le (1-\alpha)(w+y),\\
        \alpha c\le a,b &\le (1-\alpha)c.
        \end{aligned}
        $$
        
        Từ đó, $z$ và $a$ cân bằng với nhau chỉ cần
        
        $$
        \dfrac{\alpha}{1-\alpha}\le\dfrac{1-\alpha}{\alpha}\beta\alpha\le\dfrac{a}{z} = \dfrac{w+y}{z}\dfrac{a}{c+d} < \dfrac{1-\alpha(1-\alpha)}{\alpha(1-\alpha)}(1-\alpha)^2,
        $$
        
        điều này đòi hỏi
        
        $$
        \beta\ge\dfrac{\alpha}{(1-\alpha)^2}.
        $$
        
        Tiếp theo, $b$ và $d$ cân bằng với nhau chỉ cần
        
        $$
        \dfrac{\alpha}{1-\alpha}\le\dfrac{\beta}{1-\beta}\alpha \le \dfrac{b}{d} = \dfrac{c}{d}\dfrac{b}{c} \le \dfrac{1-\alpha}{\alpha}(1-\alpha) < \dfrac{1-\alpha}{\alpha},
        $$
        
        điều này đòi hỏi
        
        $$
        \beta\ge\dfrac{1}{2-\alpha}.
        $$
        
        Cuối cùng, $z+a$ và $b+d$ cân bằng với nhau chỉ cần
        
        $$
        \alpha<(1-\alpha)(1-(1-\alpha)^2)\le\frac{b+d}{x+y} = \dfrac{w+y}{x+y}\dfrac{b+d}{w+y} < (1-\alpha(1-\alpha))(1-\beta\alpha) \le 1-\alpha,
        $$
        
        điều này đòi hỏi
        
        $$
        \beta\ge\dfrac{\alpha}{1-\alpha+\alpha^2}.
        $$
    
    Tổng hợp cả ba trường hợp, chỉ cần
    
    $$
    0<\alpha\le 1-\dfrac{\sqrt{2}}{2},~\dfrac{1}{2-\alpha}\le\beta\le\dfrac{1-2\alpha}{1-\alpha},
    $$
    
    là có thể đảm bảo cây sau khi gộp có thể điều chỉnh về trạng thái cân bằng bằng chiến lược kết hợp xoay đơn và xoay kép. Điều này hiển nhiên bao hàm phạm vi tham số nêu trong bài.
    
    Cuối cùng, giải thích ngắn gọn vì sao độ phức tạp của thuật toán này là $O(|\log(x/y)|)$. Trong quy trình gộp, nếu $y$ quá nhẹ so với $x$, ta thử gộp với cây con phải của $x$; quá trình này tiếp tục cho đến khi cây con có gốc là một nút hậu duệ nào đó của $x$ cân bằng với $y$. Vì mỗi lần đi sâu xuống một tầng, trọng số cây con giảm xuống không quá $(1-\alpha)$ lần ban đầu, nên nhiều nhất chỉ cần $\log_{\frac{1}{1-\alpha}}(x/y)$ lần lặp là tìm được cây con cân bằng với $y$. Do đó, thuật toán gộp này gọi $O(|\log(x/y)|)$ lần thuật toán cân bằng[^merge-complexity-cmp], nên độ phức tạp cũng là $O(|\log(x/y)|)$.
    
    Mặc dù không rõ ràng, nhưng lập luận này phụ thuộc vào một kết luận: trong quá trình liên tục lấy cây con phải, $y$ sẽ không chuyển từ quá nhẹ so với cây con bên trái thành quá nặng so với nó chỉ sau một lần lặp. Điều này là do phạm vi trọng số của cây con có thể cân bằng với $y$ nằm giữa $\alpha y/(1-\alpha)$ và $(1-\alpha)y/\alpha$. Vì vậy, nếu chỉ trong một lần lặp mà chuyển từ $y$ quá nhẹ thành $y$ quá nặng, thì trọng số cây con của $x$ trong lần lặp đó phải giảm xuống ít nhất $\alpha^2/(1-\alpha)^2$ lần ban đầu. Tuy nhiên, trong một lần lặp đơn lẻ, trọng số cây con tối đa chỉ có thể giảm xuống $\alpha$ lần ban đầu, mà trong phạm vi của $\alpha$ nêu trên thì $\alpha>\alpha^2/(1-\alpha)^2$. Điều này chứng tỏ tình huống giả định trước đó là không thể xảy ra, sau một lần lặp nào đó nhất định sẽ xảy ra trường hợp $y$ cân bằng với một cây con nào đó của $x$.

### Duy trì thông qua phép gộp

Gộp hai cây con là, trong điều kiện đảm bảo giá trị khóa của cây con trái luôn không lớn hơn giá trị khóa của cây con phải, tạo một cây mới sao cho thông tin tất cả các nút lá của nó chính là hợp thông tin các nút lá của cây con trái và phải, đồng thời đảm bảo cây cân bằng.

Để làm điều này, có chiến lược sau[^more-join]: (vẫn giả sử $x\ge y$)

-   Nếu cây con phải $y$ rỗng, trả về trực tiếp cây con trái $x$;
-   Nếu hai cây con trái phải $x$ và $y$ đã cân bằng, tức là $y\ge\alpha(x+y)$, nối trực tiếp hai cây con;
-   Ngược lại, cây con phải $y$ quá nhẹ, nhưng nếu cây con trái $z$ của $x$ và $w+y$ có thể cân bằng, tức là $z\ge\alpha(x+y)$, thì gộp $w$ và $y$ trước, sau đó gộp $z$ và $w+y$;
-   Ngược lại, cả $z$ và $y$ đều quá nhẹ, lúc này trước tiên cần gộp $z$ và cây con trái $u$ của $w$, sau đó gộp cây con phải $v$ của $w$ và $y$, rồi **gộp** kết quả của hai lần gộp lại thành cây mới.

So sánh chiến lược này với chiến lược cân bằng ở trên, có thể thấy cách tổ hợp các nút trong hai trường hợp sau lần lượt tương tự kết quả của xoay đơn và xoay kép trong chiến lược cân bằng trước đó, chỉ khác ở chỗ thay việc nối cây con bằng phép gộp.

Có thể chứng minh rằng, khi

$$
0<\alpha \le 1-\dfrac{\sqrt{2}}{2}\approx 0.292
$$

thì cây thu được theo cách này luôn cân bằng, và độ phức tạp của thao tác như vậy là $O(|\log(x/y)|)$. Nói cách khác, chi phí gộp hai cây không liên quan đến kích thước tuyệt đối của hai cây, mà chỉ liên quan đến kích thước tương đối của chúng.

??? note "Chứng minh tính cân bằng và độ phức tạp"
    Giả sử khi gộp hai cây con có trọng số lần lượt là $x$ và $y$, số lần cần nối trực tiếp hai cây con là $\tau(x,y)$. Nói một cách chặt chẽ, cần chứng minh rằng khi $0<\alpha\le 1-\sqrt{2}/2$, tồn tại hằng số $C>0$ sao cho với mọi $x\ge y>0$, đều có
    
    $$
    \tau(x,y) \le 1+C\log^+\dfrac{\alpha x}{(1-\alpha)^2y},
    $$
    
    trong đó $\log^+ x = \max\{0,\log x\}$; hơn nữa, với mọi $x/y\le(1-\alpha)/\alpha$, đều có $\tau(x,y)=1$. Thực tế, hằng số trong công thức có thể chọn là
    
    $$
    C = -\dfrac{2}{\log(1-\alpha)}.
    $$
    
    Điều này cho thấy độ phức tạp của thuật toán gộp là $O(|\log(x/y)|)$.
    
    Để chứng minh cây thu được từ thuật toán gộp luôn cân bằng và biểu thức độ phức tạp trên đúng, cần sử dụng quy nạp. Với mọi điểm lưới ở góc phần tư thứ nhất $(x,y)\in\mathbf N^2_+$, có thể gán thứ tự từ điển theo $(x+y,|x-y|)$, đây hiển nhiên là một thứ tự tốt (well-ordering) trên tập hợp đó, nên có thể quy nạp theo thứ tự này. Điểm cơ sở quy nạp là $(x,y)=(1,1)$, lúc này cả hai cây con đều chỉ có một nút lá, cây con thu được khi nối trực tiếp tất nhiên là cân bằng, và $\tau(x,y)=1$, phù hợp với công thức trên. Dưới đây giả sử quy nạp tiến hành đến $(x,y)$, và kết luận đúng với mọi điểm đứng trước $(x,y)$. Điều này chia làm ba trường hợp:
    
    ??? note "Trường hợp 1: Cây $x$ và $y$ cân bằng, tức là $y\ge\alpha(x+y)$"
        Lúc này, cây thu được khi nối trực tiếp cũng cân bằng, và chỉ gọi thuật toán nối cây một lần, nên có $\tau(x,y)=1$.
    
    ??? note "Trường hợp 2: Cây $y$ quá nhẹ, nhưng $z$ không quá nhẹ, tức là $y<\alpha(x+y)\le z$"
        Lúc này, trước tiên gộp $w$ và $y$, sau đó gộp $z$ và $w+y$, nên
        
        $$
        \tau(x,y) = \tau(w,y) + \tau(z,w+y).
        $$
        
        Theo giả thiết quy nạp, cây con $w+y$ đã cân bằng. Đối với bước gộp thứ hai, thực ra có thể chứng minh trực tiếp $z$ và $w+y$ cân bằng:
        
        $$
        \alpha \le \dfrac{z}{z+(w+y)} = \dfrac{z}{x+y} < \dfrac{z}{z+w} \le 1-\alpha.
        $$
        
        Do đó, gộp $z$ và $w+y$ thực chất là nối trực tiếp hai cây con, có $\tau(z,w+y) = 1$. Vì vậy, cây thu được cuối cùng cũng cân bằng.
        
        Bây giờ ước lượng độ lớn của $\tau(w,y)$. Vì $y<(\alpha/(1-\alpha))x$ và $\alpha x\le w\le(1-\alpha)x$, nên qua đánh giá bất đẳng thức ta có
        
        $$
        \dfrac{\alpha}{1-\alpha}<1-\alpha=\dfrac{\alpha x}{(\alpha/(1-\alpha))x}< \dfrac{w}{y} \le \dfrac{(1-\alpha)x}{y}.
        $$
        
        Điều này cho thấy $w$ và $y$ mất cân bằng chỉ xảy ra khi $w>y$, do đó ta có
        
        $$
        \begin{aligned}
        \tau(w,y) &\le 1+C\log^+\dfrac{\alpha w}{(1-\alpha)^2y} \le 1+C\log^+\dfrac{\alpha x}{(1-\alpha)y} \\
        &= 1 + C\log(1-\alpha) + C\log^+\dfrac{\alpha x}{(1-\alpha)^2y}.
        \end{aligned}
        $$
        
        Đẳng thức ở bước cuối cùng đúng vì $x/y>(1-\alpha)/\alpha$.
        
        Vì vậy, ta có
        
        $$
        \tau(x,y) \le 2 + C\log(1-\alpha) + C\log^+\dfrac{\alpha x}{(1-\alpha)^2y}.
        $$
    
    ??? note "Trường hợp 3: Cả cây $y$ và $z$ đều quá nhẹ, tức là $y,z<\alpha(x+y)$"
        Lúc này, trước tiên gộp $z$ và $u$, rồi gộp $v$ và $y$, cuối cùng gộp $z+u$ và $v+y$. Do đó,
        
        $$
        \tau(x,y) = \tau(z,u) + \tau(v,y) + \tau(z+u,v+y).
        $$
        
        Tương tự các trường hợp trước, có thể ước lượng tỷ số trọng số của hai cây con ở mỗi bước gộp.
        
        Vì $z,y<\alpha(x+y)$, nên $w>(1-2\alpha)(x+y)$. Đồng thời, sử dụng điều kiện cân bằng, ta có $\alpha\le z/x,w/x,u/w,v/w\le 1-\alpha$. Điều này cho thấy
        
        $$
        \begin{aligned}
        \dfrac{\alpha}{1-\alpha}<\dfrac{\alpha}{1-\alpha}\frac{1}{1-\alpha}\le \dfrac{z}{u} &= \dfrac{z}{w}\dfrac{w}{u} < \dfrac{\alpha}{1-2\alpha}\dfrac{1}{\alpha} \le \dfrac{1-\alpha}{\alpha},\\
        \dfrac{\alpha}{1-\alpha}\le\alpha\dfrac{1-2\alpha}{\alpha}< \dfrac{v}{y} &= \dfrac{v}{w}\dfrac{w}{y} \le (1-\alpha)\dfrac{(1-\alpha)x}{y} = (1-\alpha)^2\dfrac{x}{y}.
        \end{aligned}
        $$
        
        Đối với số hạng cuối cùng, ta có
        
        $$
        \dfrac{z+u}{v+y} = \dfrac{x+y}{v+y}-1 = \dfrac{x+y}{y}\dfrac{y}{v+y} - 1 < (1-\alpha)\left(\dfrac{x}{y}+1\right)-1 < (1-\alpha)\dfrac{x}{y}.
        $$
        
        Ngược lại, ta có
        
        $$
        \dfrac{z+u}{v+y} = \dfrac{x+y}{v+y}-1 \ge \dfrac{x+y}{(1-\alpha)^2x+y}-1 > \dfrac{1}{(1-\alpha)^3+\alpha}-1 > \dfrac{\alpha}{1-\alpha}.
        $$
        
        Sử dụng các bất đẳng thức này, có thể chỉ ra cây thu được cuối cùng tất yếu cân bằng. Theo giả thiết quy nạp, gộp $z$ và $u$, gộp $v$ và $y$, đều có thể đảm bảo cây thu được cân bằng. Hơn nữa, trong đó bước đầu gộp $z$ và $u$ thực tế là nối trực tiếp hai cây. Đối với việc gộp cây $z+u$ và cây $v+y$, lại có hai trường hợp con:
        
        -   Nếu $z+u\le v+y$, thì tỷ số trọng số của chúng lớn hơn hẳn $\alpha/(1-\alpha)$, do đó có thể nối trực tiếp, kết quả là cân bằng;
        -   Ngược lại, tỷ số trọng số của chúng tất yếu nhỏ hơn hẳn $x/y$, nhưng $(z+u)+(v+y)=x+y$, nên $|(z+u)-(v+y)|<|x-y|$, xét theo thứ tự từ điển đã nêu ở trên, trường hợp này cũng có thể áp dụng giả thiết quy nạp, kết quả cũng là cân bằng.
        
        Áp dụng tiếp giả thiết quy nạp, ta có:
        
        $$
        \begin{aligned}
        \tau(z,u) &= 1,\\
        \tau(v,y) &\le 1+C\log^+\dfrac{\alpha x}{y},\\
        \tau(z+u,v+y) &\le 1 + C\log^+\dfrac{\alpha x}{(1-\alpha)y}.
        \end{aligned}
        $$
        
        Cộng trực tiếp ba bất đẳng thức lại sẽ làm hệ số trước số hạng logarit trở thành $2C$, không thể hoàn thành quy nạp. Do đó, ở đây cần một ước lượng tinh tế hơn.
        
        Khi $\min\{v/y,(z+u)/(v+y)\}\le(1-\alpha)/\alpha$, trong $\tau(v,y)$ và $\tau(z+u,v+y)$ tất yếu có một số hạng bằng $1$, nên ta có
        
        $$
        \begin{aligned}
        \tau(v,y) + \tau(z+u,v+y) &\le 2 + C\log^+\dfrac{\alpha x}{(1-\alpha)y}\\
        &= 2 + C\log(1-\alpha) + C\log^+\dfrac{\alpha x}{(1-\alpha)^2y}.
        \end{aligned}
        $$
        
        Ngược lại, phải có
        
        $$
        \begin{aligned}
        \tau(v,y) + \tau(z+u,v+y) 
        &\le 2 + C\log^+\dfrac{\alpha v}{(1-\alpha)^2y} + C\log^+\dfrac{\alpha(z+u)}{(1-\alpha)^2(v+y)}\\
        &= 2 + C\log\dfrac{\alpha}{(1-\alpha)^2} + C\log^+\dfrac{\alpha v(z+u)}{(1-\alpha)^2y(v+y)}.
        \end{aligned}
        $$
        
        Với $0<\alpha\le 1-\sqrt{2}/2$, ta có
        
        $$
        \dfrac{\alpha}{(1-\alpha)^2} < 1-\alpha.
        $$
        
        Hơn nữa, ta có
        
        $$
        \begin{aligned}
        \dfrac{v(z+u)}{y(v+y)} &= \left(\dfrac{v+y}{y}-1\right)\left(\dfrac{x+y}{y}\dfrac{y}{v+y} - 1\right) \\
        &= \dfrac{x+y}{y} + 1 -\dfrac{x+y}{y}\dfrac{y}{v+y}-\dfrac{v+y}{y} < \dfrac{x}{y}.
        \end{aligned}
        $$
        
        Điều này cho thấy, đối với trường hợp sau này, cũng có
        
        $$
        \tau(v,y) + \tau(z+u,v+y) < 2 + C\log(1-\alpha) + C\log^+\dfrac{\alpha x}{(1-\alpha)^2y}.
        $$
        
        Độ phức tạp gộp tổng thể là
        
        $$
        \tau(x,y) \le 3 + C\log(1-\alpha) + C\log^+\dfrac{\alpha x}{(1-\alpha)^2y}.
        $$
    
    Tổng hợp mọi trường hợp, ta có
    
    $$
    \tau(x,y) \le 3 + C\log(1-\alpha) + C\log^+\dfrac{\alpha x}{(1-\alpha)^2y}.
    $$
    
    Do đó, chỉ cần chọn $2+C\log(1-\alpha)\le 0$ là có thể hoàn thành phép quy nạp về độ phức tạp. Một lựa chọn hiển nhiên là
    
    $$
    C = -\dfrac{2}{\log(1-\alpha)}.
    $$
    
    Hằng số này cho thấy, khi gộp hai cây, số lần nối trực tiếp cây con xấp xỉ không vượt quá hai lần hiệu chiều cao của hai cây.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:merge"
    ```

Sử dụng chiến lược gộp này, cũng có thể duy trì cân bằng của cây rất dễ dàng: khi mất cân bằng, chỉ cần gộp trực tiếp cây con trái và phải là được.

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:balance-by-merging"
    ```

Vì kích thước của hai cây cần tái cân bằng luôn gần như cân bằng, nên độ phức tạp của việc duy trì cân bằng là $O(1)$.

## Các thao tác cơ bản trên cây cân bằng

Sử dụng các hàm đã cài đặt ở trên, WBLT có thể hỗ trợ tất cả các thao tác cơ bản của cây cân bằng. Phần này lấy đa tập hợp (multiset) làm ví dụ để thảo luận về phương pháp cài đặt cây cân bằng bằng WBLT.

### Dựng cây

Thao tác dựng cây rất giống với cây phân đoạn (Segment Tree), chỉ cần đệ quy chia đôi đoạn xuống dưới, cho đến khi độ dài đoạn bằng $1$ thì đặt thông tin cần duy trì lên nút lá, khi quay lui thì hợp nhất thông tin đoạn.

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-2.cpp:build"
    ```

Độ phức tạp thời gian là $O(n)$.

### Chèn và xóa

Đối với thao tác chèn, cần bắt đầu đệ quy từ nút gốc đi xuống, cho đến khi tìm được nút lá có trọng số nhỏ nhất trong số các nút lá có trọng số lớn hơn hoặc bằng phần tử cần chèn, sau đó tạo mới hai nút: một nút dùng để lưu giá trị mới chèn vào, nút còn lại làm cha mới của hai nút lá để thay thế vị trí của nút lá nhỏ nhất này, rồi nối hai nút lá này vào nút cha đó. Khi quay lui, cần duy trì cân bằng của cây.

![](./images/wblt-insert-delete.svg)

Như hình vẽ, muốn chèn phần tử có giá trị $4$ vào cây bên trái. Trước tiên tìm nút lá có giá trị $5$, sau đó tạo mới nút lá $4$ và nút không phải lá $\text{d}$, rồi nối $4$ và $5$ vào $\text{d}$. Khi đó ta thu được cây bên phải.

Đối với thao tác xóa, xét quá trình ngược lại của quá trình trên. Tức là tìm một nút lá có trọng số bằng giá trị cần xóa, xóa nó và nút cha của nó, đồng thời dùng nút con còn lại của nút cha thay thế vị trí nút cha. Khi quay lui, cũng cần duy trì cân bằng của cây.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:insert-remove"
    ```

Lưu ý cách xử lý cây rỗng. Nếu không muốn xử lý cây rỗng, có thể chèn sẵn phần tử $\infty$ vào trong cây.

Độ phức tạp thời gian của cả hai thao tác đều là $O(\log n)$.

### Truy vấn thứ hạng

Vì hình dạng của WBLT rất giống cây phân đoạn (Segment Tree), nên việc truy vấn thứ hạng có thể sử dụng cách tương tự tìm kiếm nhị phân trên cây phân đoạn: nếu giá trị lớn nhất của cây con trái lớn hơn hoặc bằng giá trị cần tìm thì nhảy sang nút con trái; ngược lại, nhảy sang nút con phải, đồng thời cộng thêm trọng số của cây con trái vào đáp án.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:rank"
    ```

Độ phức tạp thời gian là $O(\log n)$.

### Truy vấn theo thứ hạng

Vẫn sử dụng tư tưởng tìm kiếm nhị phân trên cây phân đoạn, chỉ khác là ở đây so sánh trọng số của các nút.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:kth-element"
    ```

Độ phức tạp thời gian là $O(\log n)$.

### Tìm phần tử đứng trước, đứng sau

Chỉ cần kết hợp hai chức năng trên là được.

Cài đặt tham khảo như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:prev-next"
    ```

Nếu muốn cài đặt trực tiếp, cần chú ý các nút có giá trị khóa giống nhau có thể được lưu ở nhiều nút lá.

### Thao tác tách

Thao tác tách của WBLT tương tự [Treap không xoay](./treap.md#tách-split), dựa vào kích thước cây con hoặc trọng số để quyết định đệ quy tách cây con trái hoặc cây con phải xuống dưới. Điểm khác biệt là WBLT cần **gộp** các cây con được tách ra để duy trì sự cân bằng cho các cây sau khi tách.

Cài đặt tham khảo cho việc tách theo kích thước cây con như sau:

???+ example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-2.cpp:split"
    ```

Độ phức tạp thời gian là $O(\log n)$.

??? note "Chứng minh độ phức tạp"
    Số tầng đệ quy đi xuống hiển nhiên không vượt quá chiều cao cây, là $O(\log n)$. Cần chứng minh rằng độ phức tạp của việc gộp riêng các cây con được tách ra ở hai phía trái phải là $O(\log n)$. Không mất tính tổng quát, chỉ xét các cây con ở phía bên trái, vì phía bên phải đối xứng. Giả sử các cây con được tách ra ở phía bên trái từ dưới lên trên lần lượt là $T_1,T_2,\cdots,T_\ell$, số lượng các cây con này thỏa $\ell\in O(\log n)$. Quá trình gộp có thể mô tả như sau: bắt đầu từ $T'_1=T_1$, gộp $T'_{i-1}$ với $T_i$ để được $T'_i$, thực hiện đệ quy cho đến khi gộp hết tất cả các cây con. Tổng độ phức tạp của việc gộp có thể biểu diễn là
    
    $$
    \sum_{i=2}^\ell \tau(T_i,T'_{i-1}),
    $$
    
    trong đó $\tau(T_i,T'_{i-1})$ là độ phức tạp khi gộp $T_i$ và $T'_{i-1}$ lại với nhau.
    
    Nếu luôn có $w(T_i)\ge w(T'_{i-1})$, thì theo biểu thức độ phức tạp gộp hai cây con, ta có
    
    $$
    \tau(T_i,T'_{i-1}) \in O\left(\log\dfrac{w(T_i)}{w(T'_{i-1})}\right) \subseteq O\left(\log\dfrac{w(T'_i)}{w(T'_{i-1})}\right).
    $$
    
    Vì hằng số trong các ký hiệu $O$ lớn này đều nhất quán, nên có thể cộng trực tiếp và triệt tiêu dạng sai phân (telescoping).
    
    Tuy nhiên, cần chú ý rằng $w(T_i)\ge w(T'_{i-1})$ không phải lúc nào cũng đúng, vì $T'_{i-1}$ được tách ra từ cây con phải tương ứng của $T_i$ trong cây ban đầu, mà cây con phải này có thể lớn hơn cây con trái $T_i$. Mặc dù vậy, ngay cả khi $T'_{i-1}$ lớn hơn $T_i$, với tư cách là một phần của cây con phải, trọng số $w(T'_{i-1})$ cũng sẽ không vượt quá $(1-\alpha)/\alpha$ lần $w(T_i)$, điều này có nghĩa là lúc này $T'_{i-1}$ và $T_i$ nhất định cân bằng, độ phức tạp gộp là $O(1)$.
    
    Tổng hợp cả hai trường hợp này lại, độ phức tạp của một lần gộp đơn lẻ có thể viết là
    
    $$
    \tau(T_i,T'_{i-1}) \in O\left(\log\dfrac{w(T'_i)}{w(T'_{i-1})}\right) + O(1).
    $$
    
    Từ đó, tổng độ phức tạp của việc gộp là
    
    $$
    O\left(\sum_{i=2}^\ell\left( 1+\log\dfrac{w(T'_i)}{w(T'_{i-1})}\right) \right) \subseteq O(\ell+\log w(T'_\ell)) \subseteq O(\log n).
    $$
    
    Điều này cũng chứng tỏ tổng độ phức tạp của thuật toán tách là $O(\log n)$.

## Cài đặt tham khảo

Bài viết này đã giới thiệu cách dùng WBLT để thực hiện các thao tác cơ bản của cây cân bằng. Dưới đây là [Bài mẫu cây cân bằng thông thường](https://loj.ac/p/104) được cài đặt bằng WBLT.

??? example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-1.cpp:full-text"
    ```

Sử dụng phép gộp và tách, cũng có thể cài đặt cây cân bằng đảo đoạn (Literary Balanced Tree). Dưới đây là [Bài mẫu cây cân bằng đảo đoạn](https://loj.ac/p/105) được cài đặt bằng WBLT, cần truyền nhãn lười (lazy tag) xuống khi truy cập nút theo hướng đi xuống.

??? example "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/wblt/wblt-2.cpp:full-text"
    ```

Lưu ý WBLT cần lượng không gian gấp đôi; khi liên quan đến tách và gộp, cần chú ý thu gom rác (garbage collection), thu hồi kịp thời các nút không còn dùng, nếu không không gian bộ nhớ sẽ không tuyến tính.

## Tài liệu tham khảo và chú thích

-   [Weight-balanced tree - Wikipedia](https://en.wikipedia.org/wiki/Weight-balanced_tree)
-   Nievergelt, J.; Reingold, E. M. (1973). "Binary Search Trees of Bounded Balance". SIAM Journal on Computing. 2: 33–43.
-   Blum, Norbert; Mehlhorn, Kurt (1980). "On the average number of rebalancing operations in weight-balanced trees". Theoretical Computer Science. 11 (3): 303–320.
-   Hirai, Y.; Yamamoto, K. (2011). "Balancing weight-balanced trees". Journal of Functional Programming. 21 (3): 287.
-   Blelloch, Guy E.; Ferizovic, Daniel; Sun, Yihan (2016), "Just Join for Parallel Ordered Sets", Symposium on Parallel Algorithms and Architectures, Proc. of 28th ACM Symp. Parallel Algorithms and Architectures (SPAA 2016), ACM, pp. 253–264.
-   Straka, Milan. (2011). "Adams’Trees Revisited: Correctness Proof and Efficient Implementation." International Symposium on Trends in Functional Programming. Berlin, Heidelberg: Springer Berlin Heidelberg.

[^wrong-range]: Phạm vi tham số $\alpha < 1-\dfrac{\sqrt{2}}{2},~\beta=\dfrac{1-2\alpha}{1-\alpha}$ được đưa ra trong bài báo gốc của Nievergelt và Reingold là sai. Bài báo của Hirai và Yamamoto đã cung cấp phản ví dụ tương ứng; vấn đề chủ yếu xuất hiện ở một số cây rất nhỏ, dẫn đến toàn bộ chứng minh quy nạp bị mất hiệu lực. Tất nhiên, trong thi đấu thuật toán thực tế, rất khó tạo ra bộ test có thể đánh bại các tham số sai này, nên trong thực hành có lẽ sẽ không ảnh hưởng quá lớn.

[^merge-complexity-cmp]: Vì một thao tác cân bằng đơn lẻ nhiều nhất tương đương với việc nối hai lần cây con, hơn nữa khi hai cây con cuối cùng đã cân bằng vẫn cần gọi thêm một lần thuật toán nối cây con, nên nếu tính theo số lần gọi thuật toán nối cây con, hằng số của thao tác gộp cài đặt dựa trên cân bằng và thuật toán cân bằng bằng cách gộp trực tiếp dưới đây là nhất quán với nhau.

[^more-join]: Qua chứng minh ở phần sau có thể thấy: trong trường hợp thứ ba, $z$ và $w+y$ luôn cân bằng; trong trường hợp thứ tư, $z$ và $u$ luôn cân bằng. Chúng đều có thể nối trực tiếp mà không cần gộp.
