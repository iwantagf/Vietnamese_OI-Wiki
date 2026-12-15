author: liujiaxi123456, Marcythm, hsfzLZH1, Ir1d, greyqz, Anguei, billchenchina, Chrogeek, ChungZH

## Giới thiệu

Kiến thức tiên quyết: [Hàng đợi đơn điệu](../../ds/monotonic-queue.md), [Ngăn xếp đơn điệu](../../ds/monotonic-stack.md).

Hàng đợi đơn điệu chủ yếu dùng để duy trì giá trị cực trị trên đoạn có hai đầu mút tăng đơn điệu không giảm, còn ngăn xếp đơn điệu chủ yếu dùng để tìm phần tử đầu tiên ở phía trước/sau lớn hơn/nhỏ hơn giá trị hiện tại.

???+ note "Lưu ý"
    -   Để tìm giá trị nhỏ nhất cần duy trì hàng đợi đơn điệu/ngăn xếp đơn điệu **tăng ngặt/không giảm**, và ngược lại.
    -   Khi duy trì tính tăng ngặt/giảm ngặt thì dùng phép so sánh **nhỏ hơn hoặc bằng/lớn hơn hoặc bằng**, khi duy trì tính không giảm/không tăng thì dùng phép so sánh **nhỏ hơn/lớn hơn**.

## Các bước cụ thể tối ưu bằng hàng đợi đơn điệu

-   Thêm phần tử cần thiết: Liên tục thêm phần tử vào hàng đợi đơn điệu cho đến khi phần tử hiện tại đạt đến biên phải của đoạn cần tìm, nhờ đó đảm bảo mọi phần tử cần thiết đều nằm trong hàng đợi đơn điệu.
-   Loại bỏ đầu hàng đợi vượt biên: Về bản chất, hàng đợi đơn điệu duy trì cực trị của tất cả các phần tử đã được chèn vào, nhưng thứ chúng ta cần thường là cực trị trên một đoạn. Do đó ta loại bỏ các phần tử nằm ngoài biên trái để đảm bảo các phần tử trong hàng đợi đơn điệu đều thuộc đoạn cần tìm.
-   Lấy cực trị: Lấy trực tiếp phần tử ở đầu hàng đợi làm đáp án.

## Các bước cụ thể tối ưu bằng ngăn xếp đơn điệu

-   Loại bỏ đỉnh ngăn xếp không hợp lệ: Thông qua việc so sánh phần tử hiện tại với đỉnh ngăn xếp, loại bỏ các đỉnh ngăn xếp không thỏa mãn tính chất của ngăn xếp đơn điệu. Lấy ngăn xếp tăng đơn điệu (tức đỉnh ngăn xếp lớn nhất, duy trì giá trị nhỏ nhất) làm ví dụ, ta lấy ra toàn bộ các phần tử trong ngăn xếp lớn hơn hoặc bằng phần tử hiện tại.
-   Thêm phần tử hiện tại: Đưa phần tử hiện tại vào ngăn xếp.

## Tối ưu hóa bài toán Knapsack giới hạn bằng hàng đợi đơn điệu { #tối-ưu-hóa-bài-toán-cái-túi-giới-hạn-bằng-hàng-đợi-đơn-điệu }

???+ note "Mô tả bài toán"
    Bạn có $n$ vật phẩm, mỗi vật phẩm có trọng lượng $w_i$, giá trị $v_i$, và số lượng $k_i$. Bạn có một chiếc túi với sức chứa tối đa là $W$, yêu cầu chọn các vật phẩm bỏ vào túi sao cho tổng trọng lượng không vượt quá giới hạn và tổng giá trị thu được là lớn nhất có thể. Tìm giá trị lớn nhất đó.

Nếu chưa nắm rõ DP Knapsack, vui lòng đọc trước [DP Knapsack](../knapsack/basic.md). Gọi $f_{i,j}$ là giá trị lớn nhất khi xét $i$ vật phẩm đầu tiên và xếp vào túi có sức chứa $j$, công thức truy hồi cơ bản là:

$$
f_{i,j}=\max_{k=0}^{k_i}(f_{i-1,j-k\times w_i}+v_i\times k)
$$

Độ phức tạp thời gian là $O(W\sum k_i)$.

Xét việc tối ưu hóa quá trình chuyển trạng thái cho $f_i$. Để tiện trình bày, đặt $g_{x,y}=f_{i,x\times w_i+y},g'_{x,y}=f_{i-1,x\times w_i+y}$, trong đó $0\le y \lt w_i$, khi đó công thức truy hồi có thể viết lại thành:

$$
g_{x,y}=\max_{k=0}^{k_i}(g'_{x-k,y}+v_i\times k)
$$

Đặt $G_{x,y}=g'_{x,y}-v_i\times x$. Khi đó phương trình trở thành:

$$
g_{x,y}=\max_{k=0}^{k_i}(G_{x-k,y})+v_i\times x
$$

Như vậy bài toán đã được đưa về dạng tối ưu hóa bằng hàng đợi đơn điệu kinh điển. $G_{x,y}$ có thể tính trong $O(1)$, do đó với một $y$ cố định, ta có thể tính được $g_{x,y}$ trong thời gian $O\left( \left\lfloor \dfrac{W}{w_i} \right\rfloor \right)$. Vậy độ phức tạp để tính toàn bộ các $g_{x,y}$ là $O\left( \left\lfloor \dfrac{W}{w_i} \right\rfloor \right)\times O(w_i)=O(W)$. Nhờ đó tổng độ phức tạp cho quá trình chuyển trạng thái giảm xuống còn $O(nW)$.

Khi cài đặt, chúng ta cần duyệt $y$ trước để đảm bảo khi duyệt $x$ có thể tận dụng tối ưu bằng hàng đợi đơn điệu. Trong hàng đợi đơn điệu chỉ lưu $x-k$ chứ không lưu $k$, nên khi sử dụng cần lấy giá trị $G_{x-k,y}$ tương ứng thông qua `f[last][q.front() * w[i] + y] - q.front() * v[i]`. Không khó để nhận ra $x-k\in [x - k_i,x]$, do đó khi duyệt $x$, ta cần xóa các phần tử trong hàng đợi không nằm trong đoạn này.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/dp/code/opt/monotonic-queue-stack/monotonic-queue-stack_2.cpp"
    ```

## Bài tập

???+ note "Bài tập ví dụ [CF372C Watching Fireworks is Fun](http://codeforces.com/problemset/problem/372/C)"
    Tóm tắt đề bài: Trong thị trấn có $n$ vị trí, có $m$ quả pháo hoa sắp được bắn. Thời điểm bắn của quả pháo hoa thứ $i$ là $t_i$, vị trí bắn là $a_i$. Nếu tại thời điểm pháo hoa được bắn, bạn đang đứng ở vị trí $x$, bạn sẽ nhận được $b_i-|a_i-x|$ điểm niềm vui.
    
    Ban đầu bạn có thể đứng ở bất kỳ vị trí nào, mỗi đơn vị thời gian bạn có thể di chuyển quãng đường không quá $d$ đơn vị. Hãy tìm cách tối đa hóa tổng điểm niềm vui bạn có thể nhận được.

Gọi $f_{i,j}$ là tổng điểm niềm vui lớn nhất có thể nhận được nếu tại thời điểm bắn quả pháo hoa thứ $i$, bạn đang ở vị trí $j$.

Viết công thức chuyển trạng thái: $f_{i,j}=\max\{f_{i-1,k}+b_i-|a_i-j|\}$, trong đó $j-(t_{i}-t_{i-1})\times d\le k\le j+(t_{i}-t_{i-1})\times d$.

Thử biến đổi công thức:

Vì trong biểu thức $\max$ có một hằng số xác định là $b_i$, ta có thể đưa nó ra ngoài.

$f_{i,j}=\max\{f_{i-1,k}+b_i-|a_i-j|\}=\max\{f_{i-1,k}-|a_i-j|\}+b_i$

Nếu đã xác định giá trị của $i$ và $j$, thì giá trị $|a_i-j|$ cũng là xác định, nên ta cũng có thể đưa phần này ra ngoài.

Cuối cùng, biểu thức trở thành:

$$
f_{i,j}=\max\{f_{i-1,k}-|a_i-j|\}+b_i=\max\{f_{i-1,k}\}-|a_i-j|+b_i
$$

Tiếp theo ta xét tối ưu bằng hàng đợi đơn điệu. Vì $\max$ trong biểu thức cuối cùng chỉ phụ thuộc vào giá trị lớn nhất của một đoạn liên tiếp trong trạng thái trước đó, nên khi tính giá trị trạng thái cho một $i$ mới, ta chỉ cần dựng $f_{i-1}$ thành một hàng đợi đơn điệu và duy trì nó để có thể tính được giá trị $\max\{f_{i-1,k}\}$ trong độ phức tạp thời gian khấu hao $O(1)$, từ đó tính ra giá trị $f_{i,j}$ theo công thức.

Tổng độ phức tạp thời gian là $O(nm)$.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/dp/code/opt/monotonic-queue-stack/monotonic-queue-stack_1.cpp"
    ```

-   [「Luogu P1886」Cửa sổ trượt](https://loj.ac/problem/10175)
-   [「NOI2005」Điệu Waltz tráng lệ](https://www.luogu.com.cn/problem/P2254)
-   [「SCOI2010」Giao dịch cổ phiếu](https://loj.ac/problem/10183)
