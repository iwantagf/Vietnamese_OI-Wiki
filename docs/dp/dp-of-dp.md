author: Hope666666

## Giới thiệu

Bài viết này sẽ giới thiệu tư tưởng của DP of DP, và thông qua hai bài tập ví dụ để minh họa cách áp dụng kỹ thuật này vào các bài toán cụ thể.

## Ý tưởng

"DP of DP" chỉ kỹ thuật trong quy hoạch động: trừu tượng hóa quá trình giải bài toán con (thường cũng là một bài toán DP) thành một Deterministic Finite Automaton (DFA), sau đó thiết kế một tầng DP mới dựa trên automaton này.

Kỹ thuật này chủ yếu được áp dụng cho một lớp các bài toán **đếm dãy**, **xác suất** hoặc **kỳ vọng**. Một bài toán điển hình có cấu trúc như sau:

-   Cho tập ký tự $\Sigma$ và một tập hợp các "dãy hợp lệ" có độ dài $n$ trên tập ký tự đó, ký hiệu là $A\subseteq\Sigma^n$. Tùy theo tập ký tự, dãy có thể là string nhị phân, dãy số, dãy trạng thái, v.v.
-   Với mỗi dãy cụ thể $s\in\Sigma^n$, ta có thể dùng quy hoạch động để kiểm tra xem nó có hợp lệ hay không (tức là $s\in A$), tính trọng số của nó hoặc tìm một giá trị liên quan.
-   Cuối cùng, ta muốn thống kê số lượng tất cả các dãy trong tập $A$, tổng trọng số, giá trị kỳ vọng, v.v.

Khi đó, việc duyệt tất cả các dãy là bất khả thi. Vì vậy, ta xem xét trừu tượng hóa quá trình "kiểm tra một dãy có hợp lệ hay không" (tức là DP tầng trong) thành một [Deterministic Finite Automaton](../misc/fsm.md#ô-tô-mát-hữu-hạn-đơn-định) (DFA). Tổng quát, với một dãy cố định $s\in\Sigma^n$, hàm trạng thái của DP tầng trong có thể biểu diễn là $g(i,x;s)$, tức là giá trị của một đại lượng nào đó khi đã xử lý xong tiền tố độ dài $i$ của dãy $s$ và các thành phần trạng thái khác là $x$. Tương ứng, công thức chuyển trạng thái của DP tầng trong là

$$
g(i,\cdot;s) = G(g(i-1,\cdot;s),s_i).
$$

Nói cách khác, hàm $g(i,\cdot;s)$ được xác định duy nhất bởi hàm trước đó $g(i-1,\cdot;s)$ và ký tự hiện tại $s_i$. Nếu coi hàm $g(i,\cdot;s)$ là một trạng thái của automaton, thì công thức chuyển trạng thái của DP tầng trong chính là một phép chuyển của automaton. Do đó, automaton $(Q,\Sigma,\delta,q_0,F)$ tương ứng với DP tầng trong có cấu trúc như sau:

-   Tập trạng thái $Q$ là tập hợp tất cả các hàm $g(i,\cdot;s)$ có thể có tương ứng với mọi $s\in\Sigma^n$ và $i=0,1,\cdots,n$;
-   Hàm chuyển trạng thái $\delta:Q\times\Sigma\to Q$ chính là $G$ trong công thức chuyển trạng thái của DP tầng trong;
-   Trạng thái bắt đầu $q_0$ thường rất hiển nhiên, chính là trạng thái khởi tạo của DP tầng trong;
-   Tập trạng thái kết thúc (chấp nhận) $F$ tương ứng với tất cả các dãy hợp lệ $s\in A$.

Bản thân hàm $g(i,\cdot;s)$ có thể khá phức tạp, do đó khi xử lý các bài toán cụ thể, ta thường cần dùng [Nén trạng thái](./state.md) hoặc kết hợp tối tiểu hóa DFA để thu gọn không gian trạng thái. Đây cũng là lý do chính giúp DP of DP giảm đáng kể độ phức tạp thời gian và không gian so với DP vét cạn.

Sau khi trừu tượng hóa DP tầng trong thành DFA, ta có thể thiết kế một tầng DP mới trên DFA này để giải bài toán gốc, gọi là DP tầng ngoài. Để dễ trình bày, lấy bài toán đếm đơn giản làm ví dụ. Hàm trạng thái của DP tầng ngoài được định nghĩa là $f(i,q)$, tức là số lượng tiền tố độ dài $i$ đi đến trạng thái $q\in Q$ trong DFA. Công thức chuyển trạng thái của nó là

$$
f(i,q) = \sum_{c\in\Sigma}\sum_{q'\in Q:\delta(q',c)=q} f(i-1,q').
$$

Giá trị khởi tạo tất nhiên là $f(0,q_0)=1$, còn đáp án cuối cùng cần tìm thường có thể tính dễ dàng dựa trên $\{f(n,q):q\in F\}$. DP tầng ngoài thực chất là một trường hợp đặc biệt của [Quy hoạch động trên DAG](./dag.md).

## Bài tập ví dụ

Hai bài tập ví dụ sau đây sẽ minh họa chi tiết cách làm chung của DP of DP.

### Ví dụ 1

???+ example "[Hero meet devil](https://www.luogu.com.cn/problem/P10614)"
    Cho một string $S$ trên bảng chữ cái `ACGT`, với $|S|\le 15$. Với mỗi $0\leq i \leq |S|$, hãy tìm xem có bao nhiêu string $T$ có độ dài $m$ trên bảng chữ cái `ACGT` thỏa mãn độ dài dãy con chung dài nhất (Longest Common Subsequence, LCS) của $T$ và $S$ bằng $i$.

??? note "Lời giải"
    Ban đầu ta sẽ nghĩ đến một hàm DP: gọi $f_{i,j}$ là số cách chọn string $T$ có độ dài $i$ sao cho độ dài dãy con chung dài nhất với $S$ bằng $j$. Nhưng cách này không thể chuyển trạng thái được; ta nhận thấy vấn đề chính là ta không biết dãy con chung dài nhất đó tương ứng với những ký tự nào.
    
    Xét quá trình tìm dãy con chung dài nhất cơ bản. Gọi $g_{i,j}$ là độ dài dãy con chung dài nhất của $i$ ký tự đầu của $T$ và $j$ ký tự đầu của $S$, khi đó ta có
    
    $$
    g_{i,j} = \max\{g_{i-1,j},g_{i,j-1},g_{i-1,j-1}+[T_i=S_j]\}.
    $$
    
    Ta nhận thấy rằng với một $i$ cố định, chỉ cần lưu lại giá trị tại mỗi vị trí của mảng một chiều $g_i$ là có thể duy trì chính xác trạng thái dãy con chung dài nhất hiện tại giữa $S$ và $i$ ký tự đầu của $T$. Vì độ dài của $S$ chỉ là $15$, ta thấy ý tưởng này là khả thi.
    
    Do đó, đặt lại trạng thái $f_{i,x}$ là số cách chọn string $T$ có độ dài $i$ sao cho mảng DP với $S$ (tức là $g_i$) có trạng thái là $x$. Hàm DP này thoạt nhìn có vẻ rất nhiều trạng thái, nhưng vì $g_{i,j}-g_{i,j-1}\in\{0,1\}$, ta có thể duy trì mảng hiệu của $g_i$, khi đó số trạng thái chỉ là $2^{|S|}$.
    
    Bây giờ xét cách chuyển trạng thái. Dễ thấy nếu ta biết mảng $g_i$ và biết ký tự $T_{i+1}$, ta có thể thông qua công thức chuyển LCS cơ bản (tức phương trình DP ở trên) để tính ra $g_{i+1}$. Như vậy, bài toán LCS cơ bản trở thành DP tầng trong giúp chuyển trạng thái cho $f$.
    
    Vì vậy, ta duyệt $T_{i+1}$, tính ra trạng thái $x'$ sau khi chuyển từ $x$, rồi cộng $f_{i,x}$ vào $f_{i+1,x'}$ là có thể hoàn thành bước chuyển trạng thái của DP tầng ngoài. Cuối cùng, ta ghi nhận $\textit{ans}_i$ là đáp án cho độ dài LCS bằng $i$; duyệt qua mọi trạng thái $x$, cộng $f_{m,x}$ vào $\textit{ans}_{\operatorname{popcount}(x)}$ là xong.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/dp-of-dp/dp-of-dp_1.cpp"
    ```

### Ví dụ 2

???+ example "[\[ZJOI2019\] Mạt chược](https://loj.ac/p/3042)"
    Giả sử bộ bài mạt chược có $n$ giá trị khác nhau, mỗi giá trị có $4$ lá bài. Định nghĩa một *bộ ba (mặt tử)* là ba lá bài có giá trị liên tiếp $i,i+1,i+2$ (sảnh/thuận tử) hoặc ba lá bài có cùng giá trị $i,i,i$ (bộ ba giống nhau/khắc tử), và một *đôi* là hai lá bài cùng giá trị $i,i$. Một dãy các lá bài mạt chược được gọi là *ù (hú)* khi và chỉ khi nó (xem như một đa tập hợp) có thể tách thành bốn bộ ba và một đôi, hoặc bảy đôi khác nhau. Cho trước $13$ lá bài ban đầu, $4n-13$ lá bài còn lại được xáo trộn ngẫu nhiên với xác suất đều nhau rồi bốc lần lượt. Hỏi kỳ vọng cần bốc thêm bao nhiêu lá bài nữa để thỏa mãn điều kiện tồn tại một dãy con có thể ù, đáp án lấy phần dư theo modulo $998244353$.

??? note "Lời giải"
    Trước hết, đối với một bộ bài trên tay, ta chỉ cần quan tâm đến số lượng của mỗi loại bài mà không cần quan tâm đến thứ tự của chúng. Do đó, với bất kỳ tiền tố nào của một bộ bài, ta đều có thể chuyển nó thành một dãy có độ dài $n$, mỗi vị trí nhận giá trị từ $0\sim 4$. Ban đầu, số lượng bài loại $i$ là $a_i$, điều này tương đương với việc giới hạn số thứ $i$ trong dãy, $x_i$, chỉ có thể nhận giá trị nguyên trong đoạn $[a_i,4]$. Lưu ý rằng dãy sau khi chuyển đổi không xét đến thứ tự bốc bài, nhưng dãy bài mạt chược trong đề bài lại có xét thứ tự.
    
    Gọi $X$ là số lần bốc bài tối thiểu để có thể ù. Việc tính trực tiếp kỳ vọng $\mathbf E[X]$ khá khó khăn, ta có thể xét phép biến đổi sau. Gọi $h_i$ là số cách chọn ra $i$ lá bài từ số bài còn lại (các lá khác nhau của cùng một loại bài được coi là phân biệt) sao cho **chưa ù**. Vì trong dãy bài mạt chược tương ứng, $i$ lá bài này chắc chắn nằm trước $(4n-13-i)$ lá bài còn lại, nhưng thứ tự nội bộ của $i$ lá bài này và $(4n-13-i)$ lá bài còn lại là tùy ý, nên số lượng dãy bài mạt chược mà khi chỉ bốc $i$ lá đầu tiên vẫn không thể ù là
    
    $$
    h_i\cdot i!(4n-13-i)!.
    $$
    
    Vì tổng số dãy bài mạt chược là $(4n-13)!$, nên xác suất để chỉ bốc $i$ lá đầu tiên mà không thể ù là
    
    $$
    \mathbf P[X>i] = \dfrac{h_i\cdot i!(4n-13-i)!}{(4n-13)!}.
    $$
    
    Sử dụng công thức tổng đuôi (tail-sum formula), ta thu được kỳ vọng cần tìm
    
    $$
    \mathbf E[X] = \sum_{i=0}^\infty\mathbf P[X>i] = 1 + \sum_{i=1}^{4n-13}\dfrac{h_i\cdot i!(4n-13-i)!}{(4n-13)!}.
    $$
    
    Đến đây, bài toán quy về cách tính $h_i$. Ta sử dụng phương pháp DP of DP để giải quyết vấn đề này.
    
    Trước tiên, xét DP tầng trong, tức là dùng quy hoạch động để kiểm tra xem một dãy (sau khi chuyển đổi) có tương ứng với một bộ bài có thể ù hay không. Trường hợp bảy đôi khá dễ, ta tập trung thảo luận dạng ù thứ nhất. Để làm điều đó, gọi $g_{0/1,i,j,k}$ là số lượng bộ ba tối đa khi đã xử lý xong $i$ loại bài đầu tiên, còn dư lại $j$ cặp $(i-1,i)$ và $k$ lá bài $i$, trong trạng thái chưa có / đã có đôi (tương ứng $0/1$). Nếu thực hiện DP trên một dãy và kết quả cuối cùng $g_{1,n}$ có chứa một số lớn hơn hoặc bằng $4$, thì dãy đó có thể ù.
    
    Phép chuyển trạng thái của DP này khá phức tạp. Ta chia thành hai bước để thảo luận. Bước thứ nhất, xét phép chuyển của $g_{0/1,i}$. Điều này tương đương với việc: nếu thêm $x_i$ lá bài giá trị $i$ vào thế bài hiện tại mà không tạo thêm đôi mới, thì số lượng bộ ba sẽ chuyển đổi như thế nào. Rõ ràng, nếu muốn sau khi thêm $x_i$ lá bài giá trị $i$, ta thu được $\ell$ sảnh, $j$ cặp $(i-1,i)$ và $k$ lá $i$ lẻ, thì ta phải chuyển từ $(g_{0/1,i-1})_{\ell,j}$ sang (lựa chọn này tránh lãng phí một cách tối đa), và dùng số bài còn lại $(x_i-\ell-j-k)$ để ghép thành nhiều khắc tử nhất có thể. Duyệt hết mọi khả năng, ta thu được công thức chuyển trạng thái sau:
    
    $$
    \tilde G(g_{0/1,i-1}, x_i)_{j,k} = \max\left\{(g_{0/1,i-1})_{\ell,j} + \ell + \left\lfloor\dfrac{x_i-\ell-j-k}{3}\right\rfloor:\ell+j+k\le x_i\right\}.
    $$
    
    Bước thứ hai, xét tiếp trường hợp cần tạo thành đôi. Khi thêm $x_i$ lá bài giá trị $i$, có ba phép chuyển như sau:
    
    -   Chuyển $g_{0,i-1}$ cộng thêm $x_i$ lá bài sang $g_{0,i}$;
    -   Chuyển $g_{1,i-1}$ cộng thêm $x_i$ lá bài sang $g_{1,i}$;
    -   Nếu $x_i\ge 2$, chuyển $g_{0,i-1}$ cộng thêm $x_i-2$ lá bài sang $g_{1,i}$.
    
    Từ đó, ta đã thu được toàn bộ các phép chuyển để từ $g_{i-1}$ thêm $x_i$ lá bài tạo thành $g_i$.
    
    Sau khi giải quyết xong phép chuyển trạng thái của DP tầng trong, ta có thể xây dựng **automaton ù bài**. Phép chuyển của automaton chính là phép chuyển của DP tầng trong nêu trên, và ta còn cần xét cách biểu diễn mỗi trạng thái của automaton. Mỗi trạng thái tương ứng với một bộ giá trị có thể có của $g_i$. Nó có ba chiều $(0/1,j,k)$. Vì các cặp $(i-1,i)$ và lá $i$ được giữ lại ở hai chiều $j$ và $k$ đều dùng để tạo thành sảnh trong tương lai, mà ba sảnh giống hệt nhau luôn có thể xếp lại thành ba khắc tử, nên ta chỉ cần xét nhu cầu tạo thành không quá $2$ sảnh giống nhau, tức là mỗi loại chỉ cần giữ lại không quá $2$, nghĩa là $j,k\in\{0,1,2\}$. Do đó, $g_i$ có thể biểu diễn dưới dạng một mảng $2\times 3\times 3$. Ngoài ra, để duy trì kiểu ù bảy đôi, ta còn cần thêm một bộ đếm cho mỗi trạng thái để biểu thị số lượng đôi tối đa có thể ghép được hiện tại.
    
    Miền giá trị của mỗi phần tử trong mảng $g_i$ có thể là $\{-\infty\}\cup\mathbf N$, tuy nhiên vì số lượng bộ ba lớn hơn hoặc bằng $4$ đều là ù bài, nên ta có thể giới hạn giá trị mỗi phần tử không vượt quá $4$. Do một dãy đã ù khi thêm bất kỳ lá bài nào vào vẫn là dãy ù, ta có thể vận dụng tư tưởng tối tiểu hóa DFA để nén toàn bộ các trạng thái ù thành một trạng thái duy nhất. Vì vậy, đối với các trạng thái chưa ù, giá trị tại mỗi vị trí trong $g_1$ chỉ cần xét $\{-\infty\}\cup\{0,1,2,3\}$, còn giá trị tại mỗi vị trí trong $g_0$ là $\{-\infty\}\cup\{0,1,2,3,4\}$. Khi cài đặt, $-\infty$ được biểu diễn bằng $-1$.
    
    Dẫu vậy, tổng số trạng thái có thể có vẫn còn rất lớn, lên tới $1+7\times 5^9\times 6^9$ loại. Việc liệt kê hết chúng là không thực tế. Thực ra, đại đa số các khả năng này sẽ không bao giờ thực sự xuất hiện trong automaton ù bài. Để tránh phải xét các trạng thái không tồn tại trên thực tế, ta có thể vận dụng tư tưởng BFS, bắt đầu từ trạng thái khởi tạo, mở rộng từng bước một và dừng lại ở trạng thái ù bài. Automaton thu được theo cách này chỉ có $N = 2092$ trạng thái.
    
    Cuối cùng, xét cách DP trên automaton ù bài (tức là DP tầng ngoài). Gọi $f_{i,j,k}$ là số cách khi đã xử lý xong $i$ loại bài đầu tiên, bốc tổng cộng $j$ lá bài và đi tới trạng thái số $k$ trên automaton ù bài. Khi chuyển trạng thái, duyệt số lá bài bốc thêm $0\leq t\leq 4-a_i$, trong đó $a_i$ là số lá bài giá trị $i$ có trong $13$ lá bài ban đầu; nhân số cách trước đó với số cách chọn $t$ lá bài từ $4-a_i$ lá bài là $\dbinom{4-a_i}{t}$, rồi cộng dồn lại. Một cách hình thức, ta có:
    
    $$
    f_{i,j+t,k'} \gets f_{i,j+t,k'} + \dbinom{4-a_i}{t}f_{i-1,j,k}.
    $$
    
    Trong đó, $k'=\delta(k,a_i+t)$ biểu thị trạng thái sau khi thêm $a_i+t$ lá bài vào trạng thái $k$ của automaton. Sau khi DP tầng ngoài kết thúc, ta có thể tính được số cách bốc $i$ lá bài mà vẫn chưa ù, tức là
    
    $$
    h_i=\sum_{k\notin F} f_{n,i,k},
    $$
    
    với $F$ là tập hợp các trạng thái ù bài. Thay vào biểu thức đã nêu ở trên, ta sẽ thu được kỳ vọng cần tìm.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/dp/code/dp-of-dp/dp-of-dp_2.cpp"
    ```

## Bài tập luyện tập

-   [CF979E Kuro and Topological Parity](https://codeforces.com/problemset/problem/979/E)
-   [\[TJOI2018\] Du viên hội (游园会)](https://loj.ac/p/2575)
-   [\[NOI2022\] Loại bỏ sỏi (移除石子)](https://loj.ac/p/3848)
