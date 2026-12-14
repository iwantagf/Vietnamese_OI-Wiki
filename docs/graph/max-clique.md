author: Persdre

Kiến thức tiên quyết: [Clique](./concept.md)

## Giới thiệu

Trong khoa học máy tính, bài toán clique là bài toán tính toán nhằm tìm các clique (tập con các đỉnh mà mọi cặp đỉnh đều kề nhau, còn gọi là đồ thị con đầy đủ) trong một đồ thị cho trước.

Bài toán clique cũng xuất hiện trong đời sống thực tế. Chẳng hạn, xét một mạng xã hội trong đó các đỉnh của đồ thị đại diện cho người dùng, còn các cạnh đại diện cho việc hai người dùng được nối với nhau có quen biết nhau. Khi đó, tìm được một clique tức là tìm được một nhóm người đều quen biết lẫn nhau.

Để tìm ra nhóm người quen biết nhau lớn nhất trong mạng xã hội này, ta cần đến thuật toán tìm clique lớn nhất (maximum clique).

Chúng ta đã giới thiệu khái niệm [clique cực đại](./concept.md) (maximal clique); clique lớn nhất là clique cực đại có số lượng đỉnh nhiều nhất.

## Giải thích

Ý tưởng là sử dụng đệ quy và quay lui (backtracking), dùng một danh sách để lưu các đỉnh, mỗi lần thêm một đỉnh mới vào đều kiểm tra xem các đỉnh này có còn tạo thành một clique hay không. Nếu sau khi thêm đỉnh này vào mà không còn là một clique nữa, ta quay lui về vị trí thỏa mãn điều kiện rồi thử thêm đỉnh khác.

Lý do áp dụng chiến lược quay lui là vì chúng ta không biết trước một đỉnh $v$ nào đó **cuối cùng** có thuộc về clique lớn nhất hay không. Nếu thuật toán đệ quy chọn $v$ làm thành viên của clique lớn nhất nhưng không tìm được clique lớn nhất, thì cần quay lui và tìm lời giải cho clique lớn nhất không chứa $v$.

## Quy trình

Thuật toán **Bron–Kerbosch** tối ưu hóa ý tưởng này. Dạng cơ bản của thuật toán sử dụng ba tập hợp $R$, $P$, $X$ để tìm kiếm đệ quy. Các bước như sau:

1.  Khởi tạo tập $R, X$ rỗng, tập $P$ là tập hợp tất cả các đỉnh trong đồ thị.
2.  Mỗi lần lấy một đỉnh $v$ từ tập $P$. Khi tập $P$ không còn đỉnh nào, có hai trường hợp:
    1.  Tập $R$ là một clique cực đại, lúc này tập $X$ rỗng.
    2.  Tập $X$ khác rỗng, $R$ không phải là clique cực đại, lúc này tiến hành quay lui.
3.  Với mỗi đỉnh $v$ lấy ra từ tập $P$, thực hiện các thao tác sau:
    1.  Thêm đỉnh $v$ vào tập $R$, sau đó đệ quy với các tập $R, P, X$.
    2.  Xóa đỉnh $v$ khỏi tập $P$, đồng thời thêm đỉnh $v$ vào tập $X$.
    3.  Nếu cả hai tập $P, X$ đều rỗng thì tập $R$ chính là một clique cực đại.

Phương pháp này vẫn có thể tối ưu thêm. Có thể chọn đỉnh trục (pivot vertex) để tăng tốc quá trình tìm kiếm và quay lui. Một hướng tối ưu khác là sắp xếp tất cả các đỉnh ngay từ đầu, rồi duyệt theo thứ tự chỉ số để tránh trùng lặp.

## Cài đặt

### Mã giả

```text
R := {}
P := node set of G 
X := {}

BronKerbosch1(R, P, X):
    if P and X are both empty:
        report R as a maximal clique
    for each vertex v in P:
        BronKerbosch1(R ⋃ {v}, P ⋂ N(v), X ⋂ N(v))
        P := P \ {v}
        X := X ⋃ {v}
```

### Cài đặt C++

??? note "Mã nguồn cài đặt"
    ```cpp
    --8<-- "docs/graph/code/max-clique/max-clique_1.cpp"
    ```

## Bài tập ví dụ

???+ note "[POJ 2989: All Friends](http://poj.org/problem?id=2989)"
    Tóm tắt đề bài: Cho $n$ người, trong đó có $m$ cặp bạn bè, hãy tìm số lượng clique cực đại.

Ý tưởng: Bài tập mẫu, cần sử dụng thuật toán Bron–Kerbosch.

Mã giả:

```text
 BronKerbosch(All, Some, None):  
     if Some and None are both empty:  
         report All as a maximal clique // Đã chọn xong tất cả các đỉnh và không còn đỉnh nào không thể chọn, cộng dồn vào đáp án  
     for each vertex v in Some: // Duyệt qua từng phần tử trong Some  
         BronKerbosch1(All ⋃ {v}, Some ⋂ N(v), None ⋂ N(v))   
         // Thêm v vào All; hiển nhiên chỉ những người là bạn của v mới có thể làm ứng viên, và trong None cũng chỉ những người là bạn của v mới ảnh hưởng đến bước tiếp theo  
         Some := Some - {v} // Đã tìm kiếm xong, xóa khỏi Some và thêm vào None  
         None := None ⋃ {v} 
```

Để tăng tốc quá trình tìm kiếm và quay lui, có thể chọn đỉnh trục (pivot vertex) $v$.

Trong thuật toán trên chắc chắn có nhiều nhánh tính lặp lại các clique cực đại đã tìm được trước đó rồi mới quay lui.

Lấy ba tập $R$, $P$, $X$ đã nêu ở trên làm ví dụ:

Ta xét vấn đề sau: lấy một đỉnh $u$ trong tập $P\cup X$ để kết hợp với tập $R$ tạo thành clique cực đại, khi đó đỉnh được chọn tiếp theo chắc chắn phải là một đỉnh thuộc $P\cap N(u)$ ($N(u)$ là tập các đỉnh kề với $u$).

Nếu sau khi chọn $u$ mà ta lại chọn thêm một đỉnh $v$ kề với $u$ cũng có thể thêm vào clique cực đại, thì ta chỉ cần chọn $u$ là đủ. Làm như vậy sẽ giảm được các phép tính trùng lặp đối với $v$ về sau. Sau đó ta chỉ cần xét các đỉnh không kề với $u$.

Mã nguồn C++ sau khi tối ưu:

??? note "Mã nguồn cài đặt"
    ```cpp
    --8<-- "docs/graph/code/max-clique/max-clique_2.cpp"
    ```

## Bài tập

-   [ZOJ 1492 Maximum Clique](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?page=4&problemSetProblemId=91827364991)
-   [POJ 1419 Clique lớn nhất trên đồ thị vô hướng](http://poj.org/problem?id=1419)
-   [POJ 1129 Đài phát thanh](http://poj.org/problem?id=1129)

## Tài liệu tham khảo

-   [Bài toán Clique - Wikipedia](https://en.wikipedia.org/wiki/Clique_problem)
-   [Clique cực đại, clique lớn nhất trên đồ thị vô hướng (Thuật toán Bron–Kerbosch)](https://blog.csdn.net/yo_bc/article/details/77453478)
-   [Bài toán Clique lớn nhất —— Thuật toán Bron–Kerbosch](https://hallelujahjeff.github.io/2018/04/12/34/)
-   [Bài toán Clique lớn nhất](https://www.cnblogs.com/zhj5chengfeng/archive/2013/07/29/3224092.html)
