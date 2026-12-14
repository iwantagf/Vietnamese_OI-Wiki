author: Marcythm, zyf0726, hsfzLZH1, MingqiHuang, Ir1d, greyqz, billchenchina, Chrogeek, StudyingFather, NFLSCode, c-forrest

Tối ưu hóa bằng bất đẳng thức tứ giác tận dụng tính đơn điệu của điểm quyết định trong phương trình chuyển trạng thái, thường còn được gọi là **tối ưu hóa DP bằng tính đơn điệu quyết định**.

## Kiến thức cơ bản

Xét trường hợp đơn giản nhất, ta cần giải quyết một loạt các bài toán tối ưu hóa sau đây:

$$
f(i) = \min_{1 \leq j \leq i} w(j,i) \qquad \left(1 \leq i \leq n\right) \tag{1}
$$

Ở đây giả sử hàm chi phí $w(j,i)$ có thể được tính trong thời gian $O(1)$.

???+ info "Quy ước"
    Phương trình chuyển trạng thái của Quy hoạch động (DP) thường có thể viết dưới dạng một loạt các bài toán tối ưu hóa. Lấy công thức (1) làm ví dụ, các bài toán này chứa tham số $i$, trong đó cả hàm mục tiêu và miền khả thi của bài toán đều có thể phụ thuộc vào $i$. Mỗi bài toán đều là: với tham số $i$ cho trước, chọn một nghiệm khả thi $j$ nào đó để cực tiểu hóa giá trị của hàm mục tiêu. Để thuận tiện trình bày, dưới đây sẽ gọi tắt bài toán tối ưu hóa có tham số $i$ là "bài toán $i$", nghiệm khả thi $j$ của bài toán tối ưu hóa đó gọi là "quyết định $j$", và giá trị hàm mục tiêu đạt được tại nghiệm tối ưu gọi là "trạng thái $f(i)$". Đồng thời, ký hiệu điểm quyết định tối ưu nhỏ nhất tương ứng với bài toán $i$ là $\operatorname{opt}(i)$.

Trong trường hợp tổng quát, tổng độ phức tạp thời gian của các bài toán này là $O(n^2)$. Điều này là do đối với bài toán $i$, ta cần xét mọi quyết định $j$ có thể. Tuy nhiên, khi thỏa mãn tính đơn điệu quyết định, ta có thể thu hẹp không gian quyết định một cách hiệu quả và tối ưu hóa tổng độ phức tạp.

-   **Tính đơn điệu quyết định**: Với mọi $i_1 < i_2$, luôn có $\operatorname{opt}(i_1) \leq \operatorname{opt}(i_2)$.

??? note "Ghi chú thêm"
    Đối với bài toán $i$, tập hợp các quyết định tối ưu không nhất thiết là một đoạn. Tính đơn điệu quyết định thực chất có thể được định nghĩa trên tập hợp các quyết định tối ưu. Với hai tập hợp $A$ và $B$, ta có thể định nghĩa $A \leq B$ khi và chỉ khi với mọi $a\in A$ và $b\in B$, luôn có $\min\{a,b\}\in A$ và $\max\{a,b\}\in B$. Điều này kéo theo tính đơn điệu của điểm quyết định tối ưu nhỏ nhất (lớn nhất), tức là định nghĩa được sử dụng ở đây. Các kết luận được trình bày trong bài viết này về điểm quyết định tối ưu nhỏ nhất cũng áp dụng tương tự cho điểm quyết định tối ưu lớn nhất. Tuy nhiên, tồn tại trường hợp điểm quyết định tối ưu nhỏ nhất của một bài toán lớn hơn lại nhỏ hơn ngặt điểm quyết định tối ưu lớn nhất của một bài toán nhỏ hơn, tức là có thể với một số $i_1 < i_2$ xảy ra $\mathop{\mathrm{optmax}}(i_1) > \mathop{\mathrm{optmin}}(i_2)$, do đó khi viết code, cần đảm bảo luôn tìm được điểm quyết định tối ưu nhỏ nhất hoặc lớn nhất một cách nhất quán.
    
    Mặt khác, các bài toán có cùng điểm quyết định tối ưu nhỏ nhất tạo thành một đoạn. Đoạn này, xét như một hàm của điểm quyết định tối ưu nhỏ nhất, phải tăng ngặt. Tức là, cho trước $j_1 = \operatorname{opt}(i_1)$, $j_2 = \operatorname{opt}(i_2)$, nếu $j_1 < j_2$, thì tất yếu có $i_1 < i_2$. Nói cách khác, nếu các đoạn bài toán mà quyết định $j_1 < j_2$ trở thành điểm quyết định tối ưu nhỏ nhất lần lượt là $[l_{j_1},r_{j_1}]$ và $[l_{j_2},r_{j_2}]$, thì tất yếu có $r_{j_1} < l_{j_2}$.

Phương pháp phổ biến nhất để kiểm tra tính đơn điệu quyết định là thông qua bất đẳng thức tứ giác (quadrangle inequality). Trong các ngữ cảnh khác nhau, tính chất này cũng thường được gọi là tính chất Monge (dùng để mô tả ma trận $A_{j,i}$) hoặc tính chất dưới mô-đun (submodularity, dùng để mô tả hàm $f([j,i])$ nhận đối số là đoạn).

-   **Bất đẳng thức tứ giác**: Nếu với mọi $a\leq b\leq c\leq d$ đều thỏa mãn

    $$
    w(a,c)+w(b,d) \leq w(a,d)+w(b,c),
    $$

    thì hàm $w$ được gọi là thỏa mãn bất đẳng thức tứ giác (nhớ ngắn gọn là "giao nhau nhỏ hơn bao hàm"). Nếu dấu bằng luôn xảy ra, thì hàm $w$ được gọi là thỏa mãn **đẳng thức tứ giác**.

Nếu không có giải thích đặc biệt, dưới đây luôn đảm bảo $a\leq b\leq c\leq d$. Bất đẳng thức tứ giác đưa ra một điều kiện đủ nhưng không cần cho tính đơn điệu quyết định.

???+ note "Định lý 1"
    Nếu $w$ thỏa mãn bất đẳng thức tứ giác, thì bài toán (1) thỏa mãn tính đơn điệu quyết định.

??? note "Chứng minh"
    Để chứng minh điều này, có thể dùng phương pháp phản chứng. Giả sử với một số $c < d$, ta có $a = \operatorname{opt}(d) < \operatorname{opt}(c) = b$. Khi đó ta có $a < b \leq c < d$. Theo điều kiện tối ưu, $w(a,d) \leq w(b,d)$ và $w(b,c) < w(a,c)$, do đó, $w(a,d) - w(b,d) \leq 0 < w(a,c) - w(b,c)$, điều này mâu thuẫn với bất đẳng thức tứ giác.

Bất đẳng thức tứ giác có thể hiểu là trong miền xác định hợp lý, sai phân hỗn hợp bậc hai $\Delta_i\Delta_jw(j,i)$ của $w$ là không dương.

Tận dụng tính đơn điệu quyết định, có nhiều thuật toán phổ biến có thể tối ưu hóa độ phức tạp thuật toán xuống $O(n\log n)$. Phạm vi áp dụng, độ khó cài đặt và hiệu suất chạy của các thuật toán này khác nhau, cần chọn thuật toán phù hợp dựa trên kịch bản thực tế. Điều này chủ yếu phụ thuộc vào tính chất của $w(j,i)$. Khi không nói rõ, bài viết này mặc định $w(j,i)$ có thể **truy cập ngẫu nhiên**, tức là $w(j,i)$ có thể được truy vấn hoặc tính toán trong thời gian $O(1)$. Tuy nhiên, không phải trong mọi bài toán $w(j,i)$ đều dễ tính như vậy. Do đó, ngoài trường hợp cơ bản, bài viết này còn thảo luận các phương pháp tối ưu DP bằng tính đơn điệu quyết định khi $w(j,i)$ chỉ có các tính chất sau:

-   **Truy cập di chuyển**: $w(j,i)$ có thể chuyển từ $w(j\pm 1,i)$ hoặc $w(j,i\pm 1)$ trong thời gian $O(1)$. (Tương tự như trường hợp trong [Thuật toán Mo](../../misc/mo-algo.md))
-   **Tính toán động**: Việc tính $w(j,i)$ phụ thuộc vào $\{f(j'):j' < j\}$. Điều này có nghĩa là $f$ và $w$ chỉ có thể được tính lần lượt. Phần dưới sẽ giới thiệu bài toán phân hoạch đoạn không giới hạn số lượng đoạn, vốn thuộc trường hợp này.

Hai tính chất này không loại trừ lẫn nhau, có thể tồn tại trường hợp $w(j,i)$ vừa cần tính toán động, vừa chỉ hỗ trợ truy cập di chuyển.

### Chia để trị

Để giải tất cả các trạng thái, chỉ cần tìm tất cả các điểm quyết định tối ưu. Để tìm $\operatorname{opt}(i)$ cho mọi $1 \leq i \leq n$, đầu tiên tính $\operatorname{opt}(n/2)$, sau đó lần lượt tính $\operatorname{opt}(i)$ trên $1 \leq i < n/2$ và $n/2 < i \leq n$; chú ý lúc này đã biết $\operatorname{opt}(i)$ của nửa đầu chắc chắn nằm giữa $1$ và $\operatorname{opt}(n/2)$ (bao gồm hai đầu mút), còn $\operatorname{opt}(i)$ của nửa sau chắc chắn nằm giữa $\operatorname{opt}(n/2)$ và $n$ (bao gồm hai đầu mút). Đối với hai đoạn con cũng xử lý tương tự, cho đến khi tính được quyết định tối ưu của từng bài toán. Việc ghi nhận cận trên và cận dưới tìm kiếm trong quá trình chia để trị có thể đảm bảo độ phức tạp thuật toán được kiểm soát ở mức $O(n\log n)$. Số tầng của cây đệ quy là $O(\log n)$, và trong mỗi tầng, một điểm quyết định đơn lẻ được tính tối đa hai lần, nên tổng số lần tính là $O(n\log n)$.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle-divide-conquer.cpp:core"
    ```

Ngoài trường hợp cơ bản truy cập ngẫu nhiên, thuật toán chia để trị còn có thể áp dụng cho trường hợp $w(j,i)$ chỉ hỗ trợ truy cập di chuyển. Chỉ cần duy trì con trỏ $(j,i)$ và giá trị hàm tương ứng $w(j,i)$ trong quá trình tính toán; khi cần truy vấn giá trị mới, di chuyển trực tiếp con trỏ đến vị trí hiện tại và cập nhật giá trị hàm. Độ phức tạp thời gian của cách làm này vẫn là $O(n\log n)$. Để biết thảo luận chi tiết hơn về vấn đề này, có thể tham khảo mục [Thuật toán LARSCH đơn giản hóa](#thuật-toán-larsch-đơn-giản-hóa) bên dưới. Tuy nhiên, thuật toán chia để trị không thể giải quyết trường hợp $w(j,i)$ cần tính toán động, vì thuật toán chia để trị không có cách nào tính được điểm quyết định tối ưu nhỏ nhất $\operatorname{opt}(n/2)$ tại trung điểm của đoạn khi bài toán ở nửa đoạn bên trái vẫn chưa được giải quyết.

### Hàng đợi tìm kiếm nhị phân

Nhận thấy rằng với mỗi điểm quyết định $j$, các bài toán $i$ mà tại đó $j$ có thể trở thành điểm quyết định tối ưu nhỏ nhất chắc chắn tạo thành một đoạn. Ta có thể dùng hàng đợi đơn điệu để ghi lại đoạn các bài toán mà mỗi điểm quyết định có thể giải quyết tính đến thời điểm hiện tại; như vậy, nghiệm tối ưu của bài toán tự nhiên có thể được tính từ các điểm quyết định được lưu trong hàng đợi.

Cụ thể, thuật toán cần duyệt lần lượt các điểm quyết định. Khi duyệt đến điểm quyết định $k$, hàng đợi cần lưu lại **bộ ba** gồm mỗi điểm quyết định khả thi $j$ tính đến hiện tại cùng hai đầu mút trái, phải $l_j$ và $r_j$ của đoạn bài toán mà nó có thể giải quyết. Đối với các bài toán trong đoạn $[l_j,r_j]$ cho trước, $j$ phải là quyết định tối ưu nhỏ nhất trong số các điểm quyết định đã xét tính đến nay (tức là các điểm quyết định trong đoạn $[1,k]$). Tại mọi thời điểm, các quyết định được lưu trong hàng đợi không nhất thiết liên tiếp, nhưng các bài toán chưa được giải quyết $[k,n]$ phải là hợp rời nhau của các đoạn bài toán được lưu trong hàng đợi.

Để giải thích rằng trong quá trình cập nhật hàng đợi, các bài toán $i$ nhận điểm quyết định $j$ làm quyết định tối ưu nhỏ nhất luôn tạo thành một đoạn liên tiếp, ta cần làm mạnh thêm kết luận ở phần trước:

???+ note "Hệ quả 1"
    Đặt $\operatorname{opt}_k(i)$ là quyết định tối ưu nhỏ nhất của bài toán $i$ khi chỉ xét các quyết định trong $[1,k]$. Nếu $w$ thỏa mãn bất đẳng thức tứ giác, thì với mọi $i_1 < i_2$, luôn có $\operatorname{opt}_k(i_1) \leq \operatorname{opt}_k(i_2)$.

??? note "Chứng minh"
    Đặt $M$ là một số thực dương đủ lớn. Hàm $w'(j,i) = w(j,i) + M[j > k]$ vẫn thỏa mãn bất đẳng thức tứ giác, trong đó $[\cdot]$ là dấu ngoặc Iverson. Xét bài toán DP phụ trợ với hàm chi phí $w'$. Trong bài toán DP phụ trợ này, đối với bất kỳ bài toán $i$ nào, quyết định $j > k$ đều không thể là tối ưu nhỏ nhất, tức là $\operatorname{opt}'(i) = \operatorname{opt}'_k(i) = \operatorname{opt}_k(i)$. Áp dụng Định lý 1 cho DP phụ trợ ta thu được hệ quả này.

Quá trình của thuật toán như sau:[^cmp-min-opt]

-   Ban đầu, hàng đợi rỗng. Tương tự hàng đợi đơn điệu, mỗi lần xét quyết định tiếp theo $j$, đều cần thực hiện thao tác xóa khỏi hàng đợi (pop) và thêm vào hàng đợi (push).
-   **Xóa khỏi hàng đợi (Pop đầu hàng đợi)**: Trước tiên loại bỏ bài toán trước đó $j-1$ khỏi hàng đợi. Nếu đầu mút phải của đoạn bài toán mà quyết định ở đầu hàng đợi có thể giải quyết đúng bằng $j-1$, thì pop trực tiếp phần tử đầu hàng đợi; ngược lại, cập nhật đầu mút trái của đoạn bài toán mà quyết định đầu hàng đợi giải quyết thành $j$.
-   **Thêm vào hàng đợi (Push vào cuối hàng đợi)**: Khi muốn đưa quyết định $j$ vào hàng đợi, trước tiên so sánh nó với quyết định $j'$ ở cuối hàng đợi.
    -   Nếu đối với bài toán $l_{j'}$, quyết định $j$ sắp đưa vào tốt hơn ngặt quyết định $j'$ đã có, tức là $w(j,l_{j'}) < w(j',l_{j'})$, thì pop quyết định $j'$ ở cuối hàng đợi. Thao tác này tiếp tục cho đến khi hàng đợi rỗng hoặc quyết định $j'$ ở cuối hàng đợi tốt hơn $j$ đối với bài toán $l_{j'}$.
    -   Nếu hàng đợi đã rỗng, push $(j,j,n)$, tức là coi quyết định $j$ là nghiệm tối ưu của tất cả các bài toán chưa được giải quyết.
    -   Nếu quyết định $j'$ ở cuối hàng đợi đối với bài toán $r_{j'}$ cũng không kém hơn quyết định $j$ sắp đưa vào, thì khi $r_{j'} < n$, push $(j,r_{j'}+1,n)$, biểu thị $j$ là quyết định tối ưu nhỏ nhất của các bài toán $[r_{j'}+1,n]$; ngược lại, không cần push $j$ vào, vì nó không tốt hơn các quyết định đã có.
    -   Trường hợp cuối cùng là quyết định $j'$ ở cuối hàng đợi tốt hơn ngặt quyết định $j$ sắp đưa vào đối với bài toán $l_{j'}$, nhưng lại kém hơn ngặt đối với bài toán $r_{j'}$. Điều này cho thấy tồn tại bài toán $i\in(l_{j'},r_{j'}]$ sao cho quyết định tối ưu nhỏ nhất của các bài toán $[l_{j'},i-1]$ là $j'$ và của các bài toán $[i,r_{j'}]$ là $j$. Do đó, cần dùng **tìm kiếm nhị phân** để tìm $i\in[l_{j'},r_{j'}]$ nhỏ nhất sao cho $w(j,i) < w(j',i)$, sau đó sửa đầu mút phải $r_{j'}$ của phần tử cuối hàng đợi thành $i-1$, và push $(j,i,n)$.
-   Sau khi xử lý xong quyết định $j$, ta đã xử lý tất cả các quyết định đến $j$. Lúc này, quyết định ở đầu hàng đợi chính là quyết định tối ưu nhỏ nhất của bài toán $j$, có thể ghi nhận nghiệm tối ưu tương ứng.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle-monotone-queue.cpp:core"
    ```

Tương tự như hàng đợi đơn điệu, mỗi điểm quyết định được đưa vào hàng đợi tối đa một lần và lấy ra tối đa một lần. Trong đó, thao tác lấy ra mất $O(1)$, còn thao tác đưa vào mất $O(\log n)$ (có thể cần tìm kiếm nhị phân), nên tổng độ phức tạp thời gian là $O(n\log n)$.

Vì thuật toán hàng đợi tìm kiếm nhị phân xét lần lượt tất cả các bài toán và điểm quyết định, nên nó có thể áp dụng cho trường hợp $w(j,i)$ cần tính toán động. Đây là ưu thế của nó so với thuật toán chia để trị. Tuy nhiên, do bước tìm kiếm nhị phân trong thuật toán phụ thuộc vào việc truy cập ngẫu nhiên $w(j,i)$, nó không thể áp dụng cho trường hợp $w(j,i)$ chỉ hỗ trợ truy cập di chuyển.

???+ example "Bài tập ví dụ 1: [「POI2011」Lightning Conductor](https://loj.ac/problem/2157)"
    Cho một dãy số độ dài $n$ gồm $a_1,a_2,\cdots,a_n$, yêu cầu với mỗi $1 \leq i \leq n$, tìm số nguyên không âm $f_i$ nhỏ nhất thỏa mãn
    
    $$
    \forall j\in\left[1,n\right]:a_j \leq a_i + f_i - \sqrt{|i-j|}.
    $$

??? note "Ý tưởng"
    Rõ ràng, sau khi biến đổi bất đẳng thức, ta có thể thu được số nguyên cần tìm $f_i = \max_{j}\{a_j+\sqrt{|i-j|}-a_i\}$. Có thể xét trước trường hợp $j \leq i$ (trường hợp còn lại tương tự), lúc này ta có phương trình chuyển trạng thái:
    
    $$
    f_i = -\min_{j\le i}\{-a_j-\sqrt{i-j}+a_i\}.
    $$
    
    Dựa vào tính lồi của $-\sqrt{x}$, ta dễ dàng suy ra (sẽ được mô tả chi tiết ở phần sau) hàm $w(j,i) = -a_j-\sqrt{i-j}+a_i$ thỏa mãn bất đẳng thức tứ giác, do đó áp dụng thuật toán trên là có thể giải quyết bài toán này trong thời gian $O(n\log n)$.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle_1.cpp"
    ```

### Thuật toán LARSCH đơn giản hóa

Cả hai thuật toán trước đều không thể xử lý trường hợp $w(j,i)$ vừa cần tính toán động, vừa chỉ hỗ trợ truy cập di chuyển. Mục này giới thiệu một thuật toán có thể khắc phục đồng thời cả hai khó khăn này. Đây là phiên bản đơn giản hóa của thuật toán LARSCH do Larmore và Schieber đề xuất năm 1991[^larsch], nên được gọi là **thuật toán LARSCH đơn giản hóa**. Phiên bản gốc của thuật toán này có thể giải quyết bài toán DP có tính đơn điệu quyết định trong thời gian $O(n)$, nhưng cài đặt khá phức tạp nên bài viết này không giới thiệu.

Vẫn xét cách giải chia để trị. Khi giải các bài toán trong đoạn $(l,r]$, giả sử các thông tin sau đã biết:

-   Quyết định tối ưu nhỏ nhất $\operatorname{opt}(i)$ và giá trị tối ưu của các bài toán $i$ trong đoạn $[1,l]$, và
-   Quyết định tối ưu nhỏ nhất $\operatorname{opt}_l(r)$ và giá trị tối ưu của bài toán $r$ khi chỉ xét các quyết định trong đoạn $[1,l]$.

Khi kết thúc việc giải các bài toán trong đoạn $(l,r]$, cần thu được quyết định tối ưu nhỏ nhất và giá trị tối ưu của các bài toán trong đoạn $(l,r]$.

Đặt $\textit{mid}$ là trung điểm của đoạn $(l,r]$. Quá trình giải như sau:

1.  Duyệt các quyết định $j\in[\operatorname{opt}(l),\operatorname{opt}_l(r)]$, cập nhật quyết định tối ưu nhỏ nhất và giá trị tối ưu của bài toán $\textit{mid}$.
2.  Đệ quy giải các bài toán trong đoạn $(l,\textit{mid}]$.
3.  Duyệt các quyết định $j\in(l,\textit{mid}]$, cập nhật quyết định tối ưu nhỏ nhất và giá trị tối ưu của bài toán $r$.
4.  Đệ quy giải các bài toán trong đoạn $(\textit{mid},r]$.

Trước khi thực hiện đệ quy trên toàn bộ đoạn $[1,n]$, trước tiên cần dùng quyết định $j=1$ để cập nhật các bài toán $i\in\{1,n\}$. Thuật toán dừng lại khi đệ quy đến $l=r$.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle-simplified-larsch.cpp:core"
    ```

Trước hết, có thể giải thích tính đúng đắn của thuật toán này. Để làm điều đó, chỉ cần kiểm tra trước mỗi bước giải đệ quy (tức là bước 2 và bước 4) đều thỏa mãn các điều kiện tiên quyết đã nêu ở trên. Theo Hệ quả 1 thu được ở mục trước, ta có $\operatorname{opt}(l)=\operatorname{opt}_l(l)\le\operatorname{opt}_l(\textit{mid})\le\operatorname{opt}_l(r)$, nên sau bước 1, $\operatorname{opt}_l(\textit{mid})$ đã được biết, từ đó điều kiện tiên quyết để thực hiện đệ quy giải các bài toán trong đoạn $(l,\textit{mid}]$ trước bước 2 được thỏa mãn. Vì trước đó $\{\operatorname{opt}(i):i\in[1,l]\}$ đã biết, và bước 2 lại tìm được giá trị của $\{\operatorname{opt}(i):i\in(l,\textit{mid}]\}$, nên sau đó $\{\operatorname{opt}(i):i\in[1,\textit{mid}]\}$ đều đã biết; đồng thời, vì trước đó $\operatorname{opt}_l(r)$ đã biết, nên sau bước 3, $\operatorname{opt}_\textit{mid}(r)$ cũng đã biết. Do đó, điều kiện tiên quyết để thực hiện đệ quy giải các bài toán trong đoạn $(\textit{mid},r]$ trước bước 4 cũng được thỏa mãn.

Tiếp theo, cần chứng minh độ phức tạp của thuật toán này vẫn là $O(n\log n)$. Số tầng của cây đệ quy là $O(\log n)$. Đối với mỗi nút trên cùng một tầng trong cây đệ quy, ta lần lượt duyệt các quyết định trong đoạn $[\operatorname{opt}(l),\operatorname{opt}_l(r)]$ và $(l,\textit{mid}]$. Vì $\operatorname{opt}(l)\le\operatorname{opt}_l(r)\le\operatorname{opt}(r)$, nên trên cùng một tầng, mỗi điểm quyết định chỉ được duyệt $O(1)$ lần. Do đó, tổng số lần duyệt trên mỗi tầng của cây đệ quy là $O(n)$. Giả sử độ phức tạp của một lần truy cập hoặc tính toán $w(j,i)$ là $O(1)$, thì độ phức tạp thời gian của thuật toán là $O(n\log n)$.

Đối với một số trường hợp $w(j,i)$ chỉ hỗ trợ truy cập di chuyển, độ phức tạp của thuật toán này vẫn là $O(n\log n)$. Lúc này, cần duy trì riêng con trỏ $(j,i)$ và giá trị hiện tại của $w(j,i)$ cho bước 1 và bước 3 trong quy trình thuật toán. Mỗi khi truy cập giá trị mới, cập nhật trực tiếp con trỏ $(j,i)$ từ vị trí truy cập lần trước đến vị trí hiện tại, đồng thời thực hiện chuyển đổi giá trị hàm $w(j,i)$. Dễ dàng kiểm chứng rằng khi duyệt cây đệ quy, tổng số lần cập nhật trực tiếp này là $O(n\log n)$. Vì vậy, độ phức tạp thời gian của thuật toán vẫn là $O(n\log n)$.

??? note "Chứng minh độ phức tạp cho trường hợp không truy cập ngẫu nhiên"
    Chỉ cần chứng minh tổng số lần di chuyển con trỏ là $O(n\log n)$. Đặt $A$ và $B$ lần lượt là các con trỏ tương ứng với bước 1 và bước 3. Thực tế có thể đảm bảo rằng: trước khi giải bài toán trên đoạn $(l,r]$, con trỏ $A$ ở vị trí $(\operatorname{opt}(l),l)$, con trỏ $B$ ở vị trí $(l,l)$; và sau đó, con trỏ $A$ ở vị trí $(\operatorname{opt}(r),r)$, con trỏ $B$ ở vị trí $(r,r)$.
    
    Xét quy tắc di chuyển con trỏ được xây dựng như sau. Trong bước 1, có thể cho con trỏ $A$ di chuyển theo đường đi
    
    $$
    (\operatorname{opt}(l),l)\to(\operatorname{opt}(l),\textit{mid})\to(\operatorname{opt}_l(r),\textit{mid})\to(\operatorname{opt}(l),\textit{mid})\to(\operatorname{opt}(l),l).
    $$
    
    Lúc này, cả con trỏ $A$ và $B$ đều ở đúng vị trí quy định trước khi giải bài toán trên đoạn $(l,\textit{mid}]$. Trong bước 2, theo quy định, con trỏ $A$ sẽ di chuyển đến $(\operatorname{opt}(\textit{mid}),\textit{mid})$, con trỏ $B$ sẽ di chuyển đến $(\textit{mid},\textit{mid})$. Trong bước 3, có thể cho con trỏ $B$ di chuyển theo đường đi
    
    $$
    (\textit{mid},\textit{mid}) \to (l,\textit{mid}) \to (l, r) \to (\textit{mid},r) \to (\textit{mid},\textit{mid}).
    $$
    
    Lúc này, cả con trỏ $A$ và $B$ đều ở đúng vị trí quy định trước khi giải bài toán trên đoạn $(\textit{mid},r]$. Trong bước 4, theo quy định, con trỏ $A$ sẽ di chuyển đến $(\operatorname{opt}(r),r)$, con trỏ $B$ sẽ di chuyển đến $(r,r)$. Cả hai con trỏ đều ở đúng vị trí quy định khi kết thúc giải bài toán trên đoạn $(l,r]$. Do đó, quy tắc di chuyển này phù hợp với quy định nêu trên. Hơn nữa, quy tắc di chuyển này đủ để hoàn thành mọi phép tính trong bước 1 và bước 3. Tính trực tiếp số lần di chuyển con trỏ trong quy tắc này cho thấy bước 1 cần
    
    $$
    2(\operatorname{opt}_l(r) - \operatorname{opt}(l)) + 2(\textit{mid} - l)
    $$
    
    lần di chuyển, bước 3 cần
    
    $$
    2(\textit{mid}-l)+2(r-\textit{mid}) = 2(r-l)
    $$
    
    lần di chuyển. Cộng tổng các số lần di chuyển này trên tất cả các nút của cây đệ quy, sử dụng tính chất mọi đoạn $[l,r]$ và $[\operatorname{opt}(l),\operatorname{opt}_l(r)]$ trên cùng một tầng chỉ trùng nhau tối đa tại các đầu mút, ta có thể chứng minh tổng số lần di chuyển là $O(n\log n)$.
    
    Vì quy tắc di chuyển nêu trên đặt ra nhiều điểm trung gian hơn so với việc di chuyển con trỏ khi tính toán thực tế, nên số lần di chuyển thực tế của con trỏ sẽ không vượt quá ước lượng số lần di chuyển theo quy tắc này. Do đó, số lần di chuyển thực tế của con trỏ cũng là $O(n\log n)$.

Vì thuật toán này trước khi giải bài toán trên đoạn $(l,r]$ đã tính xong các nghiệm tối ưu $f(i)$ trong đoạn $[1,l]$, nên thuật toán này cũng có thể áp dụng cho trường hợp $w(j,i)$ cần tính toán động.

## Bài toán phân hoạch đoạn

Xét bài toán phân hoạch một đoạn thành một số đoạn con. Phát biểu hình thức, phân hoạch đoạn $[1,n]$ cho trước thành $[a_1,b_1],\cdots,[a_k,b_k]$, trong đó $a_1=1$, $b_k=n$, và $b_{i}+1=a_{i+1}$ đúng với mọi $i < k$. Với một phân hoạch cho trước, chi phí là $\sum_{i=1}^kw(a_i,b_i)$. Bài toán yêu cầu cực tiểu hóa chi phí này. Có thể lập phương trình chuyển trạng thái 1D1D như sau:

$$
f(i) = \min_{1\leq j\leq i} f(j-1)+w(j,i) \qquad (1\leq i\leq n)
$$

Ở đây, $f(0)=0$. Nhận thấy rằng, chỉ cần $w(j,i)$ thỏa mãn bất đẳng thức tứ giác, thì $f(j-1)+w(j,i)$ chắc chắn thỏa mãn bất đẳng thức tứ giác, vì số hạng đầu tiên không chứa số hạng chéo giữa $j$ và $i$, nên khi lấy sai phân hỗn hợp sẽ bị triệt tiêu. Tuy nhiên, do hàm chi phí phụ thuộc vào các bài toán con phía trước, phép chuyển trạng thái này chỉ có thể tính tuần tự, nên không thể áp dụng thuật toán chia để trị đầu tiên đã mô tả ở trên, mà thường chỉ phù hợp áp dụng thuật toán hàng đợi tìm kiếm nhị phân hoặc thuật toán LARSCH đơn giản hóa. Độ phức tạp thuật toán là $O(n\log n)$.

### Trường hợp giới hạn số lượng đoạn

Bài toán trên có thể được mở rộng thành trường hợp giới hạn số lượng đoạn, tức là bài toán chỉ định phân hoạch đoạn thành đúng $m$ đoạn con. Lúc này cần đưa số lượng đoạn sau khi phân hoạch vào làm một chiều của trạng thái chuyển. Tương ứng, ta có phương trình chuyển trạng thái 2D1D như sau:

$$
f(k,i) = \min_{1\leq j\leq i} f(k-1,j-1)+w(j,i) \qquad (1\leq k\leq m,\ 1\leq i\leq n) \tag{2}
$$

Ở đây, $f(0,0)=0$, $f(0,i)=f(k,0)=\infty$ đúng với mọi $1\leq k\leq m$ và $1\leq i\leq n$. Tương tự lý lẽ ở trên, biểu thức $f(k-1,j-1)+w(j,i)$ ở đây chắc chắn thỏa mãn bất đẳng thức tứ giác. Lúc này việc tính toán cho tầng thứ $k$ không còn phụ thuộc vào kết quả của chính tầng đó nữa, nên mỗi tầng đều có thể tính bằng bất kỳ thuật toán nào đã mô tả ở mục trước, khi đó độ phức tạp thuật toán là $O(mn\log n)$.

Đối với bài toán này, bằng cách tận dụng tính đơn điệu quyết định, thực tế còn tồn tại các thuật toán tối ưu khác. Hướng tối ưu thứ hai dựa trên kết quả sau đây. Thuật toán tối ưu này rất giống với thuật toán tối ưu Knuth được mô tả chi tiết ở phần dưới.

???+ note "Định lý 2"
    Nếu $w$ thỏa mãn bất đẳng thức tứ giác, thì đối với bài toán (2) luôn có $\operatorname{opt}(k-1,i) \leq \operatorname{opt}(k,i) \leq \operatorname{opt}(k,i+1)$.

??? note "Chứng minh"
    Bất đẳng thức thứ hai chỉ là tính đơn điệu quyết định ở tầng thứ $k$. Điểm mấu chốt nằm ở bất đẳng thức thứ nhất.
    
    Dưới đây chứng minh $\operatorname{opt}(k,i) \leq \operatorname{opt}(k+1,i)$. Giả sử có hai phân hoạch sau của đoạn $[1,i]$ (đánh số theo thứ tự ngược): $[a_{k},d_{k}],\cdots,[a_1,d_1]$ và $[b_{k+1},c_{k+1}],\cdots,[b_1,c_1]$. Trong đó, đầu mút trái của mỗi đoạn đều là quyết định tối ưu nhỏ nhất của bài toán tương ứng tại đầu mút phải của nó; tương tự, xét mọi phân hoạch khả dĩ từ phải sang trái, đầu mút phải cũng là quyết định tối ưu nhỏ nhất của bài toán tương ứng với đầu mút trái. Ví dụ, $d_j$ và $c_j$ lần lượt là quyết định tối ưu nhỏ nhất cho đầu mút phải của đoạn đầu tiên tính từ trái sang khi chia $[a_j,i]$ và $[b_j,i]$ thành $j$ đoạn. Theo tính đơn điệu quyết định, nếu $a_{j-1} > b_{j-1}$, tức là $d_j > c_j$, thì tất yếu có $a_j > b_j$. Do đó, nếu điều cần chứng minh không đúng, thì có $a_1 > b_1$. Từ đó có thể chứng minh quy nạp được $a_{k} > b_{k}$. Điều này rõ ràng mâu thuẫn với giả thiết. Vậy định lý được chứng minh.
    
    Bất đẳng thức thứ nhất cũng có thể chứng minh theo cách khác như sau. Vẫn xét hai phân hoạch trong chứng minh trên. Nếu mệnh đề cần chứng minh không đúng, thì có $a_1 > b_1$, nhưng vì có $a_{k} < b_{k}$, ta có thể tìm được $j>1$ nhỏ nhất sao cho $a_j \leq b_j$. Suy ra, lúc này có $a_{j-1} > b_{j-1}$, do đó $d_j>c_j$. Ta đã tìm được một bộ đoạn thỏa mãn $a_j \leq b_j \leq c_j < d_j$. Xét kết quả khi tổ hợp lại hai phân hoạch này. Xét phân hoạch $[b_{k+1},c_{k+1}],\cdots,[b_{j+1},c_{j+1}],[b_j,d_j],[a_{j-1},d_{j-1}],\cdots,[a_1,d_1]$, gồm tổng cộng $(k+1)$ đoạn, từ tính tối ưu đã giả sử trước đó có thể suy ra,
    
    $$
    \begin{aligned}
    &w(b_{k+1},c_{k+1})+\cdots+w(b_{j+1},c_{j+1})+w(b_j,c_j)+w(b_{j-1},c_{j-1})+\cdots+w(b_1,c_1) \\
    &\qquad \leq w(b_{k+1},c_{k+1})+\cdots+w(b_{j+1},c_{j+1})+w(b_j,d_j)+w(a_{j-1},d_{j-1})+\cdots+w(a_1,d_1).
    \end{aligned}
    $$
    
    Tương tự, xét phân hoạch $[a_{k},d_{k}],\cdots,[a_{j+1},d_{j+1}],[a_j,c_j],[b_{j-1},c_{j-1}],\cdots,[b_1,c_1]$, gồm tổng cộng $k$ đoạn, thì có
    
    $$
    \begin{aligned}
    &w(a_{k},d_{k})+\cdots+w(a_{j+1},d_{j+1})+w(a_j,d_j)+w(a_{j-1},d_{j-1})+\cdots+w(a_1,d_1) \\
    &\qquad < w(a_{k},d_{k})+\cdots+w(a_{j+1},d_{j+1})+w(a_j,c_j)+w(b_{j-1},c_{j-1})+\cdots+w(b_1,c_1).
    \end{aligned}
    $$
    
    Lúc này, dấu bất đẳng thức là ngặt, vì $a_1 > b_1$, nhưng theo giả thiết, $a_1$ là đầu mút trái nhỏ nhất tối ưu trong tất cả các phân hoạch gồm $k$ đoạn ở đoạn cuối cùng. Cộng hai bất đẳng thức này lại, ta thu được $w(b_j,c_j) + w(a_j,d_j) < w(b_j,d_j) + w(a_j,c_j)$, điều này trái với bất đẳng thức tứ giác. Do đó kết luận ban đầu được chứng minh.

Tận dụng kết quả này, ta có thể giới hạn phạm vi tìm kiếm của quyết định $j$. Khi cài đặt thuật toán, duyệt xuôi $k$, duyệt ngược $i$, tìm kiếm trực tiếp $j$ trong phạm vi cận trên và cận dưới đã xác định trước đó là có thể đảm bảo độ phức tạp thuật toán là $O(n(n+m))$.

??? warning "Chú ý"
    Độ phức tạp thuật toán ở đây không phải là $O(nm)$. Việc tính độ phức tạp chính xác cần xét ma trận trạng thái kích thước $n\times m$. Bởi vì đối với bài toán $(k,i)$ chỉ cần xét các quyết định trong $\operatorname{opt}(k-1,i) \leq j \leq \operatorname{opt}(k,i+1)$, nên tổng số quyết định cần duyệt cho các bài toán trên mỗi đường chéo phụ (tức là $i-k$ bằng một hằng số) là $O(n)$. Có tổng cộng $(n+m)$ đường chéo như vậy, nên tổng độ phức tạp thời gian là $O(n(n+m))$.

Phương pháp tối ưu cuối cùng xuất phát từ nhận xét sau đây.

???+ note "Định lý 3"
    Nếu $w$ thỏa mãn bất đẳng thức tứ giác, thì nghiệm tối ưu $g(k):=f(k,n)$ của bài toán (2) là một hàm lồi theo $k$.

??? note "Chứng minh"
    Dưới đây chứng minh $g(k-1) + g(k+1) \ge 2g(k)$. Để làm điều này, xét hai phân hoạch tối ưu chia thành $(k-1)$ đoạn và $(k+1)$ đoạn, lần lượt là $[a_1,d_1],\cdots,[a_{k-1},d_{k-1}]$ và $[b_1,c_1],\cdots,[b_{k+1},c_{k+1}]$. Lấy $1 \leq j \leq k-1$ nhỏ nhất sao cho $c_{j+1} \leq d_j$, sự tồn tại của nó suy ra từ $c_{k} < n = d_{k-1}$. Theo tính nhỏ nhất của nó, ta biết được $b_{j+1} > a_j$. Do đó, $a_j < b_{j+1} \leq c_{j+1} \leq d_j$. Tương tự như trên, tráo đổi nửa sau của hai phân hoạch hiện có, ta thu được hai phân hoạch đoạn sau:
    
    $$
    \begin{aligned}
    & [a_1,d_1],\cdots,[a_{j-1},d_{j-1}],[a_j,c_{j+1}],[b_{j+2},c_{j+2}],\cdots,[b_{k+1},c_{k+1}], \\
    & [b_1,c_1],\cdots,[b_j,c_j],[b_{j+1},d_j],[a_{j+1},d_{j+1}],\cdots,[a_{k-1},d_{k-1}].
    \end{aligned}
    $$
    
    Cả hai phân hoạch thu được đều có $k$ đoạn, nên theo điều kiện tối ưu ta có
    
    $$
    \begin{aligned}
    2g(k) &\le w(a_1,d_1) + \cdots + w(a_{j-1},d_{j-1}) + w(a_j,c_{j+1}) + w(b_{j+2},c_{j+2}) + \cdots + w(b_{k+1},c_{k+1}) \\
    &\quad + w(b_1,c_1) + \cdots + w(b_j,c_j) + w(b_{j+1},d_j) + w(a_{j+1},d_{j+1}) + \cdots + w(a_{k-1},d_{k-1}) \\
    &\le w(a_1,d_1) + \cdots + w(a_{j-1},d_{j-1}) + w(a_j,d_j) + w(a_{j+1},d_{j+1}) + \cdots + w(a_{k-1},d_{k-1}) \\
    &\quad + w(b_1,c_1) + \cdots + w(b_j,c_j) + w(b_{j+1},c_{j+1}) + w(b_{j+2},c_{j+2}) + \cdots + w(b_{k+1},c_{k+1}) \\
    &= g(k-1) + g(k+1).
    \end{aligned}
    $$
    
    Ở đây bất đẳng thức thứ hai chính là bất đẳng thức tứ giác. Tính lồi cần chứng minh từ đó suy ra.

Kết luận này đảm bảo có thể dùng WQS Binary Search (nước ngoài gọi là Aliens Trick) để giải quyết bài toán này. Cụ thể, xét hàm chi phí có tham số $w_c(j,i):=w(j,i)+c$, giải bài toán không giới hạn số lượng đoạn, tìm được nghiệm tối ưu của nó là $f_c(n)$. Khi số thực $c$ tăng dần, số lượng đoạn tối ưu tương ứng giảm đơn điệu, do đó có thể tìm kiếm nhị phân để tìm tham số $c$ làm cho số lượng đoạn tối ưu đúng bằng $m$, khi đó nghiệm tối ưu của bài toán gốc là $f(m,n) = f_c(n)-cm$. Số thực $c$ ở đây có thể coi là nhân tử Lagrange cho ràng buộc số lượng đoạn. Việc cài đặt thuật toán này có nhiều chi tiết, có thể tham khảo trang [WQS Binary Search](./wqs-binary-search.md). Độ phức tạp thời gian của thuật toán này là $O(n\log n\log C)$, trong đó $C$ là kích thước khoảng giá trị của tham số $c$.

Đối với ba thuật toán giải bài toán phân hoạch đoạn có giới hạn số lượng đoạn, ở các giới hạn dữ liệu khác nhau mỗi thuật toán có ưu nhược điểm riêng, cần kết hợp với đề bài cụ thể để chọn thuật toán phù hợp.

???+ example "Bài tập ví dụ 3: [P4767 \[IOI2000\] 邮局 加强版](https://www.luogu.com.cn/problem/P4767)  [P6246 \[IOI2000\] 邮局 加强版 加强版](https://www.luogu.com.cn/problem/P6246)"
    Dọc theo đường cao tốc có một số ngôi làng. Đường cao tốc được biểu diễn như một trục số nguyên, vị trí của mỗi ngôi làng được đánh dấu bằng một tọa độ nguyên duy nhất. Không có hai ngôi làng nào ở cùng một vị trí. Khoảng cách giữa hai vị trí là giá trị tuyệt đối của hiệu hai tọa độ nguyên đó.
    
    Các bưu điện sẽ được xây dựng tại một số, nhưng không nhất thiết tất cả các ngôi làng. Để xây dựng bưu điện, cần chọn vị trí xây dựng sao cho tổng khoảng cách từ mỗi ngôi làng đến bưu điện gần nhất là nhỏ nhất.
    
    Bạn cần viết một chương trình, biết vị trí các ngôi làng và số lượng bưu điện, tính tổng nhỏ nhất có thể của tất cả các khoảng cách giữa mỗi ngôi làng và bưu điện gần nhất.

??? note "Ý tưởng"
    Mỗi ngôi làng có bưu điện gần nhất của nó, như vậy mỗi bưu điện cũng có các ngôi làng mà nó quản lý, dễ thấy đây là một đoạn.
    
    Xét việc chia $n$ ngôi làng này thành $m$ đoạn, rồi chọn một bưu điện trong mỗi đoạn.
    
    Theo kiến thức toán học, đối với đoạn $[i,j]$, bưu điện nên được xây tại ngôi làng thứ $\left\lfloor\dfrac{i+j}2\right\rfloor$. Sử dụng mảng cộng dồn (Prefix Sum) dễ dàng tính được $w(i,j)$.
    
    Bài toán chuyển về bài toán phân hoạch đoạn giới hạn số lượng đoạn. Có thể chứng minh hàm $w$ thỏa mãn bất đẳng thức tứ giác. Chỉ cần áp dụng trực tiếp các phương pháp tối ưu nêu trên.

??? note "Cài đặt 1, tối ưu thứ hai ở trên, độ phức tạp $O(n(n+m))$"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle_2.cpp"
    ```

??? note "Cài đặt 2, WQS Binary Search, độ phức tạp $O(n\log n\log C)$"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle_3.cpp"
    ```

## Bài toán gộp đoạn

Một lớp bài toán Quy hoạch động khác có thể tối ưu bằng bất đẳng thức tứ giác là bài toán gộp đoạn, tức là cần gộp từng cặp $n$ đoạn có độ dài bằng một $[i,i]$ lại với nhau, cho đến khi thu được đoạn $[1,n]$. Mỗi lần gộp $[j,k]$ và $[k+1,i]$ đều phải trả chi phí $w(j,i)$. Bài toán yêu cầu tìm cách gộp có chi phí thấp nhất. Đối với dạng bài toán này, có phương trình chuyển trạng thái 2D1D như sau:

$$
f(j,i) = \min_{j \leq k < i} f(j,k) + f(k+1,i) + w(j,i) \qquad (1\le j< i\le n) \tag{3}
$$

Trong đó, chi phí ban đầu $f(i,i)=0$. Tổng độ phức tạp của thuật toán vét cạn là $O(n^3)$, còn khi tồn tại tính đơn điệu quyết định, có thể tối ưu hóa xuống độ phức tạp thuật toán $O(n^2)$. Thuật toán này được Knuth đề xuất sớm nhất khi giải bài toán cây tìm kiếm nhị phân tối ưu, và được Diêu Trữ Phong (Frances Yao) nghiên cứu tổng kết thêm, ở nước ngoài gọi là Knuth's optimization hoặc Knuth-Yao speedup.

Ngoài bất đẳng thức tứ giác, tính đơn điệu quyết định của bài toán gộp đoạn còn yêu cầu hàm chi phí thỏa mãn tính đơn điệu bao hàm đoạn.

-   **Tính đơn điệu bao hàm đoạn**: Nếu với mọi $a \leq b \leq c \leq d$ đều thỏa mãn

    $$
    w(b,c) \leq w(a,d),
    $$

    thì hàm $w$ được gọi là có tính đơn điệu đối với quan hệ bao hàm đoạn.

Đây thực chất là điều kiện bậc nhất của hàm chi phí, tức là $w(j,i)$ giảm theo $j$ và tăng theo $i$.

???+ note "Bổ đề 1"
    Nếu $w$ thỏa mãn tính đơn điệu bao hàm đoạn và bất đẳng thức tứ giác, thì trạng thái $f(j,i)$ thỏa mãn bất đẳng thức tứ giác.

??? note "Chứng minh"
    Giả sử $a \leq b \leq c \leq d$. Dưới đây chứng minh $f(a,d) + f(b,c) \geq f(a,c) + f(b,d)$. Xét quy nạp theo $d-a$. Khi $a=b$ hoặc $c=d$, điều cần chứng minh là một đẳng thức. Đối với trường hợp tổng quát, chia trường hợp dựa theo vị trí của $d'=\operatorname{opt}(a,d)$.
    
    Trường hợp thứ nhất, $c \leq d'$ hoặc $d' < b$, tức là $[b,c]$ nằm trong $[a,d']$ hoặc $[d'+1,d]$.
    
    Giả sử $c \leq d'$, trường hợp còn lại chứng minh tương tự. Lúc này có
    
    $$
    \begin{aligned}
    f(a,d) + f(b,c)
    & = f(a,d') + f(d'+1,d) + w(a,d) + f(b,c) \\
    & \geq f(a,c) + f(b,d') + f(d'+1,d) + w(a,d) \\
    & \geq f(a,c) + f(b,d') + f(d'+1,d) + w(b,d) \\
    & \geq f(a,c) + f(b,d).
    \end{aligned}
    $$
    
    Ở đây, bất đẳng thức thứ nhất đến từ giả thiết quy nạp $f(a,c) + f(b,d') \leq f(a,d') + f(b,c)$, bất đẳng thức thứ hai đến từ tính đơn điệu bao hàm đoạn $w(b,d) \leq w(a,d)$, bất đẳng thức thứ ba đến từ điều kiện tối ưu $f(b,d) \leq f(b,d') + f(d'+1,d) + w(b,d)$.
    
    Trường hợp thứ hai, $b \leq d' < c$, tức là $d'$ nằm trong $[b,c]$. Lúc này, xét vị trí của $c'=\operatorname{opt}(b,c)$.
    
    Giả sử $c' \leq d'$, tức là $[b,c']$ nằm trong $[a,d']$, trường hợp còn lại chứng minh tương tự. Lúc này có
    
    $$
    \begin{aligned}
    f(a,d) + f(b,c)
    & = f(a,d') + f(d'+1,d) + w(a,d) + f(b,c') + f(c'+1,c) + w(b,c) \\
    & \geq f(a,c') + f(c'+1,c) + w(b,c) + f(b,d') + f(d'+1,d) + w(a,d) \\
    & \geq f(a,c') + f(c'+1,c) + w(a,c) + f(b,d') + f(d'+1,d) + w(b,d) \\
    & \geq f(a,c) + f(b,d).
    \end{aligned}
    $$
    
    Ở đây, bất đẳng thức thứ nhất đến từ giả thiết quy nạp $f(a,c') + f(b,d') \leq f(a,d') + f(b,c')$, bất đẳng thức thứ hai đến từ bất đẳng thức tứ giác $w(a,c) + w(b,d) \leq w(a,d) + w(b,c)$, bất đẳng thức thứ ba đến từ điều kiện tối ưu của $f(a,c)$ và $f(b,d)$.

???+ note "Định lý 4"
    Nếu $w$ thỏa mãn tính đơn điệu bao hàm đoạn và bất đẳng thức tứ giác, thì quyết định tối ưu nhỏ nhất $\operatorname{opt}(j,i)$ trong bài toán (3) thỏa mãn
    
    $$
    \operatorname{opt}(j,i-1) \leq \operatorname{opt}(j,i) \leq \operatorname{opt}(j+1,i). \qquad (j + 1 < i)
    $$

??? note "Chứng minh"
    Bổ đề 1 đã chứng minh $f(j,i)$ thỏa mãn bất đẳng thức tứ giác, nên hàm mục tiêu $f(j,k) + f(k+1,i) + w(j,i)$ với $j$ cho trước, xét như hàm của $(k,i)$, thỏa mãn bất đẳng thức tứ giác, do đó theo Định lý 1 ta có $\operatorname{opt}(j,i-1) \leq \operatorname{opt}(j,i)$. Chú ý rằng các số hạng không đồng thời chứa $(k,i)$ không ảnh hưởng đến việc bất đẳng thức tứ giác được thỏa mãn. Tương tự, với $i$ cho trước, xét như hàm của $(j,k)$ nó cũng thỏa mãn bất đẳng thức tứ giác, nên $\operatorname{opt}(j,i) \leq \operatorname{opt}(j+1,i)$. Ta có điều phải chứng minh.

Tận dụng kết luận này, ta cũng có thể giới hạn phạm vi tìm kiếm của điểm quyết định $k$. Ở đây, duyệt xuôi độ dài đoạn $i-j+1$, rồi duyệt tất cả các đoạn $[j,i]$ có cùng độ dài, tìm kiếm trực tiếp mọi $k$ nằm giữa $\operatorname{opt}(j,i-1)$ và $\operatorname{opt}(j+1,i)$ để tìm nghiệm tối ưu $f(j,i)$ và ghi nhận quyết định tối ưu nhỏ nhất $\operatorname{opt}(j,i)$. Đối với tất cả các đoạn có cùng độ dài, tổng độ dài không gian quyết định trong thuật toán này là $O(n)$, trong khi số lượng độ dài đoạn có thể có cũng là $O(n)$, do đó tổng độ phức tạp thuật toán là $O(n^2)$.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/dp/code/opt/quadrangle/quadrangle-knuth-optimization.cpp:core"
    ```

## Các lớp hàm thỏa mãn bất đẳng thức tứ giác

Để chứng minh thuận tiện hơn một hàm thỏa mãn bất đẳng thức tứ giác, ta có các tính chất sau:

**Tính chất 1**: Nếu các hàm $w_1(j,i)$ và $w_2(j,i)$ đều thỏa mãn bất đẳng thức tứ giác (hoặc tính đơn điệu bao hàm đoạn), thì với mọi $c_1,c_2\geq 0$, hàm $c_1w_1+c_2w_2$ cũng thỏa mãn bất đẳng thức tứ giác (hoặc tính đơn điệu bao hàm đoạn).

**Tính chất 2**: Nếu tồn tại các hàm $f(x)$ và $g(x)$ sao cho $w(j,i) = f(j)-g(i)$, thì hàm $w$ thỏa mãn đẳng thức tứ giác. Khi các hàm $f$ và $g$ đơn điệu giảm, hàm $w$ còn thỏa mãn tính đơn điệu bao hàm đoạn.

**Tính chất 3**: Giả sử $h(x)$ là một hàm lồi đơn điệu tăng, nếu hàm $w(j,i)$ thỏa mãn bất đẳng thức tứ giác và có tính đơn điệu đối với quan hệ bao hàm đoạn, thì hàm hợp $h(w(j,i))$ cũng thỏa mãn bất đẳng thức tứ giác và tính đơn điệu bao hàm đoạn.

**Tính chất 4**: Giả sử $h(x)$ là một hàm lồi, nếu hàm $w(j,i)$ thỏa mãn đẳng thức tứ giác và có tính đơn điệu đối với quan hệ bao hàm đoạn, thì hàm hợp $h(w(j,i))$ cũng thỏa mãn bất đẳng thức tứ giác.

Trước hết cần làm rõ một điểm, định nghĩa hàm lồi (Convex Function) trong các giáo trình tiếng Trung có sự khác biệt, hàm lồi ở đây chỉ hàm lồi dưới, tức là hàm có đạo hàm bậc nhất đơn điệu tăng (khi khả vi).

??? note "Chứng minh"
    Hai tính chất đầu rất dễ chứng minh theo định nghĩa, dưới đây chứng minh tính chất thứ ba, quá trình chứng minh tính chất 4 tương tự. Vì $h(x)$ đơn điệu, $h(w(j,i))$ tự nhiên bảo toàn tính đơn điệu đối với bao hàm đoạn. Điểm mấu chốt nằm ở chứng minh bất đẳng thức tứ giác.
    
    Để làm điều này, dưới đây xét sai phân hỗn hợp bậc hai trên $a \leq j \leq b \leq c \leq i \leq d$:
    
    $$
    \begin{aligned}
    \Delta_i\Delta_j h\left(w(j,i)\right)
    &= h\left(w(b,d)\right) - h\left(w(a,c) + \Delta_jw(j,c) + \Delta_iw(a,i)\right) \\
    &\quad + h\left(w(a,c) + \Delta_jw(j,c) + \Delta_iw(a,i)\right) - h\left(w(a,c) + \Delta_jw(j,c)\right) \\
    &\quad - h\left(w(a,c) + \Delta_iw(a,i)\right) + h\left(w(a,c)\right).
    \end{aligned}
    $$
    
    Ở đây, theo tính đơn điệu đoạn, $\Delta_iw(a,i) := w(a,d) - w(a,c) \geq 0$ và $\Delta_jw(j,c) := w(b,c) - w(a,c) \leq 0$. Vì $h(x)$ có tính lồi, nên với $t_1,t_2\geq 0$ luôn có $h(x + t_1 - t_2) - h(x + t_1) \leq h(x - t_2) - h(x)$, suy ra tổng của hai dòng sau chắc chắn không dương. Đồng thời, do bất đẳng thức tứ giác, $w(b,d) \leq w(a,c) + \Delta_jw(j,c) + \Delta_iw(a,i) = w(b,c) + w(a,d) - w(a,c)$, do đó hiệu ở dòng đầu tiên trong trường hợp $h(x)$ đơn điệu tăng chắc chắn cũng không dương. Vì vậy, tổng sai phân hỗn hợp bậc hai là không dương. Đây chính là bất đẳng thức tứ giác.
    
    Chứng minh này thực chất là phiên bản rời rạc của chứng minh đạo hàm sau đây:
    
    $$
    \frac{\partial^2}{\partial x\partial y}h(w(x,y)) = h''(w(x,y))\frac{\partial }{\partial x}w(x,y)\frac{\partial}{\partial y}w(x,y) + h'(w(x,y))\frac{\partial^2}{\partial x\partial y}w(x,y) \leq 0.
    $$
    
    Điều này hiển nhiên đúng dưới các điều kiện $h' \geq 0$, $h'' \geq 0$, $w_x \leq 0$, $w_y \geq 0$ và $w_{xy} \leq 0$. Trong đó, tính đơn điệu bao hàm đoạn cho ta điều kiện bậc nhất của $w$, còn bất đẳng thức tứ giác cho ta điều kiện bậc hai của nó.

## Bài tập

-   [Codeforces - Ciel and Gondolas](https://codeforces.com/contest/321/problem/E)(Be careful with I/O!)
-   [SPOJ - LARMY](https://www.spoj.com/problems/LARMY/)
-   [Codechef - CHEFAOR](https://www.codechef.com/problems/CHEFAOR)
-   [Hackerrank - Guardians of the Lunatics](https://www.hackerrank.com/contests/ioi-2014-practice-contest-2/challenges/guardians-lunatics-ioi14)
-   [ACM ICPC World Finals 2017 - Money](https://open.kattis.com/problems/money)

## Tài liệu tham khảo và chú thích

-   [Quora Answer by Michael Levin](https://www.quora.com/What-is-divide-and-conquer-optimization-in-dynamic-programming)
-   [Video Tutorial by "Sothe" the Algorithm Wolf](https://www.youtube.com/watch?v=wLXEWuDWnzI)
-   [Divide and Conquer DP](https://cp-algorithms.com/dynamic_programming/divide-and-conquer-dp.html)
-   [Knuth's Optimization](https://cp-algorithms.com/dynamic_programming/knuth-optimization.html)
-   [Quadrangle Inequality Properties](https://codeforces.com/blog/entry/86306)
-   [王钦石《浅析一类二分方法》](https://github.com/hzwer/shareOI/blob/master/%E5%9F%BA%E7%A1%80%E7%AE%97%E6%B3%95/%E6%B5%85%E6%9E%90%E4%B8%80%E7%B1%BB%E4%BA%8C%E5%88%86%E6%96%B9%E6%B3%95_%E7%8E%8B%E9%92%A6%E7%9F%B3.pdf)
-   [簡易版 LARSCH Algorithm by noshi91](https://noshi91.hatenablog.com/entry/2023/02/18/005856)
-   [四边形不等式和决策单调性 by b6e0\_ - 洛谷专栏](https://www.luogu.com.cn/article/h81hh5lk)
-   [在线决策单调性的丐版 LARSCH 算法 by Register\_int - 洛谷专栏](https://www.luogu.com.cn/article/vqf42hah)

[^cmp-min-opt]: Các từ "kém hơn" và "tốt hơn" được nhắc đến trong mô tả thuật toán đều nên được hiểu là mô tả thứ tự từ điển: so sánh giá trị hàm trước rồi mới so sánh chỉ số điểm quyết định. Theo thứ tự từ điển này, "tốt hơn" có nghĩa là hoặc giá trị hàm nhỏ hơn, hoặc giá trị hàm bằng nhau nhưng điểm quyết định nhỏ hơn.

[^larsch]: Larmore, Lawrence L., and Baruch Schieber. "On-line dynamic programming with applications to the prediction of RNA secondary structure." Journal of Algorithms 12, no. 3 (1991): 490-515.
