Cây AA là một cấu trúc dữ liệu dạng cây cân bằng dùng để lưu trữ và truy xuất hiệu quả dữ liệu có thứ tự, được giáo sư Arne Andersson giới thiệu vào năm 1993 trong bài báo "Balanced search trees made simple", với mục đích thiết kế là giảm bớt các trường hợp khác nhau cần xem xét ở cây đỏ-đen. Cây AA có thể thực hiện tìm kiếm, chèn và xóa trong thời gian $O(\log N)$. Dưới đây là một ví dụ về cây AA.

![aa-tree-1](images/aa-tree-1.svg)

Cây AA là một biến thể của cây đỏ-đen. Khác với cây đỏ-đen, nút đỏ trên cây AA chỉ có thể là nút con phải. Điều này khiến cây AA mô phỏng cây 2-3 thay vì cây 2-3-4, từ đó đơn giản hóa đáng kể các thao tác duy trì cân bằng. Thuật toán duy trì của cây đỏ-đen cần xem xét bảy trường hợp khác nhau để cân bằng cây đúng cách.

![red-black tree](images/aa-tree-2.svg)

Vì nút đỏ chỉ có thể là nút con phải, cây AA chỉ cần xem xét hai trường hợp.

![aa-tree](images/aa-tree-3.svg)

## Định nghĩa

Cây AA tuân theo các quy tắc tương tự như cây đỏ-đen, nhưng bổ sung thêm một quy tắc mới, **đó là nút đỏ không được xuất hiện với vai trò là con trái**.

1.  Mỗi nút có thể có màu đỏ hoặc đen.
2.  Nút gốc luôn có màu đen.
3.  Nút lá (NULL) luôn có màu đen.
4.  Cả hai nút con của một nút đỏ đều phải có màu đen, tức là không có hai nút đỏ liền kề nhau.
5.  Mỗi đường đi từ nút gốc đến nút NULL đều có cùng số lượng nút đen.
6.  Nút đỏ chỉ có thể là nút con phải.

## Duy trì cân bằng

Mỗi nút của cây AA duy trì một trường **level**, tương tự như mỗi nút của cây đỏ-đen duy trì một trường color ("RED" hoặc "BLACK"). Quy định về level thỏa mãn 5 điều kiện sau:

1.  Level của mỗi nút lá là 1.

2.  Level của mỗi con trái bằng level của nút cha trừ đi 1.

3.  Level của mỗi con phải bằng level của nút cha hoặc bằng level của nút cha trừ đi 1.

4.  Level của mỗi cháu phải nhỏ hơn nghiêm ngặt so với level của nút ông.

5.  Mỗi nút có level lớn hơn 1 đều có hai nút con.

![aa-tree-4](images/aa-tree-4.svg)

### Liên kết ngang (Horizontal Link)

Liên kết có level của nút con bằng với level của nút cha được gọi là **liên kết ngang**, tương tự như liên kết đỏ trong cây đỏ-đen. Cho phép có liên kết ngang bên phải đơn lẻ, nhưng không cho phép các liên kết ngang bên phải liên tiếp; không cho phép liên kết ngang bên trái. Những ràng buộc này chặt chẽ hơn so với cây đỏ-đen, do đó việc cài đặt duy trì cân bằng của cây AA đơn giản hơn nhiều so với cây đỏ-đen.

![aa-tree-5](images/aa-tree-5.svg)

Các thao tác chèn và xóa có thể tạm thời làm cho cây AA mất cân bằng (tức là vi phạm bất biến của cây AA). Để khôi phục cân bằng chỉ cần hai thao tác khác nhau: "**skew**" (làm nghiêng) và "**split**" (tách). "Skew" là phép xoay phải một cây con có chứa liên kết ngang bên trái để thay thế bằng một cây con có chứa liên kết ngang bên phải. "Split" là phép xoay trái và tăng level, để thay thế một cây con có chứa hai hoặc nhiều liên kết ngang bên phải liên tiếp thành một cây con chứa ít liên kết ngang bên phải liên tiếp hơn. Việc cài đặt chèn và xóa giữ cân bằng trở nên đơn giản hơn bằng cách dựa vào các thao tác "skew" và "split" để chỉ sửa đổi cây khi cần thiết, thay vì để hàm gọi quyết định có thực hiện "skew" hay "split" hay không.

### split (Xoay trái)

Xuất hiện chuỗi liên kết ngang hướng sang phải liên tiếp (ba nút con liên tiếp hướng sang phải thuộc cùng một level, nút R và nút X đều là nút đỏ).

Lúc này xoay trái nút *T*, coi các nút có level nhỏ hơn hoặc bằng level này như một cây con.

1.  Con phải của gốc cây con trở thành gốc cây con mới;
2.  Gốc cây con ban đầu trở thành con trái của gốc cây con mới;
3.  Level của gốc cây con mới tăng thêm 1.

![aa-tree-split](images/aa-tree-split.svg)

???+ note "Cài đặt mã giả"
    $$
    \begin{array}{ll}
    1 & \textbf{function } \text{split}(\text{root}) \\
    2 & \qquad \textbf{if } \text{root}\rightarrow\text{right}\rightarrow\text{right}\rightarrow\text{level} == \text{root}\rightarrow\text{level} \\
    3 & \qquad\qquad \text{rotate\_left}(\text{root}) \\
    4 & \textbf{end function}
    \end{array}
    $$

### skew (Xoay phải)

Xuất hiện liên kết ngang hướng sang trái (hai nút liên tiếp hướng sang trái thuộc cùng một level).

Xoay phải nút *T*, coi các nút có level nhỏ hơn hoặc bằng level này như một cây con.

1.  Con trái của gốc cây con trở thành gốc cây con mới;
2.  Gốc cây con ban đầu trở thành con phải của gốc cây con mới.

![aa-tree-skew](images/aa-tree-skew.svg)

???+ note "Cài đặt mã giả"
    $$
    \begin{array}{ll}
    1 & \textbf{function } \text{skew}(\text{root}) \\
    2 & \qquad \textbf{if } \text{root}\rightarrow\text{left}\rightarrow\text{level} == \text{root}\rightarrow\text{level} \\
    3 & \qquad\qquad \text{rotate\_right}(\text{root}) \\
    4 & \textbf{end function}
    \end{array}
    $$

## Các thao tác trên cây AA

Bản thân cây AA là một cây tìm kiếm nhị phân, nên thao tác tìm kiếm giống như các cây tìm kiếm nhị phân khác. Thao tác chèn và xóa tương tự như cây *AVL*: trước tiên chèn hoặc xóa khóa trong cây, sau đó đi ngược theo đường tìm kiếm về gốc và tái cấu trúc cây trong quá trình đó.

### Chèn

???+ note "Cài đặt mã giả"
    $$
    \begin{array}{ll}
    1 & \textbf{function } \text{insert}(\text{root}, \text{add}) \\
    2 & \qquad \textbf{if } \text{root} == \text{NULL} \\
    3 & \qquad\qquad \text{root} \gets \text{add} \\
    4 & \qquad \textbf{else if } \text{add}\rightarrow\text{key} < \text{root}\rightarrow\text{key} \qquad // \text{nếu cho phép trùng lặp dùng } <= \\ 
    5 & \qquad\qquad \text{insert}(\text{root}\rightarrow\text{left}, \text{add}) \\
    6 & \qquad \textbf{else if } \text{add}\rightarrow\text{key} > \text{root}\rightarrow\text{key} \\
    7 & \qquad\qquad \text{insert}(\text{root}\rightarrow\text{right}, \text{add}) \\
    8 & \qquad \textbf{end if} \\
    9 & \qquad \text{// nếu không cho phép trùng lặp, thực hiện skew và split trên mỗi level} \\
    10 & \qquad \text{skew}(\text{root}); \\
    11 & \qquad \text{split}(\text{root}); \\
    12 & \textbf{end function}
    \end{array}
    $$

### Xóa

Quá trình xóa tương tự như các cây tìm kiếm nhị phân cân bằng khác: trước tiên chuyển việc xóa một nút trong thành việc xóa một nút lá. Cách cụ thể là thay thế nút trong đó bằng nút tiền nhiệm hoặc kế nhiệm gần nhất của nó. Vì mọi nút có level lớn hơn 1 trong cây AA đều có hai nút con, nút tiền nhiệm hoặc kế nhiệm sẽ nằm ở level 1, nên việc xóa nút ở level 1 tương đối đơn giản.

???+ note "Cài đặt mã giả"
    $$
    \begin{array}{ll}
    1 &  \text{//To rebalance the tree} \\
    2 &  \textbf{if} \ \text{root->left->level} < \text{root->level} -1 \ \textbf{or} \ \text{root->right->level} < \text{root->level} -1 \\
    3 &  \{ \\
    4 & \qquad \textbf{if} \ \text{root->right->level} > \text{--root->level} \\
    5 & \qquad \{ \\
    6 & \qquad\qquad \text{root->right->level} \gets \text{root->level} \\
    7 & \qquad \} \\
    8 & \qquad \text{skew}(\text{root}) \\
    9 & \qquad \text{skew}(\text{root->right}) \\
    10 & \qquad \text{skew}(\text{root->right->right}) \\
    11 & \qquad \text{split}(\text{root}) \\
    12 & \qquad \text{split}(\text{root->right}) \\
    13 &  \} \\
    \end{array}
    $$

## Hiệu năng

Hiệu năng của cây AA tương đương với hiệu năng của cây đỏ-đen. Mặc dù cây AA có số lần xoay nhiều hơn cây đỏ-đen, nhưng thuật toán đơn giản hơn, nên hiệu năng của cả hai gần tương đương nhau. Hiệu năng của cây đỏ-đen ổn định hơn trong mọi trường hợp, còn cây AA thường phẳng hơn, điều này giúp cây AA có tốc độ tìm kiếm nhỉnh hơn một chút.

## Tài liệu tham khảo

1.  [AA tree - Wikipedia](https://en.wikipedia.org/wiki/AA_tree)
2.  [Introduction to AA trees](https://iq.opengenus.org/aa-trees/)
3.  [AA tree - Visualization](https://kubokovac.eu/gnarley-trees/AAtree.html)
4.  [CMSC 420 Lecture 6: 2-3, Red-black, and AA trees](https://www.cs.umd.edu/class/fall2019/cmsc420-0201/Lects/lect06-aa.pdf)
