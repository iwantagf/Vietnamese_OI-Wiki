author: sshwy

DSU (Disjoint Set Union) và cây tái cấu trúc Kruskal (Kruskal Reconstruction Tree) có tư tưởng rất giống nhau, cả hai đều có thể dùng để xử lý các bài toán liên quan đến tính liên thông. Bài viết này dùng các bài tập ví dụ để giới thiệu ứng dụng tư tưởng DSU.

## A

???+ note "A"
    Có $n$ đỉnh, ban đầu đều là các đỉnh cô lập.
    
    Tiếp theo có $m$ thao tác thêm cạnh, thao tác thứ $i$ thêm một cạnh vô hướng giữa $a_i$ và $b_i$. Gọi $L(i,j)$ là chỉ số thao tác sớm nhất mà sau thao tác thứ $L(i,j)$ thì hai đỉnh $i$ và $j$ liên thông.
    
    Sau khi hoàn tất $m$ thao tác, bạn cần tính giá trị của $\sum_{i=1}^n\sum_{j=i+1}^nL(i,j)$.

Đây là ứng dụng cơ bản của DSU, dùng DSU lưu thêm kích thước của cây con (thành phần liên thông). Xét đóng góp của mỗi thao tác. Nếu ở thao tác thứ $i$, $a_i$ và $b_i$ thuộc hai cây con khác nhau, ta hợp nhất hai cây con đó, và cộng tích kích thước của hai cây con nhân với $i$ vào đáp án. Độ phức tạp thời gian $O(n\alpha(n))$.

## B

???+ note "B"
    Có $n$ đỉnh, ban đầu đều là các đỉnh cô lập.
    
    Tiếp theo có $m$ thao tác thêm cạnh, thao tác thứ $i$ thêm một cạnh vô hướng giữa $a_i$ và $b_i$.
    
    Tiếp theo có $q$ truy vấn, truy vấn thứ $i$ hỏi $u_i$ và $v_i$ liên thông sớm nhất sau thao tác thứ mấy.

Xét việc ghi lại "cây khung DSU" khi hợp nhất trong DSU, tức là nếu ở thao tác thứ $i$, $a_i$ và $b_i$ thuộc hai cây con khác nhau, thì đưa cạnh $(a_i,b_i)$ vào cây khung. Trọng số của cạnh là $i$. Khi đó truy vấn chính là hỏi giá trị lớn nhất của trọng số cạnh trên đường đi từ $u$ đến $v$, có thể duy trì bằng Binary Lifting trên cây (Binary Lifting) hoặc Heavy-Light Decomposition (HLD). Độ phức tạp thời gian $O(n\log n)$.

Một cách khác là duy trì cây tái cấu trúc Kruskal, bản chất của nó giống hệt cây khung DSU. Độ phức tạp cũng như nhau.

## C

???+ note "C"
    Có $n$ đỉnh, ban đầu đều là các đỉnh cô lập.
    
    Tiếp theo có $m$ thao tác thêm cạnh, thao tác thứ $i$ thêm một cạnh vô hướng giữa $a_i$ và $b_i$.
    
    Tiếp theo có $q$ truy vấn, truy vấn thứ $i$ hỏi kích thước thành phần liên thông chứa đỉnh thứ $x_i$ sau thao tác thứ $t_i$.

Thuật toán ngoại tuyến (offline): Sắp xếp các truy vấn theo $t_i$ tăng dần. Khi thêm cạnh, dùng DSU để trả lời truy vấn. Độ phức tạp thời gian $O(q\log q+(n+q)\alpha(n))$.

Thuật toán trực tuyến (online): Thuật toán trực tuyến cho bài này chỉ có thể dùng cây tái cấu trúc Kruskal. Điểm khác biệt giữa cây tái cấu trúc Kruskal và DSU là: nếu ở thao tác thứ $i$, $a_i$ và $b_i$ thuộc hai cây con khác nhau, Kruskal sẽ tạo một nút mới $u$, rồi nối gốc cây con chứa $a_i$ và gốc cây con chứa $b_i$ vào $u$ làm hai con của $u$. Đặt trọng số đỉnh của $u$ là $i$. Với $n$ đỉnh ban đầu, trọng số đỉnh bằng $0$.

Với mỗi truy vấn, ta chỉ cần tìm thành phần liên thông lớn nhất chứa $x_i$ trong cây tái cấu trúc sao cho trọng số đỉnh lớn nhất trong thành phần đó không vượt quá $t_i$; đáp án của truy vấn là số lượng đỉnh có trọng số $0$ trong thành phần đó, tức là số nút lá.

Do số hiệu thao tác tăng dần, trọng số của nút cha trên cây tái cấu trúc luôn lớn hơn trọng số của nút con, nên ta có thể dùng Binary Lifting trên đường đi từ $x_i$ tới nút gốc của cây tái cấu trúc để tìm nút có trọng số lớn nhất không vượt quá $t_i$. Từ đó tìm được đáp án. Độ phức tạp thời gian $O(n\log n)$.

## D

???+ note "D"
    Cho một dãy nhị phân độ dài $n$ gồm các số $0$ và $1$: $a_1,\ldots,a_n$, ban đầu tất cả đều bằng $0$, tiếp theo thực hiện $m$ thao tác:
    
    -   Gán $a_x=1$;
    -   Tìm vị trí đầu tiên từ trái sang phải có giá trị $0$ trong $a_x,a_{x+1},\ldots,a_n$.

Xây dựng một DSU, trong đó $f_i$ biểu thị vị trí $0$ đầu tiên trong $a_i,a_{i+1},\ldots,a_n$. Ban đầu $f_i=i$.

Với một thao tác gán $a_x=1$, nếu $a_x$ vốn đã bằng $1$ thì bỏ qua. Ngược lại, ta gán $f_x=f_{x+1}$.

Độ phức tạp thời gian $O(n\log n)$; nếu dùng hợp nhất theo hạng (union by rank), việc cài đặt sẽ phức tạp hơn nhưng vẫn khả thi, tức độ phức tạp thời gian có thể đạt $O(n\alpha(n))$.

## E

???+ note "E"
    Cho ba dãy số nguyên dương độ dài $n$ là $a$, $b$, $c$. Duyệt $1\le i\le j\le n$, tìm giá trị lớn nhất của $a_i\cdot b_j\cdot \min_{i\le k\le j}c_k$.

Bài này cũng có nhiều cách làm, ở đây ta tập trung trình bày hướng tiếp cận DSU. Xét các $c_k$ theo thứ tự trọng số giảm dần. Tương đương với việc tại vị trí $k$ ta thêm một đỉnh, rồi hợp nhất nó với thành phần liên thông tại vị trí $k-1$ và $k+1$ (nếu ở hai vị trí này đã có đỉnh). Trên mỗi thành phần liên thông lưu giá trị lớn nhất của $a$ và giá trị lớn nhất của $b$, khi hợp nhất có thể cập nhật ngay đáp án. Độ phức tạp thời gian $O(n\log n)$.

## F

???+ note "F"
    Cho một cây gồm $n$ đỉnh, tiếp theo có $m$ thao tác:
    
    -   Thêm một cạnh từ $a_i$ đến $b_i$.
    -   Hỏi giữa hai đỉnh $u_i$ và $v_i$ có tồn tại ít nhất hai đường đi không chung cạnh hay không.

Truy vấn có thể quy về: kiểm tra $u_i$ và $v_i$ có nằm trên cùng một chu trình đơn hay không. Theo tư tưởng nén điểm thành phần song liên thông (BCC), mỗi lần ta thêm một cạnh giữa $a_i$ và $b_i$, ta có thể nén các đỉnh trên đường đi từ $a_i$ đến $b_i$ trên cây lại với nhau. Nếu hai cạnh $(a_i,b_i)$ và $(a_j,b_j)$ có đường đi tương ứng trên cây giao nhau, thì hai cạnh này sẽ được nén lại cùng nhau.

Nói cách khác, thao tác thêm cạnh có thể hiểu là phủ các cạnh trên đường đi từ $a_i$ đến $b_i$ trên cây một lần. Và truy vấn chuyển thành: kiểm tra trên đường đi từ $u_i$ đến $v_i$ có tồn tại cạnh nào chưa được phủ hay không. Nếu không tồn tại, thì $u_i$ và $v_i$ thuộc cùng một thành phần song liên thông cạnh, tức cũng thuộc cùng một chu trình đơn.

Xét việc duy trì bằng DSU. Chọn gốc cho cây, gọi $f_i$ là cạnh đầu tiên chưa được phủ trên đường đi từ $i$ tới gốc. Khi đó mỗi lần thêm cạnh, ta nhảy trực tiếp theo DSU. Sau khi phủ một cạnh, hợp nhất $f$ của đỉnh tương ứng với cạnh đó vào nút cha của nó. Như vậy mỗi cạnh bị phủ tối đa một lần, tổng độ phức tạp $O(n\log n)$. Dùng DSU hợp nhất theo hạng cũng có thể đạt $O(n\alpha(n))$.

Cách duy trì của bài này tương tự phiên bản trên cây của bài D.

## G

???+ note "G"
    Đồ thị vô hướng $G$ có $n$ đỉnh, ban đầu đều là các đỉnh cô lập (tức không có cạnh).
    
    Tiếp theo có $m$ thao tác thêm cạnh, thao tác thứ $i$ thêm một cạnh vô hướng giữa $a_i$ và $b_i$.
    
    Sau mỗi thao tác, bạn đều cần tính số lượng cầu (bridge) trong đồ thị.
    
    Định nghĩa cầu: Với một cạnh $(x,y)$ trong $G$, nếu xóa nó đi làm tăng số thành phần liên thông, thì $(x,y)$ được gọi là cầu.
    
    Bắt buộc xử lý trực tuyến (online).

Bài này kiểm tra mức độ hiểu các tính chất của DSU. Xét việc dùng DSU để duy trì tính liên thông. Đối với cây song liên thông cạnh (cây BCC cạnh), xét việc duy trì cây có gốc, gọi $p_i$ là cha của đỉnh $i$, tức là DSU không nén đường đi.

Nếu ở thao tác thứ $i$, $a_i$ và $b_i$ thuộc cùng một thành phần liên thông, thì ta cần nén các đỉnh trên đường đi từ $a_i$ đến $b_i$ trên cây song liên thông cạnh lại. Điều này có thể duy trì bằng DSU. Mỗi lần nén đỉnh, số lượng thành phần song liên thông cạnh giảm đi $1$, tối đa giảm $n-1$ lần, do đó độ phức tạp của phần DSU nén đỉnh là $O(n\alpha(n))$.

Để nén đỉnh, trước tiên ta cần tìm LCA của $a_i$ và $b_i$ trên cây song liên thông cạnh. Để làm vậy ta có thể duy trì một mảng đánh dấu. Sau đó bắt đầu từ $a_i$ và $b_i$, lần lượt nhảy luân phiên từng bước lên tổ tiên và đánh dấu các đỉnh đi qua. Ngay khi nhảy tới một đỉnh đã được đánh dấu trước đó, đỉnh đó chính là LCA của $a_i$ và $b_i$. Độ phức tạp của thuật toán này tuyến tính theo độ dài đường đi từ $a_i$ đến $b_i$, hoàn toàn chấp nhận được.

Nếu $a_i$ và $b_i$ thuộc hai thành phần liên thông khác nhau, ta hợp nhất hai thành phần liên thông đó, và tăng số lượng cầu thêm $1$. Lúc này ta cần nối hai cây song liên thông cạnh chứa hai đỉnh đó lại với nhau, tức là thêm một cạnh từ $a_i$ đến $b_i$. Do đó ta cần đổi gốc (re-root) một trong hai cây rồi gắn vào cây kia. Ở đây áp dụng tư tưởng hợp nhất theo kích thước/hạng (heuristic merge): ta đổi gốc cây có số đỉnh ít hơn. Tổng độ phức tạp như vậy là $O(n\log n)$.

Tóm lại, tổng độ phức tạp của thuật toán này là $O(n\log n+m\log n)$.

## Tổng kết

DSU và cây tái cấu trúc Kruskal có nhiều điểm chung, và phép tối ưu của DSU (hợp nhất theo hạng) chính là ứng dụng của tư tưởng hợp nhất heuristic. Do đó vận dụng linh hoạt DSU có thể giải quyết thuận tiện nhiều bài toán lý thuyết đồ thị liên quan đến tính liên thông.

**Một phần nội dung trang này được dịch từ bài viết [Поиск мостов в режиме онлайн](http://e-maxx.ru/algo/bridge_searching_online) và bản dịch tiếng Anh [Finding Bridges Online](https://cp-algorithms.com/graph/bridge-searching-online.html). Bản tiếng Nga phát hành theo giấy phép Public Domain + Leave a Link; bản tiếng Anh theo giấy phép CC-BY-SA 4.0.**
