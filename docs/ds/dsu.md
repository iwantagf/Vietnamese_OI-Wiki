author: HeRaNO, JuicyMio, Xeonacid, sailordiary, ouuan, Pig-Eat-Earth

![](images/disjoint-set.svg)

## Giới thiệu

DSU (Disjoint Set Union) là một cấu trúc dữ liệu dùng để quản lý các tập hợp chứa phần tử, được cài đặt dưới dạng một rừng (forest), trong đó mỗi cây biểu diễn một tập hợp, và mỗi nút trong cây biểu diễn một phần tử thuộc tập hợp tương ứng.

Đúng như tên gọi, DSU hỗ trợ hai thao tác chính:

-   Gộp (Unite): Gộp hai tập hợp chứa hai phần tử (gộp hai cây tương ứng lại với nhau).
-   Tìm kiếm (Find): Tìm tập hợp chứa một phần tử nào đó (tìm nút gốc của cây tương ứng), thao tác này có thể dùng để kiểm tra xem hai phần tử có thuộc cùng một tập hợp hay không.

Sau khi chỉnh sửa, DSU có thể hỗ trợ xóa hoặc di chuyển từng phần tử riêng lẻ, hoặc duy trì trọng số cạnh trên cây. Kết hợp với Cây phân đoạn (Segment Tree) tạo nút động, ta còn có thể cài đặt [DSU bền bỉ (Persistent DSU)](./persistent-seg.md#mở-rộng-dsu-bền-bỉ-dựa-trên-cây-chủ-tịch).

???+ warning "Warning"
    DSU không thể thực hiện thao tác tách tập hợp với độ phức tạp thấp.

## Khởi tạo

Ban đầu, mỗi phần tử nằm trong một tập hợp riêng biệt, được biểu diễn bằng một cây chỉ có duy nhất nút gốc. Để thuận tiện, ta gán cha của nút gốc là chính nó.

???+ example "Cài đặt"
    === "C++"
        ```cpp
        struct dsu {
          vector<size_t> pa;
        
          explicit dsu(size_t size) : pa(size) { iota(pa.begin(), pa.end(), 0); }
        };
        ```
    
    === "Python"
        ```python
        class Dsu:
            def __init__(self, size):
                self.pa = list(range(size))
        ```

## Tìm kiếm

Ta cần đi ngược lên theo cây cho đến khi tìm thấy nút gốc.

![](images/disjoint-set-find.svg)

???+ example "Cài đặt"
    === "C++"
        ```cpp
        size_t dsu::find(size_t x) { return pa[x] == x ? x : find(pa[x]); }
        ```
    
    === "Python"
        ```python
        def find(self, x):
            return x if self.pa[x] == x else self.find(self.pa[x])
        ```

### Nén đường đi (Path Compression)

Mỗi phần tử đi qua trong quá trình tìm kiếm đều thuộc tập hợp đó, ta có thể nối thẳng chúng vào nút gốc để tăng tốc các lần truy vấn sau.

![](images/disjoint-set-compress.svg)

???+ example "Cài đặt"
    === "C++"
        ```cpp
        size_t dsu::find(size_t x) { return pa[x] == x ? x : pa[x] = find(pa[x]); }
        ```
    
    === "Python"
        ```python
        def find(self, x):
            if self.pa[x] != x:
                self.pa[x] = self.find(self.pa[x])
            return self.pa[x]
        ```

## Gộp tập hợp

Để gộp hai cây, ta chỉ cần nối nút gốc của một cây vào nút gốc của cây còn lại.

![](images/disjoint-set-merge.svg)

???+ example "Cài đặt"
    === "C++"
        ```cpp
        void dsu::unite(size_t x, size_t y) { pa[find(x)] = find(y); }
        ```
    
    === "Python"
        ```python
        def unite(self, x, y):
            self.pa[self.find(x)] = self.find(y)
        ```

### Gộp theo kích thước / độ sâu (Heuristic Merging)

Khi gộp, việc chọn nút gốc của cây nào làm nút gốc mới sẽ ảnh hưởng đến độ phức tạp của các thao tác sau này. Ta có thể nối cây có ít nút hơn hoặc độ sâu nhỏ hơn vào cây còn lại để tránh trường hợp cây bị suy biến.

??? note "Thảo luận chi tiết về độ phức tạp"
    Vì chỉ cần hỗ trợ các thao tác gộp và tìm kiếm tập hợp, khi gộp hai tập hợp, bất kể nối tập hợp nào xuống dưới tập hợp kia đều cho kết quả đúng. Tuy nhiên, các cách nối khác nhau sẽ có sự chênh lệch về độ phức tạp thời gian. Cụ thể, nếu ta nối một cây tập hợp có số đỉnh và độ sâu đều nhỏ hơn vào dưới một cây tập hợp lớn hơn, rõ ràng so với phương án nối ngược lại, thời gian thực hiện thao tác tìm kiếm tiếp theo sẽ ít hơn (đồng thời mang lại độ phức tạp thời gian tệ nhất tốt hơn).
    
    Tất nhiên, không phải lúc nào ta cũng gặp đúng trường hợp một tập hợp có cả số đỉnh lẫn độ sâu đều nhỏ hơn. Vì cả hai đặc trưng là số đỉnh và độ sâu đều rất dễ duy trì, ta thường chọn một trong hai làm hàm đánh giá. Dù chọn cách nào, độ phức tạp thời gian đều là $O (m\alpha(m,n))$; chứng minh cụ thể có thể xem trong các bài báo được trích dẫn ở phần Tài liệu tham khảo.
    
    Trong mã nguồn thực tế của lập trình thi đấu, ngay cả khi không dùng gộp heuristic, chương trình vẫn thường hoàn thành trong giới hạn thời gian quy định. Trong bài báo của Tarjan[^tarjan1984worst], ông đã chứng minh rằng nếu không dùng gộp heuristic mà chỉ dùng nén đường đi, độ phức tạp thời gian tệ nhất là $O (m \log n)$. Trong bài báo của Andrew Yao (Diêu Kỳ Trí)[^yao1985expected], ông đã chứng minh rằng nếu không dùng gộp heuristic mà chỉ dùng nén đường đi, trong trường hợp trung bình, độ phức tạp thời gian vẫn là $O (m\alpha(m,n))$.
    
    Nếu chỉ dùng gộp heuristic mà không dùng nén đường đi, độ phức tạp thời gian là $O(m\log n)$. Do nén đường đi trong một lần gộp có thể gây ra rất nhiều thay đổi, đôi khi nén đường đi không phù hợp để sử dụng. Ví dụ, trong DSU bền bỉ (Persistent DSU), hay Chia để trị trên Cây phân đoạn (Segment Tree Divide & Conquer) + DSU, người ta thường chỉ sử dụng DSU với gộp heuristic.

Cài đặt tham khảo cho cách gộp theo số lượng nút: (lưu ý cần điều chỉnh phương thức khởi tạo)

???+ example "Cài đặt"
    === "C++"
        ```cpp
        struct dsu {
          vector<size_t> pa, size;
        
          explicit dsu(size_t size_) : pa(size_), size(size_, 1) {
            iota(pa.begin(), pa.end(), 0);
          }
        
          void unite(size_t x, size_t y) {
            x = find(x), y = find(y);
            if (x == y) return;
            if (size[x] < size[y]) swap(x, y);
            pa[y] = x;
            size[x] += size[y];
          }
        };
        ```
    
    === "Python"
        ```python
        class Dsu:
            def __init__(self, size):
                self.pa = list(range(size))
                self.size = [1] * size
        
            def unite(self, x, y):
                x, y = self.find(x), self.find(y)
                if x == y:
                    return
                if self.size[x] < self.size[y]:
                    x, y = y, x
                self.pa[y] = x
                self.size[x] += self.size[y]
        ```

## Cài đặt tham khảo

Cài đặt đầy đủ của DSU kết hợp nén đường đi và gộp theo số lượng nút như sau:

??? example "Bài mẫu [Luogu P3367【Mẫu】DSU](https://www.luogu.com.cn/problem/P3367) Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_0.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_0.py"
        ```

## Độ phức tạp

Sau khi kết hợp cả nén đường đi và gộp heuristic, thời gian trung bình cho mỗi thao tác của DSU chỉ là $O(\alpha(n))$. Trong đó, $\alpha$ là hàm nghịch đảo của hàm Ackermann, tăng trưởng cực kỳ chậm. Nói cách khác, thời gian chạy trung bình cho một thao tác của DSU có thể coi là một hằng số rất nhỏ. Chứng minh độ phức tạp thời gian được trình bày ở [trang này](./dsu-complexity.md).

???+ info "Hàm Ackermann nghịch đảo"
    [Hàm Ackermann](https://en.wikipedia.org/wiki/Ackermann_function) $A(m, n)$ được định nghĩa như sau:
    
    $A(m, n) = \begin{cases}n+1&\text{if }m=0\\A(m-1,1)&\text{if }m>0\text{ and }n=0\\A(m-1,A(m,n-1))&\text{otherwise}\end{cases}$
    
    Còn hàm Ackermann nghịch đảo $\alpha(n)$ được định nghĩa là hàm nghịch đảo của hàm Ackermann, tức là số nguyên $m$ lớn nhất sao cho $A(m, m) \leqslant n$.

Độ phức tạp không gian của DSU hiển nhiên là $O(n)$.

## Các thao tác mở rộng

Trên cơ sở DSU thông thường, ta có thể thực hiện một số chỉnh sửa để cấu trúc hỗ trợ thêm nhiều thao tác hơn hoặc duy trì thông tin phức tạp hơn.

### DSU có xóa phần tử

DSU thông thường không hỗ trợ thao tác xóa, bởi vì khi xóa một nút, ta không thể tránh khỏi việc xóa luôn toàn bộ các nút trong cây con gốc tại nút đó. Để giải quyết vấn đề này, trong DSU hỗ trợ thao tác xóa, ta có thể tạo các nút ảo (virtual nodes) để đảm bảo mọi nút thực sự lưu trữ dữ liệu luôn là nút lá. Do đó, ngay khi khởi tạo, ta tạo một nút ảo cho mỗi nút dữ liệu và gán cha của nút dữ liệu là nút ảo đó. Vì mỗi lần gộp hai tập hợp, ta chỉ nối nút gốc của hai cây với nhau, nên từ đầu đến cuối chỉ có các nút ảo mới có nút con. Điều này đảm bảo khi xóa một nút, các nút khác không bị xóa nhầm.

Lưu ý rằng sau khi xóa một nút đơn lẻ, ta cần tạo lại một nút ảo mới làm cha cho nút đó; nếu không, các thao tác gộp và xóa sau này sẽ không thể thực hiện chính xác.

??? example "Bài mẫu [SPOJ JMFILTER - Junk-Mail Filter](https://www.spoj.com/problems/JMFILTER/) Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_4.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_4.py"
        ```

Phương pháp tương tự cũng có thể dùng để di chuyển từng phần tử đơn lẻ giữa các tập hợp. Chi tiết cài đặt xem trong phần bài tập ví dụ.

### DSU có trọng số

Ta cũng có thể định nghĩa một loại trọng số trên các cạnh của DSU và phép toán sinh ra từ trọng số đó khi nén đường đi, từ đó giải quyết nhiều bài toán hơn. Chẳng hạn như bài toán kinh điển «NOI2001» Chuỗi thức ăn, ta có thể duy trì nhóm cộng modulo $3$ trên trọng số cạnh. Đối với dạng bài duy trì trọng số cạnh theo modulo với số modulo nhỏ như vậy, ta còn có thể tách mỗi đỉnh của DSU thành nhiều trạng thái để giải quyết. Kỹ thuật trong trường hợp đặc biệt này còn được gọi là «DSU phân loại» hoặc «DSU mở rộng miền». Phần sau sẽ minh họa các cách làm này bằng bài tập ví dụ.

Để duy trì trọng số cạnh trong DSU, ta cần đẩy trọng số cạnh xuống lưu ở nút con. Do đó, mỗi nút lưu trọng số của cạnh nối từ nút đó đến nút cha của nó. Chỉ khi nút cha của một nút thay đổi thì ta mới cần điều chỉnh trọng số cạnh tương ứng. Trong trường hợp tổng quát, điều này xảy ra khi nén đường đi và khi gộp hai nút. Ví dụ, nếu trọng số cạnh là khoảng cách giữa nút hiện tại và nút cha, thì khi nén đường đi, mỗi lần thay thế nút cha của nút hiện tại bằng nút gốc, ta cần cộng thêm khoảng cách từ nút cha đến nút gốc vào trọng số cạnh đang lưu ở nút hiện tại; tương tự, khi gộp hai tập hợp chứa hai nút, ta cần tính trọng số của cạnh mới nối giữa hai nút gốc.

??? example "Bài mẫu [Library Checker - Unionfind with Potential](https://judge.yosupo.jp/problem/unionfind_with_potential) Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_5.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_5.py"
        ```

## Bài tập ví dụ

Trong lập trình thi đấu, các bài tập kiểm tra trực tiếp DSU đa phần đều đòi hỏi thiết kế cấu trúc đặc thù theo đề bài.

???+ example "[UVa11987 Almost Union-Find](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=229&page=show_problem&problem=3138)"
    Cài đặt một cấu trúc dữ liệu tương tự DSU, hỗ trợ các thao tác sau:
    
    1.  Gộp hai tập hợp chứa hai phần tử.
    2.  Di chuyển một phần tử đơn lẻ sang tập hợp chứa một phần tử khác.
    3.  Truy vấn kích thước và tổng các phần tử của tập hợp chứa một phần tử nào đó.

??? note "Lời giải"
    Trong bài toán này, thao tác 1 và thao tác 3 đều dễ xử lý, điểm khó nằm ở thao tác 2. Giả sử cần di chuyển phần tử $x$ sang tập hợp chứa phần tử $y$. Trong DSU thông thường, việc gán trực tiếp cha của phần tử $x$ thành nút gốc của tập hợp chứa $y$ là không được, vì làm vậy sẽ kéo theo toàn bộ các phần tử trong cây con gốc $x$ di chuyển cùng lúc. Để giải quyết vấn đề này, ta cần đảm bảo phần tử $x$ không có nút con nào. Do đó, khi khởi tạo DSU, với mỗi phần tử $x$, ta tạo một nút ảo $\tilde x$ và trỏ cha của phần tử $x$ vào nút ảo $\tilde x$ tương ứng. Như vậy, khi gộp hai tập hợp, vì ta luôn nối một nút gốc vào một nút gốc khác mà toàn bộ nút gốc đều là nút ảo, nên chỉ có nút ảo mới có nút con, còn mọi nút thực sự lưu phần tử đều không có nút con. Khi đó, việc di chuyển phần tử trở nên dễ dàng hơn rất nhiều.

??? note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_1.py"
        ```

???+ example "[Luogu P2024「NOI2001」Chuỗi thức ăn](https://www.luogu.com.cn/problem/P2024)"
    Trong vương quốc động vật có ba loài $A,B,C$, chuỗi thức ăn của ba loài này tạo thành một vòng tròn thú vị: $A$ ăn $B$, $B$ ăn $C$, $C$ ăn $A$.
    
    Hiện có $N$ con vật, được đánh số từ $1 \sim N$. Mỗi con vật thuộc một trong ba loài $A,B,C$, nhưng ta không biết chính xác nó thuộc loài nào.
    
    Có người dùng hai loại phát biểu để mô tả quan hệ chuỗi thức ăn giữa $N$ con vật này:
    
    -   Phát biểu loại 1 là `1 X Y`, biểu thị $X$ và $Y$ cùng loài.
    -   Phát biểu loại 2 là `2 X Y`, biểu thị $X$ ăn $Y$.
    
    Người này dùng hai loại phát biểu trên để nói lần lượt $K$ câu về $N$ con vật, trong $K$ câu này có câu đúng, có câu sai. Một câu là nói dối nếu nó thỏa mãn một trong ba điều kiện sau, ngược lại là nói thật:
    
    -   Câu hiện tại mâu thuẫn với một số câu nói thật trước đó;
    -   Trong câu hiện tại có $X$ hoặc $Y$ lớn hơn $N$;
    -   Câu hiện tại biểu thị $X$ ăn $X$.
    
    Nhiệm vụ của bạn là dựa vào $N$ và $K$ câu cho trước, xuất ra tổng số câu nói dối.

??? note "Lời giải 1"
    Xét việc dùng DSU có trọng số để duy trì thông tin chuỗi thức ăn. Nếu $x$ và $y$ cùng loài thì $x\equiv y\pmod 3$; nếu $x$ ăn $y$ thì $x - y \equiv 1 \pmod 3$. Như vậy bài toán này được quy về bài mẫu ở phần trước.
    
    Cụ thể, với mỗi câu nói, ngoài những câu hiển nhiên sai khi $x>n$ hoặc $y>n$, ta cần kiểm tra xem $x$ và $y$ đã liên thông với nhau chưa: nếu đã liên thông, tính khoảng cách theo modulo giữa hai nút và so sánh với thông tin mà câu nói khẳng định; ngược lại, nối hai nút theo thông tin câu nói cung cấp. Ngoài các trường hợp hiển nhiên sai, một câu là nói dối khi và chỉ khi hai nút được nhắc đến đã liên thông, và khoảng cách tương ứng mâu thuẫn với thông tin câu nói đưa ra.

??? note "Cài đặt tham khảo 1"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_6.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_6.py"
        ```

??? note "Lời giải 2"
    Tách một sinh vật $x$ thành ba trạng thái. Trong cài đặt cụ thể, ta có thể coi trực tiếp các trạng thái khác nhau là các phần tử khác nhau:
    
    -   Trạng thái nằm cùng tập hợp với $x$ là cùng loài với $x$;
    -   Trạng thái nằm cùng tập hợp với $x+n$ bị $x$ ăn;
    -   Trạng thái nằm cùng tập hợp với $x+2n$ ăn được $x$.
    
    Khi đó, đối với một câu nói:
    
    -   `1 x y` là nói dối khi và chỉ khi:
    
        1.  $x>N$ hoặc $y>N$;
        2.  $y$ nằm cùng tập hợp với một trong hai phần tử $x+n$ hoặc $x+2n$.
    -   `2 x y` là nói dối khi và chỉ khi:
    
        1.  $x>N$ hoặc $y>N$;
        2.  $y$ nằm cùng tập hợp với một trong hai phần tử $x$ hoặc $x+2n$.
    -   Nếu là nói thật, gộp các trạng thái tương ứng lại.

??? note "Cài đặt tham khảo 2"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_2.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_2.py"
        ```

???+ example "[ABC396E Min of Restricted Sum](https://atcoder.jp/contests/abc396/tasks/abc396_e)"
    Cho các số nguyên $N, M$ và các dãy số nguyên có độ dài $M$ là $X=(X_1,X_2,\ldots,X_M)$, $Y=(Y_1,Y_2,\ldots,Y_M)$, $Z=(Z_1,Z_2,\ldots,Z_M)$. Trong đó, đảm bảo mọi phần tử của $X$ và $Y$ đều nằm trong khoảng từ $1$ đến $N$.
    
    Định nghĩa dãy số nguyên không âm có độ dài $N$ là $A=(A_1,A_2,\ldots,A_N)$ là **dãy số nguyên tốt**, khi và chỉ khi thỏa mãn điều kiện sau:
    
    -   Với mọi số nguyên $i$ thỏa mãn $1 \leq i \leq M$, ta có $A_{X_i} \oplus A_{Y_i} = Z_i$, trong đó $\oplus$ biểu thị phép toán XOR.
    
    Hãy kiểm tra xem có tồn tại dãy số nguyên tốt như vậy hay không. Nếu tồn tại, hãy tìm dãy số nguyên tốt sao cho tổng các phần tử $\displaystyle \sum_{i=1}^N A_i$ là nhỏ nhất, và xuất ra dãy đó.

??? note "Lời giải"
    Phép XOR chính là quan hệ «giống nhau» hoặc «khác nhau» trên từng bit nhị phân đơn lẻ. Vậy, khi tách tất cả các bit nhị phân của $A_i$ ra, quan hệ XOR có thể được duy trì bằng DSU có trọng số (hoặc DSU phân loại). Các phần tử trong cùng một thành phần liên thông chắc chắn tương ứng với cùng một vị trí bit của các số khác nhau trong $A$. Khi thống kê đáp án, các phần tử trong cùng một thành phần liên thông thường được chia thành hai nhóm sao cho giá trị giữa hai nhóm phải khác nhau; ta chỉ cần lấy nhóm có kích thước lớn hơn gán giá trị $0$, nhóm còn lại gán giá trị $1$ là có thể đảm bảo tổng trọng số nhỏ nhất.

??? note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/dsu/dsu_3.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/dsu/dsu_3.py"
        ```

## Bài tập tự luyện

-   [「NOI2015」Phân tích chương trình tự động](https://uoj.ac/problem/127)
-   [「JSOI2008」Chiến tranh giữa các vì sao](https://www.luogu.com.cn/problem/P1197)
-   [「NOIP2023」Logic ba giá trị](https://www.luogu.com.cn/problem/P9869)
-   [「NOI2002」Truyền thuyết anh hùng ngân hà](https://www.luogu.com.cn/problem/P1196)

## Các ứng dụng khác

Thuật toán Kruskal trong [Thuật toán Cây khung nhỏ nhất (MST)](../graph/mst.md) và thuật toán Tarjan trong [Tổ tiên chung gần nhất (LCA)](../graph/lca.md) đều là các thuật toán dựa trên DSU.

Xem chuyên đề liên quan tại [Ứng dụng của DSU](../topic/dsu-app.md).

## Tài liệu tham khảo và đọc thêm

1.  [Câu trả lời trên Zhihu: Có thật sự tồn tại tối ưu nén đường đi bằng tìm kiếm nhị phân trong DSU không?](https://www.zhihu.com/question/28410263/answer/40966441)
2.  Gabow, H. N., & Tarjan, R. E. (1985). A Linear-Time Algorithm for a Special Case of Disjoint Set Union. JOURNAL OF COMPUTER AND SYSTEM SCIENCES, 30, 209-221.[PDF](https://dl.acm.org/doi/pdf/10.1145/800061.808753)
3.  [CSDN: DSU mở rộng miền & DSU có trọng số](https://blog.csdn.net/qqqqqwerttwtwe/article/details/145440100)

[^tarjan1984worst]: Tarjan, R. E., & Van Leeuwen, J. (1984). Worst-case analysis of set union algorithms. Journal of the ACM (JACM), 31(2), 245-281.[ResearchGate PDF](https://www.researchgate.net/profile/Jan_Van_Leeuwen2/publication/220430653_Worst-case_Analysis_of_Set_Union_Algorithms/links/0a85e53cd28bfdf5eb000000/Worst-case-Analysis-of-Set-Union-Algorithms.pdf)

[^yao1985expected]: Yao, A. C. (1985). On the expected performance of path compression algorithms.[SIAM Journal on Computing, 14(1), 129-133.](https://epubs.siam.org/doi/abs/10.1137/0214010?journalCode=smjcat)
