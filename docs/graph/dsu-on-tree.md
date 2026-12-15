author: abc1763613206, cesonic, Ir1d, MingqiHuang, xinchengo, xiaofu-15191, hsefz-ChenJunJie

## Giới thiệu

Thuật toán heuristic là gì?

Thuật toán heuristic là sự tối ưu hóa một số thuật toán dựa trên kinh nghiệm và cảm nhận trực quan của con người.

Lấy một ví dụ, phổ biến nhất chính là gộp heuristic trong DSU (Disjoint Set Union), mã nguồn như sau:

```cpp
void merge(int x, int y) {
  int xx = find(x), yy = find(y);
  if (size[xx] < size[yy]) swap(xx, yy);
  fa[yy] = xx;
  size[xx] += size[yy];
}
```

Ở đây, đối với hai tập hợp có kích thước khác nhau, chúng ta gộp tập hợp nhỏ vào tập hợp lớn, chứ không gộp tập hợp lớn vào tập hợp nhỏ.

Tại sao lại như vậy? Kích thước của tập hợp này có thể được xem là chiều cao của tập hợp (trong trường hợp bình thường), và việc gộp tập hợp có chiều cao nhỏ vào tập hợp có chiều cao lớn rõ ràng giúp chúng ta tìm nút cha dễ dàng hơn.

Cho cây có chiều cao nhỏ hơn trở thành cây con của cây có chiều cao lớn hơn, tối ưu hóa này có thể được gọi là thuật toán gộp heuristic.

## Nội dung thuật toán

Gộp heuristic trên cây (dsu on tree) là một thuật toán dành cho một số bài toán ngoại tuyến (offline) trên cây, có tốc độ lớn hơn hoặc bằng phần lớn các thuật toán khác và dễ hiểu, dễ cài đặt hơn.

Xét bài toán sau: [Đếm màu trên cây](https://www.luogu.com.cn/problem/U41492).

???+ note "Bài toán mở đầu"
    Cho một cây gồm $n$ nút có gốc tại $1$, màu của nút $u$ là $c_u$. Hiện tại với mỗi nút $u$, hãy truy vấn xem trong cây con gốc $u$ xuất hiện tổng cộng bao nhiêu màu khác nhau.
    
    $n\le 2\times 10^5$.

![dsu-on-tree-1.png](./images/dsu-on-tree-1.svg)

Đối với loại bài toán này, cách giải quyết phần lớn là sử dụng rất nhiều cấu trúc dữ liệu (cây lồng cây, v.v.). Nếu có thể xử lý ngoại tuyến, liệu có phương pháp nào đơn giản hơn không?

## Quá trình

Vì hỗ trợ xử lý ngoại tuyến, ta xét việc tiền xử lý rồi xuất đáp án trong $O(1)$.

Độ phức tạp thời gian của việc tiền xử lý trực tiếp bằng vét cạn là $O(n^2)$, tức là duyệt qua từng nút con một lần; độ phức tạp mỗi lần duyệt rõ ràng cùng bậc với $n$, có $n$ nút, do đó độ phức tạp là $O(n^2)$.

Có thể thấy, đáp án của mỗi nút được suy ra từ cây con của nó và chính bản thân nó; ta xét việc tận dụng tính chất này để xử lý bài toán.

Trước tiên tiền xử lý kích thước cây con và con nặng (heavy child) của mỗi nút. Con nặng có định nghĩa giống như trong Heavy-Light Decomposition (HLD), tức là nút con có số lượng nút trong cây con nhiều nhất. Quá trình này có thể hoàn thành trong thời gian $O(n)$.

Chúng ta dùng $cnt_i$ để biểu thị số lần xuất hiện của màu $i$, $ans_u$ để biểu thị đáp án của nút $u$.

Khi duyệt nút $u$, thao tác theo các bước sau:

1.  Duyệt các con nhẹ (không phải con nặng) của $u$ trước và tính đáp án, nhưng **không giữ lại ảnh hưởng của chúng lên mảng $cnt$ sau khi duyệt**;
2.  Duyệt con nặng của nó, **giữ lại ảnh hưởng của nó lên mảng $cnt$**;
3.  Duyệt lại các nút trong cây con của các con nhẹ của $u$, thêm đóng góp của các nút này vào để thu được đáp án của $u$.

![dsu-on-tree-2.png](./images/dsu-on-tree-2.svg)

Hình trên là một ví dụ.

Như vậy, đối với một nút, chúng ta duyệt một lần cây con nặng và hai lần các cây con không nặng, rõ ràng là có lợi nhất.

Thông qua việc thực hiện quá trình này, chúng ta thu được đáp án cho tất cả các cây con của nút này.

Tại sao không gộp bước 1 và bước 3 lại? Bởi vì mảng $cnt$ không thể dùng lặp lại nhiều lần (cho từng con nhẹ đồng thời), nếu không không gian bộ nhớ sẽ quá lớn, cần hoàn thành trong không gian $O(n)$.

Rõ ràng nếu một nút $u$ được duyệt $x$ lần, thì con nặng của nó sẽ được duyệt $x$ lần, còn con nhẹ (nếu có) sẽ được duyệt $2x$ lần.

Lưu ý ngoài con nặng ra, mỗi lần duyệt xong phải xóa sạch $cnt$ về $0$.

## Chứng minh

Chúng ta định nghĩa cạnh nặng và cạnh nhẹ giống như trong Heavy-Light Decomposition (HLD) (cạnh nối tới con nặng là cạnh nặng, còn lại là cạnh nhẹ). Về định nghĩa con nặng và cạnh nặng, có thể xem hình dưới đây, đối với một cây có $n$ nút:

Số cạnh nhẹ từ nút gốc đến một nút bất kỳ trên cây không vượt quá $\log n$ cạnh. Giả sử từ gốc đến nút đó có $x$ cạnh nhẹ, kích thước cây con của nút đó là $y$; rõ ràng kích thước cây con của nút con được nối bởi cạnh nhẹ nhỏ hơn một nửa kích thước cây con của nút cha (nếu lớn hơn một nửa thì đã không phải cạnh nhẹ), vậy thì $y<n/2^x$, hiển nhiên $n>2^x$, nên $x<\log n$.

Hơn nữa, vì nếu một nút là con nặng của cha nó, thì cây con của nó chắc chắn nhiều nút nhất trong số các anh em của nó, nên tất cả các nút cha nối bởi cạnh nặng trên đường đi từ nút bất kỳ đến gốc khi tính đáp án chắc chắn sẽ không duyệt lại nút này. Do đó, số lần duyệt một nút bằng số cạnh nhẹ trên đường đi từ nó đến nút gốc $+1$ (sở dĩ phải $+1$ là vì bản thân nó cần được duyệt tới), suy ra số lần duyệt một nút $\le\log n+1$. Tổng độ phức tạp thời gian sẽ là $O(n(\log n+1))=O(n\log n)$, xuất đáp án tốn $O(m)$.

![dsu-on-tree-3.png](./images/dsu-on-tree-3.svg)

*Trong hình, các cạnh được tô đậm là cạnh nặng, nút con mà cạnh nặng hướng tới là con nặng*

## Tối ưu hóa

Trong quá trình chứng minh có đề cập, dsu on tree tận dụng khái niệm con nhẹ/con nặng trong Heavy-Light Decomposition (HLD) để tăng tốc việc gộp. Đã như vậy, chúng ta cũng có thể trực tiếp tận dụng thứ tự DFS thu được từ HLD, chuyển đệ quy thành lặp để tối ưu hóa thêm hằng số của dsu on tree.

Bản thân thứ tự DFS đã có tính chất sau: cây con của một nút chắc chắn liên tiếp trên thứ tự DFS. Vì vậy, có thể duyệt ngược mảng thứ tự DFS. Điều này đảm bảo khi duyệt đến một nút, các nút khác trong cây con của nó chắc chắn đã được xử lý xong.

Thứ tự DFS thu được từ Heavy-Light Decomposition (HLD) có tính chất ưu việt sau: một chuỗi nặng chắc chắn liên tiếp trên thứ tự DFS. Vì vậy, khi duyệt các nút theo thứ tự ngược của thứ tự DFS, đối với nút ở đỉnh của một chuỗi nặng, nút tiếp theo được duyệt chắc chắn không phải là cha của nút đó, nên phải xóa sạch ảnh hưởng của nó; ngoài ra, đối với nút không ở đỉnh chuỗi nặng, nút được duyệt ngay trước đó hoặc là con nặng của chính nó, hoặc là nút thuộc nhánh khác đã xóa sạch ảnh hưởng, nên có thể kế thừa trực tiếp ảnh hưởng của nó. Trên cơ sở đó, lại tận dụng thứ tự DFS để thống kê nhanh ảnh hưởng của tất cả các con nhẹ và ghi nhận đáp án.

Quá trình trên được gọi là cài đặt không đệ quy / cài đặt lặp của dsu on tree (còn gọi là cài đặt theo thứ tự DFS của dsu on tree). So với cài đặt đệ quy ban đầu, nó giảm bớt chi phí thời gian và không gian của việc gọi hàm đệ quy, đạt được sự tối ưu hằng số không nhỏ, **đặc biệt khi xử lý các cây chứa nhiều cấu trúc dạng chuỗi, nó có ưu thế rõ rệt về không gian ngăn xếp (stack).**

## Cài đặt

??? example "Cài đặt tham khảo"
    === "Cài đặt đệ quy"
        ```cpp
        --8<-- "docs/graph/code/dsu-on-tree/dsu-on-tree_1.cpp"
        ```
    
    === "Cài đặt không đệ quy"
        ```cpp
        --8<-- "docs/graph/code/dsu-on-tree/dsu-on-tree_2.cpp"
        ```

## Ứng dụng

1.  Một số bài toán mà lời giải chuẩn được người ra đề thiết kế là dsu on tree

    Ví dụ như [CF741D](http://codeforces.com/problemset/problem/741/D). Cho một cây, trọng số của mỗi nút là các chữ cái từ `'a'` đến `'v'`, mỗi truy vấn yêu cầu tìm một đường đi trong một cây con sao cho các ký tự trên đường đi đó sau khi sắp xếp lại trở thành một string đối xứng (palindrome).

    Vì là sắp xếp lại để thành string đối xứng, nên một ký tự xuất hiện hai lần coi như không xuất hiện, nói cách khác, đường đi này thỏa mãn **có nhiều nhất một ký tự xuất hiện lẻ lần**.

    Cách làm thông thường là DFS với mỗi nút, cứ đến một nút lại vét cạn tất cả các chữ cái để tìm đường đi có giá trị XOR với nó cho kết quả có số bit 1 không quá 1, rồi lấy giá trị lớn nhất; như vậy tốn $O(n^2\log n)$, có thể dùng dsu on tree tối ưu xuống $O(n\log^2n)$. Về cách làm cụ thể, có thể tham khảo phần đọc thêm bên dưới.

2.  Những bài toán có thể dùng dsu để giải tạm / ăn điểm thành phần

    Có thể ăn một số điểm thành phần của các bài cây lồng cây (không có thao tác chỉnh sửa), hơn nữa độ phức tạp của dsu tốt hơn $O(n\sqrt{m})$ của Mo's Algorithm trên cây.

## Bài tập luyện tập

[CF600E Lomsat gelral](http://codeforces.com/problemset/problem/600/E)

Tóm tắt đề bài: Các nút của cây có màu, một màu chiếm lĩnh một cây con khi và chỉ khi không có màu nào khác xuất hiện nhiều hơn nó trong cây con này. Tính tổng các màu chiếm lĩnh mỗi cây con.

[UOJ284 快乐游戏鸡 (Happy Game Chicken)](https://uoj.ac/problem/284)

[CF1709E XOR Tree](https://codeforces.com/contest/1709/problem/E)

## Tài liệu tham khảo / Đọc thêm

[Giới thiệu dsu on tree của tác giả bài CF741D](http://codeforces.com/blog/entry/44351)

[Lời giải của tác giả này](http://codeforces.com/blog/entry/48871)
