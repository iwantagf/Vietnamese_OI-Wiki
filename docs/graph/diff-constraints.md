author: Ir1d, Anguei, hsfzLZH1

## Định nghĩa

**Hệ bất phương trình ràng buộc hiệu** là một hệ bất phương trình bậc nhất $n$ ẩn đặc biệt, bao gồm $n$ biến $x_1,x_2,\dots,x_n$ và $m$ điều kiện ràng buộc, mỗi điều kiện ràng buộc được tạo thành từ hiệu của hai biến trong số đó, có dạng $x_i-x_j\leq c_k$, trong đó $1 \leq i, j \leq n, i \neq j, 1 \leq k \leq m$ và $c_k$ là hằng số (có thể không âm hoặc âm). Bài toán chúng ta cần giải quyết là: tìm một bộ nghiệm $x_1=a_1,x_2=a_2,\dots,x_n=a_n$ thỏa mãn tất cả các điều kiện ràng buộc, nếu không thì kết luận vô nghiệm.

Mỗi điều kiện ràng buộc $x_i-x_j\leq c_k$ trong hệ ràng buộc hiệu đều có thể biến đổi thành $x_i\leq x_j+c_k$, điều này rất giống với bất đẳng thức tam giác $dist[y]\leq dist[x]+z$ trong bài toán đường đi ngắn nhất một nguồn. Do đó, ta có thể coi mỗi biến $x_i$ là một đỉnh trong đồ thị, với mỗi điều kiện ràng buộc $x_i-x_j\leq c_k$, nối một cạnh có hướng từ đỉnh $j$ đến đỉnh $i$ với độ dài là $c_k$.

Nhận thấy rằng, nếu $\{a_1,a_2,\dots,a_n\}$ là một bộ nghiệm của hệ ràng buộc hiệu đó, thì với mọi hằng số $d$, $\{a_1+d,a_2+d,\dots,a_n+d\}$ hiển nhiên cũng là một bộ nghiệm của hệ ràng buộc hiệu đó, vì khi lấy hiệu như vậy thì $d$ vừa khéo bị triệt tiêu.

## Quy trình

Đặt $dist[0]=0$ và nối một cạnh có trọng số $0$ tới mỗi đỉnh, chạy thuật toán đường đi ngắn nhất một nguồn; nếu trong đồ thị tồn tại chu trình âm thì hệ ràng buộc hiệu đã cho vô nghiệm, ngược lại, $x_i=dist[i]$ là một bộ nghiệm của hệ ràng buộc hiệu đó.

## Tính chất

Thông thường sử dụng Bellman–Ford hoặc Bellman–Ford tối ưu bằng hàng đợi (thường gọi là SPFA, chạy rất nhanh trên một số đồ thị ngẫu nhiên) để kiểm tra xem trong đồ thị có tồn tại chu trình âm hay không, độ phức tạp thời gian trong trường hợp xấu nhất là $O(nm)$.

## Các kỹ thuật biến đổi thường dùng

### Bài tập ví dụ [luogu P1993 Trang trại của Tiểu K](https://www.luogu.com.cn/problem/P1993)

Tóm tắt đề bài: Giải hệ ràng buộc hiệu, có $m$ điều kiện ràng buộc, mỗi điều kiện có dạng $x_a-x_b\geq c_k$, $x_a-x_b\leq c_k$ hoặc $x_a=x_b$, kiểm tra xem hệ ràng buộc hiệu này có nghiệm hay không.

|   Yêu cầu đề bài   |                   Biến đổi                  |            Nối cạnh           |
| :----------------: | :-----------------------------------------: | :---------------------------: |
| $x_a - x_b \geq c$ |             $x_b - x_a \leq -c$             |        `add(a, b, -c);`       |
| $x_a - x_b \leq c$ |              $x_a - x_b \leq c$             |        `add(b, a, c);`        |
|     $x_a = x_b$    | $x_a - x_b \leq 0, \space x_b - x_a \leq 0$ | `add(b, a, 0), add(a, b, 0);` |

Kiểm tra chu trình âm, nếu không tồn tại chu trình âm thì in ra `Yes`, ngược lại in ra `No`.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/diff-constraints/diff-constraints_1.cpp"
    ```

### Bài tập ví dụ [P4926\[1007\] Người đo bội số](https://www.luogu.com.cn/problem/P4926)

Không xét đến tìm kiếm nhị phân và các phần khác, ở đây chỉ bàn về phương pháp giải hệ ràng buộc hiệu $\frac{x_i}{x_j}\leq c_k$.

Lấy $\log$ cho mỗi $x_i,x_j$ và $c_k$ thì có thể biến phép nhân thành phép cộng, tức là $\log x_i-\log x_j \leq \log c_k$, như vậy có thể giải quyết bằng ràng buộc hiệu.

## Cài đặt code kiểm tra chu trình âm bằng Bellman–Ford

Dưới đây là cài đặt thuật toán Bellman–Ford để kiểm tra xem trong đồ thị có tồn tại chu trình âm hay không, vui lòng đảm bảo đồ thị liên thông trước khi gọi hàm.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        bool Bellman_Ford() {
          for (int i = 0; i < n; i++) {
            bool jud = false;
            for (int j = 1; j <= n; j++)
              for (int k = h[j]; ~k; k = nxt[k])
                if (dist[j] > dist[p[k]] + w[k])
                  dist[j] = dist[p[k]] + w[k], jud = true;
            if (!jud) break;
          }
          for (int i = 1; i <= n; i++)
            for (int j = h[i]; ~j; j = nxt[j])
              if (dist[i] > dist[p[j]] + w[j]) return false;
          return true;
        }
        ```
    
    === "Python"
        ```python
        def Bellman_Ford():
            for i in range(0, n):
                jud = False
                for j in range(1, n + 1):
                    k = h[j]
                    while ~k:
                        if dist[j] > dist[p[k]] + w[k]:
                            dist[j] = dist[p[k]] + w[k]
                            jud = True
                        k = nxt[k]
                if jud == False:
                    break
            for i in range(1, n + 1):
                j = h[i]
                while ~j:
                    if dist[i] > dist[p[j]] + w[j]:
                        return False
                    j = nxt[j]
            return True
        ```

## Bài tập

[Usaco2006 Dec Wormholes (Lỗ sâu)](https://loj.ac/problem/10085)

[「SCOI2011」Kẹo ngọt](https://loj.ac/problem/2436)

[POJ 1364 King](http://poj.org/problem?id=1364)

[POJ 2983 Is the Information Reliable?](http://poj.org/problem?id=2983)
