Cây AVL là một loại cây tìm kiếm nhị phân cân bằng. Do phần giới thiệu về AVL trong nhiều giáo trình thuật toán khá dài dòng, nhiều người có ấn tượng rằng cây AVL phức tạp và kém thực tế. Nhưng trên thực tế, nguyên lý của cây AVL rất đơn giản và việc cài đặt cũng không hề phức tạp.

## Tính chất

1.  Cây nhị phân rỗng là một cây AVL
2.  Nếu T là một cây AVL, thì hai cây con trái và phải của nó cũng là cây AVL, đồng thời $|h(ls) - h(rs)| \leq 1$, với h là chiều cao của cây con trái và phải của nó
3.  Chiều cao cây là $O(\log n)$

Hệ số cân bằng: chiều cao cây con phải - chiều cao cây con trái

???+ note "Chứng minh chiều cao cây"
    Gọi $f_n$ là số nút ít nhất có trong một cây AVL chiều cao $n$, khi đó ta có
    
    $$
    f_n=
    \begin{cases}
    1&(n=1)\\
    2&(n=2)\\
    f_{n-1}+f_{n-2}+1& (n>2)
    \end{cases}
    $$
    
    Theo cách giải phương trình sai phân tuyến tính không thuần nhất hệ số hằng, $\{f_n+1\}$ là một dãy Fibonacci. Số hạng tổng quát của $f_n$ ở đây là:
    
    $$
    f_n=\frac{5+2\sqrt{5}}{5}\left(\frac{1+\sqrt{5}}{2}\right)^n+\frac{5-2\sqrt{5}}{5}\left(\frac{1-\sqrt{5}}{2}\right)^n-1
    $$
    
    Dãy Fibonacci tăng theo tốc độ hàm mũ; đối với chiều cao cây $n$, ta có:
    
    $$
    n<\log_{\frac{1+\sqrt{5}}{2}} (f_n+1)<\frac{3}{2}\log_2 (f_n+1)
    $$
    
    Do đó chiều cao của cây AVL là $O(\log f_n)$, trong đó $f_n$ là số nút.

## Quá trình

### Chèn nút

Tương tự như trong BST (Cây tìm kiếm nhị phân), trước tiên thực hiện một lần tìm kiếm thất bại để xác định vị trí chèn, sau khi chèn nút thì dựa vào hệ số cân bằng để quyết định có cần điều chỉnh hay không.

### Xóa nút

Việc xóa tương tự như BST: hoán đổi nút cần xóa với nút kế nhiệm (successor) của nó rồi mới xóa.

Việc xóa sẽ làm thay đổi chiều cao cây cũng như hệ số cân bằng, lúc này cần đi dọc theo đường đi từ nút bị xóa lên đến gốc để điều chỉnh sự thay đổi đó.

### Duy trì cân bằng

Việc chèn hoặc xóa nút có thể phá vỡ tính chất 2 của cây AVL. Do đó, cần duy trì cây dọc theo đường đi từ nút được chèn/xóa lên đến gốc. Nếu một nút nào đó không còn thỏa mãn tính chất 2, vì chỉ chèn/xóa một nút nên ảnh hưởng đến chiều cao cây không quá 1, do đó giá trị tuyệt đối của hệ số cân bằng tại nút đó tối đa là 2. Do tính đối xứng, ở đây chúng ta chỉ xét trường hợp chiều cao cây con trái lớn hơn cây con phải 2 đơn vị, tức là $h(B)-h(E)=2$ trong hình dưới đây. Lúc này, còn cần chia làm hai trường hợp dựa theo mối quan hệ lớn nhỏ giữa $h(A)$ và $h(C)$. Lưu ý rằng vì chúng ta duy trì cân bằng từ dưới lên trên, mọi hậu duệ của nút D vẫn thỏa mãn tính chất 2.

![](./images/avl1.svg)

#### Trường hợp 1: Chiều cao cây tại nút A không nhỏ hơn chiều cao cây tại nút C

Đặt $h(E)=x$, khi đó ta có

$$
\begin{cases}
    h(B)=x+2\\
    h(A)=x+1\\
    x\leq h(C)\leq x+1
\end{cases}
$$

Trong đó $h(C)\geq x$ là do nút B thỏa mãn tính chất 2, nên hiệu giữa $h(C)$ và $h(A)$ không vượt quá 1. Lúc này thực hiện xoay phải một lần tại nút D (thao tác xoay giống với các loại cây tìm kiếm nhị phân cân bằng khác), như hình dưới đây.

![](./images/avl2.svg)

Hiển nhiên chiều cao của các nút A, C, E không thay đổi, và ta có

$$
\begin{cases}
    0\leq h(C)-h(E)\leq 1\\
    x+1\leq h'(D)=\max(h(C),h(E))+1=h(C)+1\leq x+2\\
    0\leq h'(D)-h(A)\leq 1
\end{cases}
$$

Do đó sau khi xoay, các nút B và D cũng thỏa mãn tính chất 2.

#### Trường hợp 2: Chiều cao cây tại nút A nhỏ hơn chiều cao cây tại nút C

Đặt $h(E)=x$, tương tự như trên, ta có

$$
\begin{cases}
    h(B)=x+2\\
    h(C)=x+1\\
    h(A)=x
\end{cases}
$$

Lúc này trước tiên xoay trái một lần tại nút B, sau đó xoay phải một lần tại nút D, như hình dưới đây.

![](./images/avl3.svg)

Hiển nhiên chiều cao của các nút A, E không thay đổi, đồng thời con phải mới của B và con trái mới của D lần lượt là con trái và con phải ban đầu của C, khi đó ta có

$$
\begin{cases}
    x-1\leq h'(rs_B),h'(ls_D)\leq x\\
    0\leq h(A)-h'(rs_B)\leq 1\\
    0\leq h(E)-h'(ls_D)\leq 1\\
    h'(B)=\max(h(A),h'(rs_B))+1=x+1\\
    h'(D)=\max(h(E),h'(ls_D))+1=x+1\\
    h'(B)-h'(D)=0
\end{cases}
$$

Do đó sau khi xoay, các nút B, C, D cũng thỏa mãn tính chất 2.

???+ note "Thao tác duy trì cân bằng: Mã giả"
    $$
    \begin{array}{ll}
    1 &  \textbf{function } \mathrm{MaintainBalance}(p) \\
    2 &  \qquad l \gets ls_p, r \gets rs_p \\
    3 &  \qquad \textbf{if } h(l)-h(r)=2 \\
    4 &  \qquad\qquad \textbf{if } h(ls_l) \ge h(rs_l) \\
    5 &  \qquad\qquad\qquad \mathrm{RightRotate}(p) \\
    6 &  \qquad\qquad \textbf{else} \\
    7 &  \qquad\qquad\qquad \mathrm{LeftRotate}(l) \\
    8 &  \qquad\qquad\qquad \mathrm{RightRotate}(p) \\
    9 &  \qquad \textbf{else if } h(l)-h(r)=-2 \\
    10 &  \qquad\qquad \textbf{if } h(ls_r) \le h(rs_r) \\
    11 &  \qquad\qquad\qquad \mathrm{LeftRotate}(p) \\
    12 &  \qquad\qquad \textbf{else} \\
    13 &  \qquad\qquad\qquad \mathrm{RightRotate}(r) \\
    14 &  \qquad\qquad\qquad \mathrm{LeftRotate}(p) \\
    \end{array}
    $$

Giống như các cây tìm kiếm nhị phân cân bằng khác, các thông tin như chiều cao nút, kích thước cây con trong cây AVL cần được cập nhật khi xoay.

## Các thao tác khác

Các thao tác khác của cây AVL (Predecessor, Successor, Select, Rank, v.v.) giống với cây tìm kiếm nhị phân thông thường.

## Mã nguồn tham khảo

Đoạn mã dưới đây là `Map` được cài đặt bằng cây AVL, tức ánh xạ có thứ tự không trùng lặp khóa:

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/ds/code/avl-tree/AvlTreeMap.hpp"
    ```

## Tài liệu tham khảo khác

Tại [AVL Tree Visualization](https://www.cs.usfca.edu/~galles/visualization/AVLtree.html), bạn có thể quan sát trực quan quá trình duy trì cân bằng của cây AVL.

[Wikipedia -- Cây AVL](https://en.wikipedia.org/wiki/AVL_tree)
