Khi xuất hiện các bài toán có dạng "Cho $n$ số nguyên, hỏi $n$ số nguyên này có thể tạo thành bao nhiêu số nguyên khác (mỗi số trong $n$ số nguyên có thể được chọn lặp lại)", hay "Cho $n$ số nguyên, tìm số nguyên nhỏ nhất (lớn nhất) không thể tạo thành từ $n$ số nguyên này", hoặc "Cần ghép ít nhất bao nhiêu lần để tạo thành số chia $K$ dư $p$", ta có thể sử dụng phương pháp đường đi ngắn nhất đồng dư.

Đường đi ngắn nhất đồng dư lợi dụng phép đồng dư để xây dựng một số trạng thái, giúp đạt được mục đích tối ưu hóa độ phức tạp không gian.

Tương tự như phương pháp [Hệ bất đẳng thức hiệu](./diff-constraints.md), các trạng thái được xây dựng bằng đồng dư này có thể được xem như các đỉnh trong bài toán đường đi ngắn nhất đơn nguồn. Chuyển trạng thái của đường đi ngắn nhất đồng dư thường có dạng $f(i+y) = f(i) + y$, tương tự như $f(v) = f(u) +edge(u,v)$ trong đường đi ngắn nhất đơn nguồn.

## Bài tập ví dụ

### Ví dụ 1

???+ note "[P3403 Máy nhảy lầu](https://www.luogu.com.cn/problem/P3403)"
    Tóm tắt đề bài: Cho $x,y,z,h$. Với $k \in [1,h]$, có bao nhiêu giá trị $k$ thỏa mãn $ax+by+cz+1=k$ ($0\leq a,b,c$, $1\le x,y,z\le 10^5$, $h\le 2^{63}-1$).

Không mất tính tổng quát, giả sử $x < y < z$.

Gọi $d_i$ là tầng thấp nhất $p$ có thể đạt được chỉ thông qua **thao tác 2** và **thao tác 3** sao cho $p\bmod x = i$, tức là số nhỏ nhất đồng dư với $i$ theo modulo $x$ có thể thu được sau khi thực hiện **thao tác 2** và **thao tác 3**, dùng để đếm số lượng số thỏa mãn điều kiện trong lớp đồng dư này.

Ta có thể thu được hai trạng thái chuyển tiếp:

-   $i \xrightarrow{y} (i+y) \bmod x$

-   $i \xrightarrow{z} (i+z) \bmod x$

Lưu ý rằng thông thường ta chọn số nhỏ nhất trong nhóm $a_i$ để lấy modulo, tức là $x$ ở đây, như vậy có thể giảm thiểu tối đa độ phức tạp không gian (hệ thặng dư nhỏ nhất).

Khi đó, trên thực tế điều này tương đương với thao tác dựng cạnh trong đường đi ngắn nhất:

`add(i, (i+y) % x, y)`

`add(i, (i+z) % x, z)`

Tiếp theo chỉ cần tìm $d_0, d_1, d_2, \dots, d_{x-1}$; chỉ cần chạy thuật toán đường đi ngắn nhất một lần là có thể tìm ra các $d_i$ tương ứng.

??? example "Cài đặt dựa trên đường đi ngắn nhất"
    ```cpp
    --8<-- "docs/graph/code/mod-shortest-path/mod-shortest-path_1.cpp"
    ```

Thực tế không cần thiết phải tìm đường đi ngắn nhất theo cách thông thường, vì có hai tính chất đặc biệt:

Thứ nhất, chỉ có hai loại trọng số cạnh, và đối với mỗi đường đi, do tính chất giao hoán của phép cộng nên thứ tự đi qua hai loại trọng số cạnh không gây ảnh hưởng. Do đó có thể cân nhắc chạy đường đi ngắn nhất hai lần, mỗi lần chỉ dựng các cạnh thuộc một loại trọng số;

Thứ hai, đối với đồ thị chỉ có một loại trọng số cạnh, mỗi đỉnh $u$ đều có một bậc vào (từ $(u-y) \bmod x$) và một bậc ra (tới $(u+y) \bmod x$), nên toàn bộ đồ thị chắc chắn được tạo thành từ một số chu trình. Hơn nữa có thể chứng minh được có tổng cộng $\gcd(x,y)$ chu trình có độ dài bằng nhau.

???+ note "Chứng minh"
    Đặt $d=\gcd(x,y)$, đặt $x=da,y=db$, với $\gcd(a,b)=1$.
    
    Xét việc xuất phát từ $u$ đi $k$ bước, sẽ đến $(u+ky) \bmod x$. Nếu tạo thành chu trình thì $ky \equiv 0 \pmod x$, tức là $kb \equiv 0 \pmod a$.
    
    Vì $\gcd(a,b)=1$, giá trị $k$ nhỏ nhất là $k=a$, tức là độ dài chu trình bằng $a = \dfrac{x}{d}$. Do xuất phát từ một đỉnh bất kỳ nên mỗi chu trình có thể có đều có độ dài bằng nhau, và số lượng chu trình là $d$.

Hơn nữa, vì trọng số cạnh là dương, sau khi đi hết hai vòng quanh chu trình thì chắc chắn không thể tiếp tục thư giãn (relax) được nữa. Chỉ cần duyệt vòng lặp cập nhật một lượt là được. Xử lý như vậy sẽ không bị giới hạn bởi độ phức tạp của thuật toán đường đi ngắn nhất, có thể đạt được độ phức tạp $O(x)$.

Tương tự như bài toán hệ bất đẳng thức hiệu, khi tồn tại một bộ nghiệm $\{a_1,a_2,\cdots,a_n\}$ thì $\{a_1+d,a_2+d,\cdots,a_n+d\}$ cũng là một bộ nghiệm. Vì vậy trong bài này ta chọn $i=1$ làm đỉnh nguồn; lúc này giá trị tại đỉnh nguồn là $dis_{1}=1$ nhỏ nhất trong phạm vi đã biết, nên kết quả thu được cũng là bộ nghiệm nhỏ nhất.

Đáp án sẽ là:

$$
\sum_{i=0}^{x-1}\left(\frac{h-d_i}{x} + 1\right)
$$

Cộng thêm 1 là do tầng mà $d_i$ đang ở cũng được tính một lần.

Về mặt cài đặt code, cần chú ý phạm vi của $h$ là $h \leq 2^{63}-1$, nên trước khi tìm đường đi ngắn nhất, giá trị khởi tạo ban đầu của $d_i$ phải được đặt ít nhất là $2^{63}$, con số này vượt quá giá trị lớn nhất của kiểu `long long` trong C++. Vì vậy có thể dùng `unsigned long long` hoặc gán trước $h \gets h - 1$ rồi đặt tầng thấp nhất là tầng $0$, phần code còn lại không thay đổi.

??? example "Cài đặt tối ưu hóa dựa trên chu trình"
    ```cpp
    --8<-- "docs/graph/code/mod-shortest-path/mod-shortest-path_2.cpp"
    ```

### Ví dụ 2

???+ note "[ARC084B Small Multiple](https://atcoder.jp/contests/arc084/tasks/arc084_b)"
    Tóm tắt đề bài: Cho $n$, tìm tổng chữ số nhỏ nhất trong số các bội của $n$ ($1\le n\le 10^5$).

Bài toán này có thể dùng tích chập vòng để tối ưu bài toán Knapsack không giới hạn trong thời gian $O(n\log^2 n)$, nhưng ta mong muốn một thuật toán tuyến tính.

Nhận thấy rằng bất kỳ số nguyên dương nào cũng có thể thu được bằng cách bắt đầu từ $1$, thực hiện các thao tác nhân $10$ và cộng $1$ theo một thứ tự nào đó, trong đó số lần thực hiện thao tác cộng $1$ chính là tổng chữ số của số này. Điều này gợi ý cho ta sử dụng đường đi ngắn nhất.

Với mọi $0\le k\le n-1$, nối cạnh có trọng số $0$ từ $k$ đến $10k$; nối cạnh có trọng số $1$ từ $k$ đến $k+1$ (chỉ số các đỉnh đều xét theo modulo $n$).

Mỗi bội của $n$ trong đồ thị này đều tương ứng với một đường đi từ đỉnh $1$ đến đỉnh $0$, ta chỉ cần tìm đường đi ngắn nhất từ $1$ đến $0$. Một số đường đi không hợp lệ (như đi liên tiếp $10$ cạnh có trọng số $1$), nhưng đáp án tạo ra từ những đường đi này chắc chắn không tối ưu nên không ảnh hưởng đến kết quả.

Độ phức tạp thời gian là $O(n)$.

## Bài tập luyện tập

[Luogu P3403 Máy nhảy lầu](https://www.luogu.com.cn/problem/P3403)

[Luogu P2662 Hàng rào trang trại bò](https://www.luogu.com.cn/problem/P2662)

[\[Đội tuyển quốc gia\] Phương trình của Mặc Mặc](https://www.luogu.com.cn/problem/P2371)

[「NOIP2018」Hệ thống tiền tệ](https://loj.ac/problem/2951)

[AGC057D - Sum Avoidance](https://atcoder.jp/contests/agc057/tasks/agc057_d)

[「Vòng loại THUPC 2023」Túi](https://loj.ac/p/6872)
