author: greyqz, Ir1d, hsfzLZH1, huaruoji, banglee13

Quy hoạch phân số được dùng để tìm cực trị của một phân thức. Phát biểu hình thức của bài toán là: cho các giá trị $a_i$ và $b_i$, hãy tìm một bộ $w_i\in\{0,1\}$ sao cho tối thiểu hóa hoặc tối đa hóa giá trị của

$$
\displaystyle\frac{\sum\limits_{i=1}^na_i\times w_i}{\sum\limits_{i=1}^nb_i\times w_i}
$$

Nói một cách đơn giản, dạng bài này tương tự như: mỗi món đồ có hai trọng số $a$ và $b$, hãy chọn ra một số món đồ sao cho $\displaystyle\frac{\sum a}{\sum b}$ đạt giá trị nhỏ nhất hoặc lớn nhất.

Thông thường, bài toán quy hoạch phân số sẽ có thêm một số ràng buộc đặc biệt, chẳng hạn như "mẫu số ít nhất bằng $W$".

## Cách giải

### Phương pháp tìm kiếm nhị phân

Phương pháp tổng quát cho bài toán quy hoạch phân số là chặt nhị phân kết quả. Giả sử kết quả hiện tại đang xét là $\textit{mid}$, khi đó một bộ $\{w_i\}$ thỏa mãn điều kiện sẽ làm cho giá trị phân thức lớn hơn hoặc bằng $\textit{mid}$. Dựa vào điều kiện này, ta lập bất đẳng thức và biến đổi:

$$
\displaystyle
\begin{aligned}
&\frac{\sum a_i\times w_i}{\sum b_i\times w_i}\ge mid\\
\Longrightarrow&\sum a_i\times w_i-mid\times \sum b_i\cdot w_i\ge 0\\
\Longrightarrow&\sum w_i\times(a_i-mid\times b_i)\ge 0
\end{aligned}
$$

Khi đó, ta chỉ cần tìm giá trị lớn nhất của biểu thức ở vế trái bất đẳng thức. Nếu giá trị lớn nhất này lớn hơn hoặc bằng $0$, điều đó chứng tỏ $mid$ khả thi; ngược lại là không khả thi. Điểm khó chính của quy hoạch phân số nằm ở việc làm thế nào để tìm giá trị lớn nhất hoặc nhỏ nhất của $\displaystyle \sum w_i\times(a_i-mid\times b_i)$.

### Thuật toán Dinkelbach

Ý tưởng đại khái của thuật toán Dinkelbach[^note1] là ở mỗi bước, dùng kết quả của vòng lặp trước làm giá trị $L$ mới để đưa vào tính toán, lặp liên tục cho đến khi kết quả hội tụ.

## Bài tập ví dụ

???+ example "[LOJ 149 Quy hoạch phân số 0-1](https://loj.ac/p/149)"
    Có $n$ món đồ, mỗi món đồ có hai trọng số $a$ và $b$. Hãy tìm một bộ $w_i\in\{0,1\}$ thỏa mãn trong các $w_i$ có đúng $k$ số $1$, sao cho giá trị $\displaystyle\frac{\sum a_i\times w_i}{\sum b_i\times w_i}$ là lớn nhất.

??? note "Lời giải"
    Coi $a_i-mid\times b_i$ là trọng số của món đồ thứ $i$, sau đó tham lam chọn $k$ món đồ có trọng số lớn nhất. Nếu tổng trọng số lớn hơn hoặc bằng $0$ thì khả thi, ngược lại là không khả thi.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/misc/code/frac-programming/frac-1.cpp"
    ```

???+ example "[Luogu 4377 Talent Show G](https://www.luogu.com.cn/problem/P4377)"
    Có $n$ món đồ, mỗi món đồ có hai trọng số $a$ và $b$.
    
    Bạn cần xác định một bộ $w_i\in\{0,1\}$ sao cho $\displaystyle\frac{\sum w_i\times a_i}{\sum w_i\times b_i}$ đạt giá trị lớn nhất.
    
    Yêu cầu $\displaystyle\sum w_i\times b_i \geq W$.

??? note "Lời giải"
    Bài toán này có thêm ràng buộc mẫu số ít nhất bằng $W$, do đó không thể tiếp tục sử dụng thuật toán tham lam như bài trước.
    
    Ta có thể nghĩ đến quy hoạch động cái túi 0-1 (0-1 Knapsack). Coi $b_i$ là khối lượng của món đồ thứ $i$ và $a_i-mid\times b_i$ là giá trị của món đồ thứ $i$, khi đó bài toán được quy về bài toán cái túi. Như vậy $dp[n][W]$ chính là giá trị lớn nhất cần tìm.
    
    Trong quá trình DP, tổng khối lượng các món đồ có thể vượt quá $W$, lúc này chỉ cần coi như bằng $W$ là được.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/misc/code/frac-programming/frac-2.cpp"
    ```

???+ example "[POJ2728 Desert King](http://poj.org/problem?id=2728)"
    Mỗi cạnh có hai trọng số $a_i$ và $b_i$, hãy tìm một cây khung $T$ sao cho $\displaystyle\frac{\sum_{e\in T}a_e}{\sum_{e\in T}b_e}$ đạt giá trị nhỏ nhất.

??? note "Lời giải"
    Coi $a_i-mid\times b_i$ là trọng số của mỗi cạnh, khi đó cây khung nhỏ nhất (MST) sẽ cho ra giá trị nhỏ nhất. Trong bài toán này cần tìm cây khung nhỏ nhất trên một đồ thị đầy đủ, nên sử dụng thuật toán Prim để giải.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/misc/code/frac-programming/frac-3.cpp"
    ```

???+ example "[\[HNOI2009\] Chu trình nhỏ nhất](https://www.luogu.com.cn/problem/P3199)"
    Mỗi cạnh có trọng số là $w$, hãy tìm một chu trình $C$ sao cho $\displaystyle\frac{\sum_{e\in C}w}{|C|}$ đạt giá trị nhỏ nhất.

??? note "Lời giải"
    Coi $w-mid$ là trọng số của cạnh, khi đó chu trình có tổng trọng số nhỏ nhất sẽ cho ra giá trị nhỏ nhất.
    
    Vì ta chỉ cần kiểm tra xem giá trị nhỏ nhất có nhỏ hơn $0$ hay không, nên chỉ cần kiểm tra xem đồ thị có tồn tại chu trình âm hay không là được.
    
    Ngoài ra bài toán này còn có một thuật toán với độ phức tạp $O(nm)$, nếu quan tâm bạn có thể đọc [bài viết này](https://www.cnblogs.com/y-clever/p/7043553.html).

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/misc/code/frac-programming/frac-4.cpp"
    ```

## Bài tập

-   [JSOI2016 Đội xuất sắc nhất (最佳团体)](https://loj.ac/problem/2071)
-   [SDOI2017 Vũ hội tân sinh viên (新生舞会)](https://loj.ac/problem/2003)
-   [UVa1389 Hard Life](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=4135)
-   [Luogu P2868 \[USACO07DEC\] Sightseeing Cows G](https://www.luogu.com.cn/problem/P2868)
-   [AtCoder Beginner Contest 324 F - Beautiful Path](https://atcoder.jp/contests/abc324/tasks/abc324_f)

## Tài liệu tham khảo và chú thích

[^note1]: [Dinkelbach, Werner. "On nonlinear fractional programming." Management science 13.7 (1967): 492-498.](https://doi.org/10.1287/mnsc.13.7.492)
