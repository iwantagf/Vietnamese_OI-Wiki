author: hsfzLZH1, Ir1d, JosephusW

k-D Tree (KDT, k-Dimension Tree) là một cấu trúc dữ liệu có thể **xử lý hiệu quả thông tin trong không gian $k$ chiều**.

Khi số lượng nút $n$ lớn hơn nhiều so với $2^k$, hiệu quả thời gian khi áp dụng k-D Tree là rất tốt.

Trong các bài toán lập trình thi đấu, thông thường $k=2$. Khi phân tích độ phức tạp thời gian trên trang này, ta sẽ coi $k$ là hằng số.

## Dựng cây

k-D Tree có hình dạng của cây tìm kiếm nhị phân (BST), mỗi nút trên cây tìm kiếm nhị phân tương ứng với một điểm trong không gian $k$ chiều. Các điểm trong mỗi cây con của nó đều nằm trong một siêu hình hộp chữ nhật $k$ chiều, và mọi điểm trong siêu hình hộp chữ nhật này cũng đều nằm trong cây con đó.

Giả sử chúng ta đã biết tọa độ của $n$ điểm phân biệt trong không gian $k$ chiều, để dựng thành một cây k-D Tree, các bước như sau:

1.  Nếu trong siêu hình hộp chữ nhật hiện tại chỉ có một điểm, trả về điểm này.

2.  Chọn một chiều, chia siêu hình hộp chữ nhật hiện tại theo chiều này thành hai siêu hình hộp chữ nhật.

3.  Chọn điểm chia (cutting point): chọn một điểm trên chiều đã chọn, những điểm có giá trị trên chiều này nhỏ hơn điểm đó được đưa vào một siêu hình hộp chữ nhật (cây con trái), phần còn lại đưa vào siêu hình hộp chữ nhật kia (cây con phải).

4.  Đặt điểm đã chọn làm nút gốc của cây con này, đệ quy dựng cây con trái và cây con phải cho hai siêu hình hộp chữ nhật vừa chia, đồng thời duy trì thông tin của cây con.

Để dễ hiểu, ta xét một ví dụ khi $k=2$.

![](./images/kdt-1.svg)

Hình dạng cây k-D Tree được dựng ra có thể như sau:

![](./images/kdt-2.svg)

Trong đó tọa độ trên mỗi nút của cây là tọa độ của điểm chia đã chọn, còn $x$ hoặc $y$ bên cạnh các nút không phải nút lá là chiều chia được chọn.

Làm như vậy độ phức tạp không được đảm bảo. Đối với hai bước $2$ và $3$, ta đề xuất hai tối ưu hóa:

1.  Chọn luân phiên $k$ chiều, để đảm bảo trong bất kỳ $k$ tầng liên tiếp nào thì mọi chiều đều được chia.
2.  Mỗi lần chọn điểm chia trên một chiều, chọn **trung vị** trên chiều đó, như vậy có thể đảm bảo kích thước cây con trái và cây con phải được chia ra bằng nhau nhất có thể.

Có thể thấy, sau khi sử dụng tối ưu hóa $2$, chiều cao của cây k-D Tree được dựng ra tối đa là $\log n+O(1)$.

Hiện tại, nút thắt về độ phức tạp thời gian khi dựng k-D Tree nằm ở việc tìm nhanh trung vị trên một chiều và đặt các phần tử có giá trị nhỏ hơn trung vị ở bên trái trung vị, phần còn lại ở bên phải. Nếu mỗi lần đều dùng hàm `sort` để sắp xếp theo chiều đó, độ phức tạp thời gian là $O(n\log^2 n)$. Thực tế, độ phức tạp cho một lần tìm trung vị trong $n$ phần tử và đặt trung vị vào đúng vị trí sau khi sắp xếp có thể đạt $O(n)$.

Hãy cùng ôn lại ý tưởng của sắp xếp nhanh (Quicksort). Mỗi lần ta chọn một số, đặt các số nhỏ hơn nó sang bên trái, các số lớn hơn nó sang bên phải, đảm bảo số đó nằm đúng vị trí sau khi sắp xếp, sau đó đệ quy sắp xếp các giá trị bên trái và bên phải. Độ phức tạp kỳ vọng như vậy là $O(n\log n)$. Tuy nhiên, vì k-D Tree chỉ yêu cầu trung vị nằm đúng vị trí sau khi sắp xếp, nên ta chỉ cần đệ quy sắp xếp **một phía** chứa trung vị. Có thể chứng minh độ phức tạp kỳ vọng như vậy là $O(n)$. Trong thư viện `algorithm`, có một hàm thực hiện chức năng tương tự là `nth_element()`; để tìm giá trị tại vị trí `s[mid]` sau khi các giá trị giữa `s[l]` và `s[r]` được sắp xếp theo quy tắc `cmp`, đồng thời đảm bảo các giá trị bên trái `s[mid]` nhỏ hơn `s[mid]` và bên phải lớn hơn `s[mid]`, chỉ cần viết `nth_element(s+l,s+mid,s+r+1,cmp)`.

Nhờ ý tưởng này, độ phức tạp thời gian dựng k-D Tree là $O(n\log n)$.

## Thao tác trên không gian nhiều chiều

Khi truy vấn một số thông tin của tất cả các điểm nằm trong vùng hình chữ nhật nhiều chiều, ta lưu lại giá trị lớn nhất và nhỏ nhất của tọa độ trên mỗi chiều trong cây con của từng nút. Nếu hình chữ nhật tương ứng với cây con hiện tại không giao với hình chữ nhật cần tìm, không tiếp tục tìm kiếm cây con đó; nếu hình chữ nhật tương ứng với cây con hiện tại nằm hoàn toàn bên trong hình chữ nhật cần tìm, trả về tổng trọng số của tất cả các điểm trong cây con hiện tại; ngược lại, kiểm tra xem điểm hiện tại có nằm trong hình chữ nhật cần tìm hay không, cập nhật đáp án và đệ quy tìm đáp án ở cây con trái và cây con phải.

??? note "Cài đặt"
    ```cpp
    int query(int p) {
      if (!p) return 0;
      bool flag{false};
      for (int k : {0, 1}) flag |= (!(l.x[k] <= t[p].L[k] && t[p].R[k] <= h.x[k]));
      if (!flag) return t[p].sum;
      for (int k : {0, 1})
        if (t[p].R[k] < l.x[k] || h.x[k] < t[p].L[k]) return 0;
      int ans{0};
      flag = false;
      for (int k : {0, 1}) flag |= (!(l.x[k] <= t[p].x[k] && t[p].x[k] <= h.x[k]));
      if (!flag) ans = t[p].v;
      return ans += query(t[p].l) + query(t[p].r);
    }
    ```

### Phân tích độ phức tạp

Trước tiên xét không gian hai chiều. Khi truy vấn hình chữ nhật $R$, ta chia các nút trên k-D Tree thành ba loại:

1.  Không giao với $R$.
2.  Bị $R$ bao hoàn toàn.
3.  Bị $R$ bao một phần.

Rõ ràng độ phức tạp của một lần truy vấn chính là số lượng nút loại 3. Lưu ý rằng hình chữ nhật của các nút loại 3 hoặc là bao hoàn toàn $R$, hoặc là không bao nhau; trường hợp đầu rõ ràng chỉ có $O(h)=O(\log n)$ nút, bây giờ ta đi phân tích số lượng ở trường hợp sau.

Trước hết, có thể dịch chuyển tất cả các cạnh của hình chữ nhật một lượng $\epsilon$, sao cho hình chữ nhật truy vấn không đi qua bất kỳ điểm nào đã có. Điều này không làm ảnh hưởng đến tập điểm mà hình chữ nhật truy vấn bao phủ.

Lưu ý rằng các hình chữ nhật tương ứng với các nút loại 3 không bao nhau chắc chắn có một cạnh của $R$ đi qua. Vì vậy ta chỉ cần tính số lượng hình chữ nhật mà mỗi cạnh của $R$ đi qua, tức là một đoạn thẳng bất kỳ đi qua tối đa bao nhiêu hình chữ nhật tương ứng với các nút.

Xét một nút $u$ nào đó, nó có bốn nút cháu, và từ nó đến mỗi nút cháu đều đã thực hiện một lần chia trên cả hai chiều. Qua quan sát có thể thấy, khi chia một hình chữ nhật thành bốn hình chữ nhật con theo cách này, một đoạn thẳng song song với trục tọa độ đi qua tối đa hai vùng, tức là truy vấn xuất phát từ $u$ khi đi xuống tối đa chỉ vào hai nút cháu vẫn còn nút loại 3 (nếu đoạn thẳng vừa khít với ranh giới chia thì chưa chắc, nhưng thao tác dịch chuyển biên hình chữ nhật truy vấn của chúng ta đã làm cho trường hợp này không tồn tại).

Mà vì khi dựng cây, mỗi điểm là trung vị của toàn bộ cây con của nó trên chiều chia hiện tại, nên kích thước cây con chắc chắn giảm đi một nửa. Do đó, gọi kích thước cây con của $u$ là $n$, ta có thể viết công thức truy hồi sau:

$$
T(n)=2T(n/4)+O(1)
$$

Theo định lý Thợ (Master Theorem) ta được $T(n)=O(\sqrt{n})$.

Tổng quát hóa công thức truy hồi lên $k\ge 2$ chiều cố định, tức là $T(n)=2^{k-1}T(n/2^k)+O(1)$, suy ra $T(n)=O(n^{1-\frac1k})$. Khi $k=1$, công thức truy hồi là $T(n)=T(n/2)+O(1)$, độ phức tạp là $O(\log n)$.

### Chèn/Xóa

Nếu tập điểm $k$ chiều được duy trì là có thể thay đổi, tức là có thể chèn thêm hoặc xóa bớt một số điểm, lúc này tính cân bằng của k-D Tree không thể đảm bảo. Do cấu tạo của k-D Tree, không thể dùng trực tiếp phép xoay của cây tìm kiếm nhị phân để duy trì cân bằng, và độ ưu tiên ngẫu nhiên tương tự như FHQ Treap cũng không đảm bảo được độ phức tạp của nó. Dưới đây giới thiệu một số phương pháp duy trì, đều giả sử $k\ge 2$ là hằng số, truy vấn là đếm số điểm hoặc tính tổng trọng số trong hình chữ nhật.

#### Dựng lại kiểu Scapegoat Tree

Xét trường hợp chỉ có thao tác chèn, sau khi chèn có thể kiểm tra kích thước cây con trên đường đi chèn, làm phẳng cây con mất cân bằng và dựng lại cây theo trung vị. Khi dựng lại vẫn chọn luân phiên chiều chia theo độ sâu của nút. Cố định hằng số $\frac12<\alpha<1$, yêu cầu sau khi kết thúc mỗi thao tác, mọi nút đều thỏa mãn

$$
\max\{\operatorname{size}(\mathrm{left}),\operatorname{size}(\mathrm{right})\}\le\alpha\operatorname{size}(\mathrm{parent}).
$$

Dưới điều kiện cân bằng trọng lượng (weight-balanced) nêu trên, có thể đảm bảo độ phức tạp thời gian trường hợp xấu nhất của một lần truy vấn là

$$
O(n^p),\qquad p=\frac{k-1}{k-1+\log_2(1/\alpha)}.
$$

Trong đó $n$ là số nút còn giữ lại trong cây. Với $\frac12<\alpha<1$ cố định, ta có $1-\frac1k<p<1$. Ví dụ, khi $k=2, \alpha=0.6$ thì $p\approx 0.5757$; khi $k=2, \alpha=0.75$ thì $p\approx 0.7067$.

??? note "Chứng minh độ phức tạp"
    Xét siêu phẳng $x_i=c$ chứa một trong các biên, chỉ thống kê các cây con khác rỗng có hộp bao (bounding box) bị siêu phẳng này cắt qua.
    
    Khi chia theo chiều thứ $i$, có tối đa một cây con bị cắt qua hộp bao, và kích thước của cây con này tối đa bằng $\alpha$ lần nút cha; khi chia theo các chiều khác, có tối đa hai cây con bị cắt qua hộp bao, nhưng tổng kích thước của chúng không vượt quá kích thước nút cha. Do đó, cứ đi xuống đủ $k$ tầng, số lượng cây con bị cắt qua tối đa tăng lên $b=2^{k-1}$ lần, còn **tổng kích thước của các cây con này** tối đa còn lại $\alpha$ lần ban đầu.
    
    Gọi số lượng cây con khác rỗng bị cắt qua ở độ sâu $jk$ là $a_j$. Ước lượng theo hai góc độ số lượng và tổng kích thước, ta được
    
    $$
    a_j\le b^j,\qquad a_j\le n\alpha^j,
    $$
    
    Giữa hai độ sâu như vậy liền kề chỉ có $k-1$ tầng, tối đa đóng góp thêm một hằng số lần số nút, nên tổng số lượng là
    
    $$
    O\left(\sum_{j\ge 0}\min\{b^j,n\alpha^j\}\right).
    $$
    
    Đặt $L=\lfloor\log_{b/\alpha}n\rfloor$, tách tổng tại $L$, nửa đầu ước lượng bằng $b^j$, nửa sau ước lượng bằng $n\alpha^j$. Ta thu được
    
    $$
    \sum_{j\ge 0}\min\{b^j,n\alpha^j\}
    \le\sum_{j=0}^{L}b^j+n\sum_{j=L+1}^{\infty}\alpha^j
    =O(n^{\log_{b/\alpha}b})=O(n^p).
    $$
    
    Mỗi nút cần tiếp tục đệ quy đều có hộp bao bị siêu phẳng biên nào đó của hình chữ nhật truy vấn cắt qua; mỗi nút như vậy tối đa thăm thêm hai nút con. Cộng đóng góp của $2k$ biên lại, ta thu được cận trên của một lần truy vấn.

Dựng lại cây con kích thước $s$ cần thời gian $O(s\log s)$. Ngay khi vừa dựng lại xong, kích thước hai nút con tối đa là $s/2$, để phá vỡ lại tính cân bằng trọng lượng $\alpha$ cố định, ít nhất phải chèn vào cây con này $\Omega(s)$ điểm. Khấu hao chi phí dựng lại cho các lần chèn này, mỗi lần chèn gánh chi phí $O(\log N)$ tại mỗi tổ tiên, mà số lượng tổ tiên là $O(\log N)$, nên độ phức tạp khấu hao của một lần chèn là $O(\log^2 N)$, trong đó $N$ là kích thước lớn nhất của cây trong suốt quá trình thao tác.

#### Dựng lại theo căn (Square Root Rebuild)

Khi chèn, lưu lại các điểm chờ chèn trước, cứ mỗi $B$ lần chèn thì dựng lại cây một lần.

Khi xóa chỉ cần đánh dấu là được. Nếu yêu cầu chặt chẽ hơn, có thể duy trì số điểm đã bị xóa trong cây, đạt đến $B$ thì dựng lại.

Độ phức tạp sửa đổi khấu hao là $O(n\log n/B)$, truy vấn là $O(B+n^{1-\frac1k})$, nếu số lượng hai thao tác cùng bậc thì $B=O(\sqrt{n\log n})$ là tối ưu (sửa đổi $O(\sqrt{n\log n})$, truy vấn $O(\sqrt{n\log n}+n^{1-\frac1k})$).

#### Nhóm nhị phân (Binary Grouping)

Xét việc duy trì một số cây k-D Tree có kích thước là lũy thừa tự nhiên của $2$, sao cho tổng kích thước của các cây này bằng $n$.

Khi chèn, thêm mới một cây k-D Tree có kích thước $1$, sau đó liên tục gộp các cây có kích thước bằng nhau (làm phẳng trực tiếp rồi dựng lại). Khi cài đặt có thể chỉ dựng lại một lần.

Dễ thấy kích thước các cây cần gộp chắc chắn bắt đầu từ $2^0$ và có số mũ liên tiếp. Khi thực hiện $n$ lần chèn bắt đầu từ cấu trúc rỗng, cây có kích thước $2^i$ bị dựng lại tối đa $O(n/2^i)$ lần, mỗi lần tốn thời gian $O(2^i(i+1))$. Lấy tổng theo mọi $i$, tổng thời gian là $O(n\log^2 n)$, do đó độ phức tạp khấu hao của một lần chèn là $O(\log^2 n)$.

Khi truy vấn, chỉ cần truy vấn riêng lẻ trên từng cây, độ phức tạp là $O\left(\sum_{i\geq0} (\frac n{2^i})^{1-\frac1k}\right)=O(n^{1-\frac1k})$.

Vì vậy, đối với dãy thao tác chỉ gồm chèn và truy vấn đếm, tính tổng trong hình chữ nhật, nhóm nhị phân vừa giữ được độ phức tạp chèn khấu hao $O(\log^2 n)$ và bộ nhớ $O(n)$, vừa đạt được cận trên truy vấn tốt hơn so với phân tích cân bằng trọng lượng với $\alpha>\frac12$ cố định ở trên.

### Bài tập ví dụ

???+ note "[Luogu P4148 Bài toán đơn giản](https://www.luogu.com.cn/problem/P4148)"
    Trên một ma trận hai chiều $n\times n$ có giá trị ban đầu toàn $0$, thực hiện $q$ thao tác, mỗi thao tác thuộc một trong hai loại sau:
    
    1.  `1 x y A`: Cộng thêm $A$ vào số tại tọa độ $(x,y)$.
    2.  `2 x1 y1 x2 y2`: Xuất ra tổng các số nằm trong hình chữ nhật (bao gồm cả biên hình chữ nhật) có góc dưới trái là $(x1,y1)$ và góc trên phải là $(x2,y2)$.
    
    Bắt buộc online. Giới hạn bộ nhớ `20M`. Đảm bảo đáp án và mọi giá trị trung gian nằm trong phạm vi kiểu `int`.
    
    $1\le n\le 500000 , 1\le q\le 200000$

Giới hạn bộ nhớ 20M đã loại bỏ toàn bộ các cấu trúc cây lồng cây (tree in tree), còn yêu cầu bắt buộc online đã loại bỏ chia để trị CDQ, chỉ có thể sử dụng k-D Tree.

Dưới đây là code tham khảo sử dụng nhóm nhị phân.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/kdt/kdt_3.cpp"
    ```

## Truy vấn lân cận

???+ warning "Warning"
    Độ phức tạp thời gian trường hợp xấu nhất khi dùng k-D Tree cho một lần truy vấn điểm gần nhất vẫn là $O(n)$, nhưng đây vẫn là một thuật toán ăn điểm rất tốt, xin lưu ý khi sử dụng. Phần giảng giải về truy vấn lân cận ở đây chỉ nhằm tăng cường sự hiểu biết về cấu trúc k-D Tree.

???+ note "Bài tập ví dụ [Luogu P1429 Cặp điểm gần nhất trên mặt phẳng (Bản nâng cao)](https://www.luogu.com.cn/problem/P1429)"
    Cho $n$ điểm $(x_i,y_i)$ trên mặt phẳng, hãy tìm [khoảng cách Euclid](../geometry/distance.md#khoảng-cách-euclid) giữa hai điểm gần nhất trên mặt phẳng.
    
    $2\le n\le 200000 , 0\le x_i,y_i\le 10^9$

Trước tiên dựng cây 2-D Tree cho $n$ điểm này.

Duyệt qua từng nút, với mỗi nút tìm điểm khác nó có khoảng cách nhỏ nhất là có thể tính được đáp án. Độ phức tạp thời gian khi duyệt trâu mọi nút trên 2-D Tree mỗi lần là $O(n)$, cần phải cắt tỉa (pruning). Ta có thể duy trì tọa độ nhỏ nhất và lớn nhất trên mỗi chiều của tất cả các nút trong cây con. Giả sử khoảng cách của cặp điểm gần nhất hiện tại đã tìm được là $ans$, nếu khoảng cách **gần nhất** từ điểm truy vấn đến hình chữ nhật chứa tất cả các điểm trong cây con lớn hơn hoặc bằng $ans$, thì chắc chắn không có đáp án trong cây con này, khi tìm kiếm sẽ không đi vào cây con đó.

Ngoài ra, còn có thể sử dụng tìm kiếm heuristic: nếu cả hai cây con của một nút đều có khả năng chứa đáp án, hãy ưu tiên tìm kiếm ở cây con có khoảng cách đến điểm truy vấn gần hơn trước. Có thể coi **khoảng cách gần nhất từ điểm truy vấn đến hình chữ nhật tương ứng với cây con chính là hàm ước lượng (heuristic function) của bài toán này**.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/kdt/kdt_1.cpp"
    ```

???+ note "Bài tập ví dụ [「CQOI2016」Cặp điểm xa thứ K](https://loj.ac/problem/2043)"
    Cho $n$ điểm $(x_i,y_i)$ trên mặt phẳng, tìm khoảng cách giữa cặp điểm không có thứ tự xa thứ $k$ theo khoảng cách Euclid.
    
    $n\le 100000 , 1\le k\le 100 , 0\le x_i,y_i<2^{31}$

Tương tự bài tập ví dụ trước, từ cặp điểm gần nhất đổi thành cặp điểm xa thứ $k$, hàm ước lượng đổi thành khoảng cách xa nhất từ điểm truy vấn đến vùng hình chữ nhật tương ứng với cây con. Dùng một min-heap để duy trì khoảng cách của $k$ cặp điểm xa nhất hiện tại đã tìm được; nếu khoảng cách cặp điểm vừa tìm được lớn hơn đỉnh heap, thì lấy đỉnh heap ra và chèn khoảng cách này vào, tương tự, sử dụng khoảng cách ở đỉnh heap để cắt tỉa.

Vì đề bài nhấn mạnh cặp điểm không có thứ tự, tức là sau khi đổi chỗ hai điểm trước sau vẫn là cùng một cặp điểm, nên mỗi cặp điểm không có thứ tự sẽ bị tính hai lần, do đó giá trị $k$ đọc vào phải nhân với $2$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/kdt/kdt_2.cpp"
    ```

## Bài tập

[「SDOI2010」Trốn tìm](https://www.luogu.com.cn/problem/P2479)

[「Violet」Búp bê thiên sứ / SJY xếp quân cờ](https://www.luogu.com.cn/problem/P4169)

[「Đội tuyển quốc gia」JZPFAR](https://www.luogu.com.cn/problem/P2093)

[「BOI2007」Mokia](https://www.luogu.com.cn/problem/P4390)

[Luogu P4475 Vương quốc sô-cô-la](https://www.luogu.com.cn/problem/P4475)

[「CH Đề luyện tập các tỉnh yếu R2」TATT](https://www.luogu.com.cn/problem/P3769)
