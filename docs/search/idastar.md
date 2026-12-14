Kiến thức tiên quyết: [Thuật toán A\*](./astar.md), [Tìm kiếm sâu dần](./iterative.md)

Trang này giới thiệu ngắn gọn về thuật toán IDA\*. IDA\* chính là thuật toán A\* áp dụng kỹ thuật tìm kiếm sâu dần (Iterative Deepening).

## Quá trình

Thuật toán IDA\* là một biến thể của tìm kiếm sâu dần. Trong mỗi lần DFS, tìm kiếm sâu dần giới hạn độ sâu tìm kiếm, còn IDA\* giới hạn chi phí đường đi của một lần DFS.

Trong một lần lặp, thuật toán bắt đầu DFS từ điểm xuất phát $s$, ghi lại chi phí thực tế $g(x)$ để đi đến đỉnh hiện tại $x$, và sử dụng chi phí ước lượng tối thiểu $h(x)$ từ đỉnh đó đến đích để thực hiện cắt tỉa. Nếu tổng chi phí ước lượng để đi đến đích theo đường đi hiện tại

$$
f(x) = g(x) + h(x)
$$

vượt quá ngưỡng $C$, thì dừng việc tìm kiếm trên nhánh đó.

Ngưỡng $C$ được cập nhật động giữa các lần lặp. Ngưỡng ban đầu được lấy bằng giá trị ước lượng tổng chi phí tại điểm xuất phát $h(s)$. Trong một lần lặp, mỗi khi dừng lại do vượt quá ngưỡng, ta ghi lại giá trị nhỏ nhất trong số các tổng chi phí ước lượng của tất cả các đỉnh kế tiếp chưa được thăm. Sau khi kết thúc lần lặp, cập nhật ngưỡng thành giá trị nhỏ nhất này và tiếp tục vòng tìm kiếm tiếp theo.

## Tính chất

Do sử dụng cùng chiến lược cắt tỉa với thuật toán A\*, các phân tích về tính chất của thuật toán A\* cũng áp dụng cho thuật toán IDA\*.

So với thuật toán A\*, thuật toán IDA\* có các ưu điểm sau:

-   Không cần kiểm tra trùng lặp, không cần sắp xếp, thuận lợi cho việc cắt tỉa theo độ sâu.
-   Giảm nhu cầu bộ nhớ. Mỗi lần lặp là một tìm kiếm theo chiều sâu (DFS) có giới hạn về chi phí đường đi trong quá trình tìm kiếm; việc sử dụng DFS giúp giảm mức tiêu thụ bộ nhớ.

Đồng thời, nó cũng có nhược điểm:

-   Tìm kiếm lặp lại. Ngay cả khi hai lần tìm kiếm liên tiếp chỉ chênh lệch rất nhỏ, mỗi lần nới lỏng giới hạn vẫn phải tìm kiếm lại từ đầu.

## Cài đặt

Giả sử $h$ là một hàm đánh giá phù hợp, $s$ là điểm bắt đầu tìm kiếm. Quy trình thuật toán hoàn chỉnh đại khái như sau:

$$
\begin{array}{l}
\textbf{Algorithm. }\textrm{IdaStar}():\\
\textbf{Output. }\text{The shortest path, }\textit{path}\text{, and its cost, }C\text{, if a path exists,}\\
\quad \text{and }\textrm{NOT}\_\textrm{FOUND}\text{, otherwise.}\\
\textbf{Method.}\\
\begin{array}{ll}
1  & C \gets h(s) \\
2  & path \gets [s] \\
3  & \textbf{while }\text{true}\\
4  & \quad t \gets \textrm{Search}(\textit{path},0,C)\\
5  & \quad \textbf{if } t=\text{FOUND}\textbf{ then return }(\textit{path},C) \\
6  & \quad \textbf{if } t=\infty\textbf{ then return }\textrm{NOT}\_\textrm{FOUND} \\
7  & \quad C \gets t
\end{array}\\
\\
\textbf{Sub-Algorithm. }\textrm{Search}(\textit{path},g,C):\\
\textbf{Input. }\text{The current path, }\textit{path}\text{, its cost, }g\text{, and search limit }C.\\
\textbf{Output. }\text{FOUND, if the target node has been reached; }\infty\text{, if all}\\
\quad \text{reachable nodes have been explored; otherwise, the minimum}\\
\quad \text{total cost, }t\text{, among nodes not yet explored.}\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \textit{node} \gets \text{the last element in }\textit{path}\\
2  & f \gets g + h(\textit{node}) \\
3  & \textbf{if } f > C \textbf{ then return } f \\
4  & \textbf{if }\textit{node}\text{ is the target }\textbf{then return }\text{FOUND}\\
5  & \textit{min} \gets \infty \\
6  & \textbf{for }\text{each }\textit{child}\text{ of }\textit{node }\textbf{do}\\
7  & \quad \textbf{if }\textit{child}\text{ not in }\textit{path}\textbf{ then}\\
8  & \quad \quad \text{append }\textit{child}\text{ to }\textit{path}\\
9  & \quad \quad t \gets \text{Search}(\textit{path}, g + \text{Cost}(\textit{node},\textit{child}), C)\\
10 & \quad \quad \textbf{if }t = \text{FOUND}\textbf{ then return }\text{FOUND}\\
11 & \quad \quad \textbf{if }t < \textit{min}\textbf{ then }\textit{min}\gets t\\
12 & \quad \quad \text{remove the last element of }\textit{path}\\
13 & \textbf{return }\textit{min}
\end{array}
\end{array}
$$

## Bài tập ví dụ

???+ example "[Phân số Ai Cập](https://www.luogu.com.cn/problem/P1763)"
    Ở Ai Cập cổ đại, người ta dùng tổng các phân số đơn vị khác nhau từng đôi một (tức $1/a$, $a\in\mathbf{N}_+$) để biểu diễn mọi số hữu tỉ. Ví dụ, $\dfrac{2}{3}=\dfrac{1}{2}+\dfrac{1}{6}$, nhưng không cho phép $\dfrac{2}{3}=\dfrac{1}{3}+\dfrac{1}{3}$, vì trong các số hạng không được phép có các phân số đơn vị giống nhau.
    
    Đối với một phân số $\dfrac{a}{b}$, có rất nhiều cách biểu diễn. Quy định: trong các cách biểu diễn khác nhau của cùng một phân số, cách nào có ít số hạng hơn thì tốt hơn cách có nhiều số hạng hơn; nếu số lượng số hạng bằng nhau, thì phân số nhỏ nhất càng lớn càng tốt. Ví dụ, $\dfrac{19}{45}=\dfrac{1}{5}+\dfrac{1}{6}+\dfrac{1}{18}$ là phương án tối ưu.
    
    Nhập hai số nguyên $a,b$ ($0<a<b<1000$), hãy viết chương trình tính biểu thức tối ưu.

??? note "Ý tưởng giải"
    Bài toán này về mặt lý thuyết có thể giải bằng thuật toán quay lui, nhưng cây tìm kiếm sẽ rất "khủng khiếp" — không những độ sâu không có cận trên rõ ràng, mà số lựa chọn cho mỗi số hạng về lý thuyết cũng là vô hạn. Nói cách khác, nếu dùng duyệt theo chiều rộng (BFS), thậm chí còn không thể mở rộng hết một tầng, vì mỗi tầng đều vô hạn.
    
    Giải pháp là sử dụng tìm kiếm sâu dần: duyệt cận trên độ sâu $C$ từ nhỏ đến lớn, mỗi lần tìm kiếm chỉ xét các đỉnh có độ sâu không vượt quá $C$. Như vậy, chỉ cần độ sâu của nghiệm là hữu hạn, chắc chắn có thể tìm thấy trong thời gian hữu hạn.
    
    Cận trên độ sâu $C$ còn có thể dùng để cắt tỉa. Mở rộng theo thứ tự mẫu số tăng dần, nếu khi mở rộng đến tầng thứ $i$, tổng của $i$ phân số đầu tiên là $\dfrac{c}{d}$, và phân số thứ $i$ là $\dfrac{1}{e}$, thì tiếp theo cần ít nhất
    
    $$
    h = \left(\dfrac{a}{b}-\dfrac{c}{d}\right)/\left(\dfrac{1}{e+1}\right)
    $$
    
    phân số nữa thì tổng mới có thể đạt tới $\dfrac{a}{b}$. Ví dụ, hiện tại đang tìm kiếm đến $\dfrac{19}{45}=\dfrac{1}{5}+\dfrac{1}{100}+\cdots$, thì mỗi phân số phía sau lớn nhất là $\dfrac{1}{101}$, cần ít nhất $\left({\dfrac{19}{45}-\dfrac{1}{5}}\right)/\left({\dfrac{1}{101}}\right)=23$ số hạng thì tổng mới có thể đạt tới $\dfrac{19}{45}$, do đó $22$ lần lặp đầu tiên hoàn toàn sẽ không xét cây con này. Điểm mấu chốt ở đây là: có thể ước lượng cần ít nhất bao nhiêu bước nữa mới ra nghiệm.
    
    Chú ý rằng từ "ít nhất" ở đây thể hiện phép ước lượng mang tính "lạc quan". Giống như thuật toán A\*, một hàm ước lượng tốt cần phải mang tính "lạc quan", nghĩa là nó không được đánh giá cao hơn chi phí thực tế. Thay giới hạn độ sâu $g\le C$ trong tìm kiếm sâu dần bằng giới hạn chặt hơn $g + h \le C$, ta thu được thuật toán IDA\* được bàn đến trong bài viết này. Vì chi phí đường đi trong bài này chính là độ dài của nó, nên thuật toán IDA\* cũng giới hạn độ dài đường đi, chỉ là có thêm phần ước lượng cho số bước còn lại. Trong các bài toán tổng quát hơn, tùy thuộc vào chi phí cụ thể cần tối thiểu hóa, có thể thiết kế các hàm ước lượng khác.
    
    Trong phần cài đặt, ta tối ưu hóa cắt tỉa thêm cho thuật toán IDA\*:
    
    1.  Khi mở rộng đỉnh, mẫu số tiếp theo cần xét ít nhất là $\left(\dfrac{a}{b}-\dfrac{c}{d}\right)^{-1}$, có thể dùng điều này để cải thiện điểm bắt đầu khi duyệt $e$.
    2.  Giới hạn chi phí đường đi của IDA\* có thể biến đổi thành
    
        $$
        e \le \left(\dfrac{a}{b}-\dfrac{c}{d}\right)^{-1}(C-g) - 1.
        $$
    
        Do đó, không cần duyệt tất cả các mẫu số tiếp theo rồi kiểm tra từng cái một, chỉ cần duyệt đến cận trên này là đủ.
    3.  Khi tìm kiếm đến hai phân số cuối cùng, sử dụng trực tiếp phương trình bậc hai để tính xem có khả thi hay không, thay vì tiếp tục tìm kiếm. Cụ thể, cần tìm $e<x<y\le E_\text{max}$ sao cho
    
        $$
        \dfrac{1}{x} + \dfrac{1}{y} = \dfrac{p}{q} := \dfrac{a}{b}-\dfrac{c}{d},
        $$
    
        chỉ cần giải hệ phương trình
    
        $$
        \begin{cases}
        x + y = kp,\\
        xy = kq
        \end{cases}
        $$
    
        là được, trong đó $k\in\mathbf N_+$. Theo kiến thức về phương trình bậc hai, hệ phương trình chỉ có hai nghiệm thực phân biệt
    
        $$
        x = \dfrac{kp - \sqrt{\Delta}}{2},~ y = \dfrac{kp + \sqrt{\Delta}}{2}
        $$
    
        khi và chỉ khi
    
        $$
        \Delta = k^2p^2-4kq > 0 \iff k > \dfrac{4q}{p^2}.
        $$
    
        Vì vậy, có thể duyệt trực tiếp tất cả các giá trị $k$ khả thi để kiểm tra xem có tồn tại một cặp nghiệm nguyên như vậy hay không. Khi duyệt $k$, cận trên được xác định thông qua điều kiện $y < E_\text{max}$.
    4.  Mỗi lần thu được một bộ đáp án, điều chỉnh cận trên $M_e$ của mẫu số xuống bằng mẫu số lớn nhất trong đáp án hiện tại trừ đi một.
    
    Ngoài ra, trong cài đặt, ta lưu trực tiếp giá trị của $\dfrac{a}{b}-\dfrac{c}{d}$ và $C-g$, tử số và mẫu số của biểu thức thứ nhất lần lượt được lưu trong các biến `a` và `b`, còn biểu thức thứ hai được lưu trong biến `d`.

??? note "Mã mẫu"
    ```cpp
    --8<-- "docs/search/code/idastar/idastar_1.cpp"
    ```

## Bài tập luyện tập

-   [UVa1343 Trò chơi xoay](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=4089)
