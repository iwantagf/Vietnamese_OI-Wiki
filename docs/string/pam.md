## Định nghĩa

Cây đối xứng (EER Tree, Palindromic Tree, còn được gọi là Palindrome Automaton) là một cấu trúc dữ liệu hiệu quả có thể lưu trữ tất cả các substring đối xứng trong một string. Nó được Mikhail Rubinchik và Arseny M. Shur công bố lần đầu vào năm 2015. Lấy cảm hứng từ các cấu trúc dữ liệu hậu tố string như Suffix Tree, việc sử dụng cây đối xứng có thể giải quyết một cách đơn giản và hiệu quả hàng loạt bài toán liên quan đến string đối xứng.

## Cấu trúc

Cây đối xứng có hình dạng đại khái như sau

![](./images/pam-1.svg)

Tương tự như các automaton khác, cây đối xứng cũng được cấu thành từ các cạnh chuyển và liên kết hậu tố (con trỏ fail), mỗi nút đều có thể đại diện cho một substring đối xứng.

Vì độ dài string đối xứng được chia thành chẵn và lẻ, ta có thể chèn một ký tự không nằm trong bảng chữ cái (như `'#'`) làm ký tự phân cách giống như trong Manacher để độ dài tất cả các string đối xứng đều trở thành số lẻ, nhưng làm vậy quá rườm rà. Có cách nào tốt hơn không?

Câu trả lời tất nhiên là có. Cách tốt hơn là dựng hai cây: một cây chứa các nút tương ứng với các substring đối xứng có độ dài lẻ, và cây còn lại chứa các nút tương ứng với các substring đối xứng có độ dài chẵn.

Giống như các automaton khác, con trỏ fail của một nút trỏ đến nút tương ứng với hậu tố đối xứng dài nhất của string đối xứng mà nút này đại diện; tuy nhiên, cạnh chuyển không biểu thị việc thêm một ký tự vào sau string đối xứng của nút ban đầu, mà biểu thị việc thêm cùng một ký tự vào cả phía trước và phía sau string đối xứng của nút ban đầu (không khó hiểu, vì cần đảm bảo string được lưu trữ là string đối xứng).

Chúng ta cũng cần duy trì độ dài `len` của substring đối xứng tương ứng trên mỗi nút; thông tin này đảm bảo ta có thể dễ dàng xây dựng cây đối xứng.

## Xây dựng

Cây đối xứng có hai trạng thái khởi tạo, lần lượt đại diện cho các string đối xứng có độ dài $-1, 0$. Ta có thể gọi chúng là gốc lẻ và gốc chẵn. Chúng không biểu diễn bất kỳ string thực tế nào mà chỉ tồn tại như các trạng thái khởi tạo, tương tự như nút gốc của các automaton khác.

Con trỏ fail của gốc chẵn trỏ tới gốc lẻ, còn ta không quan tâm đến con trỏ fail của gốc lẻ, vì gốc lẻ không thể bị mất khớp (trạng thái tiếp theo chuyển từ gốc lẻ có độ dài $1$, tức một ký tự đơn lẻ, chắc chắn là substring đối xứng).

Tương tự Suffix Automaton (SAM), ta xây dựng cây đối xứng theo cách tăng dần.

Xét sau khi đã xây dựng xong cây đối xứng cho $p-1$ ký tự đầu tiên, ta thêm ký tự ở vị trí $p$ trong string gốc vào automaton.

Ta bắt đầu từ nút tương ứng với substring đối xứng dài nhất kết thúc tại ký tự trước đó, liên tục đi theo con trỏ fail cho đến khi tìm được một nút thỏa mãn $s_{p}=s_{p-len-1}$, tức là ký tự liền trước substring đối xứng tương ứng với nút này giống với ký tự cần thêm.

Dưới đây là hình vẽ trong bài báo gốc

![](./images/pam-2.svg)

Đi theo con trỏ fail để tìm nút tương ứng với `A`, sau đó thêm `X` vào hai bên, ta sẽ thu được string đối xứng hiện tại (tức `XAX`). Rất rõ ràng, nút này chính là nút trên cây tương ứng với substring đối xứng dài nhất kết thúc tại $p$. (Đồng thời, lúc này ưu thế của nút có độ dài $-1$ được thể hiện: nếu không có `X` nào khớp, điều kiện khớp sẽ trở thành $s_p=s_p$ tại cùng một vị trí, từ đó tự nhiên thu được nút đại diện cho ký tự `X`.) Nếu nút này chưa tồn tại, ta cần tạo mới.

Sau đó ta còn cần tìm con trỏ fail cho nút vừa tạo mới. Cách làm cụ thể tương tự quá trình trên: liên tục nhảy theo con trỏ fail xuất phát từ `A`, ta sẽ tìm được hậu tố đối xứng dài nhất `XBX` của `XAX`, rồi gán nút tương ứng làm đối tượng mà con trỏ fail trỏ tới.

Rõ ràng nút này không cần tạo mới: $len_B$ ký tự đầu và $len_B$ ký tự cuối của `A` giống nhau và đều là `B`; hai đầu của $len_B$ ký tự đầu theo tính đối xứng của string đối xứng đều là `X`, còn phía sau được ấn định là `X`, do đó nút `XBX` chắc chắn đã được chứa sẵn trong cây.

Nếu con trỏ fail không khớp được, ta nối nó tới nút có độ dài $0$; hiển nhiên điều này là hợp lệ (vì nó là hậu tố của mọi nút).

## Chứng minh số lượng trạng thái tuyến tính

### Định lý

Đối với một string $s$, số lượng substring đối xứng phân biệt của nó nhiều nhất chỉ có $|s|$ string.

### Chứng minh

Xét phương pháp quy nạp toán học.

-   Khi $|s| =1$, $s$ chỉ có một ký tự, đồng thời cũng chỉ có một substring, và substring này là đối xứng, do đó kết luận đúng.

-   Khi $|s| >1$, đặt $t=sc$, trong đó $t$ biểu diễn string thu được sau khi thêm một ký tự $c$ vào cuối $s$, giả sử kết luận đúng với string $s$. Xét các substring đối xứng kết thúc tại ký tự cuối cùng $c$, giả sử đầu mút trái của chúng được sắp xếp từ nhỏ đến lớn là $l_1,l_2,\dots,l_k$. Vì $t[l_1..|t|]$ là string đối xứng, nên với mọi vị trí $l_1 \le p \le |t|$, ta có $t[p..|t|]=t[l_1..l_1+|t|-p]$. Do đó, với $1 < i \le k$, $t[l_i..|t|]$ đã từng xuất hiện trong $t[1..|t|-1]$. Vì vậy, mỗi lần thêm một ký tự, số lượng substring đối xứng phân biệt tăng thêm nhiều nhất $1$.

Theo quy nạp toán học, định lý trên đúng.

Do đó số lượng trạng thái của cây đối xứng là $O(|s|)$. Đối với mỗi trạng thái, nó thực chất chỉ đại diện cho một substring đối xứng phân biệt, tức là trạng thái chuyển đến nút này là duy nhất, vì vậy tổng số cạnh chuyển cũng là $O(|s|)$.

## Chứng minh tính đúng đắn

Lấy hình trên làm ví dụ, khi thêm ký tự hiện tại `X`, theo chứng minh số lượng trạng thái tuyến tính, ta chỉ cần tìm hậu tố đối xứng dài nhất chứa ký tự cuối cùng `X`, tức là `XAX`. Tiếp tục tìm hậu tố đối xứng dài nhất `XBX` của `XAX` để thiết lập liên kết hậu tố. Trạng thái tương ứng với `XBX` đã xuất hiện trong cây đối xứng, các hậu tố đối xứng chứa ký tự cuối cùng chính là `XAX`, bản thân `XBX` và tất cả tổ tiên của trạng thái tương ứng với nó trên cây fail.

Đối với việc xây dựng cây đối xứng cho $s$, đặt $n=|s|$, hiển nhiên các thao tác khác ngoài việc nhảy con trỏ fail đều là $O(n)$.

Khi thêm ký tự, trên cơ sở lần trước, mỗi lần nhảy fail thì độ sâu của nút tương ứng trên cây fail giảm đi $1$, còn sau khi nối fail thì độ sâu chỉ $+1$ (tuy nhiên khi fail bằng $0$ (tức đến $-1$ mới khớp), độ sâu tương đương với $+2$ trên nền $-1$).

Vì chỉ thêm $n$ ký tự nên tổng cộng chỉ tăng $n$ lần độ sâu, do đó nhiều nhất cũng chỉ nhảy fail $2n$ lần.

Vì vậy, độ phức tạp thời gian để xây dựng cây đối xứng cho $s$ là $O(|s|)$.

## Ứng dụng

### Số lượng substring đối xứng phân biệt { #số-lượng-xâu-con-đối-xứng-phân-biệt }

Từ chứng minh số lượng trạng thái tuyến tính, dễ thấy số lượng substring đối xứng phân biệt của một string bằng số lượng trạng thái của cây đối xứng (loại trừ hai trạng thái gốc lẻ và gốc chẵn).

### Số lần xuất hiện của substring đối xứng { #số-lần-xuất-hiện-của-xâu-con-đối-xứng }

Xây dựng cây đối xứng, sử dụng phương pháp thống kê số lần xuất hiện tương tự như Suffix Automaton.

Do trong quá trình xây dựng cây đối xứng, các nút vốn dĩ được chèn theo thứ tự Topo, nên ta chỉ cần duyệt ngược tất cả các trạng thái, cộng số lần xuất hiện của trạng thái hiện tại vào số lần xuất hiện của trạng thái tương ứng với con trỏ fail của nó là được.

Bài tập ví dụ: [「APIO2014」Palindrome](https://www.luogu.com.cn/problem/P3649)

Định nghĩa giá trị tồn tại của một substring thuộc $s$ là số lần substring đó xuất hiện trong $s$ nhân với độ dài của substring đó. Với string $s$ cho trước, hãy tìm giá trị tồn tại lớn nhất trong tất cả các substring đối xứng.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/pam/pam_1.cpp"
    ```

### Phân hoạch đối xứng tối tiểu

> Cho một string $s(1\le |s| \le 10^5)$, tìm $k$ nhỏ nhất sao cho tồn tại $s_1,s_2,\dots,s_k$ thỏa mãn $s_i(1\le i \le k)$ đều là string đối xứng, và string thu được khi nối lần lượt $s_1,s_2, \dots ,s_k$ lại bằng $s$.

Xét Quy hoạch động (DP), gọi $dp[i]$ là số đoạn phân hoạch nhỏ nhất của tiền tố độ dài $i$ của $s$, phép chuyển trạng thái chỉ cần duyệt tất cả các string đối xứng kết thúc tại ký tự thứ $i$:

$$
dp[i]=1+\min_{ s[j+1..i] \text{ là xâu đối xứng} } dp[j]
$$

Vì một string có thể có tối đa $O(n^2)$ substring đối xứng, thuật toán trên có độ phức tạp thời gian là $O(n^2)$, không thể chấp nhận được. Để tối ưu quá trình chuyển trạng thái, dưới đây đưa ra một số bổ đề.

Ký hiệu tiền tố độ dài $i$ của string $s$ là $pre(s,i)$, hậu tố độ dài $i$ là $suf(s,i)$.

Chu kỳ: Nếu $0< p \le |s|$, $\forall 1 \le i \le |s|-p,s[i]=s[i+p]$, ta gọi $p$ là một chu kỳ của $s$.

border: Nếu $0 \le r < |s|$, $pre(s,r)=suf(s,r)$, ta gọi $pre(s,r)$ là một border của $s$.

Quan hệ giữa chu kỳ và border: $t$ là border của $s$ khi và chỉ khi $|s|-|t|$ là chu kỳ của $s$.

???+ note "Chứng minh"
    Nếu $t$ là border của $s$, thì $pre(s,|t|)=suf(s,|t|)$, do đó $\forall 1\le i \le |t|, s[i]=s[|s|-|t|+i]$, vậy $|s|-|t|$ chính là chu kỳ của $s$.
    
    Nếu $|s|-|t|$ là chu kỳ của $s$, thì $\forall 1 \le i \le |s|-(|s|-|t|)=|t|,s[i]=s[|s|-|t|+i]$, do đó $pre(s,|t|)=suf(s,|t|)$, vậy $t$ là border của $s$.

#### Bổ đề 1

$t$ là hậu tố của string đối xứng $s$, $t$ là border của $s$ khi và chỉ khi $t$ là string đối xứng.

???+ note "Chứng minh"
    Với $1 \le i \le |t|$, do $s$ và $t$ là string đối xứng nên ta có $s[i]=s[|s|-i+1]=s[|s|-|t|+i]$, vậy $t$ là border của $s$.
    
    Với $1 \le i \le |t|$, do $t$ là border của $s$ nên $s[i]=s[|s|-|t|+i]$, do $s$ là string đối xứng nên $s[i]=s[|s|-i+1]$, suy ra $s[|s|-i+1]=s[|s|-|t|+i]$, vậy $t$ là string đối xứng.

Trong hình dưới đây, các vị trí cùng màu biểu thị các ký tự tương ứng giống nhau.

![](./images/pam-3.svg)

#### Bổ đề 2

$t$ là border của string $s$ ($|s|\le 2|t|$), $s$ là string đối xứng khi và chỉ khi $t$ là string đối xứng.

???+ note "Chứng minh"
    Nếu $s$ là string đối xứng, theo Bổ đề $1$, $t$ cũng là string đối xứng.
    
    Nếu $t$ là string đối xứng, vì $t$ là border của $s$ nên $\forall 1 \le i \le |t|, s[i]=s[|s|-|t|+i]=s[|s|-i+1]$, bởi $|s| \le 2|t|$ nên $s$ cũng là string đối xứng.

#### Bổ đề 3

$t$ là border của string đối xứng $s$, khi đó $|s|-|t|$ là chu kỳ của $s$; $|s|-|t|$ là chu kỳ nhỏ nhất của $s$ khi và chỉ khi $t$ là hậu tố đối xứng thực sự dài nhất của $s$.

#### Bổ đề 4

$x$ là một string đối xứng, $y$ là hậu tố đối xứng thực sự dài nhất của $x$, $z$ là hậu tố đối xứng thực sự dài nhất của $y$. Gọi $u,v$ lần lượt là các string thỏa mãn $x=uy, y=vz$, khi đó ta có ba tính chất sau:

1.  $|u| \ge |v|$;

2.  Nếu $|u| > |v|$, thì $|u| > |z|$;

3.  Nếu $|u| = |v|$, thì $u=v$.

![](./images/pam-4.svg)

???+ note "Chứng minh"
    1.  Theo hệ quả của Bổ đề $3$, $|u|=|x|-|y|$ là chu kỳ nhỏ nhất của $x$, $|v|=|y|-|z|$ là chu kỳ nhỏ nhất của $y$. Xét phản chứng: giả sử $|u| < |v|$, vì $y$ là hậu tố của $x$ nên $|u|$ vừa là chu kỳ của $x$, vừa là chu kỳ của $y$, trong khi $|v|$ là chu kỳ nhỏ nhất của $y$, mâu thuẫn. Vậy $|u| \ge |v|$.
    2.  Vì $y$ là border của $x$, nên $v$ là tiền tố của $x$. Đặt string $w$ thỏa mãn $x=vw$ (như hình dưới đây), trong đó $z$ là border của $w$. Xét phản chứng: giả sử $|u| \le |z|$, thì $|zu| \le 2|z|$, do đó theo Bổ đề $2$, $w$ là string đối xứng; theo Bổ đề $1$, $w$ là border của $x$. Lại có $|u| > |v|$ nên $|w| > |y|$, mâu thuẫn. Vậy $|u| > |z|$.
    3.  $u,v$ đều là tiền tố của $x$ và $|u|=|v|$, nên $u=v$.
    
    ![](./images/pam-5.svg)

#### Hệ quả

Tất cả các hậu tố đối xứng của $s$ sau khi sắp xếp theo độ dài có thể được chia thành $\log |s|$ đoạn cấp số cộng.

???+ note "Chứng minh"
    Giả sử độ dài tất cả các hậu tố đối xứng của $s$ được sắp xếp từ nhỏ đến lớn là $l_1,l_2,\dots,l_k$. Với mọi $2 \le i \le k-1$, nếu $l_{i}-l_{i-1}=l_{i+1}-l_{i}$, thì $l_{i-1},l_{i},l_{i+1}$ tạo thành một cấp số cộng. Ngược lại, $l_{i}-l_{i-1}\neq l_{i+1}-l_{i}$, theo Bổ đề $4$, ta có $l_{i+1}-l_{i}>l_{i}-l_{i-1}$, và $l_{i+1}-l_{i}>l_{i-1}$, suy ra $l_{i+1}>2l_{i-1}$. Do đó, nếu hiệu độ dài giữa hai cặp hậu tố đối xứng liền kề thay đổi, thì độ dài lớn nhất chắc chắn sẽ tăng gấp đôi so với độ dài nhỏ nhất. Hiển nhiên, việc tăng gấp đôi độ dài chỉ có thể xảy ra tối đa $O(\log |s|)$ lần, tức là độ dài các hậu tố đối xứng của $s$ có thể được chia thành $\log |s|$ đoạn cấp số cộng.

Hệ quả này cũng có thể chứng minh bằng cách sử dụng bổ đề chu kỳ yếu (Weak Periodicity Lemma), phân loại tất cả các border của hậu tố đối xứng dài nhất của $s$ theo độ dài $x$, với $x \in [2^0,2^1),[2^1,2^2),\dots,[2^k,n)$, rồi xét border dài nhất trong mỗi nhóm trong $\log |s|$ nhóm này. Chứng minh chi tiết có thể tham khảo bài giảng *Tuyển tập Thuật toán String* (《字符串算法选讲》) của Kim Sách (Jin Ce) và bài luận văn đội tuyển dự tuyển IOI Trung Quốc năm 2019 *Thuật toán liên quan đến bài toán truy vấn chu kỳ substring và ứng dụng* (《子串周期查询问题的相关算法及其应用》) của Trần Tôn Lập (Chen Sunli).

Với kết luận này, bây giờ ta có thể xem xét cách tối ưu phép chuyển trạng thái của $dp$.

#### Tối ưu hóa

Mỗi nút $u$ trên cây đối xứng cần duy trì thêm hai thông tin là $diff[u]$ và $slink[u]$. $diff[u]$ biểu thị hiệu độ dài giữa string đối xứng đại diện bởi nút $u$ và $fail[u]$, tức $len[u]-len[fail[u]]$. $slink[u]$ biểu thị nút $v$ đầu tiên gặp được khi nhảy ngược theo $fail$ từ $u$ sao cho $diff[v] \neq diff[u]$, tức là nút có độ dài nhỏ nhất trong cấp số cộng chứa $u$.

Theo kết luận đã chứng minh ở trên, nếu nhảy lên trên theo con trỏ $slink$, mỗi khi thêm một ký tự vào cuối, ta chỉ cần nhảy lên $O(\log |s|)$ lần. Do đó, ta có thể tính tổng (trong bài toán gốc là $\min$) giá trị $dp$ của tất cả các string đối xứng được biểu diễn bởi một cấp số cộng và lưu vào nút tương ứng với string đối xứng dài nhất.

$g[v]$ biểu thị tổng giá trị $dp$ của cấp số cộng chứa $v$, với $v$ là nút có độ dài lớn nhất trong cấp số cộng này, thì $g[v]=\sum_{slink[x]=slink[v]} dp[i-len[x]]$, ở đây $i$ là chỉ số đang được duyệt hiện tại.

Dưới đây ta xét cách cập nhật mảng $g$ và mảng $dp$. Lấy hình dưới làm ví dụ, giả sử hiện tại đang duyệt đến ký tự thứ $i$, nút tương ứng trên cây đối xứng là $x$. $g[x]$ là tổng giá trị $dp$ tại ba vị trí màu cam (string đối xứng ngắn nhất $slink[x]$ được tính vào cấp số cộng tiếp theo). Vị trí xuất hiện gần nhất trước đó của $fail[x]$ là $i-diff[x]$ (kết thúc tại $i-diff[x]$), các giá trị $dp$ mà $g[fail[x]]$ bao gồm là các vị trí màu xanh lam. Do đó, $g[x]$ thực chất bằng $g[fail[x]]$ cộng thêm giá trị $dp$ của một vị trí dư ra, vị trí dư ra đó là $i-(len[slink[x]]+diff[x])$. Cuối cùng dùng $g[x]$ để cập nhật cho $dp[i]$, phần đóng góp của cấp số cộng này đã tính xong; tiếp tục nhảy $slink[x]$ và lặp lại quá trình này. Cách cài đặt cụ thể có thể tham khảo code bài tập ví dụ.

![](./images/pam-6.svg)

Cuối cùng, tính đúng đắn của cách làm trên phụ thuộc vào tính chất: nếu $x$ và $fail[x]$ thuộc cùng một cấp số cộng, thì vị trí xuất hiện gần nhất trước đó của $fail[x]$ là $i-diff[x]$.

???+ note "Chứng minh"
    Theo Bổ đề $1$, $fail[x]$ là border của $x$, do đó nó xuất hiện tại $i-diff[x]$.
    
    Giả sử $fail[x]$ xuất hiện tại vị trí $j$ trong khoảng $(i-diff[x],i)$. Vì $x$ và $fail[x]$ thuộc cùng một cấp số cộng nên $2|fail[x]| \ge |x|$. Phần $fail[x]$ dư ra và $fail[x]$ tại vị trí $i-diff[x]$ có phần giao nhau, gọi phần giao đó là $w$, đặt string $u$ thỏa mãn $uw=fail[x]$. Bằng cách chứng minh tương tự Bổ đề $1$, ta có thể chứng minh $w$ là string đối xứng, và tiền tố $s[i-len[x]+1..j]=uwu$ của $x$ cũng là string đối xứng, điều này mâu thuẫn với việc $fail[x]$ là tiền tố (hậu tố) đối xứng dài nhất của $x$.

Bài tập ví dụ: [Codeforces 932G Palindrome Partition](https://codeforces.com/problemset/problem/932/G)

Cho một string $s$, yêu cầu chia $s$ thành $t_1, t_2, \dots, t_k$, trong đó $k$ là số chẵn và $t_i=t_{k-i+1}$, hỏi có bao nhiêu cách chia như vậy.

??? note "Lời giải"
    Dựng string $t= s[0]s[n - 1]s[1]s[n - 2]s[2]s[n - 3] \dots s[n / 2 - 1]s[n / 2]$, bài toán tương đương với việc tìm số cách phân hoạch đối xứng chẵn của $t$. Chỉ cần đổi công thức chuyển trạng thái ở trên thành dạng tính tổng và chỉ cập nhật mảng $dp$ tại các vị trí chẵn. Độ phức tạp thời gian $O(n \log n)$, độ phức tạp không gian $O(n)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/pam/pam_2.cpp"
    ```

## Bài tập ví dụ

-   [String đối xứng kép dài nhất](https://www.luogu.com.cn/problem/P4555)

-   [Diễn tập cổ vũ](https://www.luogu.com.cn/problem/P1659)

-   [「SHOI2011」Đối xứng gấp đôi](https://www.luogu.com.cn/problem/P4287)

-   [HDU 5421 Victor and String](https://acm.hdu.edu.cn/showproblem.php?pid=5421)

-   [CodeChef Palindromeness](https://www.codechef.com/LTIME23/problems/PALPROB)

## Tài liệu tham khảo

-   [EERTREE: An Efficient Data Structure for Processing Palindromes in Strings](https://arxiv.org/pdf/1506.04862)

-   [Palindromic tree](http://adilet.org/blog/palindromic-tree/)

-   Tuyển tập luận văn đội tuyển dự tuyển IOI Trung Quốc năm 2017 — *Cây đối xứng và ứng dụng* (回文树及其应用), Ông Văn Đào (Weng Wentao)

-   Tuyển tập luận văn đội tuyển dự tuyển IOI Trung Quốc năm 2019 — *Thuật toán liên quan đến bài toán truy vấn chu kỳ substring và ứng dụng* (子串周期查询问题的相关算法及其应用), Trần Tôn Lập (Chen Sunli)

-   *Tuyển tập Thuật toán String* (字符串算法选讲), Kim Sách (Jin Ce)

-   [A bit more about palindromes](https://codeforces.com/blog/entry/19193)

-   [A Subquadratic Algorithm for Minimum Palindromic Factorization](https://arxiv.org/pdf/1403.2431.pdf)
