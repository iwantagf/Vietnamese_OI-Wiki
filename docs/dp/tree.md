author: aaron20100919

Quy hoạch động (DP) trên cây là quy hoạch động được thực hiện trên cấu trúc cây. Do tính chất đệ quy vốn có của cây, DP trên cây thường được cài đặt bằng đệ quy.

## Cơ bản

Hãy lấy bài toán dưới đây làm ví dụ để giới thiệu quy trình chung của DP trên cây.

???+ note "Bài tập ví dụ [Luogu P1352 Bữa tiệc không có cấp trên](https://www.luogu.com.cn/problem/P1352)"
    Một trường đại học có $n$ nhân viên, được đánh số từ $1 \sim n$. Giữa họ có quan hệ cấp bậc, tức là mối quan hệ của họ giống như một cái cây với gốc là hiệu trưởng, nút cha là cấp trên trực tiếp của nút con. Hiện tại có một bữa tiệc kỷ niệm thành lập trường, mỗi khi mời được một nhân viên đến dự tiệc sẽ tăng thêm một lượng chỉ số niềm vui là $a_i$. Tuy nhiên, nếu cấp trên trực tiếp của một nhân viên nào đó đã đến dự tiệc, thì nhân viên đó nhất quyết không chịu đến dự tiệc. Vì vậy, hãy lập trình tính xem nên mời những nhân viên nào để chỉ số niềm vui là lớn nhất, tìm chỉ số niềm vui lớn nhất đó.

Ta đặt $f(i,0/1)$ đại diện cho lời giải tối ưu của cây con có gốc là $i$ (chiều thứ hai bằng 0 đại diện cho $i$ không tham gia bữa tiệc, bằng 1 đại diện cho $i$ tham gia bữa tiệc).

Đối với mỗi trạng thái, đều tồn tại hai lựa chọn (trong đó các $x$ dưới đây đều là con của $i$):

-   Khi cấp trên không tham gia bữa tiệc, cấp dưới có thể tham gia hoặc không tham gia, lúc này ta có $f(i,0) = \sum\max \{f(x,1),f(x,0)\}$;
-   Khi cấp trên tham gia bữa tiệc, cấp dưới đều không tham gia, lúc này ta có $f(i,1) = \sum{f(x,0)} + a_i$.

Ta có thể dùng DFS để cập nhật lời giải tối ưu cho nút hiện tại khi quay lui về tầng trên.

```cpp
--8<-- "docs/dp/code/tree/tree_1.cpp"
```

Trạng thái của DP trên cây thường là lời giải tối ưu của nút hiện tại. Trước tiên dùng DFS duyệt tất cả các lời giải tối ưu của cây con, sau đó truyền lên cho nút cha của cây con đó để chuyển trạng thái, cuối cùng giá trị tại nút gốc chính là lời giải tối ưu cần tìm.

### Bài tập

-   [HDU 2196 Computer](https://acm.hdu.edu.cn/showproblem.php?pid=2196)

-   [POJ 1463 Strategic game](http://poj.org/problem?id=1463)

-   [\[POI2014\]FAR-FarmCraft](https://www.luogu.com.cn/problem/P3574)

## Knapsack trên cây { #balo-trên-cây }

Bài toán Knapsack trên cây, nói một cách đơn giản, chính là sự kết hợp giữa bài toán Knapsack và DP trên cây.

???+ note "Bài tập ví dụ [Luogu P2014 CTSC1997 Chọn môn học](https://www.luogu.com.cn/problem/P2014)"
    Hiện có $n$ môn học, số tín chỉ của môn thứ $i$ là $a_i$, mỗi môn học có không hoặc một môn học tiên quyết, những môn có môn tiên quyết cần phải học xong môn tiên quyết của nó mới có thể học môn đó.
    
    Một sinh viên cần học $m$ môn học, tìm số tín chỉ tối đa mà sinh viên đó có thể đạt được.
    
    $n,m \leq 300$

Đặc điểm mỗi môn học có tối đa một môn tiên quyết tương tự với đặc điểm một nút trong cây có gốc có tối đa một nút cha.

Do đó, ta có thể nghĩ đến việc dựng cây dựa trên tính chất này, tất cả các môn học sẽ tạo thành một khu rừng. Để thuận tiện xử lý, có thể thêm mới một môn học có $0$ tín chỉ (đặt số hiệu của môn học này là $0$), làm môn tiên quyết cho tất cả các môn học không có môn tiên quyết, như vậy ta đã biến khu rừng thành một cái cây có gốc là môn học số $0$.

Ta đặt $f(u,i,j)$ biểu thị trong cây con có gốc là nút $u$, đã duyệt qua $i$ cây con đầu tiên của nút $u$, chọn $j$ môn học thì đạt được số tín chỉ lớn nhất là bao nhiêu.

Quá trình chuyển trạng thái kết hợp đặc điểm của DP trên cây và [DP Knapsack](./knapsack/basic.md), ta duyệt từng nút con $v$ của nút $u$, đồng thời duyệt số môn học được chọn trong cây con có gốc là $v$, rồi gộp kết quả của cây con vào $u$.

Gọi số nút con của nút $x$ là $s_x$, kích thước cây con có gốc là $x$ là $\textit{siz}_x$, ta có thể viết công thức chuyển trạng thái dưới đây:

$$
f(u,i,j)=\max_{v,k \leq j,k \leq \textit{siz}_v} f(u,i-1,j-k)+f(v,s_v,k)
$$

Chú ý một số điều kiện ràng buộc trong công thức chuyển trạng thái ở trên, những điều kiện ràng buộc này đảm bảo thuật toán sẽ không truy cập vào các trạng thái vô nghĩa.

Sử dụng mảng lăn (rolling array) có thể lược bỏ chiều thứ hai của $f$, chú ý lúc này cần duyệt ngược giá trị của $j$.

Có thể chứng minh rằng độ phức tạp thời gian của cách làm này là $O(nm)$[^note1].

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/tree/tree_2.cpp"
    ```

### Bài tập

-   [「CTSC1997」Chọn môn học](https://www.luogu.com.cn/problem/P2014)

-   [「JSOI2018」Hành động thâm nhập](https://loj.ac/problem/2546)

-   [「SDOI2017」Cây táo](https://loj.ac/problem/2268)

-   [「Codeforces Round 875 Div. 1」Problem D. Mex Tree](https://codeforces.com/contest/1830/problem/D)

## DP đổi gốc

Bài toán DP đổi gốc (Rerooting DP) trong DP trên cây còn được gọi là quét hai lần (hai lần DFS), thường không chỉ định nút gốc, và sự thay đổi của nút gốc sẽ ảnh hưởng đến một số giá trị, ví dụ như tổng độ sâu của các nút con, tổng trọng số nút, v.v.

Thường cần hai lần DFS, lần DFS thứ nhất tiền xử lý các thông tin như độ sâu, tổng trọng số nút, và trong lần DFS thứ hai bắt đầu chạy quy hoạch động đổi gốc.

Tiếp theo hãy cùng làm quen với nội dung này qua một số bài tập ví dụ.

???+ note "Bài tập ví dụ [\[POI2008\]STA-Station](https://www.luogu.com.cn/problem/P3478)"
    Cho một cái cây có $n$ nút, hãy tìm một nút sao cho khi lấy nút này làm gốc, tổng độ sâu của tất cả các nút là lớn nhất.

Ta có thể đặt $u$ là nút hiện tại, $v$ là nút con của nút hiện tại. Trước tiên cần dùng $s_i$ để biểu thị số lượng nút trong cây con có gốc là $i$, và ta có $s_u=1+\sum s_v$. Rõ ràng cần một lần DFS để tính tất cả các $s_i$, lần DFS này tiền xử lý kích thước cây con của mỗi nút.

Xét chuyển trạng thái, đây chính là nơi thể hiện «đổi gốc». Đặt $f_u$ là tổng độ sâu của tất cả các nút khi lấy $u$ làm gốc.

$f_v\leftarrow f_u$ thể hiện việc đổi gốc, tức là chuyển từ lấy $u$ làm gốc sang lấy $v$ làm gốc. Rõ ràng trong quá trình chuyển đổi gốc, việc lấy $v$ làm gốc hay lấy $u$ làm gốc sẽ làm thay đổi độ sâu của các nút trong cây con của chúng. Cụ thể là:

-   Tất cả các nút nằm trên cây con của $v$ đều có độ sâu giảm đi một, vậy tổng độ sâu giảm đi $s_v$;

-   Tất cả các nút không nằm trên cây con của $v$ đều có độ sâu tăng thêm một, vậy tổng độ sâu tăng thêm $n-s_v$;

Dựa vào hai điều kiện này ta có thể suy ra công thức chuyển trạng thái $f_v = f_u - s_v + n - s_v=f_u + n - 2 \times s_v$.

Do đó, trong lần DFS thứ hai duyệt toàn bộ cây và chuyển trạng thái $f_v=f_u + n - 2 \times s_v$, ta sẽ tính được tổng độ sâu khi lấy mỗi nút làm gốc. Cuối cùng chỉ cần duyệt một lần qua tổng độ sâu của tất cả các nút gốc là có thể tìm ra đáp án.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/tree/tree_3.cpp"
    ```

### Bài tập

-   [Atcoder Educational DP Contest, Problem V, Subtree](https://atcoder.jp/contests/dp/tasks/dp_v)

-   [Educational Codeforces Round 67, Problem E, Tree Painting](https://codeforces.com/contest/1187/problem/E)

-   [POJ 3585 Accumulation Degree](http://poj.org/problem?id=3585)

-   [\[USACO10MAR\]Great Cow Gathering G](https://www.luogu.com.cn/problem/P2986)

-   [CodeForce 708C Centroids](http://codeforces.com/problemset/problem/708/C)

## Tài liệu tham khảo và chú thích

[^note1]: [Chứng minh độ phức tạp của DP dạng Knapsack gộp cây con - Blog CSDN của LYD729](https://blog.csdn.net/lyd_7_29/article/details/79854245)
