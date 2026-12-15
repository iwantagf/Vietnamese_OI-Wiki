author: littleparrot12345

## Định nghĩa

Trong một cây, nếu khi chọn đỉnh $x$ làm gốc, đường đi dài nhất xuất phát từ $x$ có độ dài ngắn nhất, thì $x$ được gọi là tâm của cây đó.

## Tính chất

Các tính chất dưới đây xét cây không trọng số.

-   Tâm của cây không nhất thiết là duy nhất, nhưng có tối đa $2$ tâm, và hai tâm này kề nhau.
-   Tâm của cây luôn nằm trên đường kính của cây.
-   Đường đi từ mọi đỉnh trên cây đến đỉnh xa nó nhất luôn giao nhau tại tâm của cây.
-   Khi nối hai cây bằng một cạnh, việc nối hai tâm của hai cây sẽ làm cho đường kính của cây mới là nhỏ nhất.
-   Nếu đường kính của cây có độ dài $D$, khoảng cách lớn nhất từ một đỉnh tâm đến các đỉnh khác bằng $\left\lceil D/2 \right\rceil$. Chẳng hạn, đường đi gồm bốn đỉnh có đường kính $3$ và mỗi đỉnh tâm cách đầu mút xa nhất $2$ cạnh.

## Cách tìm

Tìm một đỉnh $x$ sao cho khi chọn nó làm gốc, độ dài của đường đi dài nhất là nhỏ nhất.

### Các bước cụ thể

1.  Duy trì $len1_x$, biểu thị đường đi dài nhất trong cây con gốc $x$.
2.  Duy trì $len2_x$, biểu thị đường đi dài nhất không trùng lặp với $len1_x$.
3.  Duy trì $up_x$, biểu thị đường đi dài nhất bên ngoài cây con gốc $x$; đường đi này chắc chắn đi qua đỉnh cha của $x$.
4.  Tìm đỉnh $x$ sao cho $\max(len1_x, up_x)$ đạt giá trị nhỏ nhất, khi đó $x$ chính là tâm của cây.

???+ note "Mã tham khảo"
    ```cpp
    // Đoạn mã này mặc định đánh số đỉnh từ 1, tức i ∈ [1,n], sử dụng vector để lưu
    // đồ thị
    int d1[N], d2[N], up[N], x, y,
        mini = 1e9;  // d1, d2 tương ứng với len1, len2 ở trên
    
    struct node {
      int to, val;  // to là đỉnh mà cạnh hướng tới, val là trọng số cạnh
    };
    
    vector<node> nbr[N];
    
    void dfsd(int cur, int fa) {  // Tính len1 và len2
      for (node nxtn : nbr[cur]) {
        int nxt = nxtn.to,
            w = nxtn.val;  // nxt là đỉnh kề qua cạnh này, w là trọng số cạnh
        if (nxt == fa) {
          continue;
        }
        dfsd(nxt, cur);
        if (d1[nxt] + w > d1[cur]) {  // Có thể cập nhật đường đi dài nhất
          d2[cur] = d1[cur];
          d1[cur] = d1[nxt] + w;
        } else if (d1[nxt] + w >
                   d2[cur]) {  // Không thể cập nhật đường đi dài nhất, nhưng cập
                               // nhật được đường đi dài nhì
          d2[cur] = d1[nxt] + w;
        }
      }
    }
    
    void dfsu(int cur, int fa) {
      for (node nxtn : nbr[cur]) {
        int nxt = nxtn.to, w = nxtn.val;
        if (nxt == fa) {
          continue;
        }
        up[nxt] = up[cur] + w;
        if (d1[nxt] + w != d1[cur]) {  // Nếu đường đi dài nhất trong cây con của
                                       // mình không nằm trong cây con nxt
          up[nxt] = max(up[nxt], d1[cur] + w);
        } else {  // Đường đi dài nhất trong cây con của mình nằm trong cây con nxt,
                  // chỉ có thể dùng đường đi dài nhì
          up[nxt] = max(up[nxt], d2[cur] + w);
        }
        dfsu(nxt, cur);
      }
    }
    
    void GetTreeCenter() {  // Tìm tâm của cây, lưu vào x và y (nếu tồn tại)
      dfsd(1, 0);
      dfsu(1, 0);
      for (int i = 1; i <= n; i++) {
        if (max(d1[i], up[i]) <
            mini) {  // Tìm thấy đỉnh có max(len1[x], up[x]) nhỏ nhất hiện tại
          mini = max(d1[i], up[i]);
          x = i;
          y = 0;
        } else if (max(d1[i], up[i]) == mini) {  // Tâm còn lại
          y = i;
        }
      }
    }
    ```

### Ví dụ

Giả sử chúng ta có một cây như sau:

```text
           A
          / \
         B   C
        / \   \
       D   E   F
```

-   Đường kính của cây là $D \rightarrow B \rightarrow A \rightarrow C \rightarrow F$. Độ dài đường kính là $4$.
-   Tâm của cây là đỉnh $A$, vì đường đi dài nhất xuất phát từ $A$ (đến $D$ hoặc $F$) đều có độ dài là $2$.
-   Nếu chọn $B$ hoặc $C$ làm gốc của cây, đường đi dài nhất xuất phát từ các đỉnh này sẽ tăng lên, do đó chúng không phải là tâm của cây.

### Độ phức tạp thời gian

Độ phức tạp thời gian của thuật toán trên là $O(n)$, trong đó $n$ là số lượng đỉnh trong cây.

## Tham khảo

-   [TutorialsPoint: Centers of a Tree](https://www.tutorialspoint.com/centers-of-a-tree)
-   [ProofWiki: Definition of Center of Tree](https://proofwiki.org/wiki/Definition:Center_of_Tree)
-   [Wikipedia: Tree (graph theory)](https://en.wikipedia.org/wiki/Tree_%28graph_theory%29#Properties)
