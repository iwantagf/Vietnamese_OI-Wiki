author: 0x03A6, abc1763613206, auuuu4, CCXXXI, Conless, Enter-tainer, fanenr, happyZYM, hsfzLZH1, iamtwz, LeverImmy, leverimmy, Lhcfl, Marcythm, RIvance, Tiphereth-A, trudbot, Xeniume, Xeonacid, YBYCS, yuhuoji

Cây đỏ-đen (Red-Black Tree) là một loại cây tìm kiếm nhị phân (BST) tự cân bằng. Mỗi nút lưu thêm một trường `color` (`"RED"` hoặc `"BLACK"`) nhằm đảm bảo cây luôn duy trì trạng thái cân bằng khi thực hiện các thao tác chèn và xóa.

Cây đỏ-đen là một biến thể của B-tree bậc 4 ([cây 2-3-4](https://en.wikipedia.org/wiki/2%E2%80%933%E2%80%934_tree)).[^gilbas1978]

## Tính chất

Một cây đỏ-đen hợp lệ phải tuân theo bốn tính chất sau:

1.  Mỗi nút có màu đỏ hoặc màu đen.
2.  Các nút NIL (nút lá rỗng) có màu đen.
3.  Các nút con của một nút đỏ đều có màu đen.
4.  Trên mọi đường đi từ nút gốc đến các nút NIL, số lượng nút đen là như nhau.

Hình dưới đây minh họa một cây đỏ-đen hợp lệ:

![rbtree-example](images/rbtree-example.svg)

???+ note "Note"
    Một số tài liệu còn bổ sung tính chất thứ năm, yêu cầu nút gốc phải có màu đen. Tính chất này đòi hỏi sau khi hoàn tất thao tác chèn, nếu nút gốc có màu đỏ thì phải tô lại thành màu đen; tuy nhiên, vì việc tô đen nút gốc cũng có thể trì hoãn đến khi thực hiện thao tác xóa, nên tính chất này không bắt buộc phải thỏa mãn (phần cài đặt mã nguồn trong bài viết này có thỏa mãn tính chất này). Để đảm bảo tính chặt chẽ, dưới đây xin trích dẫn [nguyên văn từ Wikipedia](https://en.wikipedia.org/wiki/Red%E2%80%93black_tree#Properties) để làm rõ:
    
    > Some authors, e.g. Cormen & al.,[^cite_note-cormen2009-18]claim "the root is black" as fifth requirement; but not Mehlhorn & Sanders[^cite_note-mehlhorn2008-17]or Sedgewick & Wayne.[^cite_note-algs4-16]Since the root can always be changed from red to black, this rule has little effect on analysis. This article also omits it, because it slightly disturbs the recursive algorithms and proofs.

## Định nghĩa lớp cây đỏ-đen

```cpp
--8<-- "docs/ds/code/rbtree/rbtree.hpp:class-node1"
  // ...
--8<-- "docs/ds/code/rbtree/rbtree.hpp:class-node2"
```

???+ note "Note"
    Trong việc lưu trữ nút của cây đỏ-đen, sử dụng mảng để lưu con trỏ tới các nút con có thể giúp tăng khả năng tái sử dụng mã nguồn.

## Các thao tác

???+ note "Note"
    Có nhiều cách cài đặt thao tác chèn/xóa trên cây đỏ-đen. Bài viết này sử dụng cách cài đặt theo sách *Introduction to Algorithms* (CLRS), chia việc duy trì cân bằng sau khi chèn thành 3 trường hợp và sau khi xóa thành 4 trường hợp.

Các thao tác như duyệt cây đỏ-đen, tìm giá trị nhỏ nhất/lớn nhất, tìm kiếm phần tử, tìm hạng của phần tử, tìm phần tử theo hạng, tìm phần tử tiền nhiệm/kế nhiệm hoàn toàn giống với [Cây tìm kiếm nhị phân](./bst.md), nên không nhắc lại ở đây.

Ngoài ra, trong các chú thích mã nguồn của phần duy trì cân bằng khi chèn/xóa dưới đây, chúng ta quy ước như sau:

-   Dùng `p` để biểu thị nút `p` có màu đen;
-   Dùng `[p]` để biểu thị nút `p` có màu đỏ;
-   Dùng `{p}` để biểu thị nút `p` có màu đỏ hoặc màu đen;
-   Dùng `|p|` để biểu thị nút `p` là nút NIL hoặc có màu đen.

### Xoay

Thao tác xoay là chìa khóa giúp đa số các cây cân bằng duy trì được sự cân bằng; nó cho phép thay đổi độ sâu cục bộ của các nút mà không làm thay đổi kết quả duyệt theo thứ tự giữa (in-order traversal) của một BST hợp lệ.

![rbtree-rotations](images/rbtree-rotate.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:rotate"
    ```

### Chèn

Thao tác chèn trên cây đỏ-đen tương tự như trên BST thông thường. Nút mới được chèn vào ban đầu có màu đỏ; sau khi chèn xong cần căn cứ vào trạng thái của nút vừa chèn và các nút liên quan để điều chỉnh nhằm thỏa mãn bốn tính chất đã nêu ở trên.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert"
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-leaf"
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-fixup1"
        // ...
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-fixup2"
    ```

### Duy trì cân bằng sau khi chèn

???+ note "Note"
    Để hiểu sâu hơn, bạn đọc hãy tự kiểm chứng xem sau khi duy trì cân bằng thì tính chất 4 có được thỏa mãn hay không.

Vì nút được chèn vào nếu không phải là nút gốc thì chắc chắn có màu đỏ, nên sau khi chèn có thể vi phạm tính chất 3 và cần phải duy trì lại tính cân bằng.

Gọi nút vừa chèn là $n$, nút cha của nó là $p$, nút ông là $g$, và nút chú là $u$. Theo tính chất 3, ta biết $g$ chắc chắn có màu đen.

Chúng ta bắt đầu duy trì đệ quy ngược lên từ vị trí chèn; nếu $p$ có màu đen thì có thể dừng lại, ngược lại chia thành 3 trường hợp.

```cpp
--8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-aux1"
      // ...
--8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-aux2"
```

#### Insert case 1

Cả $p$ và $u$ đều có màu đỏ. Lúc này ta chỉ cần đổi màu lại là được.

![](images/rbtree-insert-case1.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-case1"
    ```

#### Insert case 2

$p$ có màu đỏ, $u$ có màu đen, hướng của $p$ và hướng của $n$ khác nhau.

Lúc này ta cần xoay nút $p$ để chuyển về trường hợp thứ ba.

![](images/rbtree-insert-case2.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-case2"
    ```

#### Insert case 3

$p$ có màu đỏ, $u$ có màu đen, hướng của $p$ và hướng của $n$ giống nhau.

Lúc này ta cần xoay nút $g$ để đưa $p$ lên làm gốc của cây con, sau đó hoán đổi màu giữa $p$ và $g$ là được.

![](images/rbtree-insert-case3.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:insert-case3"
    ```

### Xóa

Thao tác xóa trên cây đỏ-đen có thêm một số bước so với BST thông thường. Cụ thể:

-   Nếu nút $n$ cần xóa có hai nút con, ta hoán đổi dữ liệu của $n$ với nút nhỏ nhất $s$ trong cây con bên phải của nó, và gán lại $n$ là $s$. Lúc này $n$ không thể có hai nút con.
-   Nếu nút $n$ cần xóa có một nút con $s$. Theo tính chất 4, $s$ chắc chắn có màu đỏ; và theo tính chất 3, $n$ chắc chắn có màu đen. Do đó ta chỉ cần thay con trỏ tương ứng với $n$ trong nút cha $p$ bằng địa chỉ của $s$, đồng thời thay con trỏ cha của $s$ bằng địa chỉ của $p$, sau đó tô đen $s$ là xong.
-   Nếu nút $n$ cần xóa không có nút con nào. Nếu $n$ là nút gốc hoặc $n$ là nút đỏ thì xóa trực tiếp là được; ngược lại, xóa trực tiếp sẽ vi phạm tính chất 4 nên cần duy trì lại cân bằng.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete"
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-leaf"
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-fixup1"
        // ...
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-fixup2"
    ```

### Duy trì cân bằng sau khi xóa

???+ note "Note"
    Để hiểu sâu hơn, bạn đọc hãy tự kiểm chứng xem sau khi duy trì cân bằng thì tính chất 4 có được thỏa mãn hay không.

Từ phân tích trên, ta biết $n$ là nút lá màu đen và không phải nút gốc. Ta đặt nút cha của $n$ là $p$, nút anh em là $s$, và hai nút cháu lần lượt là $c$ và $d$.

Việc duy trì khi xóa cũng bắt đầu đệ quy ngược lên từ $n$; nếu $n$ là nút gốc hoặc $n$ có màu đỏ thì có thể dừng lại, ngược lại chia thành 4 trường hợp.

```cpp
--8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-aux1"
      // Delete case 1
      // ...
      // Other cases
--8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-aux2"
      // ...
--8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-aux3"
```

#### Delete case 1

$s$ có màu đỏ.

Lúc này ta xoay $p$ để đưa $s$ lên làm gốc cây con, sau đó hoán đổi màu của $s$ và $p$ để chuyển về một trong ba trường hợp còn lại.

![](images/rbtree-remove-case1.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-case1"
    ```

#### Delete case 2

Màu của $p$ không xác định, cả $s$, $c$, $d$ đều có màu đen.

Lúc này chỉ cần tô đỏ $s$ là được.

![](images/rbtree-remove-case2.svg)

Cần lưu ý rằng nếu $p$ có màu đỏ thì sẽ vi phạm tính chất 3, nhưng nếu $p$ có màu đỏ thì vòng lặp sẽ thoát ngay, vì vậy ở bước cuối cùng ta tô đen nó lại.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-case2"
    ```

#### Delete case 3

Màu của $p$ không xác định, $s$ và $d$ đều có màu đen, $c$ có màu đỏ.

Lúc này cần xoay $s$ để $c$ trở thành gốc của cây con tương ứng với $s$ ban đầu, và hoán đổi màu giữa $s$ và $c$ để chuyển về trường hợp thứ tư.

![](images/rbtree-remove-case3.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-case3"
    ```

#### Delete case 4

Màu của $p$ và $c$ không xác định, $s$ có màu đen, $d$ có màu đỏ.

Lúc này cần xoay $p$ để $s$ trở thành gốc của cây con, hoán đổi màu giữa $s$ và $p$, và tô đen $d$ để kết thúc quá trình duy trì cân bằng.

![](images/rbtree-remove-case4.svg)

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:delete-case4"
    ```

## Mã nguồn tham khảo

Đoạn mã dưới đây cài đặt `set` bằng cây đỏ-đen:

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:full"
    ```

??? note "Bài tập ví dụ: [Luogu P3369【Mẫu】Cây cân bằng cơ bản](https://www.luogu.com.cn/problem/P3369) và [Luogu P6136【Mẫu】Cây cân bằng cơ bản (Bản tăng cường dữ liệu)](https://www.luogu.com.cn/problem/P6136)"
    ```cpp
    --8<-- "docs/ds/code/rbtree/rbtree.hpp:class"
    --8<-- "docs/ds/code/rbtree/rbtree_1.cpp:main"
    ```

## Mối liên hệ với cây 2-3-4

Cây 2-3-4 là B-tree bậc 4. Giống như các B-tree thông thường, cây 2-3-4 có thể thực hiện các thao tác tìm kiếm, chèn và xóa trong thời gian $O(\log n)$. Các nút của cây 2-3-4 được chia làm ba loại: nút 2, nút 3 và nút 4, lần lượt chứa một, hai hoặc ba phần tử dữ liệu. Tất cả các nút lá đều nằm ở cùng một độ sâu (tầng thấp nhất) và mọi dữ liệu đều được lưu trữ có thứ tự.

Cây 2-3-4 và cây đỏ-đen là đẳng cấu: bất kỳ một cây đỏ-đen nào cũng tương ứng duy nhất với một cây 2-3-4. Các thao tác mở rộng, tách và gộp nút khi chèn và xóa trên cây 2-3-4 tương ứng với việc đổi màu và xoay trên cây đỏ-đen. Hình dưới đây cho thấy các nút của cây đỏ-đen tương ứng với nút 2, nút 3 và nút 4 của cây 2-3-4. Lưu ý rằng nút 3 của cây 2-3-4 tương ứng với hai trường hợp nút đỏ lệch trái và lệch phải trong cây đỏ-đen, vì vậy nhiều cây đỏ-đen khác nhau có thể tương ứng với cùng một cây 2-3-4.

![2-3-4-tree-rbt-1](images/2-3-4-tree-rbt-1.svg)

Hình dưới đây minh họa một cây đỏ-đen và cây 2-3-4 tương ứng với nó. Bằng cách đẩy các nút đỏ trong cây đỏ-đen lên hai bên trái phải của nút cha để tạo thành một nút B-tree, ta sẽ thu được cây 2-3-4 tương ứng. Có thể thấy số nút của cây đỏ-đen bằng số phần tử dữ liệu của cây 2-3-4.

![2-3-4-tree-rbt](images/2-3-4-tree-rbt-2.svg)

Ta có thể đối chiếu với cây 2-3-4 để hiểu rõ hơn về thao tác chèn và xóa trên cây đỏ-đen.[^234-vs-rbt]

## Ứng dụng trong các dự án kỹ thuật thực tế

Vì cây đỏ-đen hiện là loại cây cân bằng trong bộ nhớ có hiệu năng tổng hợp cao nhất trong công nghiệp, nó được sử dụng rộng rãi trong các dự án kỹ thuật thực tế. Dưới đây liệt kê một vài trường hợp sử dụng thực tế kèm theo liên kết mã nguồn tương ứng để bạn đọc tiện đối chiếu và học tập.

### Linux

Mã nguồn:

-   [`linux/lib/rbtree.c`](https://elixir.bootlin.com/linux/latest/source/lib/rbtree.c)

Mọi thao tác của cây đỏ-đen trong Linux đều được cài đặt bằng vòng lặp (iterative), vừa đảm bảo hiệu năng vừa dùng rất nhiều chú thích để đảm bảo tính dễ đọc của mã nguồn; rất khuyến khích bạn đọc tìm hiểu. Cây đỏ-đen được sử dụng cực kỳ rộng rãi trong nhân Linux, dưới đây chỉ liệt kê một vài ví dụ kinh điển.

-   [Bộ lập lịch tác vụ phi thời gian thực CFS](https://www.kernel.org/doc/html/latest/scheduler/sched-design-CFS.html)

    Từ phiên bản nhân ổn định 2.6.24 trở đi, Linux sử dụng bộ lập lịch mới mang tên CFS. Tất cả các tiến trình có thể chạy phi thời gian thực đều được quản lý bằng một cây đỏ-đen với khóa là thời gian chạy ảo (virtual runtime), nhằm lập lịch cho mọi tác vụ một cách công bằng và hiệu quả hơn. CFS loại bỏ mảng active/expired và việc tính toán độ ưu tiên động, không còn theo dõi thời gian ngủ của tác vụ hay phân biệt tác vụ tương tác nữa, mà sử dụng cây đỏ-đen với khóa tính theo thời gian để chọn tác vụ tiếp theo, xác định độ ưu tiên lập lịch dựa trên trạng thái thời gian chiếm dụng CPU của tất cả các tác vụ.

-   [epoll](https://man7.org/linux/man-pages/man7/epoll.7.html)

    `epoll` (viết tắt của event poll) là một cơ chế của nhân Linux dùng để hiện thực hóa I/O đa kênh (IO multiplexing), là phiên bản cải tiến của `poll`/`select` trước đây. Bản cài đặt `epoll` trong Linux chọn sử dụng cây đỏ-đen để lưu trữ các file descriptor.

### Nginx

Mã nguồn:

-   [`nginx/src/core/ngx_rbtree.h`](https://github.com/nginx/nginx/blob/master/src/core/ngx_rbtree.h)
-   [`nginx/src/core/ngx_rbtree.c`](https://github.com/nginx/nginx/blob/master/src/core/ngx_rbtree.c)

Bộ định thời (timer) ở user-space của nginx được cài đặt bằng cây đỏ-đen; tất cả các nút timer đều được duy trì bởi một cây đỏ-đen. Trong mỗi vòng lặp của tiến trình worker, hàm `ngx_process_events_and_timers` sẽ được gọi, và bên trong hàm này sẽ gọi hàm xử lý bộ định thời `ngx_event_expire_timers`. Mỗi lần chạy, hàm này liên tục lấy ra từ cây đỏ-đen các nút có giá trị thời gian nhỏ nhất, kiểm tra xem chúng đã quá hạn hay chưa, rồi thực thi hàm của chúng, cho đến khi nút lấy ra có thời gian chưa quá hạn.

Có rất nhiều tài liệu công khai phân tích mã nguồn cây đỏ-đen trong nginx, bạn đọc có thể tự tìm hiểu thêm.

### C++

Mã nguồn:

-   GNU libstdc++

    -   [`libstdc++-v3/include/bits/stl_tree.h`](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/bits/stl_tree.h)
    -   [`libstdc++-v3/src/c++98/tree.cc`](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/src/c%2B%2B98/tree.cc)

    Ngoài ra, `libstdc++` còn cung cấp [`__gnu_cxx::rb_tree`](https://github.com/gcc-mirror/gcc/blob/master/libstdc%2B%2B-v3/include/ext/rb_tree) trong `<ext/rb_tree>`, kế thừa từ `std::_Rb_tree` và có thể coi là một bí danh kiểu (type alias) dành cho bên ngoài sử dụng. Cần lưu ý rằng tệp tiêu đề này **không phải** là một phần của chuẩn C++, do đó không khuyến khích sử dụng nếu không thực sự cần thiết.

    Thư viện [`pb_ds`](../lang/pb-ds/tree.md) của `libstdc++` cũng cung cấp cây đỏ-đen.

-   LLVM libcxx
    -   [`libcxx/include/__tree`](https://github.com/llvm/llvm-project/blob/main/libcxx/include/__tree)

-   Microsoft STL
    -   [`stl/inc/xtree`](https://github.com/microsoft/STL/blob/main/stl/inc/xtree)

Cấu trúc dữ liệu bên trong của `std::set` và `std::map` trong đa số các thư viện STL chính là cây đỏ-đen (chẳng hạn như những thư viện đã nêu ở trên). Tuy nhiên cần lưu ý rằng chuẩn C++ không quy định bắt buộc phải cài đặt `std::set` và `std::map` bằng cây đỏ-đen, vì vậy không nên sử dụng trực tiếp cấu trúc dữ liệu nội bộ của `std::set` và `std::map` trong các dự án kỹ thuật.

### OpenJDK

Mã nguồn:

-   [`java.util.TreeMap<K, V>`](https://github.com/openjdk/jdk/blob/master/src/java.base/share/classes/java/util/TreeMap.java)
-   [`java.util.TreeSet<K, V>`](https://github.com/openjdk/jdk/blob/master/src/java.base/share/classes/java/util/TreeSet.java)
-   [`java.util.HashMap<K, V>`](https://github.com/openjdk/jdk/blob/master/src/java.base/share/classes/java/util/HashMap.java)

`TreeMap` và `TreeSet` trong JDK đều sử dụng cây đỏ-đen làm cấu trúc dữ liệu nền. Đồng thời, từ JDK 1.8 trở đi, khi độ dài danh sách liên kết tại mỗi mục trong bảng băm nội bộ của `HashMap` vượt quá 8, nó cũng sẽ tự động chuyển đổi thành cây đỏ-đen để nâng cao hiệu quả tìm kiếm.

## Tài liệu tham khảo

-   Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022).*Introduction to algorithms*. MIT press.
-   [Red-Black Tree - Wikipedia](https://en.wikipedia.org/wiki/Red%E2%80%93black_tree)
-   [Red-Black Tree Visualization](https://www.cs.usfca.edu/~galles/visualization/RedBlack.html)

[^gilbas1978]: L. J. Guibas and R. Sedgewick, "A dichromatic framework for balanced trees,"*19th Annual Symposium on Foundations of Computer Science (sfcs 1978)*, Ann Arbor, MI, USA, 1978, pp. 8-21, doi:[10.1109/SFCS.1978.3](https://doi.org/10.1109%2FSFCS.1978.3).

[^cite_note-cormen2009-18]: <https://en.wikipedia.org/wiki/Red–black_tree#cite_note-Cormen2009-18>

[^cite_note-mehlhorn2008-17]: <https://en.wikipedia.org/wiki/Red–black_tree#cite_note-Mehlhorn2008-17>

[^cite_note-algs4-16]: <https://en.wikipedia.org/wiki/Red–black_tree#cite_note-Algs4-16>: 432–447

[^234-vs-rbt]: [Bài viết này](https://www.cnblogs.com/zhenbianshu/p/8185345.html) cung cấp mô tả chi tiết.
