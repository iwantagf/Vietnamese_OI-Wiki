author: Ir1d, hsfzLZH1, Tiphereth-A, ksyx, Marcythm, StudyingFather, Xeonacid, ChungZH, Early0v0, chenryang, Enter-tainer, CCXXXI, cjsoft, HeRaNO, konnyakuxzy, NachtgeistW, orzAtalod, wy-luke, amlhdsan, billchenchina, c-forrest, Chrogeek, countercurrent-time, ethan-enhe, GavinZhengOI, H-J-Granger, iamtwz, luoguojie, AKindMouse, AngelKitty, chenzheAya, CJSoft, DawnMagnet, diauweb, ezoixx130, GekkaSaori, Gesrua, Haohu Shen, Henry-ZHR, hjsjhn, hly1204, jaxvanyang, Jebearssica, kenlig, Konano, kxccc, LovelyBuggies, lychees, Makkiy, megakite, Menci, mgt, minghu6, moon-dim, onelittlechildawa, ouuan, P-Y-Y, Peanut-Tang, PotassiumWings, SamZhangQingChuan, shadowice1984, shawlleyw, shuzhouliu, sshwy, SukkaW, Suyun514, weiyong1024, x2e6, Ycrpro, yifan0305, zeningc

## Giới thiệu

Cây phân đoạn (Segment Tree) là một cấu trúc dữ liệu thường dùng trong lập trình thi đấu để duy trì **thông tin đoạn**.

Cây phân đoạn có thể thực hiện các thao tác như cập nhật điểm, truy vấn điểm, cập nhật đoạn, truy vấn đoạn trong độ phức tạp thời gian $O(\log N)$.

## Cấu trúc và thao tác cơ bản

Cây phân đoạn là một cây nhị phân. Mỗi nút của nó lưu trữ thông tin của một đoạn:

-   Nút lá lưu trữ thông tin tại một phần tử đơn lẻ $x$, cũng có thể xem như thông tin trên đoạn $[x,x]$ có độ dài $1$.
-   Các nút lá của cây con có gốc tại một nút không phải lá tạo thành một đoạn liên tiếp $[l,r]$. Khi đó, nút này lưu trữ thông tin trên đoạn $[l,r]$.

Một nút không phải lá luôn có hai nút con, và đoạn tương ứng với nó chính là hợp rời nhau của hai đoạn tương ứng với hai nút con đó. Giả sử một nút không phải lá lưu trữ thông tin trên đoạn $[l,r]~(l < r)$, khi đó hai nút con của nó lần lượt lưu trữ thông tin trên $[l,m]$ và $[m+1,r]$, trong đó $l \le m < r$.

Nút gốc của cây phân đoạn lưu trữ thông tin trên toàn bộ đoạn $[L,R]$. Kích thước của cây phân đoạn được biểu diễn bằng độ dài của đoạn này là $N = R - L + 1$.

### Thông tin đoạn

Cây phân đoạn có thể duy trì thông tin đoạn. Mục này giới thiệu các tính chất thường gặp mà thông tin đoạn cần thỏa mãn cùng phương pháp cài đặt tương ứng.

Tổng quát, **thông tin đoạn** là một hàm $\varphi:\mathcal I\rightarrow M$ lấy đoạn làm biến độc lập, trong đó $\mathcal I$ biểu thị tất cả các đoạn con của $[L,R]$ (bao gồm cả đoạn rỗng), $M$ biểu thị không gian giá trị mà thông tin đoạn có thể nhận — trong bài viết này gọi là **không gian thông tin**. Thông tin đoạn $\varphi$ được lưu trữ trên cây phân đoạn cần thỏa mãn các tính chất sau:

1.  Khi chia một đoạn thành hai đoạn con, thông tin tương ứng cũng có thể thu được bằng cách gộp thông tin của hai đoạn con đó. Nói cách khác, nếu đặt $I$ là hợp rời nhau của $I_1$ và $I_2$, với $I_1$ nằm bên trái $I_2$, thì $\varphi(I)=\varphi(I_1)\circ\varphi(I_2)$, trong đó phép toán $\circ$ biểu thị thao tác **gộp thông tin**.
2.  Khi chia một đoạn thành hợp rời nhau của nhiều đoạn con, kết quả gộp thông tin các đoạn con này không phụ thuộc vào cách chia hay cách nhóm, mà luôn bằng thông tin của đoạn ban đầu. Nói cách khác, phép toán $\circ$ thỏa mãn tính kết hợp.
3.  Đoạn rỗng $\varnothing$ cũng có thông tin được định nghĩa tốt là $e=\varphi(\varnothing)$. Hơn nữa, vì mọi đoạn $I$ đều có thể xem là hợp rời nhau của chính nó với đoạn rỗng $\varnothing$, nên việc gộp bất kỳ thông tin đoạn nào với thông tin của đoạn rỗng đều giữ nguyên giá trị. Tức là $\varphi(I)\circ e = e\circ\varphi(I) = \varphi(I)$. Điều này cho thấy $e$ là phần tử đơn vị của phép toán $\circ$.

Những tính chất này đảm bảo rằng, khi cần truy vấn thông tin tương ứng với đoạn $I$, chỉ cần tìm được một tập hợp các nút sao cho các đoạn tương ứng của chúng tạo thành một phân hoạch của $I$, ta có thể gộp thông tin lưu trữ tại các nút đó để thu được thông tin của đoạn $I$.

Thông tin đoạn có thể gộp được, phép gộp thỏa mãn tính kết hợp và có phần tử đơn vị. Những tính chất này đồng nghĩa với việc không gian thông tin $M$ cùng với phép gộp thông tin $\circ$ tạo thành một [vị nhóm (monoid)](../math/algebra/basic.md#nhóm).[^monoid]

???+ info "Quy ước"
    Khi đưa ra cài đặt tham khảo cho các thao tác trên cây phân đoạn, bài viết này giả sử phần tử của không gian thông tin $M$ được lưu trong cấu trúc `Info`, hàm tạo mặc định của nó trả về phần tử đơn vị, và nó nạp chồng toán tử cộng để thực hiện thao tác gộp thông tin.

???+ example "Ví dụ"
    Có rất nhiều thông tin đoạn thỏa mãn tính chất vị nhóm. Độ dài đoạn, tổng đoạn, tích đoạn, giá trị lớn nhất trên đoạn đều là những ví dụ đơn giản. Các vị nhóm tương ứng của chúng lần lượt là $(\mathbf N,+),~(\mathbf R,+),~(\mathbf R,\times),~(\mathbf R\cup\{-\infty\},\max)$, với phần tử đơn vị tương ứng lần lượt là $0,0,1,-\infty$. Những ví dụ này có thể mở rộng sang các phép toán phổ biến khác thỏa mãn tính chất vị nhóm, chẳng hạn như phép XOR theo bit, nhân ma trận, hợp hàm, v.v.
    
    Ngoài ra còn có những ví dụ phức tạp hơn. Chẳng hạn, tổng đoạn con lớn nhất (khác rỗng) trên đoạn cũng có thể duy trì thông qua vị nhóm. Tất nhiên, nếu chỉ duy trì duy nhất biến tổng đoạn con lớn nhất thì không thể thực hiện thao tác gộp. Với phân hoạch $I = I_1 \cup I_2$, tổng đoạn con lớn nhất của đoạn $I$ có thể đạt được tại một đoạn con của $I_1$, tại một đoạn con của $I_2$, hoặc tại một đoạn con vắt ngang qua cả $I_1$ và $I_2$. Để tính giá trị lớn nhất trong trường hợp cuối cùng, cần lưu trữ riêng tổng đoạn, tổng tiền tố lớn nhất (khác rỗng) của đoạn, và tổng hậu tố lớn nhất (khác rỗng) của đoạn.
    
    === "Tổng đoạn"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-2.cpp:info"
        ```
    
    === "Giá trị lớn nhất trên đoạn (miền giá trị không âm)"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-bisect-recursive.cpp:info"
        ```
    
    === "Hàm bậc nhất"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-recursive.cpp:info"
        ```
    
    === "Tổng đoạn con khác rỗng lớn nhất trên đoạn"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-1.cpp:info"
        ```

Lưu ý rằng phép gộp thông tin đoạn không nhất thiết phải thỏa mãn tính giao hoán. Khi thực hiện thao tác gộp, cần tuân thủ nghiêm ngặt thứ tự của các đoạn con từ trái sang phải.

### Dựng cây đệ quy và cách lưu trữ

Để giảm chiều cao cây tối đa, cần chia đoạn $[l,r]$ của nút hiện tại thành hai phần đều nhau nhất có thể. Vì vậy, thường chọn

$$
m = \left\lfloor\dfrac{l + r}{2}\right\rfloor.
$$

Như vậy, nếu độ dài đoạn của nút hiện tại là $n > 1$, hai nút con $[l,m]$ và $[m+1,r]$ của nó sẽ tương ứng với các đoạn có độ dài lần lượt là $\lceil n/2\rceil$ và $\lfloor n/2\rfloor$. Cây phân đoạn thu được theo cách này có chiều cao là $\lceil\log_2N\rceil$. Điều này đảm bảo cây phân đoạn là cây nhị phân cân bằng, độ phức tạp của thao tác điểm luôn là $O(\log N)$.

![](images/seg-1.svg)

Để lưu trữ thông tin trên một đoạn có độ dài $N$, cần dựng một cây phân đoạn có $N$ nút lá. Là một cây nhị phân đầy đủ (tức mỗi nút có $0$ hoặc $2$ nút con), cây phân đoạn có đúng $2N-1$ nút lưu trữ thông tin. Nói cách khác, độ phức tạp không gian của cây phân đoạn dựng theo cách này là $\Theta(N)$; khi dựng cây đệ quy, mỗi nút được thăm đúng một lần nên độ phức tạp thời gian cũng là $\Theta(N)$.

Mặc dù cấu trúc của cây phân đoạn tương đối cố định, cách lưu trữ nó lại không hề duy nhất.

![](images/seg-2.svg)

Cách phổ biến thứ nhất là lưu trữ dạng heap (như hình trên), tức nhúng cây phân đoạn vào trong một cây nhị phân hoàn hảo. Khi đó, nút gốc có chỉ số là $1$; nếu chỉ số của nút hiện tại là $i$, thì chỉ số của hai nút con trái và phải lần lượt là $2i$ và $2i+1$. Vì chiều cao cây là $\lceil\log_2N\rceil$, cách lưu trữ cây phân đoạn này cần cấp phát mảng có độ dài $2^{\lceil\log_2N\rceil + 1}$. Để tính toán đơn giản, thông thường sẽ cấp phát thẳng mảng có độ dài $4N$[^heap-size]; hoặc làm tròn $N$ lên lũy thừa của $2$ gần nhất là $N'$ rồi cấp phát mảng độ dài $2N'$. Ưu điểm của cách lưu trữ này là không cần lưu thêm chỉ số của nút con, nhược điểm là tồn tại một số nút không dùng đến nên hiệu quả sử dụng bộ nhớ chưa cao.

![](images/seg-3.svg)

Cách phổ biến thứ hai là sử dụng vùng nhớ (memory pool) để cấp phát động chỉ số cho các nút. Vì hình dạng cây phân đoạn cố định, chỉ cần cấp phát chỉ số nút một lần khi dựng cây. Cách này đảm bảo không có nút thừa, chỉ cần cấp phát mảng có độ dài $2N$. Khi đó, chỉ số của nút chính là thứ tự duyệt tiền thứ tự (pre-order traversal) trên cây phân đoạn. Tuy nhiên, do chỉ số nút con (phải) không thể tính chỉ từ chỉ số nút hiện tại[^child-id], người ta thường cấp phát thêm một mảng có tổng độ dài $4N$ để lưu chỉ số hai nút con trái và phải. Nếu đặt không gian cần để lưu một chỉ số là $1$ và không gian cần để lưu một nút là $K$, thì chỉ cần $2NK + 4N \le 4NK$, tức là khi $K \ge 2$, lượng bộ nhớ tiêu thụ của cấp phát động sẽ không tệ hơn lưu trữ dạng heap.

Hai cách lưu trữ và dựng cây phân đoạn này được cài đặt như sau:

???+ example "Cài đặt tham khảo"
    === "Lưu trữ dạng heap"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-recursive.cpp:build"
        ```
    
    === "Cấp phát nút động"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-lazy-recursive.cpp:build"
        ```

???+ tip "Gợi ý"
    1.  Khi tính điểm giữa $m = \lfloor(l+r)/2\rfloor$ của đoạn $[l,r]$, dùng `m = l + (r - l) / 2` thay cho `m = (l + r) / 2` có thể tránh được tràn số nguyên và vấn đề phép chia số âm làm tròn về không.
    2.  Thường có thể viết một hàm `push_up` để gộp thông tin từ các nút con lên nút hiện tại.

Ngoài sự khác biệt ở cách truy cập nút con, việc chọn cách lưu trữ không ảnh hưởng đến việc cài đặt các thao tác trên cây phân đoạn sau khi dựng cây. Tuy nhiên, trong lưu trữ dạng heap, chỉ số nút được quyết định bởi vị trí của nó trong cây nhị phân hoàn hảo nên khả năng mở rộng kém, không thể hỗ trợ các mở rộng như tạo nút động (dynamic segment tree) hay cây phân đoạn bền bỉ (persistent segment tree).

### Cập nhật điểm và truy vấn điểm

Trong các thao tác trên cây phân đoạn, đơn giản nhất là thao tác điểm.

Trước hết xét thao tác truy vấn điểm. Trong cây phân đoạn, các phần tử lưu ở nút lá được sắp xếp theo thứ tự. Do đó, khi đệ quy đến một nút không phải lá, chỉ cần so sánh phần tử cần truy vấn với điểm giữa của đoạn hiện tại là có thể quyết định đi tiếp vào nút con trái hay nút con phải. Khi tìm thấy nút lá, chỉ cần trả về thông tin lưu tại nút lá đó. Vậy là hoàn thành thao tác truy vấn điểm.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-recursive.cpp:point-get"
    ```

Thao tác cập nhật điểm tương tự. Cũng đi từ trên xuống dưới để tìm nút lá cần truy cập, sau đó sửa đổi nút lá đó. Cuối cùng, khi quay lui (backtrack), cần cập nhật tương ứng thông tin của tất cả các nút tổ tiên của nút lá đó. Đó là thao tác cập nhật điểm. Vì mọi cập nhật điểm đều có thể xem như thay thế giá trị tại điểm đó, ở đây chỉ cung cấp cài đặt tham khảo cho việc thay đổi giá trị. Mục [Cập nhật đoạn và nhãn lười](#cập-nhật-đoạn-và-nhãn-lười) thảo luận về các thao tác cập nhật tổng quát hơn.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-recursive.cpp:point-set"
    ```

Vì chiều cao cây là $\Theta(\log N)$, các thao tác điểm của cây phân đoạn đều có độ phức tạp $O(\log N)$.

### Truy vấn đoạn

Tiếp theo, xét thao tác truy vấn đoạn.

![](images/seg-5.svg)

Phần trước đã giải thích rằng chỉ cần tách đoạn cần truy vấn thành hợp rời nhau của các đoạn tương ứng với một số nút trên cây phân đoạn, sau đó lần lượt gộp thông tin tại các nút này lại với nhau. Tất nhiên, số nút tách ra càng ít càng tốt. Điều này đòi hỏi các nút được tách ra phải tương ứng với **đoạn cực đại** nằm trong đoạn truy vấn. Trong hình trên, vùng màu nhạt đánh dấu đoạn thao tác, các nút viền đậm tương ứng với đoạn cực đại. Việc tìm các nút tương ứng với đoạn cực đại này cũng rất dễ dàng: bắt đầu từ nút gốc, tìm kiếm xuống tất cả các nút có đoạn tương ứng giao với đoạn truy vấn; khi gặp một nút nằm hoàn toàn bên trong đoạn truy vấn, ta đã tìm thấy một nút tương ứng với đoạn cực đại, do đó không cần tiếp tục tìm kiếm các nút hậu duệ của nó nữa.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-recursive.cpp:range-get"
    ```

???+ tip "Gợi ý"
    1.  Ngoài cách cài đặt trên, cũng có thể dừng tìm kiếm khi đi xuống đến nút có đoạn không giao với đoạn truy vấn.
    2.  Do kết quả được khởi tạo là phần tử đơn vị trong không gian thông tin $M$, kết quả trả về từ nút con trái có thể ghi đè trực tiếp mà không cần thực hiện gộp thông tin.

Có thể chứng minh rằng tổng số nút được thăm trong quá trình truy vấn đoạn — gồm tất cả các nút đoạn cực đại cùng các nút tổ tiên của chúng — là $O(\log N)$. Vì vậy, độ phức tạp của truy vấn đoạn cũng là $O(\log N)$.

??? note "Chứng minh"
    Khi thực hiện truy vấn đoạn, mọi nút không phải gốc được thăm đều có nút cha chứa đầu mút trái hoặc đầu mút phải của đoạn truy vấn. Nếu không, đoạn tương ứng với nút cha hoặc nằm hoàn toàn trong đoạn truy vấn, hoặc không giao với đoạn truy vấn, cả hai trường hợp đều không được phép đi tiếp xuống nút con (tức nút hiện tại). Hơn nữa, các nút ở cùng một độ sâu có các đoạn tương ứng đôi một rời nhau, nên có tối đa $1$ nút chứa đầu mút trái và tối đa $1$ nút chứa đầu mút phải, trong khi mỗi nút có tối đa $2$ nút con. Do đó, số nút ở cùng một độ sâu được thăm khi truy vấn đoạn tối đa chỉ có $4$ nút. Chiều cao cây phân đoạn là $\Theta(\log N)$, nên số lượng nút được thăm khi truy vấn đoạn cũng là $O(\log N)$.

### Cập nhật đoạn và nhãn lười

Cuối cùng, xét thao tác cập nhật đoạn.

Khác với thao tác truy vấn đoạn, ảnh hưởng của thao tác cập nhật đoạn không chỉ giới hạn ở các nút đoạn cực đại và các nút tổ tiên của chúng, mà còn lan sang các nút hậu duệ của chúng. Đó là vì thao tác cập nhật đoạn sẽ ảnh hưởng đến các đoạn con của những đoạn cực đại này, tức là các nút hậu duệ tương ứng. Nếu cập nhật toàn bộ các nút bị ảnh hưởng, độ phức tạp rõ ràng quá cao và không khả thi. Do đó, khi cài đặt thao tác cập nhật đoạn, người ta sử dụng tư tưởng **nhãn lười** (lazy tag). Cụ thể, mỗi thao tác cập nhật đoạn chỉ thực sự cập nhật các nút đoạn cực đại và các nút tổ tiên của chúng, còn việc cập nhật các nút hậu duệ của nút đoạn cực đại được trì hoãn cho đến khi cần thiết mới thực hiện. Để ghi nhớ các thao tác cập nhật cần thực hiện sau này, cần để lại một nhãn đánh dấu tại nút đoạn cực đại. Nhãn này ghi lại các thao tác cập nhật chưa được thực hiện đối với các nút hậu duệ của nó (không bao gồm chính nó). Đó chính là nhãn lười.

???+ info "Quy ước"
    Bài viết này giả định rằng bản thân nút mang nhãn lười đã hoàn thành việc cập nhật cho chính nó. Đây không phải yêu cầu bắt buộc và có thể thay đổi tùy theo cách cài đặt.

Trong cây phân đoạn hỗ trợ thao tác cập nhật đoạn, việc cài đặt các thao tác khác cũng cần điều chỉnh tương ứng. Khi thực hiện bất kỳ thao tác nào, trước khi truy cập các nút con của một nút, đều phải kiểm tra xem nút hiện tại có tồn tại nhãn lười chưa được xóa hay không. Nếu có, cần đẩy nhãn lười đó xuống (push down) trước rồi mới tiếp tục truy cập nút con hoặc thực hiện các thao tác khác. Khi đẩy nhãn lười xuống, cần thực hiện cập nhật tương ứng lên các nút con của nút đó, đồng thời gắn nhãn lười cho các nút con, và cuối cùng xóa nhãn của nút hiện tại.

???+ example "Ví dụ minh họa"
    Hình dưới đây minh họa cấu trúc cây phân đoạn được dựng từ mảng $[4,1,3,2,5]$.
    
    ![](images/seg-lazy-1.svg)
    
    Tại mỗi nút, $s$ biểu thị tổng các phần tử trên đoạn hiện tại, $t$ là nhãn lười dùng để thực hiện thao tác cộng trên đoạn. Ban đầu, tổng các phần tử trên mọi đoạn đều chính xác và tất cả nhãn lười đều rỗng. Bây giờ, cộng thêm $2$ vào tất cả các phần tử trên đoạn $[2,5]$, kết quả thu được như hình dưới đây.
    
    ![](images/seg-lazy-2.svg)
    
    Trong hình, vùng màu nhạt đánh dấu đoạn thao tác, các nút viền đậm tương ứng với đoạn cực đại. Tại các nút đoạn cực đại này, tổng phần tử $s$ tăng thêm $2$ lần độ dài đoạn, phản ánh chính xác sự thay đổi do thao tác cộng đoạn mang lại; đồng thời nhãn lười tăng thêm $2$, biểu thị các nút hậu duệ của nó chưa được cập nhật. Các nút tổ tiên của nút đoạn cực đại nhận được tổng phần tử đã cập nhật từ các nút con của chúng. Lúc này nếu truy vấn lại tổng các phần tử trên đoạn $[4,4]$, kết quả thu được như hình dưới đây.
    
    ![](images/seg-lazy-3.svg)
    
    Trong quá trình truy cập đoạn $[4,4]$, ta sẽ đi qua đoạn $[4,5]$ trước và nhận thấy nó đang mang nhãn lười $t=2$. Trước khi truy cập các nút con của nó, cần đẩy nhãn lười xuống: thực hiện cộng $2$ trên đoạn cho mỗi nút con của nó, nhãn lười của các nút con cũng tăng thêm $2$ để biểu thị các nút hậu duệ của chúng (dù trong hình không tồn tại) chưa được cập nhật, cuối cùng xóa nhãn tại $[4,5]$. Sau khi đẩy xuống, tiếp tục truy cập nút con đoạn $[4,4]$ thì sẽ đọc được tổng phần tử chính xác là $4$.

Khi thực hiện thao tác cập nhật đoạn hoặc đẩy nhãn lười xuống, nút cần gắn nhãn có thể đã tồn tại sẵn nhãn lười chưa xóa. Lúc này, không thể ghi đè trực tiếp lên nhãn mà phải cập nhật nhãn thành kết quả hợp của hai thao tác. Do phép hợp các thao tác không nhất thiết thỏa mãn tính giao hoán, khi hợp cần chú ý thứ tự: thao tác mới luôn được hợp vào sau nhãn cũ. Khi đẩy nhãn xuống, luôn hợp nhãn của nút cha vào sau nhãn cũ của nút con. Lý do là trước khi truy cập nút con chắc chắn đã đẩy nhãn xuống, nên vào thời điểm nhãn cũ của nút con được gắn lên, nút cha chắc chắn không mang nhãn; nhãn hiện tại của nút cha chỉ có thể đến từ các thao tác diễn ra sau đó.

Để ghi lại chính xác các thao tác cập nhật đoạn, cần hiểu rõ các tính chất mà loại thao tác này phải thỏa mãn. Vẫn đặt thông tin đoạn được ghi trên cây phân đoạn là hàm $\varphi:\mathcal I\rightarrow M$. Hơn nữa, đặt thao tác cập nhật là $\pi:M\rightarrow M$, biến đổi thông tin cũ thành thông tin mới theo một quy tắc nào đó. Khi đó, thao tác cập nhật đoạn $\pi$ cần thỏa mãn các tính chất sau:

1.  Nó được định nghĩa tốt. Tức là kết quả của cập nhật đoạn chỉ phụ thuộc vào thông tin $m\in M$, không phụ thuộc vào đoạn $I\in\mathcal I$ chứa nó. Đối với trường hợp kết quả cập nhật đoạn liên quan đến đặc trưng của đoạn (như độ dài đoạn, đầu mút trái phải, v.v.), có thể xem đặc trưng đoạn đó như một phần của thông tin đoạn.
2.  Thao tác cập nhật phải tương thích với phép gộp thông tin đoạn. Nói cách khác, nếu thông tin của một đoạn có thể thu được bằng cách gộp thông tin các đoạn con, thì kết quả sau khi thực hiện thao tác cập nhật lên đoạn đó cũng phải thu được bằng cách gộp kết quả sau khi thực hiện thao tác cập nhật lên từng đoạn con, tức là với mọi $m_1,m_2\in M$, luôn có $\pi(m_1\circ m_2) = \pi(m_1)\circ\pi(m_2)$.
3.  Đặc biệt, quy định thông tin của đoạn rỗng sau khi cập nhật vẫn là thông tin của đoạn rỗng, tức là $\pi(e)=e$.[^endo]

Điều này cho thấy thao tác cập nhật là một [tự đồng cấu (endomorphism)](../math/algebra/group-theory.md#đồng-cấu-nhóm) trên vị nhóm $M$. Hơn nữa, xét tập hợp $\Pi$ gồm các thao tác cập nhật này, chỉ cần nó đóng đối với phép hợp ánh xạ, thì do phép hợp ánh xạ thỏa mãn tính kết hợp và ánh xạ đồng nhất là phần tử đơn vị, $\Pi$ cũng là một vị nhóm.

???+ info "Quy ước"
    Khi đưa ra cài đặt tham khảo cho các thao tác trên cây phân đoạn, bài viết này giả sử thao tác cập nhật được lưu trong cấu trúc `Transform`, hàm tạo mặc định trả về phép biến đổi đồng nhất, nó nạp chồng toán tử cộng để thực hiện phép hợp thao tác, và nạp chồng toán tử ngoặc tròn để cập nhật thông tin đoạn. Để tiện kiểm tra nhãn lười có rỗng hay không (tức không cập nhật), còn nạp chồng phép ép kiểu tường minh sang kiểu boolean.

???+ example "Ví dụ"
    Số lượng thao tác cập nhật mà cây phân đoạn có thể hỗ trợ rất nhiều; cộng đoạn, nhân đoạn, gán đoạn, biến đổi affine trên đoạn đều là các ví dụ phổ biến. Điểm khó khi cài đặt thường không nằm ở bản thân thao tác, mà ở cách tác động nó lên thông tin đoạn, tức làm sao để nó thỏa mãn ba tính chất vừa nêu. Chẳng hạn, khi duy trì tổng đoạn và cần hỗ trợ cộng đoạn, phần tăng thêm đóng góp vào tổng đoạn bằng giá trị cộng thêm nhân với độ dài đoạn, nhưng độ dài đoạn lại không nằm sẵn trong thông tin đoạn. Lúc này, làm theo tính chất thứ nhất, chỉ cần đưa thêm độ dài đoạn vào thông tin đoạn là được.
    
    === "Thông tin giá trị nhỏ nhất trên đoạn & Thao tác cộng đoạn"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-perm-recursive.cpp:info"
        --8<-- "docs/ds/code/seg/seg-perm-recursive.cpp:transform"
        ```
    
    === "Thông tin tổng đoạn & Thao tác cộng đoạn"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-5.cpp:info"
        --8<-- "docs/ds/code/seg/seg-5.cpp:transform"
        ```
    
    === "Thông tin giá trị lớn nhất trên đoạn & Thao tác gán đoạn"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-bisect-recursive.cpp:info"
        --8<-- "docs/ds/code/seg/seg-bisect-recursive.cpp:transform"
        ```

Sau khi cài đặt xong cấu trúc lưu trữ thao tác cập nhật đoạn, các thao tác cập nhật lười và đẩy nhãn lười xuống có thể cài đặt như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-lazy-recursive.cpp:tag"
    ```

???+ tip "Gợi ý"
    1.  Đừng gắn nhãn lười lên nút rỗng.
    2.  Nếu cài đặt cẩn thận, cũng có thể không gắn nhãn lười lên nút lá.

Độ phức tạp của một lần đẩy nhãn xuống thường là $O(1)$.

Từ đó, thao tác cập nhật đoạn có thể cài đặt như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-lazy-recursive.cpp:range-set"
    ```

Giống như thao tác truy vấn đoạn, thao tác cập nhật đoạn trên cây phân đoạn có nhãn lười cũng có độ phức tạp $O(\log N)$. Các thao tác khác của cây phân đoạn có nhãn lười có cách cài đặt cơ bản giống với trường hợp không có nhãn lười, chỉ cần thêm thao tác đẩy nhãn xuống trước khi truy cập các nút con. Vì mỗi thao tác chỉ đẩy nhãn xuống tối đa $O(\log N)$ lần, nên độ phức tạp thời gian của các thao tác này vẫn là $O(\log N)$, chỉ có hằng số lớn hơn. Nếu không liên quan đến thao tác cập nhật đoạn, thông thường nên chọn cài đặt cây phân đoạn không có nhãn lười để giảm hằng số thuật toán.

### Cài đặt tham khảo

Dưới đây là cài đặt tham khảo đầy đủ cho cây phân đoạn không có nhãn lười và có nhãn lười.

??? example "Cài đặt tham khảo"
    === "Không có nhãn lười"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-recursive.cpp:seg-tree"
        ```
    
    === "Có nhãn lười"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-lazy-recursive.cpp:seg-tree"
        ```

Khi áp dụng thực tế, có thể cần kiểm tra tính hợp lệ của các thao tác cập nhật và truy vấn.

## Các kỹ thuật thường dùng

Mục này giới thiệu một số kỹ thuật thường dùng khi giải quyết các bài toán cụ thể bằng cây phân đoạn. Chúng giúp tối ưu hằng số thuật toán hoặc làm phong phú thêm các chức năng cơ bản.

### Cài đặt không đệ quy

Các cài đặt đệ quy của cây phân đoạn được giới thiệu ở trên đều chỉ có thể truy cập đệ quy từ trên xuống dưới, phải chịu chi phí gọi đệ quy tương ứng. Một phương pháp khác là duy trì cây phân đoạn từ dưới lên trên. Trong các tài liệu thi đấu tại Trung Quốc, cách cài đặt này được lưu truyền rộng rãi nhờ sự giới thiệu của Trương Côn Vĩ (Zhang Kunwei), nên nó còn thường được gọi là **cây phân đoạn zkw (zkw Segment Tree)**.

![](images/seg-4.svg)

Hình trên minh họa cách lưu trữ của cài đặt không đệ quy. Nó vẫn nhúng cây phân đoạn vào trong cây nhị phân hoàn hảo, nhưng đổi thành dựng cây từ dưới lên trên. Trước tiên, lưu tất cả các nút lá ở cùng một tầng có độ sâu $\lceil\log_2N\rceil$, các nút lá dư thừa lưu phần tử đơn vị $e$, có thể xem như thông tin tương ứng với đoạn rỗng. Sau đó, duyệt các nút không phải lá từ dưới lên trên, gộp thông tin các nút con vào nút hiện tại. Vì tất cả nút lá đều xếp trên cùng một tầng, cây phân đoạn được dựng theo cách này có cấu trúc hơi khác so với hai cách trước, nhưng vẫn duy trì được thông tin đoạn như thường. Về mặt không gian, giống như lưu trữ dạng heap, cần mảng có độ dài $2^{\lceil\log_2N\rceil + 1}$.

Ưu điểm lớn nhất của cách lưu trữ này là chỉ số các nút lá liên tiếp nhau, dễ định vị, và chỉ số của nút cha lẫn nút con đều có thể tính trực tiếp. Như hình trên cho thấy, nếu đặt $n=2^{\lceil\log_2N\rceil}$, tức làm tròn $N$ lên lũy thừa của $2$, thì giá trị tại phần tử $x\in[L,R]$ được lưu tại nút có chỉ số $n+x-L$; với nút không phải gốc có chỉ số $i$, chỉ số nút cha là $\lfloor i/2\rfloor$, tổng quát hơn, chỉ số nút tổ tiên bậc $d$ là $\lfloor i/2^d\rfloor$; với nút không phải lá có chỉ số $i$, chỉ số nút con trái và phải lần lượt là $2i$ và $2i+1$.

Dựa vào những đặc điểm này, thao tác dựng cây và các thao tác điểm đều rất dễ cài đặt. Thao tác dựng cây chỉ cần sao chép thông tin tương ứng của từng phần tử vào nút lá tương ứng, rồi duyệt ngược các nút $[1,n-1]$ để gộp thông tin nút con là xong. Truy vấn điểm có thể trả về trực tiếp thông tin lưu tại nút lá tương ứng. Cập nhật điểm tương tự cũng có thể sửa trực tiếp nút lá tương ứng, đồng thời cần cập nhật lại thông tin các nút tổ tiên của nó.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-nonrecursive.cpp:build"
    --8<-- "docs/ds/code/seg/seg-nonrecursive.cpp:point-get"
    --8<-- "docs/ds/code/seg/seg-nonrecursive.cpp:point-set"
    ```

![](images/seg-6.svg)

Thao tác truy vấn đoạn phức tạp hơn một chút, cần tìm tất cả các nút đoạn cực đại của đoạn $[l,r]$ trên cây phân đoạn. Hãy tạm bỏ qua đầu mút phải của đoạn truy vấn, xét trước đoạn cực đại chứa đầu mút trái $l$. Mọi nút đoạn chứa nó chính là nút lá tương ứng với $l$ và các nút tổ tiên của nó. Do đó, xuất phát từ nút lá tương ứng với $l$ rồi nhảy lên liên tục cho đến khi nút hiện tại là nút con phải của nút cha: lúc này nút cha còn chứa các phần tử bên trái nút hiện tại, mà chúng không thuộc phần chưa được thống kê, nên đoạn tương ứng với nút hiện tại chính là đoạn cực đại chứa $l$. Sau khi tích lũy thông tin của nó, dịch sang phải một nút trên cùng tầng rồi nhảy lên nút cha, ta thu được nút chứa phần tử trái nhất chưa được thống kê, và lặp lại thao tác trên. Xử lý với đầu mút phải là đối xứng. Khi cài đặt thực tế cần tiến hành đồng thời từ cả hai phía cho đến khi hai bên gặp nhau, lúc đó đoạn truy vấn vừa khít được thống kê xong. Lưu ý rằng khi tích lũy thông tin cần thống kê riêng bên trái và bên phải, cuối cùng mới gộp kết quả hai bên lại để đảm bảo đúng thứ tự gộp thông tin.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-nonrecursive.cpp:range-get"
    ```

???+ tip "Gợi ý"
    Đối với truy vấn đoạn, các cài đặt khác nhau có đôi chút khác biệt nhỏ. Ở đây cài đặt truy vấn đoạn đóng $[l,r]$, [AtCoder Library](https://github.com/atcoder/ac-library/blob/master/atcoder/segtree.hpp#L52-L65) cài đặt truy vấn $[l,r)$, còn tài liệu gốc của Trương Côn Vĩ cài đặt truy vấn $(l,r)$. Cả ba không có sự khác biệt về bản chất, chỉ khác nhau ở cách xử lý biên.

Cuối cùng, xét thao tác cập nhật đoạn, mấu chốt nằm ở việc xử lý nhãn lười. Việc duyệt nút vẫn có thể tiến hành từ dưới lên trên, nhưng việc đẩy nhãn xuống bắt buộc phải thực hiện từ trên xuống dưới, nếu không sẽ không thể xóa hết toàn bộ nhãn trên đường đi từ gốc đến lá. Do đó, chỉ cần tìm ra tất cả các nút tổ tiên của các nút đoạn cực đại, rồi đẩy nhãn xuống lần lượt từ trên xuống dưới. Để làm điều này, nhận thấy nút cha của nút đoạn cực đại chắc chắn chứa một trong hai đầu mút trái hoặc phải, và mọi nút chứa một đầu mút đều nằm trên đường đi từ gốc đến nút lá tương ứng với đầu mút đó. Tuy nhiên, không phải mọi nút trên đường đi này đều là tổ tiên của nút đoạn cực đại: đoạn từ nút đoạn cực đại chứa đầu mút đó đi xuống tới nút lá thì không phải, khi xử lý cần bỏ qua. Vì vậy, chỉ cần đi dọc theo hai đường đi đến hai nút lá tương ứng với đầu mút trái và phải, đẩy nhãn một lượt từ gốc xuống lá và bỏ qua đoạn đó. Sau khi cập nhật xong, đi dọc theo đúng hai đường đi đó từ dưới lên trên để cập nhật lại thông tin các nút tổ tiên.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-lazy-nonrecursive.cpp:range-set"
    ```

???+ tip "Gợi ý"
    1.  Ở đây vẫn cài đặt cập nhật đoạn đóng $[l,r]$, phiên bản nửa đóng nửa mở $[l,r)$ có thể tham khảo [AtCoder Library](https://github.com/atcoder/ac-library/blob/master/atcoder/lazysegtree.hpp#L110-L138). Cả hai phiên bản đều áp dụng phép toán bit và có ý tưởng cốt lõi giống nhau: đoạn nút cần bỏ qua có đầu mút trái (phải) của đoạn tương ứng trùng khít với đầu mút trái (phải) của đoạn cần cập nhật.
    2.  Đoạn nút này, khi đẩy xuống có bỏ qua hay không chỉ ảnh hưởng đến hiệu năng, nhưng khi quay lui lên thì bắt buộc phải bỏ qua: gọi `push_up` lên nút vừa được gắn nhãn lười sẽ lấy thông tin chưa được cập nhật của các nút con ghi đè lên nó.

Trong cài đặt không đệ quy có nhãn lười, các thao tác còn lại cũng chỉ cần thêm bước đẩy nhãn từ gốc xuống lá trước khi truy cập tương tự như vậy.

Cài đặt tham khảo đầy đủ cho cây phân đoạn không đệ quy như sau, cũng được chia thành hai phiên bản không có nhãn lười và có nhãn lười:

??? example "Cài đặt tham khảo"
    === "Không có nhãn lười"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-nonrecursive.cpp:seg-tree"
        ```
    
    === "Có nhãn lười"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-lazy-nonrecursive.cpp:seg-tree"
        ```

Ngoài việc độ phức tạp truy vấn điểm của cây phân đoạn không nhãn lười giảm xuống còn $O(1)$, độ phức tạp các thao tác còn lại giống với phiên bản cài đặt đệ quy, chỉ có hằng số nhỏ hơn.

Tóm lại, cài đặt không đệ quy cũng có thể hỗ trợ đầy đủ các thao tác cơ bản của cây phân đoạn, bao gồm cả cập nhật đoạn và nhãn lười. Nhưng giống như lưu trữ dạng heap, chỉ số nút được quyết định bởi vị trí, đòi hỏi các nút của toàn bộ cây nhị phân hoàn hảo phải tồn tại sẵn từ đầu, do đó không thể tạo nút động và cũng không thuận tiện để làm cây phân đoạn bền bỉ.

### Tạo nút động

Tất cả các cách lưu trữ được giới thiệu ở trên đều cần cấp phát một lần lượng bộ nhớ kích thước $\Theta(N)$ khi dựng cây. Điều này không khả thi khi độ dài đoạn $N$ quá lớn (ví dụ $\sim 10^9$). Để tiết kiệm bộ nhớ, ta có thể không dựng sẵn toàn bộ cây ngay từ đầu, mà ban đầu chỉ tạo một nút gốc đại diện cho toàn bộ đoạn. Khi cần truy cập một đoạn con nào đó, mới tạo nút con đại diện cho đoạn đó. Do chỉ số nút không cố định, cây phân đoạn tạo nút động chỉ có thể cài đặt bằng phương pháp cấp phát động từ vùng nhớ, cần dùng mảng để lưu chỉ số nút con.

Điều kiện tiên quyết để làm điều này là thông tin tương ứng với các nút chưa được tạo phải được biết trước. Trường hợp đơn giản nhất là thông tin của đoạn tương ứng với nút chưa tạo chính là phần tử đơn vị $e$ trong không gian thông tin $M$ (tức thông tin ứng với đoạn rỗng). Lúc này, khi truy vấn gặp nút rỗng chỉ cần trả về $e$, khi gộp cũng không cần xử lý đặc biệt; chỉ khi thao tác cập nhật cần ghi thông tin mới tạo các nút đi qua dọc đường. Trường hợp tổng quát hơn là thông tin của nút chưa tạo phụ thuộc vào đoạn tương ứng với nó. Với loại bài toán này, khi truy vấn nút rỗng, tạo nút mới cũng như gộp thông tin các nút con, đều cần dựa vào hai đầu mút của đoạn hiện tại để tính ra thông tin tương ứng. Nhưng dù thế nào, cây phân đoạn tạo nút động thường không thể dựng cây từ một dãy ban đầu tùy ý cho trước. Ngoài ra, vì chỉ số nút không còn hàm chứa thông tin đoạn, khi chia đoạn cần dùng lại cách làm của cài đặt đệ quy, truyền đoạn tương ứng của nút hiện tại như một tham số qua từng tầng; đặc biệt lưu ý rằng trước khi đẩy nhãn lười xuống, cũng cần tạo trước các nút con.

![](images/seg-7.svg)

Để tham khảo, dưới đây cung cấp cài đặt cây phân đoạn tạo nút động không có nhãn lười và có nhãn lười. Để đối chiếu với hai trường hợp trên, phiên bản trước giả định thông tin nút chưa tạo chính là phần tử đơn vị $e$, còn phiên bản sau giả định nó phụ thuộc vào đoạn chứa nó.

??? example "Cài đặt tham khảo"
    === "Không có nhãn lười"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-dynamic.cpp:seg-tree"
        ```
    
    === "Có nhãn lười"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-lazy-dynamic.cpp:seg-tree"
        ```

???+ tip "Gợi ý"
    Khi đẩy nhãn xuống cần tạo trước các nút con, điều này làm tăng hệ số hằng của bộ nhớ, hãy cấp phát đủ dung lượng cần thiết.

Vì mỗi lần cập nhật chỉ tạo nút dọc theo tối đa hai đường đi từ gốc đến lá, một thao tác đơn lẻ tạo mới tối đa $O(\log N)$ nút. Do đó, sau $q$ thao tác, tổng số nút là $O(q\log N)$, đây chính là lý do kỹ thuật tạo nút động có thể xử lý được các đoạn lớn. Độ phức tạp thời gian thì giống như trước, mỗi thao tác vẫn là $O(\log N)$. Cận trên $O(q\log N)$ ở đây rất lỏng. Khi sử dụng thực tế, nếu các đoạn thao tác chồng lấn lên nhau nhiều, số nút tạo mới sẽ ít hơn đáng kể; ngược lại, nếu mỗi thao tác đều liên quan đến các đoạn rời nhau, số nút sẽ tiệm cận cận trên này. Khi khởi tạo cây phân đoạn, cần dựa vào cận trên này để cấp phát đủ bộ nhớ.

Tạo nút động chỉ là một cách để xử lý loại bài toán này. Nếu biết trước tất cả các đầu mút liên quan đến các thao tác, có thể [rời rạc hóa](../misc/discrete.md) chúng trước rồi dựng cây phân đoạn thông thường trên đoạn đã rời rạc hóa, hiệu quả tương đương mà cài đặt đơn giản hơn; chỉ khi không thể biết trước các thao tác (chẳng hạn bắt buộc xử lý trực tuyến / online) mới cần cân nhắc dùng tạo nút động.

Ngoài ra, [cây phân đoạn bền bỉ](./persistent-seg.md) cũng được xây dựng trên nền tảng tạo nút động: mỗi lần cập nhật chỉ tạo mới các nút trên một đường đi từ gốc xuống lá, phần còn lại dùng chung với phiên bản cũ, nhờ đó mỗi lần cập nhật chỉ cần thêm $O(\log N)$ bộ nhớ.

### Nhãn vĩnh viễn

Các nhãn lười được giới thiệu ở trên đều cần phải đẩy xuống. Tuy nhiên, mỗi lần đẩy xuống đều cần đọc ghi các nút con nên hằng số không nhỏ; hơn nữa, trong một số trường hợp rất khó để đẩy nhãn xuống. Để tránh việc đẩy nhãn lười xuống, có thể áp dụng phương pháp nhãn vĩnh viễn (permanent lazy tag): nhãn một khi đã gắn lên sẽ nằm mãi tại chỗ đó, không đẩy xuống nữa; khi truy vấn, mới hợp các nhãn đi qua trên đường từ gốc đến nút đó lại để tác động lên thông tin lưu tại nút này.

![](images/seg-8.svg)

Nhất quán với quy ước trước, đặt nhãn tại nút $x$ chỉ có hiệu lực với các nút hậu duệ của nó, còn thông tin lưu tại bản thân $x$ đã tính cả tác dụng của nhãn đó. Nói cách khác, thông tin lưu tại $x$ là thông tin của đoạn tương ứng với $x$ khi không xét các nhãn tại các nút tổ tiên của nó. Lấy cài đặt đệ quy làm ví dụ, các thao tác đoạn trên cây phân đoạn được cài đặt lần lượt như sau:

-   Cập nhật đoạn: đệ quy từ trên xuống dưới. Khi đệ quy đến nút đoạn cực đại, gắn nhãn tại đó và cập nhật thông tin của nó, rồi trả về ngay, không đi xuống nữa. Khi quay lui, dùng thông tin các nút con gộp ra thông tin nút hiện tại, rồi tác động thêm nhãn của nút hiện tại vào.
-   Truy vấn đoạn: đệ quy từ trên xuống dưới. Khi đệ quy đến nút đoạn cực đại, trả về trực tiếp thông tin nó đang lưu. Khi quay lui, gộp kết quả trả về từ các nút con, rồi tác động thêm nhãn của nút hiện tại vào; từng tầng đi lên, nhãn của các nút dọc đường sẽ đều được tác động lên kết quả.

Độ phức tạp thời gian của hai thao tác vẫn là $O(\log N)$, nhưng bỏ qua được toàn bộ việc đẩy nhãn xuống nên hằng số nhỏ hơn. Cài đặt không đệ quy tương tự, chỉ thay đệ quy bằng vòng lặp. Cài đặt tham khảo của chúng như sau:

??? example "Cài đặt tham khảo"
    === "Cài đặt đệ quy"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-perm-recursive.cpp:seg-tree"
        ```
    
    === "Cài đặt không đệ quy"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-perm-nonrecursive.cpp:seg-tree"
        ```

Tuy nhiên, nhãn vĩnh viễn không phải lúc nào cũng khả thi, nó đòi hỏi thêm yêu cầu đối với thao tác cập nhật. Phép hợp các thao tác cập nhật phải thỏa mãn **tính giao hoán**. Phần trước đã giải thích rằng phép hợp các nhãn lười không nhất thiết giao hoán, và sở dĩ việc đẩy xuống đảm bảo được đúng thứ tự là vì trước mỗi lần truy cập nút con đều đẩy nhãn xuống trước, nhờ đó trên đường đi từ gốc đến lá, nhãn càng gần gốc càng tương ứng với thao tác xảy ra muộn hơn. Nhãn vĩnh viễn lại bỏ qua chính tính chất này: nhãn luôn đứng yên tại chỗ, vị trí do đoạn cập nhật quyết định chứ không phụ thuộc vào thứ tự trước sau của các thao tác. Do đó, nhãn trên nút tổ tiên có thể xảy ra sớm hơn, cũng có thể xảy ra muộn hơn nhãn trên nút hậu duệ. Khi truy vấn, việc hợp nhãn theo thứ tự từ gốc đến lá chỉ đảm bảo kết quả đúng khi phép hợp có tính giao hoán.

???+ example "Ví dụ"
    Các thao tác như cộng đoạn, nhân đoạn đều giao hoán nên có thể dùng nhãn vĩnh viễn. Biến đổi affine trên đoạn (tức cho phép đồng thời cả cộng đoạn và nhân đoạn) và gán đoạn[^assign] thì không giao hoán, nên không thể dùng nhãn vĩnh viễn.

Nhãn vĩnh viễn thường được áp dụng trong [cây phân đoạn bền bỉ](./persistent-seg.md) và các loại cây lồng cây (Segment Tree of Segment Trees, v.v.). Trong hai trường hợp này, chi phí đẩy nhãn xuống rất đắt đỏ; nhãn vĩnh viễn dù không bắt buộc thì thường vẫn là lựa chọn phù hợp hơn. Còn trong một số bài toán, nhãn hoàn toàn không thể đẩy xuống được (xem bài tập ví dụ «Hợp diện tích hình chữ nhật» ở phần sau), lúc này nhãn vĩnh viễn là phương pháp duy nhất.

### Tìm kiếm nhị phân trên cây phân đoạn

Một số bài toán cần tìm kiếm nhị phân trên dãy. Ví dụ, cho trước $l$, tìm $r$ lớn nhất sao cho thông tin của đoạn $[l,r]$ thỏa mãn một điều kiện nào đó. Cách làm trực tiếp là tìm kiếm nhị phân $r$, mỗi lần dùng cây phân đoạn truy vấn lại thông tin đoạn, độ phức tạp là $O(\log^2 N)$. Tuy nhiên, bản thân cây phân đoạn đã là một cấu trúc nhị phân, nếu đưa quá trình tìm kiếm nhị phân vào thực hiện trực tiếp trên cây phân đoạn thì có thể đạt được $O(\log N)$.

Vẫn đặt thông tin đoạn được lưu trên cây phân đoạn là $\varphi:\mathcal I\rightarrow M$. Đặt điều kiện là một vị từ $g:M\rightarrow\{\text{True},\text{False}\}$ trên không gian thông tin $M$. Để việc tìm kiếm nhị phân có ý nghĩa, $g$ phải thỏa mãn **tính đơn điệu** (khi gộp sang phải): nếu $g(m)$ là sai, thì với mọi $m'$, $g(m\circ m')$ cũng sai. Nói cách khác, một khi đoạn mở rộng sang phải đến mức điều kiện không còn thỏa mãn nữa thì sẽ không bao giờ thỏa mãn trở lại. Ngoài ra, còn cần $g(e)$ đúng, tức là đoạn rỗng luôn thỏa mãn điều kiện. Khi đó, bài toán trở thành: cho trước $l$, tìm $r$ lớn nhất sao cho $g(\varphi([l,r]))$ đúng; nếu $g(\varphi([l,l]))$ đã sai thì quy ước đáp án là $l-1$.

![](images/seg-9.svg)

Trong cài đặt đệ quy của cây phân đoạn, cách làm cụ thể của tìm kiếm nhị phân là đệ quy từ trên xuống dưới, đồng thời duy trì một thông tin tích lũy $m$, biểu thị thông tin của phần đã được xác định đưa vào đoạn đáp án. Khi đệ quy đến một nút nào đó, nếu đoạn $I$ tương ứng với nó nằm hoàn toàn trong $[l,R]$, hãy thử gộp toàn bộ nút này vào trước: tính $m\circ\varphi(I)$, nếu $g$ vẫn đúng, chứng tỏ có thể gộp trọn nút này vào, cập nhật $m$ và trả về đầu mút phải của nút đó; ngược lại, ranh giới của đáp án nằm bên trong nút này, cần tiếp tục đệ quy xuống dưới. Khi đệ quy đến nút lá, nếu vẫn không thỏa mãn điều kiện, chứng tỏ ranh giới nằm ngay tại đây.

Độ phức tạp của cách làm này vẫn là $O(\log N)$. Lý do là trong quá trình đệ quy chỉ có hai loại nút sẽ tiếp tục đi xuống: một loại là các nút có đoạn tương ứng vượt ra ngoài $[l,R]$, chúng đều nằm trên đường đi từ gốc đến $l$; loại còn lại là các nút mà việc gộp trọn vào sẽ làm $g$ sai, trong đó chỉ những nút nằm trên đường đi chứa ranh giới mới thực sự đi xuống, mỗi tầng tối đa một nút. Cả hai loại nút đều chỉ có $O(\log N)$ nút, các nút còn lại hoặc được gộp trọn, hoặc bị bỏ qua hoàn toàn.

![](images/seg-10.svg)

Cài đặt không đệ quy tách quá trình trên thành hai giai đoạn. Trước tiên đi từ dưới lên trên: xuất phát từ nút lá tương ứng với $l$, hễ nút hiện tại là nút con trái thì nhảy lên, cho đến khi nó là nút con phải, lúc này đầu mút trái của đoạn tương ứng với nó vừa khít với phần chưa được gộp, bèn thử gộp trọn nút này vào; nếu thành công thì dịch sang phải một nút rồi tiếp tục nhảy lên. Một khi có nút nào đó gộp vào làm $g$ sai, lập tức chuyển sang đi từ trên xuống dưới: đi xuống bên trong nút đó, ở mỗi tầng thử gộp nút con trái trước, thành công thì rẽ sang nút con phải, thất bại thì đi vào nút con trái, cho đến nút lá thì tìm được ranh giới. Mỗi giai đoạn chỉ đi đúng một lượt, độ phức tạp cũng là $O(\log N)$.

Đối xứng lại, cũng có thể cho trước $r$, tìm $l$ nhỏ nhất sao cho $g(\varphi([l,r]))$ đúng. Lúc này thông tin tích lũy phải được gộp từ phải sang trái, tức tính $\varphi(I)\circ m$ để đảm bảo đúng thứ tự gộp; khi vô nghiệm quy ước đáp án là $r+1$. Hơn nữa, $g$ cần thỏa mãn tính đơn điệu khi gộp sang trái: nếu $g(m)$ sai, thì với mọi $m'$, $g(m'\circ m)$ cũng sai.

??? example "Cài đặt tham khảo"
    === "Cài đặt đệ quy"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-bisect-recursive.cpp:max-right"
        --8<-- "docs/ds/code/seg/seg-bisect-recursive.cpp:min-left"
        ```
    
    === "Cài đặt không đệ quy"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-bisect-nonrecursive.cpp:max-right"
        --8<-- "docs/ds/code/seg/seg-bisect-nonrecursive.cpp:min-left"
        ```

???+ tip "Gợi ý"
    1.  Khi có nhãn lười, trước khi đi xuống truy cập nút con cũng cần đẩy nhãn xuống. Trong cài đặt không đệ quy, trước khi bắt đầu giai đoạn nhảy lên cần đẩy nhãn một lượt dọc theo đường đi từ gốc đến $l$.
    2.  Nếu việc kiểm tra điều kiện chỉ liên quan đến thông tin của bản thân nút hiện tại (ví dụ «trong đoạn có tồn tại phần tử lớn hơn $x$ không»), thì không cần duy trì thông tin tích lũy, cài đặt sẽ đơn giản hơn nhiều.
    3.  Trong cài đặt không đệ quy, các nút lá dư thừa lưu phần tử đơn vị, $g$ luôn đúng trên chúng, do đó giai đoạn nhảy lên có thể đi vượt qua hết các nút này. Lúc này nên trả về trực tiếp $R$, chứ không quy đổi vị trí từ chỉ số nút.

### Cây phân đoạn trọng số

Các cây phân đoạn ở trên đều được dựng trên chỉ số của dãy. Tuy nhiên, cây phân đoạn không quan tâm đến ý nghĩa của chỉ số. Nếu dựng nó trên miền giá trị, tức để nút lá tương ứng với phần tử $v$ ghi lại số lần xuất hiện của giá trị $v$ trong đa tập (multiset), ta thu được **cây phân đoạn trọng số**.

![](images/seg-11.svg)

Một cây phân đoạn như vậy có thể dùng như một tập hợp hỗ trợ các thao tác phổ biến của [cây tìm kiếm nhị phân cân bằng](./bst.md), và tất cả các thao tác này đều có thể suy ra trực tiếp từ các thao tác đã trình bày:

-   Chèn phần tử $v$: cộng $1$ tại điểm có vị trí $v$.
-   Xóa phần tử $v$: trừ $1$ tại điểm có vị trí $v$; chú ý kiểm tra phần tử có tồn tại hay không.
-   Truy vấn thứ hạng của $v$: truy vấn tổng trên đoạn giá trị $[L,v-1]$ rồi cộng thêm $1$.
-   Truy vấn phần tử nhỏ thứ $k$: dùng tìm kiếm nhị phân trên cây phân đoạn, tìm $r$ lớn nhất sao cho số lượng phần tử trên đoạn giá trị $[L,r]$ nhỏ hơn $k$; khi đó $r+1$ chính là kết quả cần tìm. Vì số lượng đếm có thể trừ cho nhau được, khi đi xuống chỉ cần so sánh số đếm của nút con trái với $k$ mà không cần duy trì thông tin tích lũy.
-   Truy vấn phần tử liền trước và liền sau: có thể thực hiện thông qua hai thao tác truy vấn thứ hạng và truy vấn phần tử nhỏ thứ $k$.

So với các cây tìm kiếm nhị phân cân bằng thông thường, cây phân đoạn trọng số có cách cài đặt đơn giản hơn nhiều và hằng số cũng nhỏ hơn; cái giá phải trả là chỉ xử lý được các phần tử trên miền giá trị, và không hỗ trợ các thao tác phụ thuộc vào chính cấu trúc cây như đảo ngược đoạn.

Vì miền giá trị thường lớn hơn rất nhiều so với số lượng phần tử, việc dựng cây trực tiếp thường không khả thi. Nếu biết trước tất cả các phần tử, chỉ cần [rời rạc hóa](../misc/discrete.md) miền giá trị rồi dựng cây phân đoạn thông thường là được; nếu không, cần phải tạo nút động. Trong trường hợp sau, thông tin nút ứng với các giá trị chưa xuất hiện chính là phần tử đơn vị, đúng vào trường hợp đơn giản nhất đã nêu ở trên.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/seg/seg-as-bst.cpp:seg-tree"
    ```

Cây phân đoạn trọng số cũng là cấu trúc nền tảng phổ biến nhất cho các mở rộng như [cây phân đoạn bền bỉ](./persistent-seg.md) và gộp cây phân đoạn (Segment Tree Merging). Cấu trúc đầu có thể truy vấn phần tử nhỏ thứ $k$ trong một đoạn của dãy, cấu trúc sau có thể gộp hai tập hợp một cách hiệu quả.

## Mở rộng

Cây phân đoạn được ứng dụng rất rộng rãi, các mở rộng và biến thể thường gặp như sau:

-   [Cây phân đoạn bền bỉ](./persistent-seg.md)
-   Các loại cây lồng cây:
    -   [Cây phân đoạn lồng cây phân đoạn](./seg-in-seg.md)
    -   [Fenwick Tree lồng cây phân đoạn](./seg-in-bit.md)
    -   [Cây phân đoạn lồng cây cân bằng](./balanced-in-seg.md)
    -   [Cây cân bằng lồng cây phân đoạn](./seg-in-balanced.md)
-   [Li Chao Tree](./li-chao-tree.md)
-   [Cây mèo (Cat Tree)](./cat-tree.md)
-   [Cây phân đoạn Ji Driver (Segment Tree Beats)](./seg-beats.md)

Nội dung chi tiết vui lòng tham khảo các trang tương ứng.

## Bài tập ví dụ

Phần trước đã giới thiệu nguyên lý cơ bản của cây phân đoạn và cung cấp một số cài đặt mẫu. Tuy nhiên việc cài đặt cây phân đoạn khá linh hoạt. Các cài đặt tham khảo ở mục này sẽ không rập khuôn theo mẫu.

???+ example "[Library Checker - Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum)"
    Cho một dãy số. Cần thực hiện các thao tác sau:
    
    -   Cộng thêm $x$ vào số thứ $p$.
    -   Tính tổng các phần tử trong đoạn $[l,r)$.

??? note "Lời giải"
    Chỉ cần cài đặt cây phân đoạn hỗ trợ cập nhật điểm và truy vấn đoạn là được.
    
    === "Cài đặt 1"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-2.cpp"
        ```
    
    === "Cài đặt 2"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-3.cpp"
        ```

???+ example "[Luogu P3372【模板】线段树 1](https://www.luogu.com.cn/problem/P3372)"
    Cho một dãy số. Cần thực hiện hai loại thao tác sau:
    
    -   Cộng thêm $k$ vào mỗi số trong một đoạn.
    -   Tính tổng các số trong một đoạn.

??? note "Lời giải"
    Chỉ cần cài đặt cây phân đoạn hỗ trợ cập nhật đoạn và truy vấn đoạn là được. Lưu ý, để thực hiện thao tác cộng đoạn, cần duy trì độ dài đoạn hiện tại như một phần của thông tin đoạn, hoặc dùng hai đầu mút của đoạn để tính khi cập nhật đoạn.
    
    === "Cài đặt 1"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-5.cpp"
        ```
    
    === "Cài đặt 2"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-4.cpp"
        ```

???+ example "[Luogu P3373【模板】线段树 2](https://www.luogu.com.cn/problem/P3373)"
    Cho một dãy số. Cần thực hiện ba loại thao tác sau:
    
    -   Nhân mỗi số trong một đoạn với $x$.
    -   Cộng thêm $x$ vào mỗi số trong một đoạn.
    -   Tính tổng các số trong một đoạn.

??? note "Lời giải"
    Chỉ cần cài đặt cây phân đoạn hỗ trợ cập nhật đoạn và truy vấn đoạn là được. Có thể cài đặt trực tiếp phép biến đổi affine trên đoạn để hỗ trợ đồng thời cả hai thao tác cộng đoạn và nhân đoạn. Nếu muốn dùng hai nhãn lười riêng biệt để ghi lại cộng đoạn và nhân đoạn, cần chú ý thứ tự đẩy hai nhãn xuống.
    
    === "Cài đặt 1"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-7.cpp"
        ```
    
    === "Cài đặt 2"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-6.cpp"
        ```

???+ example "[SPOJ GSS3 - Can you answer these queries III](https://www.spoj.com/problems/GSS3/)"
    Cho một dãy số. Cần thực hiện các thao tác sau:
    
    -   Gán số thứ $x$ thành $y$.
    -   Tính tổng đoạn con khác rỗng lớn nhất của đoạn $[x,y]$.

??? note "Lời giải"
    Chỉ cần cài đặt cây phân đoạn hỗ trợ cập nhật điểm và truy vấn đoạn là được. [Phần trước](#thông-tin-đoạn) đã phân tích phương pháp duy trì tổng đoạn con khác rỗng lớn nhất. Trong bài toán này, phép gộp thông tin không còn thỏa mãn tính giao hoán, cần chú ý thứ tự gộp khi cài đặt.
    
    ```cpp
    --8<-- "docs/ds/code/seg/seg-1.cpp"
    ```

???+ example "[Luogu P13825【模板】线段树 1.5](https://www.luogu.com.cn/problem/P13825)"
    Cho dãy $\{a_i\}$ độ dài $n\le 10^9$ ban đầu có $a_i = i$. Cần thực hiện các thao tác sau:
    
    -   Cộng thêm $k$ vào mỗi số trong một đoạn.
    -   Tính tổng các số trong một đoạn.

??? note "Lời giải"
    Do $n$ quá lớn, không thể dựng cây trực tiếp mà cần tạo nút động. Hơn nữa, vì thông tin của đoạn chưa được cập nhật không phải là phần tử đơn vị, thông tin của nút rỗng cần được tính từ hai đầu mút đoạn của nó, và khi tạo nút mới cũng phải khởi tạo theo đó. Điều này cũng có nghĩa là khi đẩy nhãn xuống hay gộp thông tin nút con, đều cần truyền vào hai đầu mút của đoạn hiện tại.
    
    Riêng với bài này, thực ra còn có thể tính riêng phần đóng góp của giá trị ban đầu, cây phân đoạn chỉ duy trì lượng tăng thêm của các phần tử. Khi đó tổng lượng tăng thêm của nút rỗng là $0$, vừa khít là phần tử đơn vị, việc tạo nút và gộp thông tin đều không cần xét đến đầu mút đoạn nữa; nhưng khi áp dụng thao tác cộng đoạn vẫn cần biết độ dài đoạn, do đó nó chỉ có thể được cung cấp qua tham số đệ quy chứ không thể gộp vào thông tin đoạn.
    
    Vì bài này không bắt buộc xử lý trực tuyến (online), cũng có thể lưu lại toàn bộ thao tác trước, rời rạc hóa các đầu mút, rồi xử lý bằng cây phân đoạn thông thường. Sau khi rời rạc hóa, mỗi nút lá tương ứng với một đoạn liên tiếp trong dãy gốc, thông tin của nó cần được khởi tạo theo độ dài và tổng các phần tử của đoạn đó.
    
    === "Cài đặt 1"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-8.cpp"
        ```
    
    === "Cài đặt 2"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-9.cpp"
        ```
    
    === "Cài đặt 3"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-10.cpp"
        ```

???+ example "[Luogu P5490【模板】扫描线 & 矩形面积并](https://www.luogu.com.cn/problem/P5490)"
    Tính diện tích hợp của $n$ hình chữ nhật có bốn cạnh song song với các trục tọa độ.

??? note "Lời giải"
    Đây là một bài mẫu về [Đường quét (Sweep Line)](../geometry/scanning.md#bài-toán-hợp-diện-tích-hình-chữ-nhật-2d). Chi tiết về cách dùng đường quét để chuyển đổi bài toán vui lòng tham khảo trang được dẫn, ở đây chỉ thảo luận về cấu trúc dữ liệu sau khi chuyển đổi. Sau khi chuyển đổi, ta cần duy trì một cấu trúc hỗ trợ tăng giảm số tầng phủ trên đoạn: mỗi thao tác cộng thêm $1$ hoặc trừ đi $1$ vào số tầng phủ của một đoạn, mỗi truy vấn tính tổng độ dài các vị trí có số tầng phủ ít nhất bằng $1$.
    
    Xét việc dùng cây phân đoạn để cài đặt các thao tác đoạn này. Một ý tưởng tự nhiên là mỗi nút duy trì số tầng phủ của đoạn đó và tổng độ dài có số tầng phủ ít nhất bằng $1$. Tuy nhiên, một khi toàn bộ đoạn bị phủ, tình trạng phủ riêng lẻ của các đoạn con bị mất khỏi tổng độ dài, sau này khi gỡ bỏ lớp phủ này sẽ không thể khôi phục lại được. Cách giải quyết là tách riêng hai loại thông tin: số tầng phủ chỉ tính các thao tác phủ vừa khít toàn bộ đoạn đó, còn tổng độ dài chỉ thống kê độ dài phủ được ghi ở các nút hậu duệ. Khi đó, độ dài thực tế bị phủ của đoạn này là: bằng độ dài đoạn nếu số tầng phủ lớn hơn $0$, ngược lại bằng tổng độ dài đã ghi. Khi gộp, cộng độ dài thực tế tính được từ hai nút con lại sẽ ra tổng độ dài của nút hiện tại. Như vậy, số tầng phủ sẽ không thể đẩy xuống được nữa, vì mỗi lần thêm và gỡ một lần phủ đều rơi vào cùng một nhóm nút, chỉ khi giữ số tầng ở nguyên vị trí ban đầu thì chúng mới triệt tiêu lẫn nhau được. Đây chính là nhãn vĩnh viễn.
    
    Tất nhiên, bài này cũng có thể cài đặt bằng mẫu cây phân đoạn ở phần trước. Chỉ cần đặt thông tin đoạn là số tầng phủ nhỏ nhất trong đoạn đó, cùng với tổng độ dài của phần đạt giá trị nhỏ nhất này. Dễ kiểm tra rằng không gian thông tin như vậy là một vị nhóm, và việc tăng giảm số tầng phủ là một tự đồng cấu trên đó, nên cập nhật đoạn và truy vấn đoạn đều có thể áp dụng nguyên mẫu. Để thu được tổng độ dài bị phủ, lấy độ dài toàn bộ đoạn trừ đi độ dài phần có số tầng phủ bằng $0$; phần sau chính là độ dài được ghi khi số tầng phủ nhỏ nhất bằng $0$, ngược lại bằng $0$.
    
    === "Cài đặt 1"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-11.cpp"
        ```
    
    === "Cài đặt 2"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-12.cpp"
        ```

???+ example "[Luogu P2894【USACO08FEB】Hotel G](https://www.luogu.com.cn/problem/P2894)"
    Có $n$ phòng, ban đầu tất cả đều là phòng trống. Cần thực hiện các thao tác sau:
    
    -   Tìm $x$ phòng trống liên tiếp. Nếu tồn tại, cho khách vào ở hết các phòng đó.
    -   Trả phòng trên đoạn $[x,x+y-1]$.
    
    Mỗi khi thực hiện thao tác thứ nhất, in ra số phòng nhỏ nhất trong $x$ phòng trống liên tiếp tìm được; nếu không tồn tại, trả về $0$.

??? note "Lời giải"
    Xét dựng cây phân đoạn, duy trì độ dài lớn nhất của dãy phòng trống liên tiếp trong mỗi đoạn. Để gộp thông tin này, còn cần duy trì tiền tố phòng trống dài nhất, hậu tố phòng trống dài nhất và độ dài đoạn: dãy phòng trống liên tiếp vắt qua điểm giữa chính là hậu tố dài nhất của đoạn con trái nối với tiền tố dài nhất của đoạn con phải. Nhãn lười chỉ cần thực hiện phép gán đoạn, tức gán cả đoạn thành trống hoặc thành đã có người ở; trường hợp không cập nhật ghi bằng một giá trị đặc biệt (ví dụ $-1$). Để tìm số phòng khả dụng nhỏ nhất, chỉ cần truy vấn $r$ nhỏ nhất sao cho độ dài lớn nhất của phòng trống liên tiếp trong $[1,r]$ không nhỏ hơn $x$, khi đó số phòng là $r-x+1$. Để làm điều này, có thể cài đặt bằng tìm kiếm nhị phân trên cây phân đoạn.
    
    ```cpp
    --8<-- "docs/ds/code/seg/seg-13.cpp"
    ```

???+ example "[Luogu P1168 中位数](https://www.luogu.com.cn/problem/P1168)"
    Cho dãy số độ dài $n$. Với mỗi số lẻ $i\le n$, in ra trung vị của $i$ số đầu tiên.

??? note "Lời giải"
    Trung vị chỉ phụ thuộc vào quan hệ lớn nhỏ giữa các phần tử, không phụ thuộc vào vị trí của chúng trong dãy, do đó có thể duy trì bằng cây phân đoạn trọng số. Lần lượt chèn từng phần tử vào, sau mỗi lần chèn được số lượng lẻ thì truy vấn phần tử nhỏ thứ $(i+1)/2$. Chỉ cần cài đặt hai thao tác là chèn và truy vấn phần tử nhỏ thứ $k$.
    
    ```cpp
    --8<-- "docs/ds/code/seg/seg-14.cpp"
    ```

## Bài tập luyện tập

Cài đặt cơ bản và thiết kế thông tin đoạn:

-   [Luogu P2574 XOR 的艺术](https://www.luogu.com.cn/problem/P2574)
-   [Luogu P4588【TJOI2018】数学计算](https://www.luogu.com.cn/problem/P4588)
-   [Luogu P1253 扶苏的问题](https://www.luogu.com.cn/problem/P1253)
-   [Luogu P1471 方差](https://www.luogu.com.cn/problem/P1471)
-   [Luogu P4513 小白逛公园](https://www.luogu.com.cn/problem/P4513)
-   [Luogu P2572【SCOI2010】序列操作](https://www.luogu.com.cn/problem/P2572)

Tạo nút động:

-   [Codeforces 915 E. Physical Education Lessons](https://codeforces.com/problemset/problem/915/E)
-   [Library Checker - Range Affine Range Sum (Large Array)](https://judge.yosupo.jp/problem/range_affine_range_sum_large_array)
-   [Codeforces 817 F. MEX Queries](https://codeforces.com/problemset/problem/817/F)

Nhãn vĩnh viễn:

-   [Luogu P1502 窗口的星星](https://www.luogu.com.cn/problem/P1502)
-   [2018 Multi-University Training Contest 5 G. Glad You Came](https://acm.hdu.edu.cn/showproblem.php?pid=6356)

Tìm kiếm nhị phân trên cây phân đoạn:

-   [AtCoder Library Practice Contest J - Segment Tree](https://atcoder.jp/contests/practice2/tasks/practice2_j)
-   [AtCoder Beginner Contest 292 Ex - Rating Estimator](https://atcoder.jp/contests/abc292/tasks/abc292_h)
-   [Luogu P4137 Rmq Problem/mex](https://www.luogu.com.cn/problem/P4137)
-   [Codeforces 773 E. Blog Post Rating](https://codeforces.com/problemset/problem/773/E)
-   [Codeforces 407 E. k-d-sequence](https://codeforces.com/problemset/problem/407/E)
-   [Codeforces 671 E. Organizing a Race](https://codeforces.com/problemset/problem/671/E)

Cây phân đoạn trọng số:

-   [Luogu P1908 逆序对](https://www.luogu.com.cn/problem/P1908)
-   [Luogu P1801 黑匣子](https://www.luogu.com.cn/problem/P1801)
-   [Luogu P1637 三元上升子序列](https://www.luogu.com.cn/problem/P1637)
-   [Luogu P2286【HNOI2004】宠物收养场](https://www.luogu.com.cn/problem/P2286)

## Ứng dụng: Tối ưu hóa dựng đồ thị bằng cây phân đoạn

Khi dựng đồ thị, đôi khi cần nối cạnh từ một đỉnh tới các đỉnh trong một đoạn liên tiếp, hoặc từ các đỉnh trong một đoạn tới một đỉnh. Việc nối từng cạnh một khi số lượng đỉnh lớn sẽ có độ phức tạp quá cao, ta có thể lợi dụng tính chất đoạn của cây phân đoạn để tối ưu hóa việc dựng đồ thị.

Dưới đây là một cây phân đoạn.

![](./images/segt5.svg)

Mỗi nút đều đại diện cho một đoạn, giả sử ta muốn nối cạnh tới đoạn $[2, 4]$.

![](./images/segt6.svg)

Trong một số bài toán, còn xuất hiện trường hợp một đoạn nối tới một đỉnh, khi đó ta chỉ cần đảo ngược toàn bộ các cạnh có hướng ở hình đầu tiên là được; cây ở trên được gọi là cây vào (in-tree), cây ở dưới được gọi là cây ra (out-tree).

![](./images/segt7.svg)

???+ note "[Legacy](https://codeforces.com/problemset/problem/786/B)"
    Tóm tắt đề bài: Có $n$ đỉnh và $q$ thao tác. Mỗi thao tác thuộc một trong ba loại sau:
    
    -   Thao tác 1: nối một cạnh có hướng $u \rightarrow v$ với trọng số $w$.
    -   Thao tác 2: với mọi $i \in [l,r]$, nối một cạnh có hướng $u \rightarrow i$ với trọng số $w$.
    -   Thao tác 3: với mọi $i \in [l,r]$, nối một cạnh có hướng $i \rightarrow u$ với trọng số $w$.
    
    Tìm đường đi ngắn nhất từ đỉnh $s$ đến các đỉnh khác.
    
    $1 \le n,q \le 10^5, 1 \le w \le 10^9$.
    
    ??? note "Mã nguồn tham khảo"
        ```cpp
        --8<-- "docs/ds/code/seg/seg_8.cpp"
        ```

## Tài liệu tham khảo và chú thích

-   [统计的力量 - 张昆玮](https://github.com/hzwer/shareOI/blob/master/%E6%95%B0%E6%8D%AE%E7%BB%93%E6%9E%84/%E7%BB%9F%E8%AE%A1%E7%9A%84%E5%8A%9B%E9%87%8F%E2%80%94%E2%80%94%E7%BA%BF%E6%AE%B5%E6%A0%91%E5%85%A8%E6%8E%A5%E8%A7%A6_%E5%BC%A0%E6%98%86%E7%8E%AE.pptx)
-   [Generalizing Segment Trees by Eklavya](https://sharmaeklavya2.github.io/blog/generalizing-segment-trees.html)
-   [线段树进阶 Part 1 by Alex\_Wei - 洛谷](https://www.luogu.com.cn/article/r1mp3hga)

[^monoid]: Nói một cách chặt chẽ, thông tin mà cây phân đoạn duy trì chỉ cần tạo thành một nửa nhóm (semigroup), không nhất thiết phải có phần tử đơn vị. Trong cài đặt đệ quy, sở dĩ dùng đến phần tử đơn vị thường là vì truy vấn đoạn lấy nó làm giá trị khởi tạo cho thông tin tích lũy; nếu đổi sang phân loại trường hợp giao nhau thì có thể tránh được. Tuy nhiên, các nút lá dư thừa trong cài đặt không đệ quy và các nút rỗng trong kỹ thuật tạo nút động đều không thể tránh khỏi phần tử đơn vị. Nói cách khác, ngay cả khi thực sự cần, ta luôn có thể thêm một phần tử $e$ vào nửa nhóm $S$, quy định kết quả phép toán giữa nó với bất kỳ phần tử nào đều là chính phần tử đó, từ đó thu được vị nhóm $S\cup\{e\}$. Trong bài viết này, để thuận tiện cho việc trình bày, luôn giả định thông tin được duy trì là thông tin vị nhóm.

[^endo]: Tương tự như thảo luận ở phần thông tin đoạn, trong nhiều cài đặt, phần tử đơn vị sẽ không được dùng làm đầu vào cho thao tác cập nhật, khi đó không nhất thiết phải yêu cầu tính chất này, mà chỉ cần thao tác cập nhật là tự đồng cấu trên nửa nhóm là đủ. Tuy nhiên, trong cài đặt không đệ quy của kỹ thuật nhãn vĩnh viễn ở phần sau, giá trị khởi tạo của thông tin tích lũy chính là phần tử đơn vị, và các nhãn dọc đường sẽ được áp dụng qua từng tầng, nên không thể bỏ qua tính chất này. Trong bài viết này, để thuận tiện cho việc trình bày, luôn giả định thao tác cập nhật là tự đồng cấu trên vị nhóm.

[^child-id]: Thực tế, khi đánh số theo thứ tự duyệt tiền thứ tự như hình minh họa, chỉ số nút con phải có thể tính được từ chỉ số nút hiện tại và kích thước cây con trái, trong khi kích thước cây con trái có thể tính thông qua độ dài đoạn. Vì khi truy cập đệ quy các nút trên cây phân đoạn, người ta thường duy trì hai đầu mút trái phải của đoạn, nên chỉ số nút con phải cũng có thể tính trực tiếp được.

[^heap-size]: Xét tỷ lệ giữa không gian $2^{\lceil\log_2N\rceil+1}$ mà cây nhị phân chiếm dụng với kích thước $N$ của cây phân đoạn. Tử số chỉ phụ thuộc vào chiều cao của cây nhị phân. Khi chiều cao cây phân đoạn là $k$, kích thước nhỏ nhất của cây phân đoạn là $N = 2^{k-1}+1$. Tương ứng, tỷ lệ giữa hai đại lượng là $(4N-4)/N = 4 - 4/N$, có cận trên đúng (supremum) là $4$. Đây là lý do vì sao khi lưu trữ cây phân đoạn kích thước $N$, cần cấp phát mảng kích thước $4N$ cho cây nhị phân hoàn hảo tương ứng.

[^assign]: Bản thân thao tác gán đoạn không giao hoán. Nếu đồng thời lưu lại dấu thời gian $t$ của thao tác gán, và quy định phép hợp của nhãn $(v_1,t_1)$ với $(v_2,t_2)$ lấy nhãn có dấu thời gian lớn hơn, thì ta thu được nhãn có tính giao hoán. Lợi dụng phương pháp này, có thể cài đặt cây phân đoạn nhãn vĩnh viễn hỗ trợ gán đoạn và truy vấn điểm: khi truy vấn, lấy nhãn có dấu thời gian lớn nhất dọc đường đi rồi tác động lên nút lá. Tuy nhiên, nó không thể hỗ trợ truy vấn đoạn, vì $(v,t)$ không phải là tự đồng cấu trên không gian thông tin: trong một đoạn, những vị trí nào đã bị ghi đè bởi phép gán muộn hơn thì không thể biết được chỉ từ thông tin của đoạn đó.
