author: sshwy, zhouyuyang2002, StudyingFather, Ir1d, ouuan, Enter-tainer, AtomAlpaca

## Giới thiệu

Cartesian Tree là một loại cây nhị phân, mỗi nút được cấu tạo từ một cặp khóa $(k,w)$. Yêu cầu $k$ thỏa mãn tính chất của cây tìm kiếm nhị phân (BST), còn $w$ thỏa mãn tính chất của heap. Nếu các khóa $k,w$ của Cartesian Tree đã được xác định, đồng thời các giá trị $k$ đôi một khác nhau và các giá trị $w$ cũng đôi một khác nhau, thì cấu trúc của Cartesian Tree này là duy nhất. Như hình dưới đây:

![eg](./images/cartesian-tree-1.svg)

(Hình ảnh từ Wikipedia)

Cartesian Tree ở trên tương đương với việc lấy giá trị phần tử của mảng làm khóa $w$, còn chỉ số mảng làm khóa $k$. Có thể thấy, khóa $k$ của cây này thỏa mãn tính chất BST, còn khóa $w$ thỏa mãn tính chất của min-heap. Theo tính chất của cây tìm kiếm nhị phân, trong loại Cartesian Tree đặc biệt này, các chỉ số bên trong một cây con tạo thành một đoạn liên tiếp.

Khi sử dụng Cartesian Tree trong lập trình thi đấu, người ta thường dùng chỉ số mảng làm khóa $k$ của cặp khóa, và chỉ số mảng $k$ thỏa mãn tính chất BST.

Khi sử dụng $k,w$ ở phần dưới đây, mặc định $k$ thỏa mãn tính chất BST và $w$ thỏa mãn tính chất heap.

## Xây dựng Cartesian Tree bằng ngăn xếp đơn điệu

### Quá trình

Chúng ta xét việc chèn lần lượt các phần tử theo thứ tự $k$ tăng dần vào Cartesian Tree hiện tại.

Đối với một Cartesian Tree, định nghĩa "chuỗi phải" (right spine) là chuỗi được tạo thành bằng cách đi từ nút gốc liên tục xuống con phải, cho đến khi gặp một nút không có con phải. Khi đó, sau khi chèn một nút mới, nút này chắc chắn nằm trên chuỗi phải. Vì ta chèn theo thứ tự $k$ tăng dần (thỏa mãn tính chất BST), nên nút mới chèn chắc chắn nằm ở **ngoài cùng bên phải** của cây. Nút này không thể là con trái và cũng không có con phải.

Do đó, ta so sánh từ dưới lên trên giá trị $w$ của các nút trên chuỗi phải với nút hiện tại $u$; nếu tìm thấy một nút $x$ trên chuỗi phải thỏa mãn $w_x<w_u$, ta gắn $u$ làm con phải của $x$, còn cây con phải ban đầu của $x$ sẽ trở thành cây con trái của $u$.

Phần khung màu đỏ trong hình chính là chuỗi phải mà chúng ta luôn duy trì:

![build](./images/cartesian-tree-2.svg)

Hiển nhiên mỗi phần tử vào và ra khỏi chuỗi phải tối đa một lần (hay nói cách khác, thời gian tồn tại của mỗi nút trên chuỗi phải là một khoảng liên tục). Ta có thể dùng ngăn xếp đơn điệu (monotonic stack) để duy trì các nút trên chuỗi phải của Cartesian Tree hiện tại. Khi một nút không còn nằm trên chuỗi phải nữa thì lấy nó ra khỏi ngăn xếp. Như vậy mỗi nút vào và ra tối đa một lần, độ phức tạp là $O(n)$.

???+ note "Cartesian Tree và Treap"
    Thực tế, Treap là một dạng của Cartesian Tree, chỉ khác là giá trị $w$ trong Treap hoàn toàn ngẫu nhiên. Treap có thuật toán xây dựng tuyến tính: nếu sắp xếp trước các khóa $k$, ta có thể sử dụng thuật toán ngăn xếp đơn điệu nêu trên để xây dựng, chỉ là ít khi dùng theo cách này.

### Cài đặt C++

```cpp
// stk duy trì chỉ số trong dãy tương ứng với các nút trên Cartesian Tree
for (int i = 1; i <= n; i++) {
  int k = top;  // top biểu thị đỉnh ngăn xếp trước thao tác, k biểu thị đỉnh
                // ngăn xếp hiện tại
  while (k > 0 && w[stk[k]] > w[i]) k--;  // Duy trì các nút trên chuỗi phải
  if (k) rs[stk[k]] = i;  // Phần tử đỉnh ngăn xếp.con phải := phần tử hiện tại
  if (k < top)
    ls[i] =
        stk[k +
            1];  // Phần tử hiện tại.con trái := phần tử vừa bị pop ra trước đó
  stk[++k] = i;  // Đưa phần tử hiện tại vào ngăn xếp
  top = k;
}
```

## Bài tập ví dụ

???+ note "[HDU 1506. Largest Rectangle in a Histogram](https://acm.hdu.edu.cn/showproblem.php?pid=1506)"
    Cho $n$ vị trí, chiều cao tại mỗi vị trí là $h_i$, hãy tìm hình chữ nhật con có diện tích lớn nhất. Như hình dưới đây:
    
    ![eg](./images/cartesian-tree-3.svg)
    
    Phần tô đậm chính là hình chữ nhật con lớn nhất trong hình.

??? note "Ý tưởng giải"
    Cụ thể, ta lấy chỉ số làm khóa $k$ và $h_i$ làm khóa $w$ thỏa mãn tính chất min-heap để xây dựng một Cartesian Tree gồm các cặp $(i,h_i)$.
    
    Khi đó, ta duyệt qua từng nút $u$, lấy $w_u$ (tức chiều cao $h$ của nút $u$) làm chiều cao của hình chữ nhật con lớn nhất. Do Cartesian Tree ta xây dựng thỏa mãn tính chất min-heap, nên chiều cao của mọi nút trong cây con gốc $u$ đều lớn hơn hoặc bằng $w_u$. Mặt khác, ta cũng biết các chỉ số trong cây con gốc $u$ tạo thành một đoạn liên tiếp. Vì vậy, chỉ cần biết kích thước cây con là có thể tính được diện tích hình chữ nhật con lớn nhất trên đoạn này. Chỉ cần dùng giá trị tính được ở mỗi nút để cập nhật đáp án. Hiển nhiên việc này có thể thực hiện trong một lần DFS, nên độ phức tạp là $O(n)$.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/cartesian-tree/cartesian-tree_1.cpp"
    ```

## Tài liệu tham khảo

[Cartesian Tree - Wikipedia](https://zh.wikipedia.org/wiki/%E7%AC%9B%E5%8D%A1%E5%B0%94%E6%A0%91)
