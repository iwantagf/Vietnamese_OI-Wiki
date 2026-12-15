author: Backl1ght

Thuật toán AHU dùng để kiểm tra xem hai cây có gốc có đẳng cấu với nhau hay không.

Một cách phổ biến khác để kiểm tra đẳng cấu cây là [Hash cây](tree-hash.md).

Kiến thức tiên quyết: [Kiến thức cơ bản về cây](tree-basic.md), [Trọng tâm của cây](tree-centroid.md)

Khuyến khích xem kết hợp với các ví dụ được đưa ra trong phần tài liệu tham khảo.

## Định nghĩa đẳng cấu cây

### Đẳng cấu cây có gốc

Đối với hai cây có gốc $T_1(V_1,E_1,r_1)$ và $T_2(V_2,E_2,r_2)$, nếu tồn tại một song ánh $\varphi: V_1 \rightarrow V_2$ sao cho

$$
\forall u,v \in V_1,(u,v) \in E_1 \iff (\varphi(u),\varphi(v))  \in E_2
$$

**và** $\varphi(r_1)=r_2$ thỏa mãn, thì hai cây có gốc $T_1(V_1,E_1,r_1)$ và $T_2(V_2,E_2,r_2)$ được gọi là đẳng cấu.

### Đẳng cấu cây không gốc

Đối với hai cây không gốc $T_1(V_1,E_1)$ và $T_2(V_2,E_2)$, nếu tồn tại một song ánh $\varphi: V_1 \rightarrow V_2$ sao cho

$$
\forall u,v \in V_1,(u,v) \in E_1 \iff (\varphi(u),\varphi(v))  \in E_2
$$

thỏa mãn, thì hai cây không gốc $T_1(V_1,E_1)$ và $T_2(V_2,E_2)$ được gọi là đẳng cấu.

Nói một cách đơn giản, nếu có thể đánh số lại tất cả các nút của cây $T_1$ sao cho cây $T_1$ và cây $T_2$ **hoàn toàn giống nhau**, thì hai cây này được gọi là đẳng cấu.

## Chuyển đổi bài toán

Bài toán đẳng cấu cây không gốc có thể được chuyển đổi thành bài toán đẳng cấu cây có gốc. Cách thực hiện cụ thể như sau:

Đối với hai cây không gốc $T_1(V_1, E_1)$ và $T_2(V_2,E_2)$, trước tiên hãy tìm **tất cả** các trọng tâm của từng cây.

-   Nếu số lượng trọng tâm của hai cây không gốc này khác nhau, thì hai cây này không đẳng cấu.
-   Nếu số lượng trọng tâm của cả hai cây đều là $1$, ký hiệu lần lượt là $c_1$ và $c_2$, thì nếu cây có gốc $T_1(V_1,E_1,c_1)$ và cây có gốc $T_2(V_2,E_2,c_2)$ đẳng cấu, thì hai cây không gốc $T_1(V_1, E_1)$ và $T_2(V_2,E_2)$ đẳng cấu, ngược lại thì không đẳng cấu.
-   Nếu số lượng trọng tâm của cả hai cây đều là $2$, ký hiệu lần lượt là $c_1,c'_1$ và $c_2,c'_2$, thì nếu cây có gốc $T_1(V_1,E_1,c_1)$ và cây có gốc $T_2(V_2,E_2,c_2)$ đẳng cấu **hoặc** cây có gốc $T_1(V_1,E_1,c'_1)$ và cây có gốc $T_2(V_2,E_2,c_2)$ đẳng cấu, thì hai cây không gốc $T_1(V_1, E_1)$ và $T_2(V_2,E_2)$ đẳng cấu, ngược lại thì không đẳng cấu.

Do đó, sau khi chuyển đổi bài toán đẳng cấu cây không gốc sang bài toán đẳng cấu cây có gốc theo cách trên, ta chỉ cần giải quyết bài toán sau.

Nếu có một thuật toán giải quyết bài toán đẳng cấu cây có gốc trong thời gian $O(\left|V\right|)$, thì theo phương pháp trên, ta cũng có thể giải quyết bài toán đẳng cấu cây không gốc trong thời gian $O(\left|V\right|)$.

## Thuật toán AHU naive { #thuật-toán-ahu-ngây-thơ }

Thuật toán AHU naive dựa trên thứ tự dấu ngoặc.

### Nguyên lý 1

Chúng ta biết rằng một dãy ngoặc hợp lệ tương ứng duy nhất với một cây có gốc, và thứ tự dấu ngoặc của một cây được ghép từ thứ tự dấu ngoặc của các cây con của nó. Nếu thay đổi thứ tự ghép các dãy ngoặc của các cây con để thu được một dãy ngoặc mới, thì cây tương ứng với dãy ngoặc mới sẽ đẳng cấu với cây tương ứng với dãy ngoặc ban đầu.

### Nguyên lý 2

Quan hệ đẳng cấu của cây có tính chất bắc cầu. Tức là nếu $T_1$ và $T_2$ đẳng cấu, $T_2$ và $T_3$ đẳng cấu, thì $T_1$ và $T_3$ đẳng cấu.

### Hệ quả

Xét thuật toán đệ quy tìm thứ tự dấu ngoặc của cây, khi quay lui ta ghép các dãy ngoặc của các cây con lại. Khi ghép, ta ghép các dãy có thứ tự từ điển nhỏ hơn trước, và ký hiệu kết quả cuối cùng là $NAME$.

Lấy $NAME$ của cây con có gốc tại nút $r$ làm $NAME$ của nút $r$, ký hiệu là $NAME(r)$. Khi đó, đối với hai cây có gốc $T_1(V_1,E_1,r_1)$ và $T_2(V_2,E_2,r_2)$, nếu $NAME(r_1)=NAME(r_2)$, thì $T_1$ và $T_2$ đẳng cấu.

### Thuật toán đặt tên

???+ note "Cài đặt"
    $$
    \begin{array}{ll}
    1 & \textbf{Input. } \text{A rooted tree }T\\
    2 & \textbf{Output. } \text{The name of rooted tree }T\\
    3 & \text{ASSIGN-NAME(u)}\\
    4 & \qquad \text{if  } u \text{  is a leaf}\\
    5 & \qquad \qquad \text{NAME(} u \text{) = (0)}\\
    6 & \qquad \text{else }\\
    7 & \qquad \qquad \text{for all children } v \text{ of } u\\
    8 & \qquad \qquad \qquad \text{ASSIGN-NAME(}v\text{)}\\
    9 & \qquad \text{sort the names of the children of }u\\
    10 & \qquad \text{concatenate the names of all children of }u\text{ to temp}\\
    11 & \qquad \text{NAME(} u \text{) = (temp)}
    \end{array}
    $$

### Thuật toán AHU

???+ note "Cài đặt"
    $$
    \begin{array}{ll}
    1 & \textbf{Input. } \text{Two rooted trees }T_1(V_1,E_1,r_1)\text{ and }T_2(V_2,E_2,r_2) \\
    2 & \textbf{Output. } \text{Whether these two trees are isomorphic}\\
    3 & \text{AHU}(T_1(V_1,E_1,r_1), T_2(V_2,E_2,r_2))\\
    4 & \qquad \text{ASSIGN-NAME(}r_1\text{)}\\
    5 & \qquad \text{ASSIGN-NAME(}r_2\text{)}\\
    6 & \qquad \text{if  NAME}(r_1) = \text{NAME}(r_2)\\
    7 & \qquad \qquad \text{return true}\\
    8 & \qquad \text{else}\\
    9 & \qquad \qquad \text{return false}
    \end{array}
    $$

### Chứng minh độ phức tạp

Đối với một cây có gốc gồm $n$ nút, giả sử nó có dạng chuỗi (đường thẳng), khi đó độ dài tên của nút có thể lên tới $n$, nên độ phức tạp của thuật toán ASSIGN-NAME là một hằng số lần của $1+2+\cdots+n$, tức là $\Theta(n^2)$. Từ đó, độ phức tạp của thuật toán AHU naive là $O(n^2)$.

## Thuật toán AHU tối ưu

Nhược điểm của thuật toán AHU naive là độ dài $NAME$ của cây có thể quá lớn, chúng ta có thể tối ưu điểm này.

### Nguyên lý 1

Chia cây thành các tầng, các nút ở tầng thứ $i$ có khoảng cách ngắn nhất đến gốc là $i$. $NAME$ của một nút nằm ở tầng thứ $i$ có thể được ghép **chỉ** từ $NAME$ của các nút nằm ở tầng thứ $i+1$.

### Nguyên lý 2

Trong cùng một tầng, $NAME$ của một nút có thể được định danh duy nhất bởi thứ hạng của nó trong tầng đó.

**Lưu ý**, thứ hạng ở đây được xét trên cả hai cây: giả sử nút $u$ nằm ở tầng thứ $i$, thì thứ hạng của nút $u$ bằng số lượng các nút nằm ở tầng thứ $i$ của cả $T_1$ và $T_2$ có $NAME$ nhỏ hơn $NAME(u)$.

### Hệ quả

Chúng ta có thể thay thế $NAME$ ban đầu của nút bằng thứ hạng của nó trong tầng, sau đó thay việc ghép string $NAME$ của các nút bằng việc thêm phần tử vào mảng.

Việc dùng số nguyên và mảng để thay thế cho string như vậy vừa không làm ảnh hưởng đến tính đúng đắn của thuật toán, vừa giảm đáng kể độ phức tạp của thuật toán.

### Chứng minh độ phức tạp

Trước hết, nhận thấy rằng tổng độ dài của các $NAME$ thu được từ việc ghép ở tầng thứ $i$ chính là tổng số nút con của các nút ở tầng thứ $i$, tức là tổng số nút ở tầng thứ $i+1$, sau đây ký hiệu là $L_i$. Bước tiếp theo của thuật toán sẽ coi các $NAME$ này như các string (mảng) và sắp xếp chúng, sau đó thay thế chúng bằng thứ hạng của chúng trong tầng (tức là ánh xạ lại thành một số). Bổ đề sau đây cho biết độ phức tạp của việc sắp xếp $m$ string có tổng độ dài $L$:

1.  Chúng ta có thể sử dụng Sắp xếp cơ số (Radix Sort) để hoàn thành việc sắp xếp trong thời gian $O(L+|\Sigma|)$, trong đó $|\Sigma|$ là kích thước của bảng chữ cái. (Có một số chi tiết cài đặt, xem tài liệu tham khảo)
2.  Chúng ta có thể sử dụng Sắp xếp nhanh (Quicksort) để hoàn thành việc sắp xếp trong thời gian $O(L \log m)$. Ý tưởng sơ lược của chứng minh là chiều cao cây đệ quy của Quicksort là $O(\log m)$, và độ phức tạp để so sánh trực tiếp hai string có độ dài $\ell_1$ và $\ell_2$ là $O(\min\{\ell_1,\ell_2\})$.

Trong thuật toán AHU, kích thước bảng chữ cái của các string ở tầng thứ $i$ tối đa bằng số nút ở tầng thứ $i+1$, tức là $L_i$, vì vậy độ phức tạp của Sắp xếp cơ số là tuyến tính. Dựa vào $\sum_i L_i=O(n)$, và cộng độ phức tạp của mỗi tầng lại, có thể thấy rằng nếu sử dụng Sắp xếp cơ số cho string, thì tổng độ phức tạp của thuật toán là $T(n)=O(n)$. Tương tự, nếu dùng Quicksort để sắp xếp string, thì $T(n)=O(n \log n)$.

## Bài tập ví dụ

[SPOJ-TREEISO](https://www.spoj.com/problems/TREEISO/en/)

Tóm tắt đề bài: Cho hai cây không gốc, hãy kiểm tra xem hai cây có đẳng cấu với nhau hay không.

???+ note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-ahu/tree-ahu_1.cpp"
    ```

## Tài liệu tham khảo

Phần lớn nội dung bài viết này được dịch từ [Paper](http://wwwmayr.in.tum.de/konferenzen/Jass08/courses/1/smal/Smal_Paper.pdf) và [Slide](https://logic.pdmi.ras.ru/~smal/files/smal_jass08_slides.pdf). Các chứng minh trong tài liệu tham khảo sẽ đầy đủ và chặt chẽ hơn, bài viết này đã lược giản một phần.

Về phân tích độ phức tạp của thuật toán AHU cũng như thuật toán sắp xếp cơ số cho string trong thời gian tuyến tính, có thể tham khảo mục 3.2 Radix sorting và Example 3.2 trong cuốn The Design and Analysis of Computer Algorithms.
