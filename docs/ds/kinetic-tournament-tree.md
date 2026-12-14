author: Jerry3128

Kiến thức tiên quyết: [Cây phân đoạn (Segment Tree)](./seg.md)

## Đặt vấn đề

Cho dãy các hàm tuyến tính một biến $F=\{f_1,\dots,f_n\}$: $f_i: \mathbf{R} \rightarrow \mathbf{R}$. Trong đó $f_i(x)=k_ix+b_i$ và $k_i,b_i \in \mathbf{R}$. Chúng ta cần hỗ trợ các thao tác sau:

-   $\operatorname{QueryMax}(l,r)$: Cho $l$ và $r$, trả về $\max_{i=l}^r{f_i(0)}$.
-   $\operatorname{TranslateLeft}(l,r,\delta)$: Cho $l$, $r$ và $\delta$, với mọi $i\in[l,r]$, thực hiện thao tác $f_i(x) \leftarrow f_i(x+\delta)$, thao tác này tương đương với việc thực hiện $b_i\leftarrow b_i+k_i\delta$. Trong đó $\delta > 0$.

Để thuận tiện, ta giả sử tất cả các hàm đều phân biệt nhau.

Bản chất của việc tịnh tiến đoạn các hàm bậc nhất sang trái là $b_i \leftarrow b_i+k_i\cdot \delta$, tức là đối với hằng số $b_i$, ta cộng thêm hệ số góc $k_i$ nhân với độ dời hoành độ $\delta$; thao tác này tương đương với phép "cộng đoạn có trọng số theo hệ số vị trí" mà chúng ta thường gặp trong nhiều bài toán cấu trúc dữ liệu: nghĩa là với mỗi chỉ số $i$ trong đoạn $[l, r]$, cộng thêm vào giá trị của nó một số cố định $\delta$ nhân với hệ số riêng $k_i$ tại vị trí đó. Do đó, về bản chất, phép tịnh tiến đoạn hàm bậc nhất chính là phép cộng đoạn có trọng số theo hệ số vị trí.

Để trình bày cấu trúc chia để trị dạng cây nhị phân độc đáo của KTT, chúng ta sẽ bắt đầu trực tiếp từ phép tịnh tiến đoạn.

## Kinetic Data Structures

Kinetic Data Structures viết tắt là KDS. KDS được dùng để duy trì các thuộc tính của một hệ thống đối tượng hình học trong quá trình chuyển động liên tục.

### Hàng đợi sự kiện

Giả sử mỗi điểm đều có một kế hoạch chuyển động đã biết, kế hoạch này cung cấp toàn bộ hoặc một phần thông tin chuyển động của nó, chẳng hạn đường cong hoặc đường thẳng tạo bởi hàm $f_i(x)$ có thể mô tả tốt quỹ đạo chuyển động của điểm động $i$. Kế hoạch chuyển động có thể thay đổi bất cứ lúc nào, có thể do va chạm hoặc tương tác với môi trường; ta gọi nguyên nhân gây ra sự thay đổi kế hoạch chuyển động là sự kiện (event). Hàng đợi sự kiện sẽ cung cấp các sự kiện theo thứ tự thời gian.

Một khía cạnh then chốt của KDS là cần có các sự kiện dễ duy trì, tức là các loại sự kiện trong hàng đợi sự kiện tương ứng với những thay đổi tổ hợp có thể xảy ra, liên quan đến một số lượng hằng số và thường rất ít đối tượng. Ví dụ, trong việc duy trì ở bài toán này, một loại sự kiện mà ta sử dụng là "mối quan hệ thứ tự giữa $f_i(0)$ và $f_j(0)$ thay đổi".

Hàng đợi sự kiện có thể được duy trì một cách ngầm định.

### Chứng chỉ

Các sự kiện này phải tương đương với việc được đảm bảo thông qua giao của một loạt các điều kiện đại số bậc thấp, mỗi điều kiện đại số chỉ liên quan đến một số lượng hữu hạn đối tượng. Ta gọi các điều kiện này là chứng chỉ (certificate) của KDS. Ví dụ: $[f_i(0) > f_j(0)]$.

## Kinetic Tournament Tree

### Giới thiệu

Kinetic Tournament Tree (viết tắt là KTT), thuộc họ Kinetic Data Structures, xuất hiện lần đầu năm 1999 trong bài báo [Data Structures for Mobile Data](https://www.sciencedirect.com/science/article/pii/S0196677498909889), được dùng để duy trì dữ liệu biến đổi liên tục. Tổng quát hơn, mọi cấu trúc áp dụng chiến lược động hóa (kinetization strategy) sau đây đều có thể gọi là Kinetic Tournament:

-   Tạo các chứng chỉ đúng đắn cho những thao tác then chốt trong thuật toán tĩnh (ví dụ như phép so sánh), và liên kết mỗi chứng chỉ với một hàng đợi sự kiện toàn cục, ghi lại thời điểm chứng chỉ đó có thể mất hiệu lực.
-   Khi một chứng chỉ nào đó mất hiệu lực, ta có thể cập nhật hiệu quả đầu ra của thuật toán và duy trì tập hợp các chứng chỉ.

Trong cộng đồng lập trình thi đấu, cấu trúc này trở nên phổ biến từ bài luận văn đội tuyển quốc gia năm 2020 "[浅谈函数最值的动态维护](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/IOI2020%E4%B8%AD%E5%9B%BD%E5%9B%BD%E5%AE%B6%E5%80%99%E9%80%89%E9%98%9F%E8%AE%BA%E6%96%87%E9%9B%86%20%E9%9D%9E%E6%AD%A3%E5%BC%8F%E7%89%88.pdf)" (Bàn sơ lược về việc duy trì động giá trị cực trị của hàm số). KTT trong giới học thuật và KTT trong lập trình thi đấu có sự khác biệt về lĩnh vực ứng dụng và cách cài đặt, vì vậy chúng ta sẽ giới thiệu KTT đã được tối ưu cho lập trình thi đấu.

### Cấu trúc cơ bản

Trước tiên, hãy xét việc dùng cấu trúc tương tự cây phân đoạn (Segment Tree) để duy trì giá trị lớn nhất tĩnh. Khi dựng cây, trọng số của mỗi nút không phải lá lấy giá trị lớn hơn trong trọng số của hai nút con. Sau khi thực hiện $O(n)$ lần so sánh, trọng số của nút gốc chính là giá trị lớn nhất toàn cục. Bây giờ, các trọng số bắt đầu thay đổi. Chỉ cần KTT có thể phát hiện ra mỗi lần nguồn gốc của giá trị lớn nhất tại một nút trên cây thay đổi, chúng ta có thể duy trì được giá trị lớn nhất toàn cục.

Để KTT có thể phát hiện mỗi lần nguồn gốc giá trị lớn nhất trên cây thay đổi, đối với nút $x$ trên cây cùng hai hàm $f_L$ và $f_R$ do con trái và con phải của nó cung cấp, ta định nghĩa chứng chỉ là "mối quan hệ lớn nhỏ giữa $f_L$ và $f_R$ không đổi". Khi chứng chỉ mất hiệu lực, cần đi dọc theo đường đi trên cây để tìm nút có chứng chỉ bị mất hiệu lực và cập nhật thông tin của nó. Để duy trì thời điểm mỗi chứng chỉ mất hiệu lực, ta nhận thấy thời điểm chứng chỉ mất hiệu lực chính là lúc hai hàm có giá trị bằng nhau; khi đó bài toán trở thành tìm hoành độ giao điểm của hai hàm tuyến tính, có thể giải quyết trong thời gian $O(1)$.

Bằng cách duy trì cho mỗi nút trên cây hàm đạt giá trị lớn nhất tại $0$, thời điểm chứng chỉ hiện tại mất hiệu lực, cũng như thời điểm mất hiệu lực sớm nhất của chứng chỉ trong toàn bộ cây con, ta có thể tìm được nút tương ứng và cập nhật thông tin khi chứng chỉ mất hiệu lực. Những thông tin trên là thông tin của bản thân các hàm. Tiếp theo, xét thao tác tịnh tiến đoạn: do lượng tịnh tiến có tính cộng dồn, ta có thể duy trì bằng nhãn lười (lazy tag).

Ta định nghĩa nhãn lười $\Delta_v$ biểu thị mọi hàm tại các nút khác trong cây con của nút $v$ đều phải được tịnh tiến sang trái $\Delta_v$ đơn vị. Lúc này, đối với nút $v$ trên cây, một thao tác mới muốn tịnh tiến đoạn toàn bộ các hàm trong cây con của nó sang trái $\delta$, tức là $f(x)\leftarrow f(x+\delta)$. Ta cần cập nhật nhãn lười: $\Delta_v\leftarrow \Delta_v + \delta$, tức là cộng dồn độ lệch cho tất cả các nút khác trong cây con. Đồng thời, việc tịnh tiến sang trái cũng đồng nghĩa với sự thay đổi giá trị hàm tại điểm $0$. Ta có thể thấy nếu hoành độ mất hiệu lực của chứng chỉ là $t$, thì sau khi tịnh tiến, hoành độ mất hiệu lực phải là $t-\delta$; lúc này, nếu $t-\delta$ vượt qua điểm $0$, nghĩa là chứng chỉ đã mất hiệu lực, cần đệ quy xuống dưới để tìm nút chứa chứng chỉ đó, cập nhật nút đó và đẩy thông tin mới lên tới gốc. Quá trình này có thể thực hiện đồng thời cùng với thao tác sửa đổi.

Từ đó ta có thể thu được cách cài đặt đơn giản.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/ktt/ktt_1.cpp:core"
    ```

### Phân tích độ phức tạp

Để chứng minh độ phức tạp thời gian của KTT, cần sử dụng phân tích thế năng (potential analysis).

Gọi $d(x)$ là độ sâu của nút $x$ trên cây phân đoạn, độ sâu của nút gốc là $1$. Định nghĩa thế năng của nút $x$ trên cây phân đoạn là:

$$
\alpha(x) = \begin{cases}
d(x) & \text{if the lower slope function has larger value}  \\
0    & \text{otherwise}\\
\end{cases}
$$

Tức là trong hai hàm được so sánh tại $x$, nếu hàm có hệ số góc nhỏ hơn lại có giá trị lớn hơn tại điểm $0$, thì thế năng của nút hiện tại là $d(x)$, ngược lại là $0$.

Định nghĩa thế năng của toàn bộ KTT là tổng thế năng của tất cả các nút:

$$
\Phi = \sum_x \alpha(x)
$$

Xét một lần cập nhật đối với nút $x$ và nút cha $p$ của nó với chi phí thực tế $c=1$, thế năng trước và sau khi cập nhật lần lượt là $\Phi$ và $\Phi'$. Ta tính chi phí khấu hao (amortized cost) khi cập nhật nút $x$. Vì đã cập nhật nút $x$ hiện tại, ngay lúc đó thế năng của nó chắc chắn giảm từ $d(x)$ xuống $0$. Còn đối với $p$, thế năng của nó trong trường hợp xấu nhất có thể tăng từ $0$ lên $d(p)$:

$$
\begin{aligned}
\hat{c} &= 1 + \Phi' - \Phi\\
    &= 1 + (\alpha'(p) + \alpha'(x)) - (\alpha(p) + \alpha(x))\\
    &= 1 + (\alpha'(p) - \alpha(p)) + (\alpha'(x) - \alpha(x))\\
    &\leq 1 + d(p) - d(x)\\
    &= 0
\end{aligned}
$$

Lấy tổng các chi phí thực tế, gọi thế năng ban đầu là $\Phi_s$ và thế năng cuối cùng là $\Phi_t$:

$$
\begin{aligned}
\sum c  &= \sum \hat{c} + \Phi_{s} - \Phi_{t}\\
    &\leq \Phi_{s} - \Phi_{t}\\
    &=O(n\log n)
\end{aligned}
$$

Phần này là số lần KTT cập nhật xong toàn bộ các chứng chỉ mất hiệu lực trong trường hợp chỉ có sửa đổi toàn cục.

Ngoài ra, xét ảnh hưởng của phép tịnh tiến đoạn lên thế năng. Với một phép tịnh tiến đoạn nào đó, các nút cần xem xét là những nút mà trong cây con của chúng có tồn tại nút được thực hiện tịnh tiến đoạn nhưng không phải toàn bộ cây con đều được tịnh tiến. Đây chính là các nút đi qua trên cây khi sửa đổi, số lượng của chúng không quá $O(\log n)$ nút, trong trường hợp xấu nhất thế năng của mỗi nút tăng thêm $d(x)\le \log n$, do đó mỗi thao tác làm tăng thêm lượng thế năng $O(\log^2 n)$.

Để duy trì phép tịnh tiến đoạn, thao tác cập nhật chứng chỉ sẽ được thực hiện $O(n\log n + m\log^2 n)$ lần. Mỗi lần cập nhật chứng chỉ, ta cần đi dọc theo đường đi trên cây xuống tới nút có chứng chỉ mất hiệu lực, phần này tốn $O(\log n)$. Do đó tổng độ phức tạp thời gian là $O(n\log^2 n+ m\log^3 n)$.

Điểm ưu việt của phương pháp này là nó đã chạm tới cận dưới độ phức tạp thời gian của bài toán là $O(\lambda_{s}(n)\log^2 n)$. Trong đó $\lambda_{s}(n)$ biểu thị độ dài lớn nhất của dãy Davenport-Schinzel bậc $(n, s)$. Với hàm tuyến tính tương ứng $s=1$ ta có $\lambda_1(n)=n$. Phần này thuộc nội dung hình học tính toán, bài viết này không đi sâu thêm tại đây.

### Trường hợp bậc cao

Nếu đối tượng chúng ta duy trì không phải hàm tuyến tính mà là hàm đa thức, hoặc các hàm phức tạp hơn thì ta xử lý như thế nào. Hai hàm phức tạp có thể có nhiều giao điểm. Cho một dãy hàm một biến liên tục, xác định đầy đủ $F=\{f_1,\dots,f_n\}$: $f_i: \mathbf{R} \rightarrow \mathbf{R}$. Trong đó đồ thị của mỗi cặp hàm cắt nhau tại tối đa $s$ điểm. Tiêu biểu là tập hợp các hàm đa thức bậc $s$ thỏa mãn yêu cầu này.

Đối với cùng bài toán trên, ta sử dụng phân tích thế năng.

Gọi $d(x)$ là độ sâu của nút $x$ trên cây phân đoạn, độ sâu của nút gốc là $1$. Định nghĩa $I(x)$ biểu thị số giao điểm sau điểm $0$ của hai hàm được so sánh tại nút $x$. Định nghĩa thế năng của nút $x$ trên cây phân đoạn là:

$$
\alpha(x)=d(x)^{\log_2(s+1)}I(x)
$$

Định nghĩa thế năng của toàn bộ KTT là tổng thế năng của tất cả các nút:

$$
\Phi = \sum_x \alpha(x)
$$

Xét một lần cập nhật đối với nút $x$ và nút cha $p$ của nó với chi phí thực tế $c=1$, thế năng trước và sau khi cập nhật lần lượt là $\Phi$ và $\Phi'$. Ta tính chi phí khấu hao khi cập nhật nút $x$. Vì đã cập nhật nút $x$ hiện tại, ngay lúc đó thế năng của nó chắc chắn giảm từ $d(x)^{\log_2(s+1)}I(x)$ xuống $d(x)^{\log_2(s+1)}(I(x)-1)$. Còn đối với $p$, thế năng của nó trong trường hợp xấu nhất có thể tăng từ $0$ lên $sd(p)^{\log_2(s+1)}$:

$$
\begin{aligned}
        \hat{c} &= 1 + \Phi' - \Phi\\
                &= 1 + (\alpha'(x) - \alpha(x)) + (\alpha'(p) - \alpha(p))\\
                &\leq 1 - d(x)^{\log_2{(s+1)}} + s(d(x)-1)^{\log_2{(s+1)}}\\
                &\leq 0
    \end{aligned}
$$

Từ dòng thứ ba sang dòng thứ tư, ta đã sử dụng ràng buộc $d(x)$ là số nguyên dương.

Lấy tổng các chi phí thực tế, gọi thế năng ban đầu là $\Phi_s$ và thế năng cuối cùng là $\Phi_t$:

$$
\begin{aligned}
    \sum c  &= \sum \hat{c} - \Phi_t + \Phi_s\\
            &\leq \Phi_s - \Phi_t\\
            &= O(ns (\log n)^{\log_2{(s+1)}})
\end{aligned}
$$

Ta thu được cận trên của độ phức tạp là $O(ns (\log n)^{1+\log_2{(s+1)}} + ms (\log n)^{2+\log_2{(s+1)}})$.[^ref1]

### Trường hợp xấp xỉ

Cho một dãy hàm một biến liên tục, xác định đầy đủ $F=\{f_1,\dots,f_n\}$, định nghĩa $\mathfrak U_F(x)$, $\mathfrak L_F(x)$ và $\mathfrak E_F(x)$ lần lượt là bao trên, bao dưới và biên độ.

$$
\begin{aligned}
    \mathfrak U_F(x) & = \max\{f_i(x) \mid f_i \in F\} \\
    \mathfrak L_F(x) & = \min\{f_i(x) \mid f_i \in F\} \\
    \mathfrak E_F(x) & = \mathfrak U_F(x) - \mathfrak L_F(x)
\end{aligned}
$$

Ta chỉ yêu cầu chương trình trả về $\tilde{\mathfrak U}_F(x)$ thỏa mãn

$$
\mathfrak U_F(x) \geq \tilde{\mathfrak U}_F(x) \geq \mathfrak U_F(x) - \epsilon \mathfrak E_F(x)
$$

Khi đó trong trường hợp phức tạp, ta có thể đạt được $O((1/\epsilon^2)n\log^3 n)$, không phụ thuộc vào bậc của đa thức, đồng thời cho phép các hàm thực hiện đồng thời phép tịnh tiến đoạn sang trái hoặc sang phải.

## Tài liệu tham khảo và chú thích

[^ref1]: Cần lưu ý rằng, đây chỉ là cận trên được đưa ra, cận dưới của độ phức tạp phải là $O(\lambda_{s}(n)\log n)$. Người viết phỏng đoán việc xây dựng phân tích thế năng ở đây nên tham khảo công thức tổng quát của $\lambda_{s}(n)$ tương ứng với dãy Davenport-Schinzel để thu được cận trên chặt hơn.

-   P. K. Agarwal, S. Har-Peled, and K. R. Varadarajan. Approximating extent measures of points. J. ACM, 51(4):606–635, July 2004.
-   J. Basch, L. J. Guibas, and J. Hershberger. Data structures for mobile data. Journal of Algorithms, 31(1):1–28, 1999.
-   G. Alexandron, H. Kaplan, and M. Sharir. Kinetic and dynamic data structures for convex hulls and upper envelopes. Computational Geometry, 36(2):144–158, 2007.
