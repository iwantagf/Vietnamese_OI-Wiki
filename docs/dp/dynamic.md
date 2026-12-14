Kiến thức tiên quyết: [Ma trận](../math/linear-algebra/matrix.md), [Heavy-Light Decomposition (HLD)](../graph/hld.md).

Bài toán DP động (Dynamic DP) là một kỹ thuật nâng cao được Mao Kun giới thiệu tại WC2018, thường được dùng để giải các bài toán DP trên cây có thao tác chỉnh sửa trọng số đỉnh (hoặc trọng số cạnh).

## Ví dụ

Lấy bài toán mẫu dưới đây làm ví dụ để giải thích quá trình thực hiện DP động.

???+ note "Bài tập ví dụ [Luogu P4719【Mẫu】DP động](https://www.luogu.com.cn/problem/P4719)"
    Cho một cây gồm $n$ đỉnh, mỗi đỉnh có một trọng số. Có $m$ thao tác, mỗi thao tác cho $x,y$ biểu thị việc sửa trọng số của đỉnh $x$ thành $y$. Sau mỗi thao tác, bạn cần tìm tổng trọng số của tập độc lập có trọng số lớn nhất trên cây này.

### Phép nhân ma trận tổng quát

Định nghĩa phép nhân ma trận tổng quát $A\times B=C$ là:

$$
C_{i,j}=\max_{k=1}^{n}(A_{i,k}+B_{k,j})
$$

Tương đương với việc biến phép nhân trong phép nhân ma trận thông thường thành phép cộng, và phép cộng thành phép $\max$.

Đồng thời phép nhân ma trận tổng quát thỏa mãn tính chất kết hợp, vì vậy có thể sử dụng lũy thừa nhanh ma trận.

### Khi không có thao tác chỉnh sửa

Gọi $f_{i,0}$ là đáp án lớn nhất khi không chọn $i$, $f_{i,1}$ là đáp án lớn nhất khi chọn $i$.

Khi đó ta có công thức DP:

$$
\begin{cases}f_{i,0}=\sum_{son}\max(f_{son,0},f_{son,1})\\f_{i,1}=w_i+\sum_{son}f_{son,0}\end{cases}
$$

Đáp án chính là $\max(f_{root,0},f_{root,1})$.

### Khi có thao tác chỉnh sửa

Trước tiên thực hiện Heavy-Light Decomposition (HLD) trên cây này, giả sử có một chuỗi nặng (heavy chain) như sau:

![](./images/dynamic.svg)

Đặt $g_{i,0}$ là đáp án lớn nhất khi không chọn $i$ và chỉ cho phép chọn trong các cây con chứa con nhẹ (light child) của $i$, $g_{i,1}$ là đáp án lớn nhất khi chọn $i$ mà không xét đến $son_i$, với $son_i$ là con nặng (heavy child) của $i$.

Giả sử chúng ta đã biết $g_{i,0/1}$, khi đó ta có công thức DP:

$$
\begin{cases}f_{i,0}=g_{i,0}+\max(f_{son_i,0},f_{son_i,1})\\f_{i,1}=g_{i,1}+f_{son_i,0}\end{cases}
$$

Đáp án là $\max(f_{root,0},f_{root,1})$.

Có thể xây dựng ma trận:

$$
\begin{bmatrix}
g_{i,0} & g_{i,0}\\
g_{i,1} & -\infty
\end{bmatrix}\times 
\begin{bmatrix}
f_{son_i,0}\\f_{son_i,1}
\end{bmatrix}=
\begin{bmatrix}
f_{i,0}\\f_{i,1}
\end{bmatrix}
$$

Lưu ý, ở đây chúng ta sử dụng quy tắc nhân tổng quát.

Có thể thấy rằng, khi thực hiện thao tác chỉnh sửa chỉ cần cập nhật $g_{i,1}$ và từng chuỗi nặng đi ngược lên trên.

### Ý tưởng cụ thể

1.  Tiền xử lý bằng DFS để tính $f_{i,0/1}$ và $g_{i,0/1}$.

2.  Thực hiện Heavy-Light Decomposition (HLD) trên cây (lưu ý, khi truy vấn một đỉnh cần tính tích ma trận trên đoạn từ đỉnh đó đến cuối chuỗi nặng chứa nó, do đó với mỗi đỉnh ta lưu $End_i$ biểu thị chỉ số đỉnh cuối cùng của chuỗi nặng chứa $i$), xây dựng Cây phân đoạn (Segment Tree) cho mỗi chuỗi nặng, Cây phân đoạn lưu trữ ma trận $g$ và tích ma trận $g$ trên đoạn.

3.  Khi chỉnh sửa, trước tiên cập nhật $g_{i,1}$ và ma trận tại nút $i$ trong Cây phân đoạn, tính lượng thay đổi của ma trận tại $top_i$, rồi cập nhật lên ma trận của $fa_{top_i}$.

4.  Khi truy vấn chính là tích trên đoạn từ 1 đến cuối chuỗi nặng chứa nó, cuối cùng lấy $\max$ là xong.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/dp/code/dynamic/dynamic_1.cpp"
    ```

## Bài tập

-   [SPOJ GSS3 - Can you answer these queries III](https://www.spoj.com/problems/GSS3/)
-   [「NOIP2018」Bảo vệ vương quốc](https://loj.ac/p/2955)
-   [「SDOI2017」Trò chơi cắt cây](https://loj.ac/p/2269)
