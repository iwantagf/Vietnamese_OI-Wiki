## Bao lồi 2 chiều

### Định nghĩa

#### Đa giác lồi

Đa giác lồi là **đa giác đơn** có tất cả các góc trong đều nằm trong đoạn $[0,\pi]$.

#### Bao lồi

Đa giác lồi nhỏ nhất trên mặt phẳng có thể chứa tất cả các điểm đã cho được gọi là bao lồi.

Định nghĩa của nó là: cho tập hợp $X$, giao $S$ của tất cả các tập lồi chứa $X$ được gọi là **bao lồi** của $X$.

Có thể hình dung một cách trực quan như hình dạng của một sợi dây thun bọc quanh tất cả các điểm đã cho.

Bao lồi bao quanh tất cả các điểm đã cho với chu vi nhỏ nhất. Nếu một đa giác lõm bao quanh tất cả các điểm, chu vi của nó chắc chắn không phải là nhỏ nhất, như hình dưới đây. Theo bất đẳng thức tam giác, đa giác lồi chắc chắn là tối ưu nhất về mặt chu vi.

![](./images/ch.svg)

### Thuật toán Andrew tìm bao lồi

Các phương pháp tìm bao lồi thường dùng gồm thuật toán quét Graham (Graham Scan) và thuật toán Andrew; ở đây chủ yếu giới thiệu thuật toán Andrew.

#### Tính chất

Độ phức tạp thời gian của thuật toán này là $O(n\log n)$, trong đó $n$ là kích thước tập điểm cần tìm bao lồi; nút thắt của độ phức tạp nằm ở việc sắp xếp tất cả các điểm theo hai khóa tọa độ.

#### Quá trình

Đầu tiên, sắp xếp tất cả các điểm với hoành độ là khóa thứ nhất và tung độ là khóa thứ hai.

Hiển nhiên sau khi sắp xếp, phần tử nhỏ nhất và phần tử lớn nhất chắc chắn nằm trên bao lồi. Hơn nữa, vì là đa giác lồi, nếu ta xuất phát từ một điểm và đi ngược chiều kim đồng hồ, quỹ đạo luôn "rẽ trái"; một khi xuất hiện "rẽ phải", điều đó chứng tỏ đoạn này không nằm trên bao lồi. Do đó, có thể dùng ngăn xếp đơn điệu để duy trì bao lồi dưới và bao lồi trên.

Vì khi nhìn từ trái sang phải, chiều quay của bao lồi dưới và bao lồi trên là khác nhau, để ngăn xếp đơn điệu phát huy tác dụng, trước tiên ta **duyệt theo thứ tự tăng dần** để tìm bao lồi dưới, sau đó **duyệt theo thứ tự giảm dần** để tìm bao lồi trên.

Khi tìm bao lồi, một khi phát hiện điểm sắp đưa vào ngăn xếp ($P$) và hai điểm trên đỉnh ngăn xếp ($S_1,S_2$, trong đó $S_1$ là đỉnh ngăn xếp) có hướng di chuyển rẽ sang phải, tức là tích có hướng nhỏ hơn $0$: $\overrightarrow{S_2S_1}\times \overrightarrow{S_1P}<0$, thì lấy đỉnh ngăn xếp ra, quay lại bước trước và tiếp tục kiểm tra cho đến khi $\overrightarrow{S_2S_1}\times \overrightarrow{S_1P}\ge 0$ hoặc trong ngăn xếp chỉ còn lại một phần tử.

Thông thường không cần giữ lại các điểm nằm trên cạnh của bao lồi, do đó dấu "$<$" trong điều kiện $\overrightarrow{S_2S_1}\times \overrightarrow{S_1P}<0$ ở đoạn trên có thể đổi thành $\le$ tùy tình huống, đồng thời điều kiện phía sau đổi thành $>$.

![Andrew](./images/andrew.svg)

#### Cài đặt

???+ note "Cài đặt"
    === "C++"
        ```cpp
        // stk[] là mảng số nguyên, lưu chỉ số
        // p[] lưu vector hoặc điểm
        tp = 0;                       // Khởi tạo ngăn xếp
        std::sort(p + 1, p + 1 + n);  // Sắp xếp các điểm
        stk[++tp] = 1;
        // Thêm phần tử đầu tiên vào ngăn xếp và không cập nhật used, để phần tử 1 cũng
        // cập nhật ngăn xếp đơn điệu khi khép kín bao lồi ở cuối
        for (int i = 2; i <= n; ++i) {
          while (tp >= 2  // Toán tử * ở dòng dưới được nạp chồng thành tích có hướng
                 && (p[stk[tp]] - p[stk[tp - 1]]) * (p[i] - p[stk[tp]]) <= 0)
            used[stk[tp--]] = 0;
          used[i] = 1;  // used biểu thị điểm nằm trên bao lồi
          stk[++tp] = i;
        }
        int tmp = tp;  // tmp biểu thị kích thước bao lồi dưới
        for (int i = n - 1; i > 0; --i)
          if (!used[i]) {
            // ↓ Không ảnh hưởng đến bao lồi dưới khi tìm bao lồi trên
            while (tp > tmp && (p[stk[tp]] - p[stk[tp - 1]]) * (p[i] - p[stk[tp]]) <= 0)
              used[stk[tp--]] = 0;
            used[i] = 1;
            stk[++tp] = i;
          }
        for (int i = 1; i <= tp; ++i)  // Sao chép sang mảng mới
          h[i] = p[stk[i]];
        int ans = tp - 1;
        ```
    
    === "Python"
        ```python
        # stk là mảng số nguyên, lưu chỉ số
        # p lưu vector hoặc điểm, chỉ số bắt đầu từ 1
        tp = 0  # Khởi tạo ngăn xếp
        p[1 : n + 1] = sorted(p[1 : n + 1])  # Sắp xếp các điểm
        tp = tp + 1
        stk[tp] = 1
        # Thêm phần tử đầu tiên vào ngăn xếp và không cập nhật used, để phần tử 1 cũng cập nhật ngăn xếp đơn điệu khi khép kín bao lồi ở cuối
        for i in range(2, n + 1):
            while tp >= 2 and (p[stk[tp]] - p[stk[tp - 1]]) * (p[i] - p[stk[tp]]) <= 0:
                # Toán tử * ở dòng trên được nạp chồng thành tích có hướng
                used[stk[tp]] = 0
                tp = tp - 1
            used[i] = 1  # used biểu thị điểm nằm trên bao lồi
            tp = tp + 1
            stk[tp] = i
        tmp = tp  # tmp biểu thị kích thước bao lồi dưới
        for i in range(n - 1, 0, -1):
            if used[i] == False:
                #      ↓ Không ảnh hưởng đến bao lồi dưới khi tìm bao lồi trên
                while tp > tmp and (p[stk[tp]] - p[stk[tp - 1]]) * (p[i] - p[stk[tp]]) <= 0:
                    used[stk[tp]] = 0
                    tp = tp - 1
                used[i] = 1
                tp = tp + 1
                stk[tp] = i
        for i in range(1, tp + 1):
            h[i] = p[stk[i]]
        ans = tp - 1
        ```

Theo đoạn mã trên, cuối cùng trên bao lồi có $\textit{ans}$ phần tử (lưu thêm điểm số $1$, nên mảng $h$ có $\textit{ans}+1$ phần tử), và được sắp xếp theo chiều ngược kim đồng hồ. Chu vi chính là

$$
\sum_{i=1}^{\textit{ans}}\left|\overrightarrow{h_ih_{i+1}}\right|
$$

### Thuật toán quét Graham

#### Tính chất

Tương tự thuật toán Andrew, độ phức tạp thời gian của thuật toán quét Graham là $O(n\log n)$, nút thắt độ phức tạp cũng nằm ở việc sắp xếp tất cả các điểm.

#### Quá trình

Đầu tiên tìm điểm $P$ có tung độ nhỏ nhất trong tất cả các điểm. Theo định nghĩa bao lồi, ta biết điểm này chắc chắn nằm trên bao lồi. Sau đó sắp xếp tất cả các điểm theo góc cực đối với điểm $P$.

![](./images/ch1.svg)

Tương tự như thuật toán Andrew, ta xét việc xuất phát từ điểm $P$ và đi ngược chiều kim đồng hồ trên bao lồi, khi đó tất cả các đỉnh đi qua chắc chắn đều "rẽ trái". Nói một cách hình thức, với ba điểm liên tiếp bất kỳ $P_1, P_2, P_3$ đi qua theo chiều ngược kim đồng hồ trên bao lồi, luôn thỏa mãn $\overrightarrow{P_1 P_2} \times \overrightarrow{P_2 P_3} \ge 0$.

Tạo một ngăn xếp mới để lưu thông tin của bao lồi, trước tiên đẩy $P$ vào ngăn xếp, sau đó lần lượt thử thêm từng điểm theo thứ tự góc cực. Nếu điểm sắp vào ngăn xếp $P_0$ và hai điểm trên đỉnh ngăn xếp $P_1, P_2$ (với $P_1$ là đỉnh ngăn xếp) có hướng di chuyển "rẽ phải", thì lấy $P_1$ ra khỏi đỉnh ngăn xếp, lặp lại quá trình trên cho đến khi điểm sắp vào ngăn xếp và hai điểm trên đỉnh ngăn xếp thỏa mãn điều kiện, hoặc trong ngăn xếp chỉ còn lại một phần tử, rồi mới đẩy $P_0$ vào ngăn xếp.

![](./images/ch2.svg)

![](./images/ch3.svg)

???+ note "Cài đặt"
    ```cpp
    struct Point {
      double x, y, ang;
    
      Point operator-(const Point& p) const { return {x - p.x, y - p.y, 0}; }
    } p[MAXN];
    
    double dis(Point p1, Point p2) {
      return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    }
    
    bool cmp(Point p1, Point p2) {
      if (p1.ang == p2.ang) {
        return dis(p1, p[1]) < dis(p2, p[1]);
      }
      return p1.ang < p2.ang;
    }
    
    double cross(Point p1, Point p2) { return p1.x * p2.y - p1.y * p2.x; }
    
    int main() {
      for (int i = 2; i <= n; ++i) {
        if (p[i].y < p[1].y || (p[i].y == p[1].y && p[i].x < p[1].x)) {
          std::swap(p[1], p[i]);
        }
      }
      for (int i = 2; i <= n; ++i) {
        p[i].ang = atan2(p[i].y - p[1].y, p[i].x - p[1].x);
      }
      std::sort(p + 2, p + n + 1, cmp);
      sta[++top] = 1;
      for (int i = 2; i <= n; ++i) {
        while (top >= 2 &&
               cross(p[sta[top]] - p[sta[top - 1]], p[i] - p[sta[top]]) < 0) {
          top--;
        }
        sta[++top] = i;
      }
      return 0;
    }
    ```

## Tổng Minkowski

### Định nghĩa

Tổng Minkowski $P+Q$ của hai tập điểm $P$ và $Q$ được định nghĩa là $P+Q=\{a+b|a\in P,b\in Q\}$, tức là coi mỗi điểm trong tập $Q$ như một vector, tịnh tiến mỗi điểm trong tập $P$ theo các vector này, tập hợp kết quả cuối cùng thu được chính là tập điểm $P+Q$. Ở đây chỉ bàn luận về tổng Minkowski của **bao lồi**.

Ví dụ: với tập điểm $P=\{(0,0),(-3,3),(2,1)\}$ và tập điểm $Q=\{(0,0),(-1,3),(1,4),(2,2)\}$,

![](./images/convex-hull1.svg)

Tịnh tiến $P$ theo từng vector của $Q$:

![](./images/convex-hull2.svg)

Không khó để nhận thấy hình mới tạo thành cũng là một **bao lồi**:

![](./images/convex-hull3.svg)

### Tính chất

1.  Nếu các tập điểm $P$, $Q$ là tập lồi, thì tổng Minkowski $P+Q$ của chúng cũng là tập lồi.

    ??? note "Chứng minh"
        Giả sử $e,f\in P+Q$, khi đó tồn tại $a,b \in P$, $c,d\in Q$ sao cho $e=a+c,f=b+d$, với mọi $t\in[0,1]$ ta đều có:
        
        $$
        \begin{aligned}
        te + (1-t)f &= t(a+c)+(1-t)(b+d)\\
        &=(ta+(1-t)b)+(tc+(1-t)d)\\
        &\in P+Q.
        \end{aligned}
        $$
        
        Điều phải chứng minh.
2.  Nếu các tập điểm $P$, $Q$ là tập lồi, thì tập cạnh của tổng Minkowski $P+Q$ là kết quả của việc nối các cạnh của tập lồi $P$, $Q$ sau khi đã sắp xếp theo góc cực.

    ??? note "Chứng minh"
        Không mất tính tổng quát, giả sử hệ số góc của bất kỳ cạnh nào trong tập lồi $P$ đều khác hệ số góc của bất kỳ cạnh nào trong $Q$. Xoay hệ trục tọa độ sao cho một cạnh $XY$ trên $P$ song song với trục $x$ và nằm ở vị trí thấp nhất.
        
        Giả sử khi đó điểm thấp nhất trong $Q$ là $U$, điểm **thấp nhất** và **nằm ngoài cùng bên trái** của $P+Q$ là $A$.
        
        Ta biết $\vec{A} = \vec{X} + \vec{U}$, nên $A$ chắc chắn nằm trên biên của $P+Q$.
        
        Tương tự, điểm **thấp nhất** và **nằm ngoài cùng bên phải** $B$ trong $P+Q$ có $\vec{B} = \vec{Y} + \vec{U}$, cũng chắc chắn nằm trên biên của $P+Q$.
        
        Do đó, ta có $\vec{AB} = \vec{XY}$.
        
        Nếu xoay lần lượt theo thứ tự, kết quả sẽ liên tiếp tạo thành từng cạnh trong $P+Q$.
        
        Điều phải chứng minh.

### Cài đặt

Dựa theo tính chất 2, ta có thể sắp xếp các tập lồi $P,Q$ theo góc cực để thu được thứ tự xuất hiện của chúng trên $P+Q$, coi $P_1+Q_1$ là điểm xuất phát của $P+Q$, sau đó dùng cách làm tương tự **trộn (merge)** để lần lượt đặt các cạnh vào.

Độ phức tạp thời gian: $O(n+m)$

???+ note "Cài đặt"
    ```cpp
    template <class T>
    struct Point {
      T x, y;
    
      Point(T x = 0, T y = 0) : x(x), y(y) {}
    
      friend Point operator+(const Point &a, const Point &b) {
        return {a.x + b.x, a.y + b.y};
      }
    
      friend Point operator-(const Point &a, const Point &b) {
        return {a.x - b.x, a.y - b.y};
      }
    
      // Tích vô hướng
      friend T operator*(const Point &a, const Point &b) {
        return a.x * b.x + a.y * b.y;
      }
    
      // Tích có hướng
      friend T operator^(const Point &a, const Point &b) {
        return a.x * b.y - a.y * b.x;
      }
    };
    
    template <class T>
    vector<Point<T>> minkowski_sum(vector<Point<T>> a, vector<Point<T>> b) {
      vector<Point<T>> c{a[0] + b[0]};
      for (usz i = 0; i + 1 < a.size(); ++i) a[i] = a[i + 1] - a[i];
      for (usz i = 0; i + 1 < b.size(); ++i) b[i] = b[i + 1] - b[i];
      a.pop_back(), b.pop_back();
      c.resize(a.size() + b.size() + 1);
      merge(a.begin(), a.end(), b.begin(), b.end(), c.begin() + 1,
            [](const Point<T> &a, const Point<T> &b) { return (a ^ b) < 0; });
      for (usz i = 1; i < c.size(); ++i) c[i] = c[i] + c[i - 1];
      return c;
    }
    ```

### Bài tập ví dụ

???+ note "[Bài tập ví dụ \[JSOI2018\] Chiến tranh](https://loj.ac/p/2549)"
    Có hai bao lồi $P,Q$, tịnh tiến $Q$ tổng cộng $q$ lần, hỏi sau mỗi lần di chuyển chúng có giao điểm hay không. $1\le n,m\le 10^5,1\le q\le 10^5$.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/geometry/code/convex-hull/convex-hull_1.cpp"
    ```

## Bao lồi 3 chiều

### Kiến thức cơ bản

> Phép nghịch đảo đường tròn: tâm nghịch đảo là $O$, bán kính nghịch đảo là $R$, nếu đường thẳng đi qua $O$ đi qua $P$, $P'$, và $OP\times OP'=R^{2}$, thì $P$ và $P'$ được gọi là nghịch đảo của nhau qua $O$.

### Quá trình

Quá trình tìm bao lồi như sau:

-   Đầu tiên tạo một nhiễu nhỏ cho các điểm để tránh bốn điểm đồng phẳng.
-   Đối với một bao lồi đã biết, thêm một điểm mới $P$, coi $P$ như một nguồn sáng điểm và chiếu các tia tới bao lồi; có thể thấy rằng các mặt nhìn thấy được bởi ánh sáng và các mặt không nhìn thấy được chắc chắn được ngăn cách bởi một số cạnh.
-   Xóa đi các mặt nhìn thấy được bởi ánh sáng, và thêm các mặt phẳng mới tạo thành bởi các cạnh phân chia đó với $P$.
    Lặp lại quá trình này; theo [Định lý Pick](./pick.md), công thức Euler (trong đa diện lồi, số đỉnh $V$, số cạnh $E$ và số mặt $F$ thỏa mãn $V−E+F=2$) và phép nghịch đảo đường tròn, độ phức tạp là $O(n^2)$.[^3d-v]

### Bài tập mẫu

[P4724【Mẫu】Bao lồi 3 chiều](https://www.luogu.com.cn/problem/P4724)

Lặp lại quá trình trên là có thể thu được đáp án.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/geometry/code/3d/3d_1.cpp"
    ```

## Luyện tập

-   [UVa11626 Convex Hull](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=78&page=show_problem&problem=2673)

-   [「USACO5.1」Fencing the Cows](https://www.luogu.com.cn/problem/P2742)

-   [POJ1873 The Fortified Forest](http://poj.org/problem?id=1873)

-   [POJ1113 Wall](http://poj.org/problem?id=1113)

-   [USACO22JAN Multiple Choice Test P](https://www.luogu.com.cn/problem/P8101)

-   [「SHOI2012」Bao lồi thẻ tín dụng](https://www.luogu.com.cn/problem/P3829)

## Tài liệu tham khảo và chú thích

[^3d-v]: [Ghi chép nhỏ về việc học bao lồi 3 chiều](https://www.cnblogs.com/xzyxzy/p/10225804.html)
