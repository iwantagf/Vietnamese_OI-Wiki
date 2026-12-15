author: Ir1d, 0xis-cn

## Giới thiệu

**Scapegoat Tree** là một loại cây cân bằng theo trọng lượng (weight-balanced tree) dựa vào thao tác tái cấu trúc để duy trì sự cân bằng. Sau các thao tác chèn và xóa, Scapegoat Tree sẽ kiểm tra xem cây có bị mất cân bằng hay không; nếu mất cân bằng, nó sẽ thực hiện tái cấu trúc có mục tiêu để khôi phục sự cân bằng.

Thông thường, Scapegoat Tree không hỗ trợ các thao tác trên đoạn và không thể fully persistent; tuy nhiên, nó có ưu điểm là cài đặt đơn giản và hằng số nhỏ.

## Cấu trúc cơ bản và các thao tác

Các thao tác cốt lõi của Scapegoat Tree là tái cấu trúc, chèn và xóa.

### Thông tin nút

Scapegoat Tree cần lưu trữ các thông tin sau để phục vụ cho thao tác tự cân bằng của cây:

-   Thông tin cấu trúc cây:
    -   `id`: số lượng nút đã sử dụng;
    -   `rt`: nút gốc;
    -   `lc[x]`, `rc[x]`: con trái, con phải;
    -   `tot[x]`: kích thước cây con gốc $x$ (mỗi nút được tính là $1$)[^tot-cnt];
    -   `tot_active`: số lượng nút chưa bị xóa (tức `cnt[x] != 0`) trong toàn bộ cây.

Khi sử dụng Scapegoat Tree để cài đặt cây cân bằng, cần lưu trữ thêm các thông tin sau:

-   Thông tin nút của cây cân bằng:
    -   `val[x]`: giá trị lưu tại nút;
    -   `cnt[x]`: số lần xuất hiện của giá trị lưu tại nút (có thể bằng $0$);
    -   `sz[x]`: tổng số lượng các giá trị được lưu trong cây con gốc $x$.

Để duy trì thông tin nút, ta có thể cài đặt thao tác `push_up`:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:push-up"
    ```

Cần chú ý sự khác nhau trong cách cập nhật `tot[x]` và `sz[x]`.

### Thao tác tái cấu trúc

Khi cây bị mất cân bằng, cần tái cấu trúc một cây con nào đó để làm cho nó cân bằng nhất có thể. Quá trình tái cấu trúc gồm hai bước:

-   Thực hiện duyệt trung tự (in-order traversal) trên cây con cần tái cấu trúc, lưu tất cả các nút chưa bị xóa vào một dãy;
-   Xây dựng cây nhị phân theo kiểu chia đôi, tức là lấy điểm chính giữa làm gốc, đệ quy xây dựng cây con ở hai phía trái và phải, đồng thời cập nhật thông tin nút.

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:rebuild"
    ```

Khi dựng cây cần chú ý duy trì thông tin nút, bao gồm cả thông tin của các nút lá.

Độ phức tạp của một lần tái cấu trúc là $\Theta(|T_x|)$, do đó nếu thực hiện tái cấu trúc ở mỗi lần chèn hoặc xóa thì độ phức tạp sẽ không thể chấp nhận được. Tư tưởng cốt lõi của Scapegoat Tree là chọn thời điểm tái cấu trúc thích hợp, từ đó đạt được độ phức tạp khấu hao $O(\log n)$.

### Thao tác chèn

Thao tác chèn có thể gây ra sự mất cân bằng của cây. Để phán đoán cây có mất cân bằng hay không, ta cần đưa vào tham số $\alpha\in(0.5,1)$, thường được chọn trong khoảng $0.7\sim 0.8$.

Nếu độ sâu của nút mới được chèn vượt quá $\lfloor\log_{1/\alpha}|T|\rfloor$, trong đó $|T|$ là kích thước của cây sau khi cập nhật, thì khi quay lui cần tìm nút xảy ra mất cân bằng và tiến hành tái cấu trúc. Lúc này, ta phán đoán cây con gốc $x$ bị mất cân bằng theo điều kiện sau:

$$
\max\{|T_{\mathrm{left}(x)}|,|T_{\mathrm{right}(x)}|\} > \alpha\cdot |T_x|,
$$

trong đó $\mathrm{left}(x)$ và $\mathrm{right}(x)$ lần lượt là con trái và con phải của $x$, $|T_x|$ là kích thước cây con gốc $x$.

Các bước cụ thể của thao tác chèn như sau:

-   Trước tiên, sử dụng tính chất của cây tìm kiếm nhị phân để đi xuống tìm vị trí của giá trị cần chèn, đồng thời ghi lại độ sâu trong quá trình đi xuống;
-   Nếu đã có nút tại vị trí đó thì sửa trực tiếp thông tin nút, ngược lại thì tạo nút mới;
-   Quay lui từ dưới lên gốc để cập nhật thông tin nút; nếu nút mới tạo quá sâu, còn cần ghi lại nút đầu tiên (hoặc bất kỳ) có cây con bị mất cân bằng trong quá trình quay lui;
-   Nếu tồn tại nút mất cân bằng, tái cấu trúc cây con của nút mất cân bằng đó.

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:insert"
    ```

Chú ý rằng một lần chèn tối đa chỉ gây ra một lần tái cấu trúc. Nếu không có nút mới được thêm vào, hoặc nút mới thêm không quá sâu, hoặc trong quá trình quay lui lần này đã thực hiện tái cấu trúc rồi, thì không cần tiếp tục kiểm tra mất cân bằng nữa. Việc tái cấu trúc dư thừa có thể dẫn đến suy giảm hiệu năng[^insert-complexity]. Nút mất cân bằng đầu tiên gặp phải trong quá trình quay lui chính là cái gọi là "con dê gánh tội" (scapegoat).

### Thao tác xóa

Việc xử lý thao tác xóa lại rất đơn giản. Chiến lược xóa của Scapegoat Tree là "xóa lười" (lazy deletion), tức là khi nút trở nên rỗng, ta không gỡ bỏ nút đó ngay mà để lại xử lý sau.

Tất nhiên, nếu trong cây có quá nhiều nút rỗng, hiệu quả truy cập cây sẽ giảm đi đáng kể. Do đó, Scapegoat Tree duy trì hai bộ đếm: số lượng nút chưa bị xóa trong toàn bộ cây và số lượng nút thực tế đang được sử dụng trong toàn bộ cây. Đối với ngưỡng được chọn[^threshold] $\alpha\in(0,1)$, khi tỉ số giữa đại lượng thứ nhất và đại lượng thứ hai giảm xuống dưới $\alpha$, ta sẽ thực hiện tái cấu trúc toàn bộ cây một lần, và loại bỏ tất cả các nút rỗng trong quá trình tái cấu trúc.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:remove"
    ```

### Độ phức tạp thời gian

Trong Scapegoat Tree có kích thước $n$, độ phức tạp thời gian cho một lần truy cập nút là $O(\log n)$; độ phức tạp thời gian cho $\Theta(n)$ lần thao tác chèn và xóa cũng có độ phức tạp khấu hao là $O(\log n)$ mỗi lần.

Mục này chỉ trình bày lập luận ngắn gọn về độ phức tạp thời gian của Scapegoat Tree; chứng minh chi tiết xin tham khảo bài báo gốc.

??? note "Chứng minh độ phức tạp thời gian của Scapegoat Tree"
    Do áp dụng chiến lược xóa lười, một Scapegoat Tree có số lượng nút chưa bị xóa là $n$ có thể chiếm dụng tới $\alpha^{-1}n$ nút. Vì chỉ sai khác một hằng số nhân, trong phần trình bày này ta không phân biệt số lượng nút chưa bị xóa và số lượng nút chiếm dụng của Scapegoat Tree, mà gọi chung là "kích thước của cây".
    
    1.  **Thao tác truy cập**: Độ phức tạp của thao tác truy cập được đảm bảo vì chiều cao của Scapegoat Tree kích thước $n$ luôn là $O(\log n)$.
    
        Trước hết, phân biệt hai khái niệm:
    
        -   $\alpha$-cân bằng theo trọng lượng: Tại mọi nút, kích thước cây con của con trái và con phải đều không vượt quá $\alpha$ lần kích thước cây con tại nút đó;
        -   $\alpha$-cân bằng theo chiều cao: Chiều cao của cây không vượt quá $\lfloor\log_{1/\alpha}|T|\rfloor$, trong đó $|T|$ là kích thước của cây.
    
        $\alpha$-cân bằng theo trọng lượng suy ra được $\alpha$-cân bằng theo chiều cao, vì mỗi khi độ sâu tăng thêm một, kích thước cây con giảm xuống không quá $\alpha$ lần kích thước ban đầu; điều ngược lại chưa chắc đúng. Nói một cách chặt chẽ hơn, sau khi kết thúc mỗi thao tác, Scapegoat Tree luôn là $\alpha$-cân bằng theo chiều cao[^hei-bal], điều này đảm bảo độ phức tạp của thao tác truy cập.
    
        Chỉ có thao tác chèn mới làm thay đổi cấu trúc cây, nên ta chỉ cần chỉ ra rằng sau mỗi thao tác chèn, Scapegoat Tree vẫn là $\alpha$-cân bằng theo chiều cao. Nếu nút mới chèn quá sâu, khiến toàn bộ cây không còn $\alpha$-cân bằng theo chiều cao nữa, thì khi quay lui từ nút đó lên gốc, ít nhất sẽ gặp một nút, tức "con dê gánh tội", mà cây con của nó không còn $\alpha$-cân bằng theo trọng lượng. Sau khi tái cấu trúc nó, chiều cao của cây con sẽ giảm ít nhất một, do đó nút mới chèn sẽ không còn quá sâu nữa.
    2.  **Thao tác chèn**: Độ phức tạp của thao tác chèn là khấu hao $O(\log n)$.
    
        Giả sử sau một thao tác chèn nào đó, tại nút $x$ xảy ra một lần tái cấu trúc cây con với chi phí thời gian là $\Theta(|T_x|)$. Bởi vì khi nút $x$ vừa được chèn vào, hoặc ngay sau khi nó vừa trải qua lần tái cấu trúc trước đó (của chính nó hoặc của nút tổ tiên), hai cây con trái và phải của nó chênh lệch nhau tối đa một nút. Trong khi đó, trước lần tái cấu trúc này, tại nút $x$ chắc chắn thỏa mãn
    
        $$
        \max\{|T_{\mathrm{left}(x)}|,|T_{\mathrm{right}(x)}|\} > \alpha\cdot |T_x|.
        $$
    
        Điều kiện này đảm bảo hiệu kích thước giữa hai cây con trái và phải ít nhất là $(2\alpha-1)|T_x|$. Vì vậy, giữa hai lần tái cấu trúc này, đã có $\Omega(|T_x|)$ nút được chèn vào trong cây con $T_x$.
    
        Sử dụng phân tích khấu hao có thể thấy[^alternative-analysis], nếu mỗi lần chèn nút, ta đều tăng thêm $\Theta(1)$ thế năng tại mỗi nút trên đường đi từ gốc đến nút đó (trước khi có thể xảy ra tái cấu trúc), thì trước khi cây con tại nút $x$ được tái cấu trúc, tại nút $x$ chắc chắn đã tích lũy được $\Omega(|T_x|)$ thế năng, đủ để chi trả cho chi phí $\Theta(|T_x|)$ của việc tái cấu trúc cây con tại $x$. Vì độ sâu của cây đều là $O(\log n)$, nên lượng thế năng tăng thêm trong một lần chèn là $O(\log n)$; điều này cho thấy tổng thế năng tăng thêm trong $\Theta(n)$ lần chèn là $O(n\log n)$. Từ đó, tổng chi phí tái cấu trúc cây con cũng là $O(n\log n)$, và độ phức tạp thời gian khấu hao của một lần thao tác chèn (bao gồm cả tái cấu trúc) là $O(\log n)$.
    
        Chú ý rằng trong phân tích này không giả định rằng giữa hai lần tái cấu trúc tại nút $x$, bên trong cây con $T_x$ không xảy ra các lần tái cấu trúc khác. Do đó, chỉ cần chỉ tái cấu trúc cây con tại nút thỏa mãn điều kiện mất cân bằng là có thể đảm bảo độ phức tạp đúng đắn.
    3.  **Thao tác xóa**: Độ phức tạp của thao tác xóa cũng là khấu hao $O(\log n)$.
    
        Việc tái cấu trúc do xóa gây ra sẽ làm cho toàn bộ cây không còn nút rỗng nào. Mà trước khi một lần xóa gây ra tái cấu trúc, trong toàn bộ cây đã có $\Theta(n)$ nút rỗng, điều này có nghĩa là ít nhất đã thực hiện $\Theta(n)$ lần thao tác xóa. Vì độ phức tạp tìm vị trí của mỗi lần xóa là $O(\log n)$, và độ phức tạp của một lần tái cấu trúc là $\Theta(n)$, nên chi phí thời gian thực tế của $\Theta(n)$ lần thao tác xóa này là
    
        $$
        \Theta(n)O(\log n)+\Theta(n).
        $$
    
        Do đó, độ phức tạp khấu hao của một lần xóa là $O(\log n)$.

## Các thao tác trên cây cân bằng

Mục này giới thiệu phương pháp dùng Scapegoat Tree để duy trì đa tập hợp (multiset).

Ngoài các thao tác đã giới thiệu ở mục trước, các thao tác còn lại đều là các thao tác thường gặp của cây cân bằng. Tuy nhiên, vì trong Scapegoat Tree có thể tồn tại các nút rỗng, các thao tác này cũng cần được điều chỉnh tương ứng.

### Truy vấn thứ hạng

Sử dụng tính chất của cây tìm kiếm nhị phân để tìm xuống vị trí của nút, trong quá trình đó ghi lại số lượng giá trị được lưu ở phía bên trái đường đi là được.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:find-rank"
    ```

### Truy vấn giá trị theo thứ hạng

Sử dụng thông tin số lượng giá trị lưu trong cây con được ghi lại tại các nút để tìm xuống là được. Chú ý có thể tồn tại các nút có bộ đếm bằng không.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:find-kth"
    ```

### Truy vấn phần tử liền trước, liền sau

Kết hợp hai chức năng trên là được.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:pred-succ"
    ```

Nếu muốn cài đặt trực tiếp, cần chú ý xử lý các nút có bộ đếm bằng không.

### Cài đặt tham khảo

Cuối mục này, xin đưa ra cài đặt tham khảo cho bài tập mẫu [Cây cân bằng phổ thông](https://loj.ac/p/104).

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/sgt/sgt.cpp:full-text"
    ```

## Tài liệu tham khảo

-   Galperin, Igal, and Ronald L. Rivest. "Scapegoat trees." Proceedings of the fourth annual ACM-SIAM Symposium on Discrete algorithms. 1993.
-   [Scapegoat Tree - Wikipedia](https://en.wikipedia.org/wiki/Scapegoat_tree)
-   [替罪羊树 - riteme 的博客](https://riteme.site/blog/2016-4-6/scapegoat.html)

[^tot-cnt]: Cũng có thể chỉ thống kê số lượng nút chưa bị xóa, khi đó không cần thống kê `tot_active` nữa mà cần thống kê tổng số nút chiếm dụng `tot_max`, điều chỉnh mã nguồn tương ứng là được.

[^insert-complexity]: Theo phân tích độ phức tạp ở phần sau có thể thấy, những tổn thất hiệu năng này chỉ đồng nghĩa với hệ số hằng số lớn hơn, còn độ phức tạp vẫn chính xác. Do việc kiểm tra độ sâu của cây có thể liên quan đến nhiều phép toán logarit số thực dấu phẩy động, mã nguồn không kiểm tra độ sâu mà chỉ kiểm tra mất cân bằng có thể chạy nhanh hơn trên một số bộ dữ liệu.

[^threshold]: Không nhất thiết phải giống với tham số được chọn trong thao tác chèn ở trên. Mặc dù bài báo gốc có đặt giả định như vậy, nhưng việc chọn các tham số khác nhau chỉ dẫn đến sự thay đổi của hạng tử hằng số trong độ phức tạp của một thao tác, còn độ phức tạp tổng thể vẫn chính xác.

[^hei-bal]: Theo định nghĩa trong bài báo gốc, $n$ chỉ số lượng nút chưa bị xóa, do đó chỉ có thể đảm bảo chiều cao cây không vượt quá $\lfloor\log_{1/\alpha}n\rfloor+1$, điều này gọi là $\alpha$-cân bằng theo chiều cao yếu. Ở đây không đi sâu vào sự khác biệt của hạng tử hằng số này.

[^alternative-analysis]: Một số bài viết phân tích đơn giản rằng $\Omega(|T_x|)$ lần chèn tương ứng với một lần tái cấu trúc, do đó độ phức tạp khấu hao là $\dfrac{\Omega(|T_x|)O(\log n)+\Theta(|T_x|)}{\Omega(|T_x|)} = O(\log n)$. Cách suy nghĩ như vậy có thể hỗ trợ hiểu tại sao độ phức tạp khấu hao lại đúng, nhưng không chặt chẽ. Lý do là vì một lần chèn có thể tương ứng với việc tái cấu trúc của nhiều nút tổ tiên, do đó khi nút $x$ xảy ra tái cấu trúc, số lượng nút bên trong cây con không gây ra tái cấu trúc chưa hiển nhiên là $\Omega(|T_x|)$.
