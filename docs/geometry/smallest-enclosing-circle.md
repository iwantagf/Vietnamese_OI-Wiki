author: Ir1d, Catreap, TianyiQ, Tiphereth-A, Enter-tainer, Henry-ZHR, HeRaNO, iamtwz, ksyx, ouuan, sshwy, Xeonacid, GWBailang553

## Giới thiệu

Cho $n~(n\ge 1)$ điểm $P_1,P_2,\cdots,P_n$ trên mặt phẳng, hãy tìm một đường tròn có bán kính nhỏ nhất sao cho không có điểm nào nằm ngoài đường tròn đó. Đường tròn này được gọi là **đường tròn bao nhỏ nhất** (Minimum Enclosing Circle, MEC) của các điểm đó.

Trong bài viết này, chúng ta cho phép đường tròn có bán kính bằng $0$, tức là khi tất cả các điểm trùng nhau tại một điểm $P$, ta coi đường tròn bao nhỏ nhất của $n$ điểm này là đường tròn có tâm $P$ và bán kính $0$.

Không khó để nhận thấy đường tròn bao nhỏ nhất là duy nhất.

??? note "Chứng minh"
    Giả sử tồn tại hai đường tròn bao nhỏ nhất khác nhau có tâm lần lượt là $O_1,O_2$ và cùng có bán kính $r$. Gọi $M$ là trung điểm của $O_1O_2$, khi đó với mọi điểm $P$ ta đều có
    
    $$
    \begin{aligned}
        |P-M|^2&=\frac{|P-O_1|^2+|P-O_2|^2}{2}-\frac{|O_1-O_2|^2}{4}\\
        &\le r^2-\frac{|O_1-O_2|^2}{4}<r^2.
    \end{aligned}
    $$
    
    Do đó, ta có thể dựng một đường tròn bao có tâm $M$ với bán kính nhỏ hơn, dẫn đến mâu thuẫn.
    
    ![](./images/smallest-enclosing-circle3.svg)

## Quy trình

Cách làm phổ biến để giải bài toán đường tròn bao nhỏ nhất là thuật toán Welzl[^welzl] dựa trên [phương pháp gia tăng ngẫu nhiên](random-incremental.md). Thao tác cốt lõi của thuật toán này là: trước tiên xáo trộn ngẫu nhiên các điểm, sau đó duy trì đường tròn bao nhỏ nhất của một tập điểm và lần lượt thêm các điểm mới vào tập điểm đó. Mặc dù thuật toán chứa ba vòng lặp lồng nhau, độ phức tạp thời gian kỳ vọng của nó chỉ là $O(n)$.

### Thêm một điểm

Trước tiên ta xét xem điều gì xảy ra khi thêm một điểm mới vào tập điểm đang được duy trì. Giả sử đường tròn hiện tại $C$ là đường tròn bao nhỏ nhất của tập điểm đã xử lý, bây giờ thêm điểm $P$.

-   Nếu $P$ nằm bên trong hoặc trên chu vi của $C$, thì $C$ vẫn là đường tròn bao nhỏ nhất.
-   Nếu $P$ nằm ngoài $C$, khi đó $P$ chắc chắn nằm trên chu vi của đường tròn bao nhỏ nhất mới, do đó có thể chuyển bài toán về bài toán con: biết $P$ nằm trên chu vi, tìm đường tròn bao nhỏ nhất.

??? tip "Tại sao điểm mới nằm ngoài đường tròn chắc chắn phải nằm trên chu vi của đường tròn mới"
    Gọi tâm của đường tròn cũ và đường tròn mới lần lượt là $O_0,O_1$, bán kính lần lượt là $r_0,r_1$, khi đó $r_0\le r_1$. Giả sử $P$ nằm hoàn toàn bên trong đường tròn mới. Với $0<t<1$, xét đường tròn $(O_t,r_t)$ thỏa mãn
    
    $$
    O_t=(1-t)O_1+tO_0,\qquad r_t^2=(1-t)r_1^2+tr_0^2-t(1-t)|O_1-O_0|^2<r_1^2,
    $$
    
    lúc này chọn $t$ đủ nhỏ sao cho $P$ vẫn nằm trong đường tròn $(O_t,r_t)$. Với mọi điểm $Q$, ta có
    
    $$
    |Q-O_t|^2-r_t^2=(1-t)(|Q-O_1|^2-r_1^2)+t(|Q-O_0|^2-r_0^2).
    $$
    
    Vì vậy, các điểm trong tập điểm cũ vẫn được bao phủ bởi đường tròn $(O_t,r_t)$, và các điểm ban đầu đồng thời được cố định trên chu vi của cả đường tròn $(O_0,r_0)$ và đường tròn $(O_1,r_1)$ thì vẫn nằm trên chu vi của đường tròn $(O_t,r_t)$. Vì $P$ nằm trong đường tròn $(O_t,r_t)$, nên đường tròn $(O_t,r_t)$ là một đường tròn bao hợp lệ, nhưng ta lại có $r_t<r_1$, mâu thuẫn với tính tối ưu của đường tròn mới.
    
    ![](./images/smallest-enclosing-circle4.svg)

Kết luận trên cũng áp dụng cho trường hợp thêm điểm mới khi đã cố định một hoặc hai điểm trên chu vi.

### Ba vòng lặp

Tiếp theo ta xét phần chính của thuật toán Welzl. Ta xáo trộn ngẫu nhiên các điểm đầu vào với xác suất đều, vẫn ký hiệu là $P_1,P_2,\cdots,P_n$, và đặt $S_i=\{P_1,\cdots,P_i\}$, $S_0=\varnothing$. Duy trì đường tròn hiện tại $C$, ban đầu có tâm là $P_1$, bán kính là $0$, và không có điểm cố định nào trên chu vi.

1.  (Vòng lặp thứ nhất) Không cố định điểm nào trên chu vi: lần lượt duyệt $i=2,\cdots,n$. Nếu $P_i$ đã nằm trong $C$ thì tiếp tục; ngược lại cố định $P_i$ trên chu vi và tìm lại đường tròn nhỏ nhất bao phủ $S_{i-1}$.
2.  (Vòng lặp thứ hai) Cố định một điểm $P_i$ trên chu vi: trước tiên đặt $C$ là đường tròn có đường kính $P_iP_1$, sau đó lần lượt duyệt $j=2,\cdots,i-1$. Nếu $P_j$ đã nằm trong $C$ thì tiếp tục; ngược lại cố định thêm $P_j$ trên chu vi và tìm lại đường tròn nhỏ nhất bao phủ $S_{j-1}$.
3.  (Vòng lặp thứ ba) Cố định hai điểm $P_i,P_j$ trên chu vi: trước tiên đặt $C$ là đường tròn có đường kính $P_iP_j$, sau đó lần lượt duyệt $k=1,\cdots,j-1$. Nếu $P_k$ đã nằm trong $C$ thì tiếp tục; ngược lại cập nhật $C$ thành đường tròn ngoại tiếp của $\triangle P_iP_jP_k$.

Ở đây, "nằm trong đường tròn" đều bao gồm cả trên chu vi, và đường tròn hiện tại ở mỗi bước đều là **đường tròn nhỏ nhất** thỏa mãn ràng buộc tương ứng. Khi kết thúc vòng lặp thứ ba, đường tròn đã bao phủ $S_{j-1}$ và có $P_j$ trên chu vi, vừa khớp cho ra đáp án cần thiết cho vòng lặp thứ hai; khi kết thúc vòng lặp thứ hai, tương tự thu được đáp án cho vòng lặp thứ nhất. Tính khả thi của vòng lặp bên trong được đảm bảo bởi vòng lặp bên ngoài, hơn nữa không khó để thấy rằng khi vòng lặp thứ ba cập nhật, ba điểm $P_iP_jP_k$ không thẳng hàng, do đó thuật toán là đúng đắn.

??? tip "Khi vòng lặp thứ ba cập nhật đường tròn nhỏ nhất, tại sao ba điểm không thẳng hàng"
    Vì $P_j$ từng nằm ngoài đường tròn đi qua $P_i$, nên $P_i\ne P_j$. Nếu $P_i,P_j,P_k$ thẳng hàng và $P_k$ nằm ngoài đường tròn hiện tại $C$, thì $P_k$ bắt buộc phải nằm ngoài đoạn thẳng $P_iP_j$. Tiếp theo xét hai trường hợp:
    
    -   Nếu $P_j$ nằm giữa $P_i$ và $P_k$, thì khi vòng lặp thứ hai duyệt đến $P_j$, đường tròn nhỏ nhất hiện tại đi qua $P_i$ và bao phủ $P_k$ trong $S_{j-1}$, do đó cũng bao phủ $P_j$ trên đoạn thẳng $P_iP_k$. Điều này mâu thuẫn với việc $P_j$ kích hoạt vòng lặp thứ ba.
    -   Nếu $P_i$ nằm giữa $P_j$ và $P_k$, thì khi vòng lặp thứ nhất duyệt đến $P_i$, đường tròn nhỏ nhất hiện tại bao phủ $P_j,P_k$ trong $S_{i-1}$, do đó cũng bao phủ $P_i$ trên đoạn thẳng $P_jP_k$. Điều này mâu thuẫn với việc $P_i$ kích hoạt vòng lặp thứ hai.
    
    ![](./images/smallest-enclosing-circle5.svg)

### Tính đường tròn ngoại tiếp

Các thao tác hình học tính toán trong thuật toán Welzl khá cơ bản, chủ yếu gồm ba loại: kiểm tra vị trí tương đối giữa điểm và đường tròn, đường tròn nhận hai điểm làm đường kính, và đường tròn ngoại tiếp qua ba điểm. Hai thao tác đầu ta xin lược qua, chỉ tập trung vào thao tác thứ ba.

Cho ba điểm không thẳng hàng $A=(x_A,y_A), B=(x_B,y_B), C=(x_C,y_C)$, tâm đường tròn ngoại tiếp của chúng là giao điểm của hai đường trung trực của đoạn thẳng $AB$ và $AC$, có thể tính bằng phương pháp trong [Tìm giao điểm của hai đường thẳng](./2d.md#tìm-giao-điểm-của-hai-đường-thẳng).

Ta cũng có thể lập hệ phương trình để giải trực tiếp. Đặt tâm đường tròn ngoại tiếp $O=(x,y)$, khi đó

$$
\begin{cases}
(x-x_A)^2+(y-y_A)^2=(x-x_B)^2+(y-y_B)^2,\\
(x-x_A)^2+(y-y_A)^2=(x-x_C)^2+(y-y_C)^2,
\end{cases}
$$

đặt

$$
\begin{aligned}
A_1&=2(x_B-x_A),&B_1&=2(y_B-y_A),&C_1&=x_B^2+y_B^2-x_A^2-y_A^2,\\
A_2&=2(x_C-x_A),&B_2&=2(y_C-y_A),&C_2&=x_C^2+y_C^2-x_A^2-y_A^2,
\end{aligned}
$$

thì ta có

$$
x=\frac{C_1B_2-C_2B_1}{A_1B_2-A_2B_1},\quad y=\frac{A_1C_2-A_2C_1}{A_1B_2-A_2B_1}.
$$

Sau khi tìm được tâm đường tròn, lấy $r=|O-A|$ là được. Mẫu số $A_1B_2-A_2B_1$ khác $0$ tương ứng với việc ba điểm không thẳng hàng. Khi ba điểm gần thẳng hàng, sai số dấu phẩy động của phương pháp này có thể bị khuếch đại, cần đặc biệt lưu ý khi sử dụng thực tế.

### Ví dụ minh họa

Cho các điểm $P_1=(-2,0)$, $P_2=(2,0)$, $P_3=(0,1)$, $P_4=(0,3)$. Ký hiệu $C_i$ là đường tròn bao nhỏ nhất sau khi xử lý xong $i$ điểm đầu tiên, hình dưới đây minh họa kết quả của vòng lặp ngoài cùng. Đường nét liền màu xanh dương biểu thị đường tròn hiện tại, đường nét đứt màu xám biểu thị đường tròn trước khi cập nhật, điểm đặc màu cam biểu thị điểm được thêm vào ở lượt này, điểm rỗng màu xám biểu thị điểm chưa được thêm vào.

![](./images/smallest-enclosing-circle1.svg)

Ban đầu bán kính bằng $0$. Sau khi thêm $P_2$, đường tròn bao hiện tại nhận $P_1P_2$ làm đường kính. $P_3$ nằm trong đường tròn nên khi thêm nó vào, đường tròn không thay đổi. $P_4$ nằm ngoài đường tròn nên bắt buộc phải tính lại. Sau khi tính lại xong, tâm đường tròn là $(0,5/6)$, bán kính là $13/6$, các điểm $P_1,P_2,P_4$ nằm trên chu vi, còn $P_3$ nằm bên trong đường tròn.

Dưới đây là chi tiết quá trình tính lại khi $i=4$. Điểm màu cam biểu thị điểm đang được kiểm tra, vòng ngoài màu tím đánh dấu các điểm trên chu vi được cố định ở tầng vòng lặp hiện tại, tập hợp của chúng ký hiệu là $R$. Đường nét liền màu xanh dương và đường nét đứt màu xám lần lượt biểu thị đường tròn hiện tại và đường tròn ở bước trước đó.

![](./images/smallest-enclosing-circle2.svg)

1.  $P_4$ nằm ngoài đường tròn cũ $C_3$, đi vào vòng lặp thứ hai.
2.  Cố định $P_4$, trước tiên lấy đường tròn có đường kính $P_4P_1$. Khi kiểm tra đến $j=2$, phát hiện $P_2$ nằm ngoài đường tròn này, đi vào vòng lặp thứ ba.
3.  Cố định $P_4,P_2$, đặt đường tròn hiện tại là đường tròn có đường kính $P_4P_2$. Khi kiểm tra đến $k=1$, phát hiện $P_1$ vẫn nằm ngoài đường tròn.
4.  Cập nhật thành đường tròn ngoại tiếp của $\triangle P_4P_2P_1$, hoàn thành vòng lặp thứ ba. Sau khi quay lại vòng lặp thứ hai, $P_3$ ứng với $j=3$ đã nằm trong đường tròn nên bỏ qua, thu được $C_4$.

Đường tròn tạm thời trong quá trình tính lại chỉ cần thỏa mãn ràng buộc của bài toán con hiện tại, nên không nhất thiết phải bao phủ toàn bộ các điểm đã xử lý ở tầng trên. Ví dụ, đường tròn trong hình con thứ hai chưa bao phủ $P_2$, đường tròn trong hình con thứ ba chưa bao phủ $P_1$, đó chính là lý do để đi vào tầng tiếp theo hoặc cập nhật đường tròn ngoại tiếp.

### Phân tích độ phức tạp

Xét theo quy trình, cận trên độ phức tạp thời gian trong trường hợp xấu nhất của thuật toán này là $O(n^3)$, nhưng việc xáo trộn ngẫu nhiên làm giảm xác suất đi vào vòng lặp bên trong, giúp độ phức tạp thời gian kỳ vọng giảm xuống còn $O(n)$.

Đường tròn bao nhỏ nhất có thể được xác định bởi tối đa ba điểm: khi chỉ có một điểm phân biệt thì bán kính là $0$, ngược lại, đường tròn bao nhỏ nhất được xác định bởi hai đầu mút của một đường kính hoặc ba điểm không thẳng hàng. Sau khi cố định một điểm trên chu vi, chỉ cần dùng tối đa hai điểm nữa là có thể xác định được nghiệm tối ưu.

??? tip "Sau khi cố định một điểm trên chu vi, tại sao chỉ cần tối đa hai điểm nữa"
    Tịnh tiến điểm cố định về gốc tọa độ. Đặt vector tâm đường tròn là $\vec{u}$, khi đó bán kính của đường tròn này là $|\vec{u}|$. Điều kiện để điểm $x$ được bao phủ tương đương với
    
    $$
    |\vec{x}-\vec{u}|^2\le |\vec{u}|^2\iff 2\vec{u}\cdot \vec{x}\ge |\vec{x}|^2.
    $$
    
    Mỗi điểm khác gốc tọa độ đều áp đặt một ràng buộc nửa mặt phẳng lên tâm đường tròn, các tâm đường tròn khả thi nằm trong [giao nửa mặt phẳng](./half-plane.md) này, còn tâm đường tròn tối ưu là điểm gần gốc tọa độ nhất trong số đó. Trong không gian hai chiều, chỉ cần giữ lại tối đa hai ràng buộc có hiệu lực là có thể giữ nguyên điểm gần nhất này.[^note1] Do đó, ngoài điểm cố định, giữ lại tối đa hai điểm đầu vào nữa là đủ để giữ nguyên nghiệm tối ưu.
    
    Trong hình dưới đây, vùng màu xanh dương $H$ biểu thị tất cả các tâm đường tròn khả thi, điểm màu cam $\vec{u}_*$ là điểm gần gốc tọa độ nhất trong đó. Việc bỏ đi các ràng buộc tương ứng với biên màu xám đều không làm thay đổi tâm đường tròn tối ưu.
    
    ![](./images/smallest-enclosing-circle6.svg)

Vì vậy, một điểm mà khi xóa đi sẽ làm thay đổi đường tròn tối ưu chắc chắn phải thuộc về bất kỳ một bộ điểm xác định nào như vậy. Khi không cố định điểm trên chu vi, số điểm như thế có tối đa ba điểm; khi cố định một điểm trên chu vi, số điểm như thế có tối đa hai điểm.

Bây giờ ta tiến hành phân tích ngược. Trước tiên cố định $P_i$ và tập điểm không có thứ tự $S_j$ ở một bước nào đó của vòng lặp thứ hai. Vì thứ tự ban đầu là ngẫu nhiên, nên $P_j$ tương đương với một điểm được chọn với xác suất đều từ $S_j$. Chỉ khi việc xóa $P_j$ làm thay đổi đường tròn tối ưu có ràng buộc thì việc thêm $P_j$ mới kích hoạt vòng lặp thứ ba, do đó xác suất kích hoạt tối đa là $\min(1,2/j)$. Quá trình quét ở vòng lặp thứ ba mất thời gian $O(j)$, nên thời gian kỳ vọng của toàn bộ vòng lặp thứ hai là

$$
O(1)+\sum_{j=2}^{i-1}\left(O(1)+\frac{2}{j}\cdot O(j)\right)=O(i).
$$

Tương tự, cố định tập điểm không có thứ tự $S_i$ của vòng lặp thứ nhất, số điểm kích hoạt việc tính lại ở vòng lặp thứ hai có tối đa ba điểm, xác suất tối đa là $\min(1,3/i)$. Sau khi cố định điểm đó, thứ tự tương đối của các điểm trước đó vẫn là ngẫu nhiên, do đó thời gian kỳ vọng có điều kiện cho lần tính lại này là $O(i)$. Cộng thêm chi phí cho mỗi lần kiểm tra và chi phí xáo trộn ban đầu, tổng độ phức tạp thời gian kỳ vọng là

$$
O(n)+\sum_{i=2}^{n}\left(O(1)+\min\left(1,\frac{3}{i}\right)\cdot O(i)\right)=O(n).
$$

## Bài tập ví dụ

???+ note "[Luogu P1742 Vòng tròn bao nhỏ nhất](https://www.luogu.com.cn/problem/P1742)"
    Cho $N$ điểm, hãy tìm đường tròn nhỏ nhất chứa tất cả các điểm, in ra bán kính và tọa độ tâm của đường tròn.

Phần cài đặt dưới đây trực tiếp duy trì tâm và bán kính đường tròn, sử dụng `std::shuffle` để xáo trộn thứ tự các điểm. Ba vòng lặp lần lượt tương ứng với các bài toán con có không, một và hai điểm cố định trên chu vi như đã nêu ở trên, `geto` dùng để tìm tâm đường tròn ngoại tiếp của ba điểm.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/geometry/code/smallest-enclosing-circle/smallest-enclosing-circle_1.cpp"
    ```

## Luyện tập

-   [「POI 2011」WYK-Plot](https://www.luogu.com.cn/problem/P3517)
-   [Library Checker - Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle)

## Tài liệu tham khảo và chú thích

-   [Smallest-circle problem - Wikipedia](https://en.wikipedia.org/wiki/Smallest-circle_problem)
-   [Minimum Enclosing Circle - Algorithms for Competitive Programming](https://cp-algorithms.com/geometry/enclosing-circle.html)
-   [Computational Geometry Lecture 4: Smallest enclosing circles and more - University of Florida](https://www.cise.ufl.edu/~sitharam/COURSES/CG/kreveldnbhd.pdf)

[^welzl]: Welzl, E. (1991). Smallest enclosing disks (balls and ellipsoids). In: Maurer, H. (eds) New Results and New Trends in Computer Science. Lecture Notes in Computer Science, vol 555. Springer, Berlin, Heidelberg.

[^note1]: Tham khảo nội dung liên quan đến [Quy hoạch tuyến tính](../math/linear-programming.md).
