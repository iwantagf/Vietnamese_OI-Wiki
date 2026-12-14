Kiến thức tiên quyết: [Giới thiệu Lý thuyết trò chơi](./intro.md)

Bài viết này thảo luận về [trò chơi có tổng bằng không](./intro.md#trò-chơi-có-tổng-bằng-không--tổng-khác-không) (hai người chơi).

Trong trò chơi có tổng bằng không, tổng lợi ích của hai người chơi luôn bằng không; lợi ích của một bên tất yếu đồng nghĩa với tổn thất của bên còn lại. Trò chơi có tổng bằng không có thể xem là trường hợp đặc biệt của trò chơi có tổng không đổi. Ngược lại, bất kỳ trò chơi có tổng không đổi nào cũng có thể được quy đổi tương đương thành trò chơi có tổng bằng không bằng cách cộng hoặc trừ một hằng số vào toàn bộ lợi ích của một bên, do đó chỉ cần xét trò chơi có tổng bằng không.

Trong lập trình thi đấu, các trò chơi có tổng bằng không thường gặp có thể chia đại khái thành hai loại: trò chơi tuần tự có tổng bằng không và trò chơi đồng thời có tổng bằng không.

## Trò chơi tuần tự có tổng bằng không

Trong trò chơi tuần tự có tổng bằng không, hai người chơi lần lượt hành động cho đến khi trò chơi kết thúc.

Trong trò chơi tuần tự có tổng bằng không, hàm lợi ích của người chơi thể hiện cấu trúc đệ quy. Tập các trạng thái $S$ của trò chơi có thể chia thành ba loại: trạng thái kết thúc $S_0$, trạng thái đến lượt người chơi $1$ hành động $S_1$, và trạng thái đến lượt người chơi $2$ hành động $S_2$. Giả sử tại trạng thái kết thúc $s\in S_0$, lợi ích của người chơi $1$ là $v(s)$, tương ứng lợi ích của người chơi $2$ là $-v(s)$. Do đó, khi đến lượt người chơi $2$ hành động, việc tối đa hóa lợi ích của người chơi $2$ tương đương với việc tối thiểu hóa lợi ích của người chơi $1$. Từ đó, giả sử cả hai bên đều áp dụng chiến lược tối ưu, lợi ích lớn nhất $V(s)$ mà người chơi $1$ có thể đạt được tại trạng thái $s\in S$ thỏa mãn hệ thức truy hồi sau:

$$
V(s) = \begin{cases}
v(s), & s \in S_0,\\
\max_{t\in s} V(t), & s\in S_1,\\
\min_{t\in s} V(t), & s\in S_2.
\end{cases}
$$

Trong đó, $t\in s$ biểu thị $t$ là trạng thái kế tiếp của $s$. Đây chính là [tư tưởng Minimax](../../search/alpha-beta.md#thuật-toán-minimax).

Khi áp dụng thuật toán này vào bài toán thực tế, thường có các phương pháp cụ thể sau:

-   Nếu số lượng trạng thái trong trò chơi ít, có thể cài đặt trực tiếp thuật toán này bằng cách duyệt vét cạn.

-   Nếu số lượng trạng thái trong trò chơi khá lớn và không có cấu trúc đặc biệt, có thể cân nhắc dùng [Cắt tỉa Alpha–Beta](../../search/alpha-beta.md#cắt-tỉa-alphabeta) kết hợp với các thuật toán cắt tỉa tìm kiếm khác.

-   Nếu một trạng thái đơn lẻ trong trò chơi thường xuyên là trạng thái kế tiếp của nhiều trạng thái khác, để tránh tìm kiếm lặp lại, có thể cân nhắc tìm kiếm có nhớ hoặc các thuật toán quy hoạch động khác.

-   Nếu lợi ích cuối cùng của người chơi trong trò chơi là tổng lợi ích của tất cả các hành động trước khi kết thúc, có thể tối ưu hóa cách mô hình hóa một cách hợp lý. Cụ thể, giả sử khi đi đến trạng thái kết thúc $s\in S_0$, chuỗi hành động của người chơi $i=1,2$ lần lượt là $\{a^{(i)}_j\}_{j=1}^{k_i}$, lợi ích tương ứng với hành động $a$ là $w(a)$, và hàm lợi ích của người chơi $1$ là

    $$
    v(s) = \sum_{j=1}^{k_1}w(a_j^{(1)}) - \sum_{j=1}^{k_2}w(a_j^{(2)}).
    $$

    Khi đó, có thể đặt $\tilde V(s)$ là giá trị lớn nhất của hiệu giữa lợi ích người chơi đang hành động thu được và lợi ích đối thủ thu được trong phần trò chơi sau trạng thái $s\in S$. Đối với trạng thái ban đầu $s_0$ do người chơi $1$ hành động trước, ta có $V(s_0)=\tilde V(s_0)$, do vậy chỉ cần tính $\tilde V(\cdot)$ là đủ để giải bài toán gốc. Đối với $\tilde V(\cdot)$, ta có hệ thức truy hồi sau:

    $$
    \tilde V(s) = \begin{cases}
    0, & s \in S_0, \\
    \max_{t\in s} \{w(a_{s\to t}) - \tilde V(t)\}, & s\in S_1\cup S_2.
    \end{cases}
    $$

    Trong đó, $a_{s\to t}$ biểu thị hành động có thể chuyển trạng thái từ $s$ sang $t$; nếu có nhiều hành động như vậy, ta chọn hành động có lợi ích $w(a)$ cao nhất.

-   Các trò chơi tổ hợp công bằng đều là trò chơi tuần tự có tổng bằng không, chỉ cần đặt lợi ích của bên thắng và bên thua lần lượt là $+1$ và $-1$. Lúc này, hệ thức truy hồi của hàm lợi ích $V(\cdot)$ thực chất chính là [bổ đề](./impartial-game.md#đồ-thị-trò-chơi-và-trạng-thái) xác định trạng thái thắng và trạng thái thua.

    Dạng bài này còn có một biến thể phổ biến là tìm số lượt ít nhất mà bên thắng cần và số lượt nhiều nhất mà bên thua có thể cầm cự. Để làm điều đó, ta thực hiện BFS từ các trạng thái kết thúc, xác định trạng thái thắng và trạng thái thua theo bổ đề, đồng thời ghi lại số vòng BFS tại thời điểm mỗi trạng thái được xác định — đó chính là số lượt cần tìm. Lý do là vì để xác định một trạng thái thắng chỉ cần một trạng thái kế tiếp là trạng thái thua, nên nó luôn được chuyển từ trạng thái thua có số vòng nhỏ nhất trong các trạng thái kế tiếp; còn để xác định một trạng thái thua thì đòi hỏi mọi trạng thái kế tiếp đều là trạng thái thắng, nên nó luôn được chuyển từ trạng thái thắng có số vòng lớn nhất trong các trạng thái kế tiếp.

    Phương pháp này cũng có thể tổng quát hóa cho [trò chơi trên đồ thị có hướng](./impartial-game.md#trò-chơi-trên-đồ-thị-có-hướng) nói chung.

### Bài tập ví dụ

???+ example "[Codeforces 794 E. Choosing Carrot](https://codeforces.com/problemset/problem/794/E)"
    Cho một dãy số $\{a_i\}$ có độ dài $n$. Hai người chơi $1$ và $2$ lần lượt lấy đi một số ở một trong hai đầu của dãy, cho đến khi trong dãy chỉ còn lại đúng một số cuối cùng. Mục tiêu của người chơi $1$ là tối đa hóa số còn lại cuối cùng này, còn mục tiêu của người chơi $2$ là tối thiểu hóa nó. Trước khi trò chơi chính thức bắt đầu, người chơi $1$ có thể thực hiện trước $k$ hành động. Giả sử cả hai người chơi đều áp dụng chiến lược tối ưu trong suốt quá trình. Với mỗi $k = 0,1,2,\cdots,n-1$, hãy tìm số còn lại cuối cùng khi trò chơi kết thúc. Biết rằng $1 \le n \le 3\times 10^5$.

??? note "Lời giải"
    Vì bất kể hai bên lấy số như thế nào, phần còn lại của dãy số luôn là một đoạn liên tiếp nguyên vẹn, nên trạng thái trong trò chơi có thể được mô tả chỉ bằng đoạn $[l,r]$ và người chơi đang hành động $i=1,2$, có thể giải bằng thuật toán quy hoạch động. Gọi $f(l,r,i)$ là số còn lại cuối cùng của trò chơi khi trạng thái được mô tả bởi $(l,r,i)$. Theo phân tích ở trên, khi $l < r$, hàm này thỏa mãn công thức chuyển trạng thái:
    
    $$
    \begin{aligned}
    f(l,r,1) &= \max\{f(l+1,r,2),f(l,r-1,2)\},\\
    f(l,r,2) &= \min\{f(l+1,r,1),f(l,r-1,1)\}.
    \end{aligned}
    $$
    
    Điều kiện biên là $f(l,l,1)=f(l,l,2) = a_l$. Dựa vào đó, có thể tính giá trị hàm cho mọi trạng thái có thể trong thời gian $\Theta(n^2)$. Với mỗi $k$, đáp án là
    
    $$
    g(k) = \max f(l,r,1) \text{ subject to } r - l + 1 = n - k.
    $$
    
    Thuật toán này không thể vượt qua giới hạn dữ liệu của đề bài gốc, vì vậy cần xem xét tối ưu hóa bước chuyển trạng thái. Có nhiều cách xử lý, bài viết này chỉ trình bày một trong số đó.
    
    Hãy coi công thức chuyển trạng thái như một phép biến đổi lên toàn bộ dãy số. Hai công thức chuyển lần lượt biểu thị việc lấy giá trị lớn nhất và nhỏ nhất của hai số kề nhau để thu được dãy số mới; ta gọi chúng lần lượt là "phép tối đa hóa" và "phép tối thiểu hóa". Mỗi phép biến đổi làm độ dài dãy giảm đi $1$. Tổng cộng có $(n-d+1)$ kết quả tương ứng với các đoạn có độ dài $d$, điều này tương đương với dãy thu được sau khi thực hiện $(d-1)$ phép biến đổi lên dãy ban đầu. Ngoài ra, để thu được kết quả $f(l,r,1)$, cần đảm bảo phép biến đổi cuối cùng là phép tối đa hóa. Do đó, trong chuỗi phép biến đổi này, hai loại phép toán xen kẽ nhau và luôn kết thúc bằng phép tối đa hóa.
    
    Xét sự thay đổi của dãy số sau hai phép biến đổi liên tiếp. Không mất tính tổng quát, xét việc thực hiện phép tối thiểu hóa trước, rồi đến phép tối đa hóa. Khi đó, dãy $a_1,a_2,a_3$ sẽ trở thành
    
    $$
    \max\{\min\{a_1,a_2\},\min\{a_2,a_3\}\}.
    $$
    
    Duyệt tất cả các quan hệ thứ tự có thể giữa ba số $a_1,a_2,a_3$, ta thấy rằng ngoại trừ trường hợp $a_1 < a_2$ và $a_2 > a_3$ (tức $a_2$ là điểm cực đại nghiêm ngặt), biểu thức này luôn bằng $a_2$. Nói cách khác, nếu một dãy số không tồn tại bất kỳ điểm cực đại nghiêm ngặt nào, thì ảnh hưởng duy nhất của hai phép biến đổi liên tiếp lên nó là xóa đi một số ở đầu và một số ở cuối dãy. Điều này rõ ràng giúp đơn giản hóa đáng kể bước chuyển trạng thái. Vấn đề duy nhất còn lại là: làm thế nào để đảm bảo dãy số không tồn tại điểm cực đại nghiêm ngặt nào? Thực tế, chỉ cần thực hiện một lần phép tối đa hóa lên dãy thì có thể đảm bảo không còn điểm cực đại nghiêm ngặt nào nữa. Do đó, kết quả của mọi số chẵn lần biến đổi có thể thu được bằng cách lấy dãy sau khi thực hiện hai phép biến đổi lên dãy ban đầu rồi lần lượt xóa từng cặp phần tử đầu và cuối; kết quả của mọi số lẻ lần biến đổi có thể thu được bằng cách lấy dãy sau khi thực hiện một phép biến đổi lên dãy ban đầu rồi lần lượt xóa từng cặp phần tử đầu và cuối. (Trường hợp không thực hiện phép biến đổi nào, tức $k=n-1$, đáp án chính là $\max_i a_i$ và cần xử lý riêng.)
    
    Vì số lần thực hiện phép biến đổi toàn phần lên dãy nhiều nhất là $3$ lần, và việc thống kê đáp án sau đó chỉ cần $2$ lần duyệt, nên tổng độ phức tạp thời gian của thuật toán này là $\Theta(n)$.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/math/code/zero-sum-game/zero-sum-game-1.cpp"
    ```

### Bài tập

-   [Luogu P2734 \[USACO3.3\] 游戏 A Game](https://www.luogu.com.cn/problem/P2734)
-   [Luogu P4576 \[CQOI2013\] 棋盘游戏](https://www.luogu.com.cn/problem/P4576)
-   [Luogu P7097 \[yLOI2020\] 牵丝戏](https://www.luogu.com.cn/problem/P7097)
-   [Codeforces 388 C. Fox and Card Game](https://codeforces.com/problemset/problem/388/C)
-   [Codeforces 794 E. Choosing Carrot](https://codeforces.com/problemset/problem/794/E)
-   [Codeforces 1628 D2. Game on Sum (Hard Version)](https://codeforces.com/problemset/problem/1628/D2)
-   [Luogu P3210 \[HNOI2010\] 取石头游戏](https://www.luogu.com.cn/problem/P3210)

## Trò chơi đồng thời có tổng bằng không

Trong trò chơi đồng thời có tổng bằng không, hai người chơi hành động cùng lúc.

Trò chơi đồng thời có tổng bằng không thường được biểu diễn bằng ma trận lợi ích. Giả sử tập hành động của người chơi $i=1,2$ là $A_i$, và khi người chơi $i=1,2$ lần lượt chọn hành động $a_i\in A_i$, lợi ích của hai người lần lượt là $v(a_1,a_2)$ và $-v(a_1,a_2)$.

???+ example "Ví dụ"
    Xét trò chơi oẳn tù tì (kéo búa bao). Giả sử thắng được $1$ điểm, thua được $-1$ điểm, hòa được $0$ điểm. Khi đó, lợi ích của hai người trong trò chơi có thể biểu diễn là
    
    $$
    \begin{pmatrix}
    0,0 & 1,-1 & -1,1 \\
    -1,1 & 0,0 & 1,-1 \\
    1,-1 & -1,1 & 0,0
    \end{pmatrix}.
    $$
    
    Trò chơi đồng thời hai người nói chung cũng có thể biểu diễn dưới dạng tương tự, vì vậy còn được gọi là [trò chơi song ma trận](https://en.wikipedia.org/wiki/Bimatrix_game) (bimatrix game). Đối với trò chơi có tổng bằng không, vì ma trận lợi ích của người chơi $1$ và ma trận lợi ích của người chơi $2$ đối nhau, nên chỉ cần xét ma trận lợi ích của người chơi $1$:
    
    $$
    V = (v(a_1,a_2))_{(a_1,a_2)\in A_1\times A_2} = \begin{pmatrix}
    0 & 1 & -1 \\
    -1 & 0 & 1 \\
    1 & -1 & 0
    \end{pmatrix}.
    $$

Bài toán cần giải quyết là: Cho ma trận lợi ích $V = (v(a_1,a_2))_{(a_1,a_2)\in A_1\times A_2}$, làm thế nào để tìm chiến lược tối ưu và lợi ích lớn nhất của hai người chơi?

### Chiến lược hỗn hợp

So với trò chơi tuần tự có tổng bằng không, vai trò của hai người chơi trong trò chơi đồng thời là đối xứng. Tuy nhiên, vì ta đã giải quyết được trò chơi tuần tự có tổng bằng không, hãy thử xét phiên bản tuần tự của trò chơi đồng thời. Chẳng hạn, nếu giả sử người chơi $1$ hành động trước, rồi người chơi $2$ mới hành động, thì theo thảo luận ở trên, lợi ích của người chơi $1$ khi kết thúc trò chơi sẽ được cho bởi

$$
w_-=\max_{a_1\in A_1}\min_{a_2\in A_2} v(a_1,a_2).
$$

Vì hành động của người chơi $1$ bị lộ một chiều đối với người chơi $2$, đây phải là kết quả tệ nhất mà người chơi $1$ có thể nhận được. Đối xứng lại, nếu giả sử người chơi $2$ hành động trước, thì lợi ích của người chơi $1$ sẽ được cho bởi

$$
w_+ = \min_{a_2\in A_2}\max_{a_1\in A_1} v(a_1,a_2).
$$

Vì hành động của người chơi $2$ bị lộ một chiều đối với người chơi $1$, đây phải là kết quả tốt nhất mà người chơi $1$ có thể nhận được. Người chơi $1$ kỳ vọng rằng khi chơi thực tế, lợi ích thu được sẽ thỏa mãn $w\in[w_-,w_+]$. Mặc dù bất đẳng thức $w_-\le w_+$ luôn đúng (chứng minh xem tại [Định lý đối ngẫu yếu](../linear-programming.md#nguyên-lý-đối-ngẫu)), nhưng dấu bằng không nhất thiết xảy ra, do đó chỉ dùng các phương pháp phân tích trò chơi tuần tự nhìn chung không thể xác định duy nhất kết quả trò chơi.

???+ example "Ví dụ (tiếp)"
    Trong trò chơi oẳn tù tì, nếu có thứ tự ra tay trước sau thì người đi trước chắc chắn thua, người đi sau chắc chắn thắng. Chuyển sang ngôn ngữ toán học, đó chính là bất đẳng thức sau:
    
    $$
    w_- = -1 \le +1 = w_+.
    $$
    
    Lúc này, $w_- = w_+$ không xảy ra.

Quá trình phân tích trên đã bỏ sót một yếu tố then chốt của trò chơi đồng thời, đó là người chơi không thể dự đoán chính xác hành động của đối thủ. Về mặt hình thức, điều này có nghĩa là hai bên có thể áp dụng một chiến lược ngẫu nhiên nào đó. Ý tưởng này không đứng vững trong ngữ cảnh trò chơi tuần tự, vì bất kể người đi trước chọn ngẫu nhiên hành động như thế nào, người đi sau luôn có thể quan sát chính xác hành động đó và đáp trả một cách có chủ đích. Nhưng đối với trò chơi đồng thời, sự mơ hồ chiến lược do chiến lược ngẫu nhiên mang lại sẽ khiến đối thủ không thể khắc chế hiệu quả hành động của mình.

???+ example "Ví dụ (tiếp)"
    Trong trò chơi oẳn tù tì, nếu người chơi $1$ chọn ngẫu nhiên đều một trong ba hành động búa, kéo, bao, thì tùy theo hành động của người chơi $2$, lợi ích mà người chơi $1$ có thể nhận được là
    
    $$
    \dfrac{1}{3}(0,1,-1)^T + \dfrac{1}{3}(-1,0,1)^T + \dfrac{1}{3}(1,-1,0)^T = (0,0,0)^T.
    $$
    
    Lúc này, bất kể người chơi $2$ chọn hành động nào, lợi ích kỳ vọng của người chơi $1$ luôn là $0$. Điều này rõ ràng tốt hơn việc chọn một hành động cố định một cách tất định.

Từ đây, ta đưa ra khái niệm chiến lược hỗn hợp.

???+ abstract "Chiến lược hỗn hợp"
    Trong trò chơi đồng thời, **chiến lược hỗn hợp** (mixed strategy), gọi tắt là **chiến lược**, của người chơi $i$ là một hàm $s_i:A_i\to[0,1]$ thỏa mãn $\sum_{a_i\in A_i}s_i(a_i)=1$. Nói cách khác, chiến lược $s_i$ là một phân phối xác suất trên tập hành động $A_i$ của người chơi $i$. Tập hợp tất cả các chiến lược hỗn hợp của người chơi $i$ được ký hiệu là $S_i=\Delta(A_i)$, trong đó $\Delta(A_i)$ biểu thị tập hợp tất cả các phân phối xác suất trên $A_i$. Nếu $s_i$ là một phân phối xác suất suy biến, tức tồn tại $a\in A_i$ sao cho $s_i(a)=1$, thì chiến lược $s_i$ còn được gọi là **chiến lược thuần túy** (pure strategy).

Lợi ích của chiến lược hỗn hợp chính là kỳ vọng của lợi ích từng hành động đơn lẻ:

$$
v(s_1,s_2) = \sum_{a_1\in A_1}\sum_{a_2\in A_2}s_1(a_1)s_2(a_2)v(a_1,a_2).
$$

Khi coi mỗi hành động đơn lẻ như chiến lược thuần túy tương ứng, ta có thể nhúng tập hành động $A_i$ vào tập chiến lược (hỗn hợp) $S_i$, và $v(s_1,s_2)$ định nghĩa ở trên có thể xem là sự mở rộng của $v(a_1,a_2)$ từ $A_1\times A_2$ lên $S_1\times S_2$.

### Định lý von Neumann

Sau khi đưa vào chiến lược hỗn hợp, kết quả thu được từ tư tưởng Maximin và tư tưởng Minimax là nhất quán với nhau; nhờ vậy, kết quả của trò chơi đồng thời có tổng bằng không cũng được xác định duy nhất.

???+ note "Định lý (von Neumann)"
    Trong trò chơi đồng thời có tổng bằng không cho phép chiến lược hỗn hợp, nếu cả hai bên đều áp dụng chiến lược tối ưu, thì lợi ích lớn nhất của người chơi $1$ là
    
    $$
    w = \max_{s_1\in S_1}\min_{s_2\in S_2} v(s_1,s_2) = \min_{s_2\in S_2}\max_{s_1\in S_1} v(s_1,s_2),
    $$
    
    và lợi ích lớn nhất của người chơi $2$ là $-w$.

??? note "Chứng minh"
    Đặt $w = \max_{s_1\in S_1}\min_{s_2\in S_2} v(s_1,s_2)$. Xét bài toán tối thiểu hóa ở lớp trong: vì $v(s_1,s_2)=\sum_{a_2\in A_2}s_2(a_2)v(s_1,a_2)$, nên $\min_{s_2\in S_2}v(s_1,s_2)=\min_{a_2\in A_2}v(s_1,a_2)$, và chiến lược thuần túy tương ứng với nghiệm tối ưu của vế sau chính là một nghiệm tối ưu của vế trước. Do đó, ta có $w = \max_{s_1\in S_1}\min_{a_2\in A_2} v(s_1,a_2)$. Tiếp theo, đưa vào biến phụ $u$, bài toán có thể viết lại thành
    
    $$
    w = \max_{u,s_1} u \text{ subject to }u \le \min_{a_2\in A_2} v(s_1,a_2).
    $$
    
    Ràng buộc này tương đương với $u\le v(s_1,a_2)$ đúng với mọi $a_2\in A_2$. Cuối cùng, thay định nghĩa của chiến lược hỗn hợp $s_1$ và biểu thức của hàm lợi ích $v(s_1,a_2)$ vào, bài toán gốc tương đương với [bài toán quy hoạch tuyến tính](../linear-programming.md)
    
    $$
    (P) \qquad
    \begin{aligned}
    w = \max_{u,s_1}\; & u\\
    \text{subject to }& \sum_{a_1\in A_1}s_1(a_1)v(a_1,a_2) \ge u,~\forall a_2\in A_2,\\
    & \sum_{a_1\in A_1}s_1(a_1) = 1,\\
    & s_1(a_1) \ge 0,~\forall a_1\in A_1.
    \end{aligned}
    $$
    
    Bài toán này hiển nhiên khả thi và hàm mục tiêu bị chặn, nên tồn tại nghiệm tối ưu. Theo [nguyên lý đối ngẫu](../linear-programming.md#nguyên-lý-đối-ngẫu), giá trị tối ưu của nó bằng giá trị tối ưu của bài toán đối ngẫu:
    
    $$
    (D) \qquad
    \begin{aligned}
    w = \min_{t,s_2}\; & t\\
    \text{subject to }&\sum_{a_2\in A_2}s_2(a_2)v(a_1,a_2) \le t,~\forall a_1\in A_1,\\
    &\sum_{a_2\in A_2}s_2(a_2) = 1,\\
    &s_2(a_2)\ge 0,~\forall a_2\in A_2.
    \end{aligned}
    $$
    
    Lặp lại các bước ở trên, bài toán này tương đương với $\min_{s_2\in S_2}\max_{s_1\in S_1}v(s_1,s_2)$. Định lý được chứng minh.

Chiến lược tối ưu của hai bên tạo thành một [cân bằng Nash](https://en.wikipedia.org/wiki/Nash_equilibrium) của trò chơi này. Nghĩa là, giả sử cả hai bên đều chọn chiến lược tối ưu trong cân bằng, thì không có người chơi nào có thể thu được lợi ích lớn hơn một cách nghiêm ngặt bằng cách đơn phương lệch khỏi chiến lược cân bằng.

### Quy về bài toán quy hoạch tuyến tính

Chứng minh của định lý von Neumann đồng thời cũng chỉ ra phương pháp giải trò chơi đồng thời có tổng bằng không. Gọi $n$ và $m$ lần lượt là số hành động mà người chơi $1$ và $2$ có thể thực hiện. Cho ma trận lợi ích $V\in\mathbf R^{n\times m}$ của người chơi $1$, ta có thể giải bài toán quy hoạch tuyến tính sau:

$$
\begin{aligned}
w = \max_{(u,s)\in\mathbf R\times\mathbf R^n}\; & u\\
\text{subject to }& V^Ts \ge u\mathbf 1,\\
& \mathbf 1^Ts = 1,\\
& s \ge 0.
\end{aligned}
$$

Đây là bài toán quy hoạch tuyến tính gồm $n+1$ biến và $m+1$ ràng buộc (không tính các ràng buộc không âm), có thể giải hiệu quả bằng [phương pháp đơn hình](../simplex.md). Vì $u$ có thể âm, trước hết có thể cộng cùng một hằng số $c$ vào tất cả các phần tử của $V$ để chúng đều dương, nhờ đó có thể yêu cầu $u\ge 0$; điều này không làm thay đổi chiến lược tối ưu, và lấy $w$ tìm được trừ đi $c$ sẽ ra giá trị của trò chơi gốc. Nghiệm tối ưu $s$ mà thuật toán thu được chính là chiến lược (hỗn hợp) tối ưu của người chơi $1$. Để tìm chiến lược tối ưu của người chơi $2$, chỉ cần lấy các biến đối ngẫu (tức giá bóng — shadow price) của nghiệm tối ưu bài toán này từ bảng đơn hình.

### Bài tập

-   [Luogu P4232 无意识之外的捉迷藏](https://www.luogu.com.cn/problem/P4232)

## Tài liệu tham khảo và chú thích

-   [Zero-sum game - Wikipedia](https://en.wikipedia.org/wiki/Zero-sum_game)
-   [Minimax theorem - Wikipedia](https://en.wikipedia.org/wiki/Minimax_theorem)
