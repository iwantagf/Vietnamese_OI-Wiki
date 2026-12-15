## Mô tả

Cho một string $s$ có độ dài $n$, hãy tìm tất cả các cặp $(i, j)$ sao cho substring $s[i \dots j]$ là một string đối xứng (palindrome). Một string $t$ là string đối xứng khi $t = t_{\text{rev}}$ (trong đó $t_{\text{rev}}$ là string đảo ngược của $t$).

## Giải thích

Rõ ràng trong trường hợp xấu nhất có thể có tới $O(n^2)$ substring đối xứng, do đó thoạt nhìn có vẻ như bài toán này không thể giải bằng thuật toán tuyến tính.

Tuy nhiên, thông tin về các string đối xứng có thể được biểu diễn theo **một cách gọn nhẹ hơn**: với mỗi vị trí $i = 0 \dots n - 1$, ta tìm hai giá trị $d_1[i]$ và $d_2[i]$. Hai giá trị này lần lượt biểu thị số lượng string đối xứng có độ dài lẻ và độ dài chẵn nhận vị trí $i$ làm tâm. Ở một góc nhìn khác, chúng cũng biểu thị độ dài bán kính của string đối xứng dài nhất có tâm tại vị trí $i$ (cả hai bán kính $d_1[i]$ và $d_2[i]$ đều là số lượng ký tự tính từ vị trí $i$ đến vị trí ngoài cùng bên phải của string đối xứng).

Ví dụ, string $s = \mathtt{abababc}$ có ba string đối xứng độ dài lẻ nhận $s[3] = b$ làm tâm, bán kính của string đối xứng dài nhất là $3$, tức là $d_1[3] = 3$:

$$
a\ \overbrace{b\ a\ \underset{s_3}{b}\ a\ b}^{d_1[3]=3}\ c
$$

String $s = \mathtt{cbaabd}$ có hai string đối xứng độ dài chẵn nhận $s[3] = a$ làm tâm, bán kính của string đối xứng dài nhất là $2$, tức là $d_2[3] = 2$:

$$
c\ \overbrace{b\ a\ \underset{s_3}{a}\ b}^{d_2[3]=2}\ d
$$

Vì vậy, ý tưởng mấu chốt là: nếu có một string đối xứng độ dài $l$ nhận vị trí $i$ làm tâm, thì ta cũng có các string đối xứng độ dài $l - 2$, $l - 4$, v.v. nhận $i$ làm tâm. Do đó, hai mảng $d_1[i]$ và $d_2[i]$ đã đủ để biểu diễn toàn bộ thông tin về mọi substring đối xứng trong string.

Một sự thật đáng kinh ngạc là tồn tại một thuật toán có độ phức tạp tuyến tính và đủ đơn giản để tính hai "mảng tính chất đối xứng" $d_1[]$ và $d_2[]$ nêu trên. Trong bài viết này, chúng ta sẽ mô tả chi tiết thuật toán đó.

## Cách giải

Nhìn chung, bài toán này có nhiều cách giải: áp dụng Hash string, bài toán có thể giải trong thời gian $O(n \log n)$, còn khi sử dụng Suffix Array và LCA nhanh, bài toán có thể giải trong thời gian $O(n)$.

Nhưng thuật toán được mô tả ở đây đơn giản hơn **một cách áp đảo**, đồng thời có hằng số nhỏ hơn về cả độ phức tạp thời gian lẫn không gian. Thuật toán này được **Glenn K. Manacher** đề xuất vào năm 1975.

## Thuật toán naive { #thuật-toán-ngây-thơ }

Để tránh gây hiểu nhầm trong phần trình bày sau, ở đây chúng ta sẽ chỉ rõ thế nào là "thuật toán naive".

Thuật toán hoạt động như sau: với mỗi vị trí tâm $i$, sau khi so sánh một cặp ký tự tương ứng, bất cứ khi nào có thể, thuật toán sẽ thử tăng đáp án thêm $1$.

Thuật toán này khá chậm: nó chỉ có thể tính đáp án trong thời gian $O(n^2)$.

Cài đặt của thuật toán naive như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        vector<int> d1(n), d2(n);
        for (int i = 0; i < n; i++) {
          d1[i] = 1;
          while (0 <= i - d1[i] && i + d1[i] < n && s[i - d1[i]] == s[i + d1[i]]) {
            d1[i]++;
          }
        
          d2[i] = 0;
          while (0 <= i - d2[i] - 1 && i + d2[i] < n &&
                 s[i - d2[i] - 1] == s[i + d2[i]]) {
            d2[i]++;
          }
        }
        ```
    
    === "Python"
        ```python
        d1 = [0] * n
        d2 = [0] * n
        for i in range(0, n):
            d1[i] = 1
            while 0 <= i - d1[i] and i + d1[i] < n and s[i - d1[i]] == s[i + d1[i]]:
                d1[i] += 1
        
            d2[i] = 0
            while 0 <= i - d2[i] - 1 and i + d2[i] < n and s[i - d2[i] - 1] == s[i + d2[i]]:
                d2[i] += 1
        ```

## Thuật toán Manacher

Ở đây chúng tôi chỉ trình bày thuật toán tìm tất cả các substring đối xứng độ dài lẻ, tức là chỉ tính $d_1[]$; thuật toán tìm tất cả các substring đối xứng độ dài chẵn (tức là tính mảng $d_2[]$) chỉ cần chỉnh sửa đôi chút trên cơ sở này.

Để tính toán nhanh chóng, ta duy trì **biên $[l, r]$** của substring đối xứng nằm ngoài cùng bên phải nhất đã tìm thấy (tức là string đối xứng có giá trị $r$ lớn nhất, trong đó $l$ và $r$ lần lượt là vị trí biên trái và biên phải của string đối xứng đó). Ban đầu, ta đặt $l = 0$ và $r = -1$ (*-1* cần phân biệt với chỉ số đánh số ngược, ở đây có thể là bất kỳ số âm nào, chỉ nhằm mục đích thuận tiện khi khởi tạo vòng lặp).

### Quy trình

Bây giờ giả sử ta cần tính $d_1[i]$ cho vị trí $i$ tiếp theo, trong khi tất cả các giá trị $d_1[]$ trước đó đã được tính xong. Ta sẽ tính theo các bước sau:

-   Nếu $i$ nằm ngoài substring đối xứng hiện tại, tức là $i > r$, thì ta gọi thuật toán naive.

    Do đó, ta sẽ liên tục tăng $d_1[i]$, đồng thời ở mỗi bước kiểm tra xem substring hiện tại $[i - d_1[i] \dots i + d_1[i]]$ ($d_1[i]$ biểu thị độ dài bán kính, tương tự cho phần dưới) có phải là string đối xứng hay không. Nếu ta tìm thấy cặp ký tự tương ứng đầu tiên khác nhau, hoặc chạm tới biên của $s$, thuật toán sẽ dừng lại. Trong cả hai trường hợp, ta đều đã tính xong $d_1[i]$. Sau đó, vẫn cần nhớ cập nhật $(l, r)$.

-   Bây giờ xét trường hợp $i \le r$. Ta sẽ thử tận dụng một số thông tin từ các giá trị $d_1[]$ đã tính trước đó. Trước tiên, lấy đối xứng vị trí $i$ qua tâm của substring đối xứng $(l, r)$, tức là ta thu được $j = l + (r - i)$. Bây giờ hãy xét giá trị $d_1[j]$. Vì vị trí $j$ đối xứng với vị trí $i$, ta **hầu như luôn** có thể đặt $d_1[i] = d_1[j]$. Hình minh họa cho ý tưởng này như sau (có thể coi string đối xứng có tâm tại $j$ được "sao chép" sang vị trí có tâm tại $i$):

    $$
    \ldots\
    \overbrace{
        s_l\ \ldots\
        \underbrace{
            s_{j-d_1[j]+1}\ \ldots\ s_j\ \ldots\ s_{j+d_1[j]-1}
        }_\text{palindrome}\
        \ldots\
        \underbrace{
            s_{i-d_1[j]+1}\ \ldots\ s_i\ \ldots\ s_{i+d_1[j]-1}
        }_\text{palindrome}\
        \ldots\ s_r
    }^\text{palindrome}\
    \ldots
    $$

    Tuy nhiên, có một **trường hợp hóc búa** cần được xử lý đúng đắn: khi string đối xứng "bên trong" chạm tới biên của string đối xứng "bên ngoài", tức là $j - d_1[j] + 1 \le l$ (hoặc nói cách khác, $i + d_1[j] - 1 \ge r$). Vì tính đối xứng bên ngoài phạm vi của string đối xứng "bên ngoài" không được đảm bảo, nên việc đặt trực tiếp $d_1[i] = d_1[j]$ sẽ không chính xác: ta không có đủ thông tin để khẳng định rằng string đối xứng tại vị trí $i$ có cùng độ dài.

    Trên thực tế, để xử lý đúng trường hợp này, ta nên "cắt bớt" độ dài của string đối xứng, tức là đặt $d_1[i] = r - i + 1$. Sau đó ta sẽ chạy thuật toán naive để thử tăng giá trị $d_1[i]$ nhiều nhất có thể.

    Hình minh họa cho trường hợp này như sau (string đối xứng có tâm tại $j$ đã bị cắt bớt để nằm gọn trong string đối xứng "bên ngoài"):

    $$
    \ldots\
    \overbrace{
        \underbrace{
            s_l\ \ldots\ s_j\ \ldots\ s_{j+(j-l)}
        }_\text{palindrome}\
        \ldots\
        \underbrace{
            s_{i-(r-i)}\ \ldots\ s_i\ \ldots\ s_r
        }_\text{palindrome}
    }^\text{palindrome}\
    \underbrace{
        \ldots \ldots \ldots \ldots \ldots
    }_\text{try moving here}
    $$

    Hình minh họa cho thấy, mặc dù string đối xứng có tâm tại $j$ có thể dài hơn đến mức vượt ra ngoài string đối xứng "bên ngoài", nhưng tại vị trí $i$, ta chỉ có thể tận dụng phần nằm hoàn toàn bên trong string đối xứng "bên ngoài" của nó. Tuy nhiên đáp án tại vị trí $i$ có thể lớn hơn giá trị này, do đó tiếp theo ta sẽ chạy thuật toán naive để thử mở rộng nó ra ngoài string đối xứng "bên ngoài", tức là vùng được đánh dấu "try moving here".

Cuối cùng, vẫn cần nhắc lại rằng ta phải nhớ cập nhật cặp giá trị $(l, r)$ sau khi tính xong mỗi $d_1[i]$.

Đồng thời, xin nhắc lại một lần nữa: thuật toán tính mảng string đối xứng độ dài chẵn $d_2[]$ hoàn toàn tương tự với thuật toán tính mảng string đối xứng độ dài lẻ $d_1[]$ nêu trên.

## Độ phức tạp của thuật toán Manacher

Vì khi tính đáp án tại một vị trí cụ thể ta luôn chạy thuật toán naive, nên thoạt nhìn việc thuật toán này có độ phức tạp thời gian tuyến tính là điều không hiển nhiên.

Tuy nhiên, phân tích kỹ hơn cho thấy thuật toán này có độ phức tạp tuyến tính. Ở đây chúng ta cần lưu ý rằng [thuật toán tính Z-function](./z-func.md) khá tương đồng với thuật toán này và cũng có độ phức tạp thời gian tuyến tính.

Thực tế, nhận thấy mỗi bước lặp của thuật toán naive đều làm $r$ tăng thêm $1$, và $r$ không bao giờ giảm trong suốt quá trình chạy thuật toán. Từ đó suy ra, thuật toán naive chỉ thực hiện tổng cộng $O(n)$ bước lặp.

Phần còn lại của thuật toán Manacher hiển nhiên cũng có độ phức tạp tuyến tính, do đó tổng độ phức tạp là $O(n)$.

## Cài đặt thuật toán Manacher

### Xét từng trường hợp

Để tính $d_1[]$, ta có đoạn mã sau:

=== "C++"
    ```cpp
    vector<int> d1(n);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
      int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
      while (0 <= i - k && i + k < n && s[i - k] == s[i + k]) {
        k++;
      }
      d1[i] = k--;
      if (i + k > r) {
        l = i - k;
        r = i + k;
      }
    }
    ```

=== "Python"
    ```python
    d1 = [0] * n
    l, r = 0, -1
    for i in range(0, n):
        k = 1 if i > r else min(d1[l + r - i], r - i + 1)
        while 0 <= i - k and i + k < n and s[i - k] == s[i + k]:
            k += 1
        d1[i] = k
        k -= 1
        if i + k > r:
            l = i - k
            r = i + k
    ```

Đoạn mã tính $d_2[]$ rất tương tự, nhưng có một chút khác biệt trong các biểu thức số học:

=== "C++"
    ```cpp
    vector<int> d2(n);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
      int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
      while (0 <= i - k - 1 && i + k < n && s[i - k - 1] == s[i + k]) {
        k++;
      }
      d2[i] = k--;
      if (i + k > r) {
        l = i - k - 1;
        r = i + k;
      }
    }
    ```

=== "Python"
    ```python
    d2 = [0] * n
    l, r = 0, -1
    for i in range(0, n):
        k = 0 if i > r else min(d2[l + r - i + 1], r - i + 1)
        while 0 <= i - k - 1 and i + k < n and s[i - k - 1] == s[i + k]:
            k += 1
        d2[i] = k
        k -= 1
        if i + k > r:
            l = i - k - 1
            r = i + k
    ```

### Xử lý đồng nhất

Mặc dù trong quá trình giảng giải và phần cài đặt trên chúng ta tách riêng việc tính $d_1[]$ và $d_2[]$, nhưng thực tế có thể dùng một mẹo để gộp chung việc tính toán cả hai thành việc tính $d_1[]$.

Cho một string $s$ độ dài $n$, ta chèn ký tự phân cách $\#$ vào $n + 1$ khoảng trống của nó, từ đó tạo thành string $s'$ có độ dài $2n + 1$. Ví dụ, với string $s = \mathtt{abababc}$, string tương ứng sẽ là $s' = \mathtt{\#a\#b\#a\#b\#a\#b\#c\#}$.

Đối với các dấu $\#$ nằm giữa các chữ cái, ý nghĩa thực tế của chúng là các "khoảng trống" tương ứng trong $s$. Còn hai dấu $\#$ ở hai đầu là để thuận tiện cho việc cài đặt.

Nhận thấy rằng sau khi tính $d_1[]$ trên $s'$, đối với một vị trí $i$, substring đối xứng dài nhất được mô tả bởi $d_1[i]$ chắc chắn phải kết thúc bằng $\#$ (nếu kết thúc bằng một chữ cái, vì hai bên chữ cái đó chắc chắn đều có một dấu $\#$ nên có thể mở rộng ra ngoài thêm một bước để được string dài hơn). Do đó, đối với một substring đối xứng cực đại có tâm là chữ cái trong $s$, giả sử độ dài của nó là $m + 1$, thì trong $s'$ nó tương ứng với một substring đối xứng cực đại có tâm là chữ cái tương ứng và độ dài $2m + 3$; còn đối với một substring đối xứng cực đại có tâm là khoảng trống trong $s$, giả sử độ dài của nó là $m$, thì trong $s'$ nó tương ứng với một substring đối xứng cực đại có tâm là dấu $\#$ biểu thị khoảng trống tương ứng và độ dài $2m + 1$ (trong cả hai trường hợp trên $m$ đều là số chẵn, nhưng tính chất này đúng hay không cũng không ảnh hưởng đến kết luận). Tổng hợp các quan sát trên và qua một chút tính toán, ta dễ dàng thu được rằng trong $s'$, $d_1[i]$ biểu thị **tổng độ dài cộng một** của substring đối xứng cực đại nhận vị trí tương ứng làm tâm trong $s$.

Kết luận trên đã thiết lập mối liên hệ giữa $d_1[]$ của $s'$ với $d_1[]$ và $d_2[]$ của $s$.

Vì cách xử lý đồng nhất này về bản chất chính là tìm $d_1[]$ của $s'$, nên sau khi có được $s'$, đoạn mã sẽ giống hệt đoạn mã tính $d_1[]$ ở mục trên.

## Bài tập luyện tập

-   [UVa #11475 "Extend to Palindrome"](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=2470)
-   [\[Đội tuyển Quốc gia\] String đối xứng kép dài nhất](https://www.luogu.com.cn/problem/P4555)
-   [CF1326D2. Labyrinth](https://codeforces.com/contest/1326/problem/D2)

**Trang này được dịch chủ yếu từ bài viết [Нахождение всех подпалиндромов](http://e-maxx.ru/algo/palindromes_count) và bản dịch tiếng Anh của nó là [Finding all sub-palindromes in $O(N)$](https://cp-algorithms.com/string/manacher.html). Trong đó, bản tiếng Nga thuộc giấy phép Public Domain + Leave a Link; bản tiếng Anh thuộc giấy phép CC-BY-SA 4.0.**
