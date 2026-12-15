Kiến thức tiên quyết: [Thuật toán Dijkstra](./shortest-path.md#thuật-toán-dijkstra), [Thuật toán A\*](../search/astar.md), [Persistent Mergeable Heap](../ds/persistent-heap.md)

## Mô tả bài toán

Cho một đồ thị có hướng gồm $n$ đỉnh và $m$ cạnh, hãy tìm độ dài của đường đi ngắn thứ $k$ trong số tất cả các đường đi khác nhau từ $s$ đến $t$.

???+ info "«Đường đi»"
    «Đường đi» được đề cập trong bài viết này cho phép đi qua cùng một cạnh hoặc cùng một đỉnh nhiều lần, do đó tên gọi chính xác phải là «[hành trình](./concept.md#đường-đi)» (walk) chứ không phải «đường đi» (path). Bài toán được thảo luận trong bài viết này nói một cách chặt chẽ cũng là bài toán **hành trình ngắn thứ $k$** ($k$ shortest walk). Tuy nhiên, bài viết vẫn sử dụng tên gọi «đường đi» theo thói quen, còn đối với đường đi không tự cắt thì gọi là «đường đi đơn».

## Thuật toán A\*

Thuật toán A\* là một thuật toán tìm kiếm. Nó thiết lập cho mỗi trạng thái hiện tại $x$ một hàm đánh giá $f(x)=g(x)+h(x)$, trong đó $g(x)$ là chi phí thực tế để đi từ trạng thái ban đầu đến trạng thái hiện tại, và $h(x)$ là chi phí ước lượng cho đường đi tối ưu nhất từ trạng thái hiện tại đến trạng thái đích. Khi tìm kiếm, mỗi lần lấy ra trạng thái $x$ có $f(x)$ tối ưu nhất, mở rộng tất cả các trạng thái kế tiếp của nó. Có thể dùng **hàng đợi ưu tiên** để duy trì giá trị này.

Khi giải bài toán đường đi ngắn thứ $k$, đặt $h(x)$ là độ dài đường đi ngắn nhất từ đỉnh hiện tại đến đỉnh đích $t$. Giá trị này có thể được tiền xử lý cho mỗi đỉnh bằng cách chạy thuật toán đường đi ngắn nhất một nguồn từ đỉnh $t$ trên đồ thị đảo ngược. Đối với mỗi trạng thái, cần lưu hai giá trị là đỉnh hiện tại $x$ đang đứng và khoảng cách đã đi qua $g(x)$, ký hiệu trạng thái này là $(x,g(x))$. Ban đầu, đưa trạng thái khởi tạo $(s,0)$ vào hàng đợi ưu tiên. Mỗi lần lấy ra một trạng thái có hàm đánh giá $f(x)=g(x)+h(x)$ nhỏ nhất, duyệt tất cả các cạnh đi ra từ đỉnh $x$ của trạng thái đó, rồi đưa các trạng thái kế tiếp tương ứng vào hàng đợi ưu tiên. Khi một đỉnh nào đó được lấy ra khỏi hàng đợi lần thứ $k$, giá trị $g(x)$ của trạng thái tương ứng chính là độ dài đường đi ngắn thứ $k$ từ đỉnh bắt đầu $s$ đến đỉnh đó.

Quá trình tìm kiếm này có thể được tối ưu hóa. Vì chỉ cần tìm đường đi ngắn thứ $k$ từ đỉnh bắt đầu đến đỉnh đích, nên khi một đỉnh đã được lấy ra khỏi hàng đợi $k$ lần, các trạng thái của đỉnh đó được lấy ra sau này đều không cần mở rộng các trạng thái kế tiếp của nó nữa. Những trạng thái này sẽ không ảnh hưởng đến đáp án cuối cùng. Nguyên nhân là vì trong $k$ lần lấy đỉnh đó ra trước đó, đã hình thành $k$ đường đi hợp lệ đến đỉnh đó, đủ để xây dựng $k$ đường đi ngắn nhất đến đỉnh đích.

Vì mỗi đỉnh được mở rộng tối đa $k$ lần, mỗi cạnh được đưa vào hàng đợi ưu tiên tối đa $k$ lần, nên độ phức tạp thời gian của thuật toán là $O(km\log km)$ và độ phức tạp không gian là $O(km)$. So với tìm kiếm trực tiếp, thuật toán A\* thực hiện cắt tỉa nhắm vào đỉnh đích $t$, nhưng điều này chỉ cải thiện hằng số chứ không cải thiện độ phức tạp tiệm cận. Thuật toán nêu trong mục này tuy có độ phức tạp chưa thật sự xuất sắc, nhưng có thể tìm ra $k$ đường đi ngắn nhất từ đỉnh bắt đầu $s$ đến mỗi đỉnh (trong cây đường đi ngắn nhất gốc $t$) với cùng độ phức tạp đó.

### Cài đặt

??? example "Bài mẫu [Library Checker - K-Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk) cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/k-shortest-walk/k-shortest-walk-1.cpp"
    ```

## Phương pháp dùng Persistent Mergeable Heap { #phương-pháp-dùng-heap-hợp-nhất-bền-bỉ }

Thuật toán nêu trên tìm đường đi ngắn thứ $k$ đến mọi đỉnh. Nếu chỉ cần tìm đường đi ngắn thứ $k$ đến một đỉnh đích $t$ cho trước, ta có thể làm nhanh hơn. Mục này trình bày một phương pháp dựa trên Persistent Mergeable Heap với độ phức tạp $O(m\log m+k\log k)$.

### Cây đường đi ngắn nhất và cạnh rẽ nhánh

Điểm nghẽn của thuật toán trước nằm ở việc chỉ khi đến được đỉnh đích $t$ mới cập nhật đáp án. Tuy nhiên, giữa các đường đi khác nhau có thể không chênh lệch nhau nhiều. Ví dụ, đường đi ngắn thứ nhì khác với đường đi ngắn nhất có thể chỉ ở chỗ đi vòng thêm một đỉnh tại một cạnh nào đó, còn các phần khác của đường đi đều giống nhau; nhưng thuật toán trước có thể phải tìm kiếm lặp lại các cạnh giống nhau này một lần nữa mới tìm thấy đường đi ngắn thứ nhì. Vì chỉ phần đi vòng mới là điểm mấu chốt, nên để có được $k$ đường đi ngắn nhất, ta chỉ cần xét $k$ cách đi vòng có chi phí nhỏ nhất. Điều này dẫn đến khái niệm cây đường đi ngắn nhất.

Chạy thuật toán đường đi ngắn nhất một nguồn bắt đầu từ đỉnh đích $t$ trên đồ thị đảo ngược, ghi lại độ dài đường đi ngắn nhất $h(x)$ từ mỗi đỉnh $x$ đến $t$, và ghi lại cạnh đầu tiên $f_x$ mà đường đi ngắn nhất từ đỉnh $x$ đi qua; nếu có nhiều lựa chọn tối ưu, chỉ cần lấy cạnh được ghi nhận khi nới lỏng (relax) trong thuật toán Dijkstra. Tất cả các cạnh $f_x$ này cùng các đầu mút của chúng tạo thành một cây, và đường đi đơn từ mỗi đỉnh $x$ trên cây đến đỉnh gốc $t$ đều là một đường đi ngắn nhất từ $x$ đến $t$. Đây chính là **cây đường đi ngắn nhất** $T$.

Sau khi có được cây đường đi ngắn nhất $T$, ta có thể tính được mỗi cạnh không nằm trên $T$ sẽ đi vòng thêm bao nhiêu. Với cạnh $e=(u,v)\notin T$ có trọng số $w$, ta có thể định nghĩa một cạnh mới vẫn hướng từ $u$ đến $v$ với chi phí $\Delta(e)=w + h(v) - h(u)$. Bài viết này gọi một cách hình tượng những cạnh có trọng số $\Delta(e)$ này là **cạnh rẽ nhánh** (sidetrack), còn trọng số $\Delta(e)$ được gọi là chi phí rẽ nhánh. Do $h(u)\le w+h(v)$, chi phí rẽ nhánh luôn không âm. Nếu các đầu mút của một cạnh không nằm hoàn toàn trong cây đường đi ngắn nhất $T$, nó sẽ không ảnh hưởng đến việc tính toán đường đi ngắn thứ $k$ đến đỉnh $t$, và ta có thể xóa bỏ nó trực tiếp.

Bên trái hình dưới đây là đồ thị có hướng $G$, bên phải là cây đường đi ngắn nhất $T$ tương ứng (cạnh đậm) và các cạnh rẽ nhánh tương ứng (cạnh mảnh):

![](./images/k-shortest-path-1.svg)

Giả sử dãy các cạnh mà một đường đi từ $s$ đến $t$ đi qua là $P$, loại bỏ phần giao của $P$ với $T$ ta thu được $P'$. Khi đó, sắp xếp các cạnh trong $P'$ theo thứ tự, hai cạnh kề nhau bất kỳ $e_1=(u_1,v_1)$ và $e_2=(u_2,v_2)$ nhất định thỏa mãn

-   Điều kiện $(*)$: điểm đầu $u_2$ của cạnh sau là tổ tiên của điểm cuối $v_1$ của cạnh trước trên cây đường đi ngắn nhất $T$ (bao gồm cả chính nó). Đối với cạnh đầu tiên, quy ước «điểm cuối của cạnh trước» là $s$.

Điều này là do trong đường đi gốc $P$ tương ứng, giữa $v_1$ và $u_2$ được nối với nhau bởi một số cạnh cây trong $T$. Ngược lại, đối với một dãy cạnh $P'$ thỏa mãn điều kiện $(*)$, chắc chắn tồn tại duy nhất một đường đi $P$ trong đồ thị $G$ tương ứng với nó. Điều này là do đường đi đơn giữa $v_1$ và $u_2$ trên cây đường đi ngắn nhất $T$ là duy nhất. Như vậy có thể thấy, bất kỳ đường đi $P$ nào trong đồ thị gốc đều tương ứng 1-1 với một dãy cạnh rẽ nhánh $P'$ thỏa mãn điều kiện $(*)$. Hơn nữa, độ dài của đường đi $P$ bằng đúng độ dài đường đi ngắn nhất $h(s)$ cộng với tổng các chi phí rẽ nhánh này:

$$
h(s)+\sum_{e\in P'}\Delta(e).
$$

Những phân tích trên cho thấy nhiệm vụ tìm đường đi ngắn thứ $k$ được quy về nhiệm vụ tìm dãy cạnh rẽ nhánh $P'$ có chi phí nhỏ thứ $k$ và thỏa mãn điều kiện $(*)$.

Để xử lý điều kiện $(*)$, thay vì mỗi lần truy vấn lại phải tìm tổ tiên trên cây đường đi ngắn nhất, ta có thể truyền thẳng tập hợp các cạnh rẽ nhánh của mỗi đỉnh xuống các đỉnh con cháu trên cây đường đi ngắn nhất. Điều này tương đương với việc dựng đồ thị $G'$ như sau:

![](./images/k-shortest-path-2.svg)

Trên đồ thị này, điều kiện $(*)$ được chuyển thành yêu cầu các cạnh trong $P'$ nối tiếp đầu đuôi với nhau, tức là $P'$ là một đường đi trong đồ thị $G'$. Bài toán tiếp tục được quy về việc tìm đường đi xuất phát từ $s$ **đến một đỉnh bất kỳ** có độ dài nhỏ thứ $k$ trong đồ thị này. So với bài toán đường đi ngắn thứ $k$ ban đầu, ở đây không còn yêu cầu đường đi nhất thiết phải kết thúc tại đỉnh đích $t$.

Bài toán sau khi chuyển đổi rất dễ giải quyết. Xuất phát trực tiếp từ đỉnh bắt đầu $s$, dùng hàng đợi ưu tiên để mở rộng theo thứ tự độ dài đường đi tăng dần (cùng một đỉnh có thể được lấy ra khỏi hàng đợi nhiều lần). Mỗi lần lấy một đỉnh ra khỏi hàng đợi ưu tiên, điều đó tương đương với việc tìm thấy một đường đi trong đồ thị $G'$, cũng tương ứng với một đường đi đến đỉnh đích $t$ trong đồ thị $G$.

### Tối ưu bằng Persistent Mergeable Heap { #tối-ưu-bằng-heap-hợp-nhất-bền-bỉ }

Ý tưởng thuật toán đã rõ ràng. Tuy nhiên, cài đặt naive thuật toán này có độ phức tạp quá cao. Do trong đồ thị $G'$, kích thước tập cạnh tại một đỉnh đơn lẻ có thể là $\Theta(m)$, nên mỗi lần mở rộng đỉnh đều có thể phải đẩy một tập cạnh có kích thước $\Theta(m)$ vào hàng đợi ưu tiên. Thực tế, không cần thiết phải đẩy tất cả các cạnh vào hàng đợi ưu tiên: trong nhiều trường hợp, trong số các cạnh được đẩy vào hàng đợi, chỉ những cạnh ngắn nhất mới có khả năng được lấy ra khỏi hàng đợi trong các bước tính toán sau. Nói cách khác, ta hoàn toàn có thể coi toàn bộ tập cạnh tại một đỉnh như một đơn vị lưu trữ để đẩy vào hàng đợi ưu tiên, miễn là mỗi lần có thể truy cập nhanh cạnh ngắn nhất trong tập cạnh đó.

Điều này gợi ý cho ta sử dụng min-heap để lưu trữ tập cạnh tại một đỉnh đơn lẻ. Trong hàng đợi ưu tiên đó, chỉ cần lưu các heap này, chi phí của chúng chính là chi phí đường đi tương ứng với cạnh ở đỉnh heap. Mỗi lần lấy phần tử đầu hàng đợi ra, ta cũng cần đồng thời lấy cạnh ở đỉnh heap ra khỏi heap ở đầu hàng đợi đó. Sau đó, vừa phải đẩy heap sau khi đã xóa đỉnh heap trở lại hàng đợi ưu tiên, vừa phải đẩy heap tương ứng với tập cạnh rẽ nhánh tại điểm cuối của cạnh ở đỉnh heap vào hàng đợi ưu tiên.

Việc sử dụng heap để lưu tập cạnh cũng giải quyết được vấn đề truyền tập cạnh dọc theo cây đường đi ngắn nhất. Vì việc truyền tập cạnh xuống dưới tương đương với việc cần hợp nhất tập cạnh của đỉnh hiện tại vào các đỉnh con của nó, nên heap cần hỗ trợ thao tác hợp nhất (merge); đồng thời khi hợp nhất vào đỉnh con, không được làm hỏng tập cạnh tại đỉnh hiện tại, nên heap cũng cần hỗ trợ tính persistent. Đây chính là Persistent Mergeable Heap.

Từ đó, ta thu được quy trình đầy đủ của thuật toán:

1.  Xuất phát từ đỉnh đích $t$, chạy thuật toán đường đi ngắn nhất một nguồn để tìm cây đường đi ngắn nhất.
2.  Xây dựng tập hợp các cạnh rẽ nhánh tương ứng cho mỗi đỉnh trên cây đường đi ngắn nhất, lưu vào trong Persistent Mergeable Heap.
3.  Dọc theo các cạnh của cây đường đi ngắn nhất, bắt đầu từ đỉnh đích $t$ từ trên xuống dưới (ví dụ theo thứ tự BFS), hợp nhất heap tại mỗi đỉnh vào heap của các đỉnh con của nó.
4.  Ghi nhận độ dài đường đi ngắn nhất $h(s)$ làm đáp án đầu tiên, sau đó xuất phát từ đỉnh bắt đầu $s$, đẩy heap tại đỉnh đó vào hàng đợi ưu tiên.
5.  Lấy heap ở đầu hàng đợi ưu tiên ra, ghi nhận đáp án, sau đó đẩy heap sau khi đã xóa phần tử đỉnh heap trở lại hàng đợi ưu tiên, và đẩy heap tại điểm cuối của cạnh ở đỉnh heap vào hàng đợi ưu tiên.

Thông thường người ta dùng Leftist Tree hoặc heap ngẫu nhiên (randomized heap) để cài đặt Persistent Mergeable Heap. Lúc này, bước cuối cùng vẫn có thể tối ưu tiếp. Cấu trúc bên trong của các heap này đều là cây nhị phân. Sau khi lấy đỉnh heap ra, ban đầu phải hợp nhất hai nút con trái và phải rồi mới đẩy đỉnh heap sau hợp nhất vào hàng đợi ưu tiên; nhưng trong thuật toán này, có thể không cần thực hiện thao tác hợp nhất mà đẩy trực tiếp riêng hai heap tương ứng với hai nút con vào hàng đợi ưu tiên. Như vậy sẽ tiết kiệm được độ phức tạp $O(\log m)$ của mỗi lần hợp nhất đơn lẻ. Vì mỗi lần lấy heap ở đầu hàng đợi ra, tối đa sẽ có ba heap mới được đẩy vào hàng đợi ưu tiên, nên kích thước của hàng đợi ưu tiên là $O(k)$. Nhờ đó, độ phức tạp thời gian của mỗi lần truy vấn giảm xuống còn $O(\log k)$. Tổng độ phức tạp truy vấn là $O(k\log k)$.

Vì độ phức tạp của việc xây dựng cây đường đi ngắn nhất và xây dựng Persistent Mergeable Heap đều là $O(m\log m)$, nên tổng độ phức tạp thời gian của thuật toán là $O(m\log m+k\log k)$.

### Cài đặt

??? example "Bài mẫu [Library Checker - K-Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk) cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/k-shortest-walk/k-shortest-walk-2.cpp"
    ```

## Bài tập

-   [「SDOI2010」魔法猪学院](https://www.luogu.com.cn/problem/P2483)

## Tài liệu tham khảo và chú thích

-   [\[Tutorial\] k shortest paths and Eppstein's algorithm by meooow - Codeforces](https://codeforces.com/blog/entry/102085)
