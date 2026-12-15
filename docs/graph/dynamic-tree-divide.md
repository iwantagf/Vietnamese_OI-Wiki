## Phân rã trọng tâm động

Phân rã trọng tâm động (Dynamic Centroid Decomposition) được dùng để giải quyết các bài toán thống kê thông tin đường đi trên cây **có thao tác thay đổi trọng số đỉnh / trọng số cạnh**.

### Cây phân rã trọng tâm

Nhắc lại quá trình tính toán của phân rã trọng tâm (Centroid Decomposition).

Đối với đỉnh $x$, các đường đi đơn trong cây con của nó gồm hai loại: đi qua đỉnh $x$, được tạo thành từ một hoặc hai đường đi xuất phát từ $x$; và không đi qua đỉnh $x$, tức là những đường đi đã nằm hoàn toàn trong cây con của các đỉnh con của nó.

Để tính toán các đường đi đơn trong một cây con, ta chọn một tâm chia để trị $rt$, tính toán thông tin các đường đi trong cây con đi qua đỉnh này, sau đó đối với mỗi đỉnh con của nó, coi thành phần liên thông chứa đỉnh đó sau khi xóa $rt$ là một cây con và đệ quy tính toán. Các tâm chia để trị được chọn sẽ tạo thành một cấu trúc dạng cây, gọi là **cây phân rã trọng tâm (Centroid Tree)**. Ta nhận thấy tổng kích thước của các thành phần liên thông đại diện bởi các đỉnh ở cùng một tầng trong cây phân rã trọng tâm (tức là các thành phần liên thông lấy đỉnh đó làm tâm chia để trị) là $O(n)$. Điều này có nghĩa là độ phức tạp thời gian của phân rã trọng tâm phụ thuộc vào độ sâu của cây phân rã trọng tâm; nếu độ sâu của cây phân rã trọng tâm là $h$, thì độ phức tạp của phân rã trọng tâm là $O(nh)$.

Có thể chứng minh rằng, khi mỗi lần ta chọn trọng tâm của thành phần liên thông làm tâm chia để trị, độ sâu của cây phân rã trọng tâm là nhỏ nhất, đạt $O(\log n)$. Như vậy, ta có thể thống kê thông tin của $O(n^2)$ đường đi trên cây trong độ phức tạp thời gian $O(n\log n)$.

Trong quá trình phân rã trọng tâm động, cấu trúc cây ban đầu không thay đổi, do đó cấu trúc của cây phân rã trọng tâm cũng không thay đổi.

Dưới đây là mã nguồn tham khảo để dựng cây phân rã trọng tâm:

```cpp
void calcsiz(int x, int f) {
  siz[x] = 1;
  maxx[x] = 0;
  for (int j = h[x]; j; j = nxt[j])
    if (p[j] != f && !vis[p[j]]) {
      calcsiz(p[j], x);
      siz[x] += siz[p[j]];
      maxx[x] = max(maxx[x], siz[p[j]]);
    }
  maxx[x] = max(maxx[x], sum - siz[x]);  // maxx[x] biểu thị kích thước cây con
                                         // lớn nhất khi lấy x làm gốc
  if (maxx[x] < maxx[rt])
    rt = x;  // Ở đây không được viết <=, đảm bảo trong lần calcsiz thứ hai thì
             // rt không thay đổi
}

void pre(int x) {
  vis[x] = true;  // Đánh dấu không xét đỉnh x trong quá trình sau này
  for (int j = h[x]; j; j = nxt[j])
    if (!vis[p[j]]) {
      sum = siz[p[j]];
      rt = 0;
      maxx[rt] = inf;
      calcsiz(p[j], -1);
      calcsiz(rt, -1);  // Tính hai lần, lần thứ hai tìm kích thước các cây con
                        // khi lấy rt làm gốc
      fa[rt] = x;
      pre(rt);  // Ghi nhận cha trên cây phân rã trọng tâm
    }
}

int main() {
  sum = n;
  rt = 0;
  maxx[rt] = inf;
  calcsiz(1, -1);
  calcsiz(rt, -1);
  pre(rt);
}
```

### Cài đặt thao tác cập nhật

Khi truy vấn và cập nhật, ta nhảy trực tiếp lên các đỉnh cha trên cây phân rã trọng tâm để sửa đổi. Vì độ sâu của cây phân rã trọng tâm tối đa là $O(\log n)$, nên độ phức tạp của cách làm này được đảm bảo.

Trong quá trình phân rã trọng tâm động, ta cần biết khoảng cách từ một đỉnh đến các tổ tiên của nó trên cây phân rã trọng tâm và các thông tin khác. Do một đỉnh có tối đa $O(\log n)$ tổ tiên, ta có thể tính thêm độ sâu $dep[x]$ khi dựng cây phân rã trọng tâm hoặc sử dụng LCA để tiền xử lý các khoảng cách này hoặc truy vấn trực tiếp theo thời gian thực. **Lưu ý**: khoảng cách từ một đỉnh đến các tổ tiên của nó trên cây phân rã trọng tâm không nhất thiết tăng dần, nên không thể cộng dồn!

Trong quá trình phân rã trọng tâm động, một đỉnh có thể bị tính trùng lặp trong thông tin của các đỉnh tổ tiên trên cây phân rã trọng tâm, khi đó ta cần loại bỏ ảnh hưởng của phần trùng lặp. Phương pháp chung là đối với một thành phần liên thông ta lưu trữ theo hai cách: một là thông tin khoảng cách từ nó đến tâm chia để trị, hai là thông tin khoảng cách từ nó đến cha của tâm chia để trị trên cây phân rã trọng tâm. Các bài tập ví dụ sẽ minh họa cách làm này.

??? note "Bài tập ví dụ [「ZJOI2007」Trốn tìm](https://www.luogu.com.cn/problem/P2056)"
    Cho một cây có $n$ đỉnh, ban đầu tất cả các đỉnh đều có màu đen. Bạn cần thực hiện hai loại thao tác sau:
    
    1.  Đảo ngược màu của một đỉnh (trắng thành đen, đen thành trắng);
    2.  Hỏi khoảng cách giữa hai đỉnh màu đen xa nhau nhất trên cây.
    
        $n\le 10^5,m\le 5\times 10^5$

Dựng cây phân rã trọng tâm, đối với mỗi đỉnh $x$ ta duy trì hai **heap hỗ trợ xóa (deletable heap)**. $dist[x]$ lưu thông tin khoảng cách từ tất cả các đỉnh đen trong thành phần liên thông đại diện bởi $x$ đến $x$; $ch[x]$ biểu thị thông tin khoảng cách đến $x$ của các đỉnh đen trong tất cả các đỉnh con của $x$ trên cây phân rã trọng tâm và chính $x$. Do cách tìm đáp án tham lam của bài toán này, và hai đường đi xuất phát từ cùng một cây con không thể tạo thành một đường đi hợp lệ hoàn chỉnh, nên trong heap này ta chỉ chèn giá trị của chính nó và giá trị lớn nhất trong mỗi cây con của nó. Ta nhận thấy tổng của hai giá trị lớn nhất trong $ch[x]$ (nếu không đủ hai giá trị thì lấy tất cả) chính là đường đi có hai đầu mút màu đen dài nhất đi qua đỉnh $x$ khi tâm chia để trị là $x$. Ta có thể dùng heap hỗ trợ xóa $ans$ để lưu đáp án của tất cả các đỉnh, giá trị lớn nhất trong heap này chính là đáp án cần tìm.

Ta có thể duy trì các heap hỗ trợ xóa $dist[x], ch[x], ans$ theo định nghĩa trên. Khi giá trị trong $dist[x]$ thay đổi, ta cũng có thể cập nhật $ch[x], ans$ trong độ phức tạp thời gian $O(\log n)$.

Dưới đây phân tích sự thay đổi của $dist[x]$ khi đảo ngược màu của một đỉnh. Nếu đỉnh ban đầu là màu đen thì thực hiện thao tác xóa; nếu ban đầu là màu trắng thì thực hiện thao tác chèn.

Giả sử ta cần đảo ngược màu của đỉnh $x$. Đối với mọi tổ tiên $u$ của nó, ta chèn hoặc xóa $dist(x,u)$ trong $dist[u]$, đồng thời cập nhật giá trị của $ch[x], ans$. Đặc biệt, ta cần chèn hoặc xóa giá trị $0$ trong $ch[x]$.

Mã nguồn tham khảo:

```cpp
--8<-- "docs/graph/code/dynamic-tree-divide/dynamic-tree-divide_1.cpp"
```

???+ note "Bài tập ví dụ [Luogu P6329【Mẫu】Cây phân rã trọng tâm | Sóng chấn động](https://www.luogu.com.cn/problem/P6329)"
    Cho một cây có $n$ đỉnh, mỗi đỉnh trên cây có một trọng số $v[x]$. Thực hiện hai loại thao tác sau:
    
    1.  Hỏi tổng trọng số của các đỉnh có khoảng cách đến đỉnh $x$ không vượt quá $y$;
    2.  Sửa đổi trọng số của đỉnh $x$ thành $y$, tức là $v[x]=y$.

Ta sử dụng Segment Tree trọng số cấp phát động (Dynamic Segment Tree) để lưu thông tin khoảng cách.

Tương tự ý tưởng bài trên, đối với mỗi đỉnh, ta duy trì Segment Tree $dist[x]$ biểu thị thông tin khoảng cách từ tất cả các đỉnh trong khối chia để trị $x$ đến đỉnh $x$, với chỉ số là khoảng cách và giá trị cộng thêm là trọng số đỉnh. Segment Tree $ch[x]$ biểu thị thông tin khoảng cách từ tất cả các đỉnh trong khối chia để trị $x$ đến đỉnh cha của đỉnh $x$ trên cây phân rã trọng tâm.

Trong bài toán này, mọi truy vấn và cập nhật đều cần thao tác trên tất cả các tổ tiên trên cây phân rã trọng tâm.

Lấy thao tác truy vấn làm ví dụ: nếu ta muốn hỏi tổng trọng số các đỉnh có khoảng cách đến đỉnh $x$ không vượt quá $y$, trước tiên ta cộng vào đáp án tổng trọng số có chỉ số từ $0$ đến $y$ trong Segment Tree $dist[x]$. Sau đó ta duyệt qua tất cả các tổ tiên $u$ của $x$, gọi tổ tiên cấp thấp hơn ngay sau nó là $v$, đặt $d=dist(x,u)$. Nếu ta không đi vào cây con chứa $x$, tức là cây con gốc $v$, thì ta cộng vào đáp án tổng trọng số có chỉ số từ $0$ đến $y-d$ trong Segment Tree $dist[u]$. Vì ta đã tính trùng lặp phần nằm trong cây con gốc $v$, nên ta phải trừ khỏi đáp án tổng trọng số có chỉ số từ $0$ đến $y-d$ trong Segment Tree $ch[v]$.

Khi cập nhật, cần duy trì đồng thời cả $dist[x]$ và $ch[x]$.

Mã nguồn tham khảo:

```cpp
--8<-- "docs/graph/code/dynamic-tree-divide/dynamic-tree-divide_2.cpp"
```
