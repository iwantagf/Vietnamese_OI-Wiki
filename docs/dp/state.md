## Giới thiệu

Quy hoạch động (DP) trạng thái nén (Bitmask DP) là một dạng quy hoạch động, trong đó tập hợp các trạng thái được chuyển đổi thành số nguyên và lưu trong trạng thái DP để thực hiện chuyển trạng thái.

Để đạt được độ phức tạp thời gian thấp hơn, thường cần tìm cách biểu diễn có số lượng trạng thái ít hơn. Trong phần lớn các bài toán, ta sử dụng trạng thái nhị phân (hai giá trị), dùng một số nhị phân $n$ bit để biểu diễn $n$ trạng thái nhị phân độc lập.

Việc sử dụng nén trạng thái thường liên quan đến các phép toán bit; về các phép toán bit cơ bản, xem chi tiết tại trang [Phép toán bit](../math/bit.md).

## Bài tập ví dụ 1

???+ note "[「SCOI2005」Không xâm phạm lẫn nhau](https://loj.ac/problem/2153)"
    Đặt $K$ quân vua lên bàn cờ kích thước $N\times N$ ($1 \leq N \leq 9, 1 \leq K \leq N \times N$) sao cho chúng không tấn công lẫn nhau. Hỏi có tất cả bao nhiêu cách đặt?
    
    Quân vua có thể tấn công các ô kề nó theo $8$ hướng: trên, dưới, trái, phải, cũng như trên-trái, dưới-trái, trên-phải, dưới-phải, tổng cộng $8$ ô.

### Giải thích

Gọi $f(i,j,l)$ là số cách đặt hợp lệ cho $i$ hàng đầu tiên, với trạng thái của hàng thứ $i$ là $j$ và đã đặt tổng cộng $l$ quân vua trên bàn cờ.

Đối với trạng thái có chỉ số là $j$, ta dùng số nguyên nhị phân $sit(j)$ để biểu diễn cách đặt quân vua: một bit của $sit(j)$ bằng $0$ nghĩa là không đặt quân vua tại vị trí tương ứng, bằng $1$ nghĩa là đặt quân vua tại vị trí tương ứng; dùng $sta(j)$ để biểu diễn số lượng quân vua ở trạng thái này, tức là số lượng bit $1$ trong biểu diễn nhị phân $sit(j)$. Ví dụ, trạng thái như hình dưới đây có thể được biểu diễn bằng số nhị phân $100101$ (bên trái bàn cờ tương ứng với các bit thấp), khi đó $sit(j)=100101_{(2)}=37, sta(j)=3$.

![](./images/state-kings.svg)

Gọi trạng thái của hàng hiện tại là $j$ và trạng thái của hàng trước đó là $x$, ta thu được công thức chuyển trạng thái: $f(i,j,l) = \sum f(i-1,x,l-sta(j))$.

Với chỉ số trạng thái của hàng trước là $x$, dưới điều kiện đảm bảo hàng hiện tại và hàng trước không xung đột, ta duyệt tất cả các giá trị $x$ có thể để thực hiện chuyển trạng thái, công thức chuyển trạng thái là:

$$
f(i,j,l) = \sum f(i-1,x,l-sta(j))
$$

### Cài đặt

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/dp/code/state/state_1.cpp"
    ```

## Bài tập ví dụ 2

???+ note "[\[POI2004\] PRZ](https://www.luogu.com.cn/problem/P5911)"
    Có $n$ người cần qua cầu, người thứ $i$ có cân nặng là $w_i$ và thời gian qua cầu là $t_i$. Những người này sẽ được chia thành một số nhóm để qua cầu; chỉ sau khi tất cả mọi người trong một nhóm đã qua cầu hết thì các nhóm còn lại mới được qua cầu. Tải trọng tối đa của cầu là $W$. Hỏi thời gian ngắn nhất để tất cả mọi người qua cầu là bao nhiêu?
    
    $100\le W \le 400$, $1\le n\le 16$, $1\le t_i\le 50$, $10\le w_i\le 100$.

### Giải thích

Ta dùng $S$ để biểu diễn một tập con của tập hợp tất cả mọi người, gọi $t(S)$ là thời gian qua cầu lớn nhất của những người trong $S$, $w(S)$ là tổng cân nặng của tất cả mọi người trong $S$, và $f(S)$ là thời gian ngắn nhất để tất cả mọi người trong $S$ qua cầu, khi đó:

$$
\begin{cases}
    f(\varnothing)=0,\\
    f(S)=\min\limits_{T\subseteq S;~w(T)\leq W}\left\{t(T)+f(S\setminus T)\right\}.
\end{cases}
$$

Lưu ý rằng ở đây không thể duyệt trực tiếp tất cả các tập hợp rồi kiểm tra xem có phải tập con hay không, mà nên sử dụng kỹ thuật [Duyệt tập con](../math/binary-set.md#duyệt-mặt-nạ-con-của-mọi-mặt-nạ) để đạt được độ phức tạp thời gian $O(3^n)$.

### Cài đặt

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/dp/code/state/state_2.cpp"
    ```

## Bài tập

-   [「NOI2001」Trận địa pháo binh](https://loj.ac/problem/10173)
-   [「USACO06NOV」Cánh đồng ngô Corn Fields](https://www.luogu.com.cn/problem/P1879)
-   [「Thi liên tỉnh 9 tỉnh 2018」Một đôi cờ gỗ](https://loj.ac/problem/2471)
