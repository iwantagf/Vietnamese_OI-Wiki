## Giới thiệu

Trước khi đọc nội dung dưới đây, hãy đảm bảo bạn đã nắm vững phần [Các khái niệm liên quan đến Lý thuyết đồ thị](./concept.md).

Đọc thêm: [Khớp và Cầu](./cut.md)

## Định nghĩa

Để xem định nghĩa chặt chẽ hơn về khớp và cầu, hãy tham khảo [Các khái niệm liên quan đến Lý thuyết đồ thị](./concept.md).

Trong một đồ thị vô hướng liên thông, với hai đỉnh $u$ và $v$, nếu dù xóa bất kỳ cạnh nào (chỉ được xóa một cạnh) cũng không thể làm chúng mất liên thông, ta nói $u$ và $v$ **song liên thông cạnh**.

Trong một đồ thị vô hướng liên thông, với hai đỉnh $u$ và $v$, nếu dù xóa bất kỳ đỉnh nào (chỉ được xóa một đỉnh, và không được xóa chính $u$ hay $v$) cũng không thể làm chúng mất liên thông, ta nói $u$ và $v$ **song liên thông đỉnh**.

Tính song liên thông cạnh có tính chất bắc cầu, tức là nếu $x,y$ song liên thông cạnh và $y,z$ song liên thông cạnh, thì $x,z$ song liên thông cạnh.

Tính song liên thông đỉnh **không** có tính chất bắc cầu; phản ví dụ như hình dưới đây: $A,B$ song liên thông đỉnh, $B,C$ song liên thông đỉnh, nhưng $A,C$ **không** song liên thông đỉnh.

![bcc-counterexample.png](./images/bcc-0.svg)

Đồ thị con song liên thông cạnh **cực đại** trong đồ thị vô hướng được gọi là **Thành phần song liên thông cạnh**.

Đồ thị con song liên thông đỉnh **cực đại** trong đồ thị vô hướng được gọi là **Thành phần song liên thông đỉnh**.

## Cây khung DFS

Với một đồ thị vô hướng liên thông, bắt đầu DFS từ một đỉnh bất kỳ, ta thu được một cây khung DFS của đồ thị ban đầu (với gốc là đỉnh bắt đầu DFS). Các cạnh nằm trên cây khung này gọi là **cạnh cây** (tree edge), các cạnh không nằm trên cây khung gọi là **cạnh ngoài cây** (non-tree edge).

Do tính chất của DFS, ta có thể đảm bảo rằng với mọi cạnh ngoài cây nối hai đỉnh, trên cây khung chắc chắn có một đỉnh là tổ tiên của đỉnh kia.

Mã nguồn của DFS như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void DFS(int p) {
          visited[p] = true;
          for (int to : edge[p])
            if (!visited[to]) DFS(to);
        }
        ```
    
    === "Python"
        ```python
        def DFS(p):
            visited[p] = True
            for to in edge[p]:
                if visited[to] == False:
                    DFS(to)
        ```

## Thành phần song liên thông cạnh

???+ note "[Ví dụ: Luogu P8436 【Mẫu】Thành phần song liên thông cạnh](https://www.luogu.com.cn/problem/P8436)"
    Cho một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, hãy in ra số lượng thành phần song liên thông cạnh và xuất ra từng thành phần song liên thông cạnh đó.

### Thuật toán Tarjan 1

Quá trình dùng Tarjan để tìm thành phần song liên thông tương tự như tìm thành phần liên thông mạnh, bạn có thể đọc trước thuật toán Tarjan trong bài [Thành phần liên thông mạnh (SCC)](./scc.md).

Ta xét cách tìm tất cả các cầu trước, sau đó dùng DFS để tìm các thành phần song liên thông cạnh.

Cách tìm cầu có thể tham khảo phần về cầu trong bài [Khớp và Cầu](./cut.md).

Độ phức tạp thời gian là $O(n+m)$.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/bcc/bcc_1.cpp"
    ```

### Thuật toán Tarjan 2

Trước tiên ta rút ra một tính chất quan trọng: trong đồ thị vô hướng, các cạnh đối với cây khung DFS nếu không phải cạnh cây thì chỉ có thể là cạnh ngoài cây.

Liên hệ với phương pháp tìm thành phần liên thông mạnh: trong đồ thị vô hướng, chỉ cần một thành phần không có cầu thì trên cây khung DFS, tất cả các đỉnh của nó đều nằm trong cùng một thành phần liên thông mạnh.

Ngược lại, một thành phần liên thông mạnh trên cây khung DFS chính là một thành phần song liên thông cạnh trong đồ thị vô hướng ban đầu.

Có thể thấy, quá trình tìm thành phần song liên thông cạnh thực chất chính là quá trình tìm thành phần liên thông mạnh.

Độ phức tạp thời gian là $O(n+m)$.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/bcc/bcc_2.cpp"
    ```

### Thuật toán mảng hiệu

Tương tự như thuật toán Tarjan 1, trước tiên ta tìm tất cả các cầu, sau đó dùng mảng hiệu để tìm các thành phần song liên thông cạnh.

Đầu tiên, thực hiện DFS trên đồ thị ban đầu.

![bcc-1.png](./images/bcc-1.svg)

Như hình trên, các cạnh màu đen và màu xanh lục là cạnh cây, các cạnh màu đỏ là cạnh ngoài cây. Hai đầu mút của mỗi cạnh ngoài cây tương ứng duy nhất với một đường đi đơn gồm các cạnh cây trên cây khung; ta nói cạnh ngoài cây này **phủ** tất cả các cạnh trên đường đi đơn đó.

Trong hình, các cạnh cây màu xanh lục được phủ bởi **ít nhất** một cạnh ngoài cây, còn các cạnh cây màu đen **không** bị phủ bởi bất kỳ cạnh ngoài cây nào.

Hiển nhiên, **cạnh ngoài cây** và **cạnh cây màu xanh lục** chắc chắn không phải là cầu, còn **cạnh cây màu đen** chắc chắn là cầu.

Trước tiên xét cách làm vét cạn: với mỗi cạnh ngoài cây, lần lượt tô màu xanh lục cho từng cạnh cây mà nó phủ, độ phức tạp thời gian là $O(nm)$.

Ta tối ưu bằng mảng hiệu trên cây. Với mỗi cạnh ngoài cây, đánh dấu `-1` tại đầu mút có độ sâu nhỏ hơn trên cây, đánh dấu `+1` tại đầu mút có độ sâu lớn hơn trên cây, sau đó tính tổng các giá trị đánh dấu trong cây con của mỗi đỉnh trong $O(n)$.

Đối với một đỉnh $u$, tổng các giá trị đánh dấu trong cây con của nó bằng số lượng cạnh ngoài cây phủ cạnh cây giữa $u$ và $fa_u$. Nếu giá trị này bằng $0$, thì cạnh cây giữa $u$ và $fa_u$ là **cầu**.

Sau đó dùng DFS để tìm các thành phần song liên thông cạnh.

Độ phức tạp thời gian là $O(n+m)$.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/bcc/bcc_4.cpp"
    ```

???+ note "[#2788.「CEOI2015 Day1」Ống dẫn](https://loj.ac/p/2788)"
    Cho một đồ thị vô hướng gồm $N$ đỉnh và $M$ cạnh, không đảm bảo liên thông. Coi mỗi thành phần liên thông như một đồ thị con, hãy tìm các cầu trong mỗi đồ thị con đó. **Bạn chỉ có 16 MB bộ nhớ.**

??? note "Lời giải"
    Đặc trưng lớn nhất của bài toán này là bạn không thể lưu trữ toàn bộ các cạnh.
    
    Xét việc tối ưu hóa lưu trữ cạnh: nếu một cạnh ngoài cây bị một cạnh ngoài cây khác phủ hoàn toàn, thì cạnh đó là vô dụng.
    
    Chỉ cần dùng DSU để duy trì là được.

## Thành phần song liên thông đỉnh

???+ note "[Ví dụ: Luogu P8435 【Mẫu】Thành phần song liên thông đỉnh](https://www.luogu.com.cn/problem/P8435)"
    Cho một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, hãy in ra số lượng thành phần song liên thông đỉnh và xuất ra từng thành phần song liên thông đỉnh đó.

### Thuật toán Tarjan

Cần học về khớp trước, bạn có thể tham khảo phần khớp trong bài [Khớp và Cầu](./cut.md).

Trước tiên ta đưa ra hai tính chất:

1.  Hai thành phần song liên thông đỉnh có tối đa một đỉnh chung, và đỉnh đó chắc chắn là khớp.
2.  Đối với một thành phần song liên thông đỉnh, đỉnh có giá trị dfn nhỏ nhất của nó trên cây tìm kiếm DFS chắc chắn là khớp hoặc gốc cây.

Dựa vào tính chất thứ hai, ta chia các trường hợp:

1.  Khi đỉnh này là khớp, nó chắc chắn là gốc của thành phần song liên thông đỉnh, vì nếu chứa cả đỉnh cha của nó thì nó vẫn là khớp.
2.  Khi đỉnh này là gốc cây:
    1.  Có từ hai cây con trở lên, nó là một khớp.
    2.  Chỉ có một cây con, nó là gốc của một thành phần song liên thông đỉnh.
    3.  Nó không có cây con nào, được coi là một thành phần song liên thông đỉnh.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/bcc/bcc_3.cpp"
    ```

### Thuật toán mảng hiệu

![bcc-2.png](./images/bcc-2.svg)

Như hình trên, các cạnh màu đen là cạnh cây, các cạnh màu đỏ là cạnh ngoài cây; hai đầu mút của mỗi cạnh ngoài cây tương ứng duy nhất với một đường đi đơn gồm các cạnh cây trên cây khung.

Xét một đồ thị mới, trong đó mỗi đỉnh của đồ thị mới tương ứng với mỗi cạnh cây trong đồ thị ban đầu (được biểu diễn bằng các điểm màu xanh lam trong hình). Với mỗi cạnh ngoài cây trong đồ thị ban đầu, ta nối tất cả các điểm xanh lam tương ứng với các cạnh trên đường đi đơn của cạnh ngoài cây đó thành một thành phần liên thông trong đồ thị mới (được thể hiện bằng các cạnh màu xanh lam trong hình).

Khi đó, một đỉnh **không phải** là khớp khi và chỉ khi tất cả các điểm xanh lam tương ứng với các cạnh kề với nó trong đồ thị mới đều **thuộc** cùng một thành phần liên thông.

Hai đỉnh **là** song liên thông đỉnh khi và chỉ khi tất cả các điểm xanh lam tương ứng với các cạnh trên đường đi giữa chúng trên cây của đồ thị ban đầu đều **thuộc** cùng một thành phần liên thông, tức là mỗi thành phần liên thông gồm các điểm xanh lam trong đồ thị mới đều tương ứng với một thành phần song liên thông đỉnh.

Quan hệ liên thông giữa các điểm xanh lam có thể được duy trì bằng phương pháp mảng hiệu tương tự như khi tìm thành phần song liên thông cạnh, độ phức tạp thời gian là $O(n+m)$.
