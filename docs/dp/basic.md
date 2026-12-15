author: Ir1d, CBW2007, ChungZH, xhn16729, Xeonacid, tptpp, hsfzLZH1, ouuan, Marcythm, HeRaNO, greyqz, Chrogeek, partychicken, zhb2000, xyf007, Persdre, XiaoSuan250, hhc0001, ZhangZhanhaoxiang, Taoran\_01

Trang này chủ yếu giới thiệu tư tưởng cơ bản của Quy hoạch động (DP), cũng như cách thiết kế trạng thái và phương trình chuyển trạng thái trong quy hoạch động, giúp người mới bắt đầu có cái nhìn sơ bộ về quy hoạch động.

Các trang khác trong phần này sẽ giới thiệu cách xây dựng mô hình quy hoạch động cho các dạng bài toán khác nhau, cũng như một số kỹ thuật tối ưu hóa quy hoạch động.

## Giới thiệu

???+ note "[\[IOI1994\] Tam giác số](https://www.luogu.com.cn/problem/P1216)"
    Cho một tam giác số gồm $r$ hàng ($r \leq 1000$), cần tìm một đường đi từ đỉnh cao nhất xuống đến một điểm bất kỳ ở đáy sao cho tổng các số đi qua trên đường đi là lớn nhất. Ở mỗi bước có thể đi xuống điểm ở phía dưới bên trái hoặc phía dưới bên phải của điểm hiện tại.
    
    ```plain
            7 
          3   8 
        8   1   0 
      2   7   4   4 
    4   5   2   6   5 
    ```
    
    Trong ví dụ trên, đường đi tối ưu là $7 \to 3 \to 8 \to 7 \to 5$.

Ý tưởng đơn giản và thô sơ nhất là thử tất cả các đường đi. Vì số lượng đường đi ở mức $O(2^r)$, cách làm này không thể chấp nhận được.

Nhận thấy một sự thật rằng: một đường đi tối ưu thì mọi bước quyết định trên đó đều là tối ưu.

Lấy đường đi tối ưu trong bài toán ví dụ làm minh họa: chỉ xét bốn bước đầu tiên $7 \to 3 \to 8 \to 7$, không tồn tại đường đi nào khác từ đỉnh cao nhất đến số thứ $2$ ở hàng $4$ có trọng số lớn hơn.

Bước quyết định tiếp theo của mỗi điểm chỉ có hai lựa chọn: đi xuống góc dưới bên trái hoặc góc dưới bên phải (nếu tồn tại). Do đó chỉ cần ghi lại trọng số lớn nhất tại điểm hiện tại, dùng nó để thực hiện quyết định bước tiếp theo và cập nhật trọng số lớn nhất cho các điểm kế tiếp.

Cách làm này còn có một lợi ích khác: chúng ta đã thu nhỏ thành công quy mô của bài toán, chia một bài toán lớn thành nhiều bài toán có quy mô nhỏ hơn. Để có được phương án tối ưu từ đỉnh đến hàng thứ $r$, ta chỉ cần biết thông tin về phương án tối ưu từ đỉnh đến hàng thứ $r-1$ là đủ.

Lúc này vẫn còn một vấn đề: các bài toán con có rất nhiều phần gối lên nhau, cùng một bài toán con có thể bị truy cập lặp lại nhiều lần, khiến hiệu suất vẫn chưa cao. Cách giải quyết vấn đề này là lưu lại lời giải của mỗi bài toán con, thông qua phương pháp ghi nhớ (memoization) để giới hạn thứ tự truy cập, đảm bảo mỗi bài toán con chỉ được truy cập đúng một lần.

Trên đây là một số ý tưởng cơ bản của quy hoạch động. Phần tiếp theo sẽ giới thiệu tư tưởng quy hoạch động một cách có hệ thống hơn.

## Nguyên lý Quy hoạch động

Một bài toán có thể giải bằng quy hoạch động cần thỏa mãn ba điều kiện: cấu trúc con tối ưu, tính không hậu hiệu và bài toán con gối nhau.

### Cấu trúc con tối ưu

Bài toán có cấu trúc con tối ưu cũng có thể phù hợp để giải bằng phương pháp tham lam.

Chú ý phải đảm bảo rằng chúng ta đã xem xét tất cả các bài toán con được sử dụng trong lời giải tối ưu.

1.  Chứng minh thành phần đầu tiên của lời giải tối ưu là đưa ra một lựa chọn;
2.  Đối với một bài toán đã cho, trong số các lựa chọn bước đầu tiên có thể có, giả sử bạn đã biết lựa chọn nào sẽ dẫn đến lời giải tối ưu. Lúc này bạn không cần quan tâm cụ thể lựa chọn đó được tìm ra như thế nào, chỉ cần giả sử đã biết lựa chọn đó;
3.  Sau khi xác định lựa chọn mang lại lời giải tối ưu, hãy xác định xem lựa chọn này sẽ sinh ra những bài toán con nào, và làm thế nào để mô tả không gian bài toán con một cách tốt nhất;
4.  Chứng minh lời giải của mỗi bài toán con trong lời giải tối ưu của bài toán ban đầu đều là lời giải tối ưu của chính bài toán con đó. Phương pháp là phản chứng: nếu lời giải của một bài toán con nào đó không tối ưu, thì trong lời giải của bài toán ban đầu ta thay thế nó bằng lời giải tối ưu của bài toán con đó, sẽ thu được một lời giải tốt hơn cho bài toán ban đầu, mâu thuẫn với giả thiết lời giải bài toán ban đầu là tối ưu.

Cần giữ cho không gian bài toán con càng đơn giản càng tốt, chỉ mở rộng khi thực sự cần thiết.

Sự khác biệt của cấu trúc con tối ưu thể hiện ở hai khía cạnh:

1.  Có bao nhiêu bài toán con liên quan đến lời giải tối ưu của bài toán ban đầu;
2.  Khi xác định những bài toán con nào được dùng trong lời giải tối ưu, cần xem xét bao nhiêu lựa chọn.

Trong đồ thị bài toán con, mỗi đỉnh tương ứng với một bài toán con, còn các lựa chọn cần xem xét tương ứng với các cạnh nối tới đỉnh bài toán con đó.

### Tính không hậu hiệu

Các bài toán con đã được giải quyết sẽ không bị ảnh hưởng bởi các quyết định về sau.

### Bài toán con gối nhau

Nếu có lượng lớn các bài toán con gối nhau, có thể dùng không gian lưu trữ để lưu lại lời giải của chúng, tránh việc giải lặp lại cùng một bài toán con, từ đó nâng cao hiệu suất.

### Tư tưởng cơ bản

Đối với một bài toán có thể giải bằng quy hoạch động, thông thường áp dụng hướng giải quyết như sau:

1.  Chia bài toán ban đầu thành nhiều **giai đoạn**, mỗi giai đoạn tương ứng với một số bài toán con, trích xuất đặc trưng của các bài toán con này (gọi là **trạng thái**);
2.  Tìm các **quyết định** khả dĩ của mỗi trạng thái, hay nói cách khác là cách thức chuyển đổi qua lại giữa các trạng thái (diễn đạt bằng ngôn ngữ toán học chính là **phương trình chuyển trạng thái**).
3.  Giải quyết từng giai đoạn của bài toán theo thứ tự.

Nếu hiểu theo tư tưởng lý thuyết đồ thị, ta xây dựng một [đồ thị có hướng không chu trình (DAG)](../graph/dag.md), mỗi trạng thái tương ứng với một đỉnh trên đồ thị, quyết định tương ứng với cạnh nối giữa các đỉnh. Như vậy bài toán được chuyển thành bài toán tìm đường đi dài (ngắn) nhất trên DAG (tham khảo: [DP trên DAG](./dag.md)).

## Dãy con chung dài nhất

???+ note "Bài toán Dãy con chung dài nhất"
    Cho một dãy $A$ độ dài $n$ và một dãy $B$ độ dài $m$ ($n,m \leq 5000$), hãy tìm một dãy dài nhất sao cho dãy đó vừa là dãy con của $A$, vừa là dãy con của $B$.

Định nghĩa dãy con có thể tham khảo tại [Dãy con](../string/basic.md). Một ví dụ ngắn gọn: các dãy con chung của string `abcde` và string `acde` gồm `a`, `c`, `d`, `e`, `ac`, `ad`, `ae`, `cd`, `ce`, `de`, `acd`, `ade`, `ace`, `cde`, `acde`; độ dài của dãy con chung dài nhất là 4.

Đặt $f(i,j)$ là độ dài dãy con chung dài nhất khi chỉ xét $i$ phần tử đầu tiên của $A$ và $j$ phần tử đầu tiên của $B$. Việc tìm độ dài dãy con chung dài nhất lúc này chính là **bài toán con**. $f(i,j)$ chính là **trạng thái** mà chúng ta nói đến, khi đó $f(n,m)$ là trạng thái cuối cùng cần đạt tới, cũng chính là kết quả cần tìm.

Đối với mỗi $f(i,j)$, tồn tại ba quyết định: nếu $A_i=B_j$, có thể nối nó vào cuối dãy con chung; hai quyết định còn lại lần lượt là bỏ qua $A_i$ hoặc bỏ qua $B_j$. Phương trình chuyển trạng thái như sau:

$$
f(i,j)=\begin{cases}f(i-1,j-1)+1&A_i=B_j\\\max(f(i-1,j),f(i,j-1))&A_i\ne B_j\end{cases}
$$

Có thể tham khảo [trang web tương tác LCS trên SourceForge](http://lcs-demo.sourceforge.net/) để hiểu rõ hơn quá trình cài đặt LCS.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/dp/code/basic/lcs.cpp:core"
        ```
    
    === "Python"
        ```cpp
        --8<-- "docs/dp/code/basic/lcs.py:core"
        ```

Độ phức tạp thời gian của cách làm này là $O(nm)$.

Ngoài ra, bài toán này còn tồn tại thuật toán với độ phức tạp $O\left(\dfrac{nm}{w}\right)$[^ref1]. Các bạn có hứng thú có thể tự tìm hiểu thêm.

## Dãy con không giảm dài nhất

???+ note "Bài toán Dãy con không giảm dài nhất"
    Cho một dãy $a$ độ dài $n$ ($n \leq 5000$), hãy tìm một dãy con dài nhất của $a$ thỏa mãn phần tử đứng sau của dãy con đó không nhỏ hơn phần tử đứng trước.

### Thuật toán 1

Đặt $f(i)$ là độ dài dãy con không giảm dài nhất kết thúc tại $a_i$, khi đó kết quả cần tìm là $\max_{1 \leq i \leq n} f(i)$.

Khi tính $f(i)$, ta thử nối $a_i$ vào sau các dãy con không giảm dài nhất khác để cập nhật đáp án. Từ đó có thể viết được phương trình chuyển trạng thái như sau: $f(i)=\max_{1 \leq j < i,~a_j \leq a_i} (f(j)+1)$.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/dp/code/basic/lis-1.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/dp/code/basic/lis-1.py:core"
        ```

Dễ thấy độ phức tạp thời gian của thuật toán này là $O(n^2)$.

### Thuật toán 2

Khi giới hạn của $n$ mở rộng lên $n \leq 10^5$, cách làm thứ nhất không còn đủ nhanh nữa, dưới đây là một cách làm với độ phức tạp $O(n \log n)$.

Xét trạng thái $(i, l)$ đã định nghĩa trước đó, biểu thị dãy con không giảm kết thúc tại phần tử thứ $i$ có độ dài lớn nhất là $l$. Khác với phương pháp xử lý trạng thái theo $i$ cố định trước đây, ở đây ta kiểm tra trực tiếp xem $(i, l)$ có hợp lệ hay không:

-   Trạng thái ban đầu $(1,1)$ chắc chắn hợp lệ.
-   Với $(i, l)$ bất kỳ, nếu tồn tại $j < i$ sao cho $(j, l-1)$ hợp lệ, đồng thời $a_j \le a_i$, thì $(i, l)$ hợp lệ.

Cuối cùng, chỉ cần tìm trạng thái $(i,l)$ hợp lệ có $l$ lớn nhất là có thể thu được độ dài dãy con không giảm dài nhất.

Giả sử dãy ban đầu là $a_1, \cdots, a_n$, định nghĩa mảng $d$, trong đó vị trí thứ $x$ biểu thị giá trị nhỏ nhất của phần tử cuối cùng trong các dãy con không giảm có độ dài $x$. Ban đầu dãy rỗng. Cho $i$ duyệt từ $1$ đến $n$, lần lượt tìm độ dài dãy con không giảm dài nhất của $i$ phần tử đầu tiên. Đối với phần tử hiện tại $a_i$:

-   Nếu $a_i$ lớn hơn hoặc bằng phần tử cuối cùng trong dãy $d$, chèn trực tiếp phần tử $a_i$ vào cuối dãy $d$.
    -   Giải thích: Nếu $a_i$ lớn hơn hoặc bằng phần tử cuối cùng của dãy con dài nhất hiện tại, điều đó có nghĩa là tồn tại một dãy con không giảm có thể nối thêm $a_i$. Không chèn vào sẽ làm mất tính tối ưu.
-   Nếu $a_i$ nhỏ hơn hẳn phần tử cuối cùng trong $d$, tìm phần tử **đầu tiên** lớn hơn nó và thay thế phần tử đó bằng $a_i$.
    -   Giải thích: Nếu chèn thẳng vào cuối sẽ phá vỡ tính đơn điệu của $d$; thao tác thay thế giúp đảm bảo phần tử cuối của mỗi độ dài là nhỏ nhất có thể, từ đó giữ lại nhiều khả năng hơn cho các phần tử tiếp theo.
    -   Tối ưu: Vì $d$ đơn điệu không giảm, có thể dùng tìm kiếm nhị phân để tìm trực tiếp vị trí chèn phần tử, giảm độ phức tạp tổng thể xuống $O(n\log n)$ thay vì $O(n^2)$ khi tìm kiếm vét cạn.

Nếu cần in ra cụ thể dãy con không giảm dài nhất, có thể duy trì thêm mảng $d'_x$, biểu thị vị trí của phần tử cuối nhỏ nhất trong các dãy con không giảm độ dài $x$ (nếu có nhiều vị trí có thể chọn tùy ý một vị trí). Khi duy trì cụ thể, chỉ cần lúc chèn phần tử $a_i$ vào $d_x$, đồng thời cập nhật $d'_x$ thành $i$ là được. Đồng thời, cần ghi lại phần tử đứng trước tối ưu của $i$ là $p_i = d'_{x-1}$. Cuối cùng, xuất phát từ một trạng thái có độ dài lớn nhất bất kỳ, truy vết ngược theo $p_i$ sẽ thu được dãy con hoàn chỉnh.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/dp/code/basic/lis-2.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/dp/code/basic/lis-2.py:core"
        ```

Độ phức tạp thời gian của thuật toán này là $O(n\log n)$. Độ phức tạp thời gian để xuất đáp án là $O(\textit{ans})$.

???+ tip "Chú ý"
    Đối với bài toán dãy con **tăng** dài nhất, tương tự, ta có thể đặt $d_i$ là giá trị nhỏ nhất của phần tử cuối cùng trong tất cả các dãy con tăng có độ dài $i$.
    
    Điều cần lưu ý là ở bước 2, nếu $a_i \leq d_{len}$, do trong dãy con tăng dài nhất các phần tử kề nhau không được bằng nhau, nên cần tìm trong dãy $d$ phần tử **đầu tiên** **không nhỏ hơn** $a_i$, rồi thay thế nó bằng $a_i$.
    
    Về mặt cài đặt (lấy C++ làm ví dụ), cần đổi hàm `upper_bound` thành `lower_bound`.

## Tài liệu tham khảo và chú thích

-   [Giải thích chi tiết thuật toán nlogn cho Dãy con không giảm dài nhất - lvmememe - Blog Cnblogs](https://www.cnblogs.com/itlqs/p/5743114.html)

[^ref1]: [Tìm dãy con chung dài nhất bằng phép toán bit - -Wallace- - Blog Cnblogs](https://www.cnblogs.com/-Wallace-/p/bit-lcs.html)
