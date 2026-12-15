Bài viết này trình bày về bài toán xử lý cực trị lịch sử trên đoạn bằng Segment Tree được thầy Cát (吉如一 - Ji Ruyi) đề cập trong [Luận văn đội tuyển quốc gia năm 2016](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2016%E8%AE%BA%E6%96%87%E9%9B%86.pdf).

## Cực trị trên đoạn

Nói một cách tổng quát, thao tác cực trị trên đoạn là việc lấy $\max$ hoặc $\min$ toàn bộ các số trong đoạn $[l,r]$ với $x$, tức là $a_i=\max(a_i,x)$ hoặc $a_i=\min(a_i,x)$.

???+ note "[HDU5306 Gorgeous Sequence](https://acm.hdu.edu.cn/showproblem.php?pid=5306)"
    Duy trì một dãy số $a$, thực hiện các thao tác sau:
    
    1.  `0 l r t` $\forall l\le i\le r,~ a_i=\min(a_i,t)$.
    2.  `1 l r` In ra $\max\limits_{i=l}^r a_i$.
    3.  `2 l r` In ra $\sum\limits_{i=l}^r a_i$.
    
    Gồm nhiều bộ test, đảm bảo $T\le 100,~\sum n,\sum m\le 10^6$.

Lấy $\min$ trên đoạn đồng nghĩa với việc chỉ thay đổi những số lớn hơn $t$. Do đó, đối tượng của thao tác này không còn là toàn bộ đoạn nữa, mà là «những số lớn hơn $t$ trong đoạn này». Từ đó ta có ý tưởng sau: mỗi nút duy trì giá trị lớn nhất $Max$, giá trị lớn thứ hai $Se$, tổng trên đoạn $Sum$ và số lượng giá trị lớn nhất $Cnt$. Tiếp theo ta xét thao tác lấy $\min$ trên đoạn với $t$:

1.  Nếu $Max\le t$, hiển nhiên giá trị $t$ này không có ý nghĩa gì, trả về ngay;
2.  Nếu $Se<t < Max$, khi đó $t$ có thể cập nhật giá trị lớn nhất trong đoạn hiện tại. Vậy ta cộng thêm $Cnt(t-Max)$ vào tổng trên đoạn, sau đó cập nhật $Max$ thành $t$ và gắn một nhãn (tag).
3.  Nếu $t\le Se$, lúc này ta nhận thấy không biết có bao nhiêu số bị ảnh hưởng bởi việc cập nhật. Vì vậy chiến lược của chúng ta là đệ quy thẳng xuống các nút con để xử lý, sau đó cập nhật thông tin lên trên.

Độ phức tạp của thuật toán này là bao nhiêu? Sử dụng phương pháp phân tích thế năng (potential analysis) có thể chứng minh được độ phức tạp là $O(m\log n)$. Quá trình phân tích chi tiết xem trong luận văn.

```cpp
--8<-- "docs/ds/code/seg-beats/seg-beats_1.cpp"
```

???+ note "[BZOJ4695 Tuyển thủ nữ giả tạo nhất](https://loj.ac/p/6565)"
    Duy trì một dãy số $a$, thực hiện các thao tác sau:
    
    1.  `1 l r x` $\forall l\le i\le r,~ a_i=a_i+x$.
    2.  `2 l r x` $\forall l\le i\le r,~ a_i=\max(a_i,x)$.
    3.  `3 l r x` $\forall l\le i\le r,~ a_i=\min(a_i,x)$.
    4.  `4 l r` In ra $\sum\limits_{i=l}^r a_i$.
    5.  `5 l r` In ra $\max\limits_{i=l}^r a_i$.
    6.  `6 l r` In ra $\min\limits_{i=l}^r a_i$.
    
    $n,m\le 5\times 10^5,~|a_i|\le 10^8$. Mọi thao tác loại $1$ có $|x|\le 10^3$, các thao tác còn lại thỏa mãn $|x|\le10^8$.

Với phương pháp tương tự, ta duy trì giá trị lớn nhất, lớn thứ hai, số lượng giá trị lớn nhất, giá trị nhỏ nhất, nhỏ thứ hai, số lượng giá trị nhỏ nhất và tổng trên đoạn. Ngoài các thông tin này, ta còn cần duy trì nhãn $\max$ trên đoạn, $\min$ trên đoạn và cộng trên đoạn. So với bài trước, điều này liên quan đến thứ tự đẩy nhãn xuống. Ta áp dụng chiến lược sau:

1.  Ta coi nhãn cộng trên đoạn có độ ưu tiên cao nhất, hai loại nhãn còn lại có vai trò ngang nhau.
2.  Khi cộng thêm một nhãn $v$ vào một nút, ngoài việc dùng $v$ để cập nhật thông tin phụ trợ và nhãn cộng trên đoạn của nút hiện tại, ta còn dùng $v$ này để cập nhật nhãn $\max$ trên đoạn và nhãn $\min$ trên đoạn.
3.  Khi lấy $\min$ một nút với $v$ (ở đây bỏ qua quá trình đệ quy vét cạn, giả sử nhãn thỏa mãn điều kiện để gắn), ngoài việc cập nhật thông tin phụ trợ, ta cần so sánh với nhãn $\max$ trên đoạn. Nếu $v$ nhỏ hơn nhãn $\max$ trên đoạn, thì tất cả các số cuối cùng đều sẽ biến thành $v$, do đó đổi luôn nhãn $\max$ trên đoạn thành $v$. Ngược lại thì bỏ qua.
4.  Thao tác lấy $\max$ trên đoạn với $v$ làm tương tự.

Khi duy trì thông tin, nếu chỉ có một hoặc hai số, có thể xảy ra sự trùng lặp tập giá trị, chẳng hạn một số vừa là giá trị lớn nhất vừa là giá trị nhỏ thứ hai, cần xử lý trường hợp đặc biệt này.

```cpp
--8<-- "docs/ds/code/seg-beats/seg-beats_2.cpp"
```

Thầy Cát đã chứng minh được độ phức tạp của thuật toán này là $O(m\log^2 n)$.

???+ note "Mzl loves segment tree"
    Cho hai dãy số $A,B$, ban đầu các số trong $B$ đều bằng $0$. Các thao tác cần duy trì là:
    
    1.  Lấy $\min$ trên đoạn đối với $A$
    2.  Lấy $\max$ trên đoạn đối với $A$
    3.  Cộng trên đoạn đối với $A$
    4.  Hỏi tổng trên đoạn của $B$
    
    Sau mỗi lần thực hiện thao tác, nếu giá trị của $A_i$ thay đổi thì cộng thêm $1$ vào $B_i$. $n,m\le 3\times 10^5$.

Trước tiên xét thao tác cộng trên đoạn đơn giản nhất. Chỉ cần $x\neq 0$ thì toàn bộ các số trong đoạn đều thay đổi, vì vậy chỉ cần cộng trên đoạn cho $B$ một lần là được.

Đối với thao tác lấy cực trị trên đoạn, ta nhận thấy việc gắn nhãn và đẩy nhãn tương ứng một-một với mảng $B$. Về bản chất, ta chia các số trong dãy thành ba loại: giá trị lớn nhất, giá trị nhỏ nhất, và không phải cực trị, rồi duy trì riêng biệt (chỉ là ta không dựng ra tập hợp cực trị cụ thể mà thôi, nhưng điều này không cản trở thao tác duy trì). Do đó khi gắn nhãn, ta nhân tiện cập nhật thông tin cho $B$ luôn (chú ý không phải gắn nhãn cho $B$! Mà là cập nhật thông tin!). Khi truy vấn, ta truy vấn trên $A$, lúc đẩy nhãn xuống thì nhân tiện cập nhật thông tin của $B$. Sau khi tìm được nút cần thiết, trả về thông tin của $B$ là xong. Bản chất của thao tác này là giao thông tin của cực trị cho $B$ duy trì. Ngoài ra vẫn phải xử lý vấn đề trùng lặp tập giá trị.

???+ note "[CTSN loves segment tree](https://www.luogu.com.cn/problem/U180387)"
    Duy trì hai dãy số $a,b$, thực hiện các thao tác sau:
    
    1.  `1 l r x` $\forall l\le i\le r,~ a_i=\min(a_i,x)$.
    2.  `2 l r x` $\forall l\le i\le r,~ b_i=\min(b_i,x)$.
    3.  `3 l r x` $\forall l\le i\le r,~ a_i=a_i+x$.
    4.  `4 l r x` $\forall l\le i\le r,~ b_i=b_i+x$.
    5.  `5 l r` In ra $\max\limits_{i=l}^r (a_i+b_i)$.
    
    $n,m\le 3\times 10^5,~|a_i|,|b_i|,|x|\le 10^9$.

Ta chia các ứng cử viên đáp án $A_i+B_i$ trong đoạn $[l,r]$ thành bốn loại: $A_i,B_i$ đều không phải giá trị lớn nhất trên đoạn của dãy $A,B$; $A_i$ là giá trị lớn nhất trên đoạn của dãy $A$ nhưng $B_i$ không phải giá trị lớn nhất trên đoạn của dãy $B$; $A_i$ không phải giá trị lớn nhất trên đoạn của dãy $A$ nhưng $B_i$ là giá trị lớn nhất trên đoạn của dãy $B$; $A_i,B_i$ đều là giá trị lớn nhất trên đoạn của dãy $A,B$. Ta có thể đặt lần lượt là $C_{0,0},C_{1,0},C_{0,1},C_{1,1}$. Ngoài ra ta duy trì bình thường giá trị lớn nhất và lớn thứ hai trên đoạn của dãy $A,B$. Khi đẩy nhãn cộng trên đoạn và nhãn $\min$ xuống, cách xử lý đối với giá trị lớn nhất và lớn thứ hai của $A,B$ giống hệt hai bài tập ví dụ trên. Nhãn $\min$ đối với $A$ sẽ ảnh hưởng đến $C_{1,1}$ và $C_{1,0}$, nhãn đối với $B$ sẽ ảnh hưởng đến $C_{1,1}$ và $C_{0,1}$. Phép cộng đối với $A,B$ thì sẽ ảnh hưởng đến cả $C_{0,0},C_{1,0},C_{0,1},C_{1,1}$. Chỉ cần chú ý các trường hợp biên khi $C_{0,0},C_{1,0},C_{0,1}$ không tồn tại là được (ví dụ đoạn $[i,i]$ chỉ có giá trị lớn nhất của $A,B$ và $C_{1,1}$ tồn tại).

Tiếp theo cần xét cách duy trì $C_{0,0},C_{1,0},C_{0,1},C_{1,1}$ khi pushup. Sau khi cập nhật giá trị lớn nhất của $A,B$, ta chia trường hợp dựa trên việc giá trị lớn nhất của $A,B$ ở nút con trái/phải có bằng giá trị lớn nhất của $A,B$ ở nút hiện tại hay không. Ta lấy nút con trái làm ví dụ để giải thích, nút con phải hoàn toàn tương tự:

-   Khi giá trị lớn nhất của $A,B$ ở nút con trái đều bằng giá trị lớn nhất của $A,B$ ở nút hiện tại, thì $C_{0,0},C_{1,0},C_{0,1},C_{1,1}$ của nút con trái sẽ lần lượt đóng góp vào $C_{0,0},C_{1,0},C_{0,1},C_{1,1}$ của nút hiện tại.
-   Khi giá trị lớn nhất của $A$ ở nút con trái bằng giá trị lớn nhất của $A$ ở nút hiện tại, nhưng giá trị lớn nhất của $B$ không bằng, thì $C_{1,0},C_{1,1}$ của nút con trái sẽ đóng góp vào $C_{1,0}$ của nút này, còn $C_{0,0},C_{0,1}$ sẽ đóng góp vào $C_{0,0}$ của nút này.
-   Khi giá trị lớn nhất của $A$ ở nút con trái không bằng giá trị lớn nhất của $A$ ở nút hiện tại, nhưng giá trị lớn nhất của $B$ bằng, thì $C_{0,1},C_{1,1}$ của nút con trái sẽ đóng góp vào $C_{0,1}$ của nút này, còn $C_{0,0},C_{1,0}$ sẽ đóng góp vào $C_{0,0}$ của nút này.
-   Khi giá trị lớn nhất của $A,B$ ở nút con trái đều không bằng giá trị lớn nhất của $A,B$ ở nút hiện tại, thì $C_{0,0},C_{1,0},C_{0,1},C_{1,1}$ của nút con trái chỉ đóng góp vào $C_{0,0}$ của nút này.

Kết quả truy vấn trên đoạn là $\max(C_{0,0},C_{1,0},C_{0,1},C_{1,1})$.

Do cần duy trì đồng thời phép $\min$ trên đoạn và phép cộng trên đoạn, nên độ phức tạp vẫn là $O(m\log^2 n)$.

```cpp
--8<-- "docs/ds/code/seg-beats/seg-beats_4.cpp"
```

### Tổng kết

Chương này đưa ra bốn bài tập ví dụ, lần lượt trình bày về cách duy trì thao tác cực trị trên đoạn cơ bản, xử lý độ ưu tiên của nhiều nhãn, tư tưởng phân loại tập số và duy trì nhiều phân loại. Về bản chất, tư tưởng cơ bản để xử lý cực trị trên đoạn là phân loại duy trì thông tin của tập số và gộp lại một cách hiệu quả. Chương tiếp theo sẽ tìm hiểu về bài toán cực trị lịch sử trên đoạn.

## Bài toán cực trị lịch sử

### Cực trị lịch sử không phải là Persistent { #cực-trị-lịch-sử-không-phải-là-bền-bỉ-persistent }

Lưu ý rằng bài toán cực trị lịch sử được nói đến trong chương này khác với cái gọi là cấu trúc dữ liệu persistent. Loại bài toán đặc biệt này được chúng tôi gọi là bài toán cực trị lịch sử. Bài toán cực trị lịch sử có thể chia làm ba loại.

#### Giá trị lớn nhất lịch sử

Nói một cách đơn giản, giá trị lớn nhất lịch sử của một vị trí là giá trị lớn nhất trong số các giá trị từng xuất hiện tại vị trí hiện tại. Định nghĩa một cách hình thức: ta định nghĩa một mảng phụ $B$, ban đầu hoàn toàn giống $A$. Sau mỗi thao tác trên $A$, ta lấy $\max$ trên toàn bộ mảng:

$$
\forall i\in[1,n],\ B_i=\max(B_i,A_i)
$$

Khi đó, ta gọi $B_i$ là giá trị lớn nhất lịch sử tại vị trí này.

#### Giá trị nhỏ nhất lịch sử

Định nghĩa tương tự giá trị lớn nhất lịch sử: sau mỗi thao tác trên $A$, ta lấy $\min$ trên toàn bộ mảng. Khi đó, ta gọi $B_i$ là giá trị nhỏ nhất lịch sử tại vị trí này.

#### Tổng các phiên bản lịch sử

Mảng phụ $B$ ban đầu toàn bộ bằng $0$. Sau mỗi thao tác, ta cộng dồn toàn bộ mảng $A$ vào mảng $B$:

$$
\forall i\in[1,n], \ B_i=B_i+A_i
$$

Ta gọi $B_i$ là tổng các phiên bản lịch sử tại vị trí $i$.

Tiếp theo, chúng ta sẽ chia bài toán cực trị lịch sử thành bốn loại để thảo luận.

### Các bài toán có thể xử lý bằng nhãn (tag)

???+ note "[Giám sát CPU](https://www.luogu.com.cn/problem/P4314)"
    Hai dãy số $A,B$ ban đầu giống nhau:
    
    1.  Gán đoạn trên $A$ bằng $x$
    2.  Cộng trên đoạn của $A$ thêm $x$
    3.  Hỏi $\max$ trên đoạn của $A$
    4.  Hỏi $\max$ trên đoạn của $B$
    
    Sau mỗi thao tác, ta đều thực hiện một lần cập nhật $\forall i\in [1,n],\ B_i=\max(B_i,A_i)$. $n,m\le 10^5$.

Trước tiên ta tạm không xét thao tác 1. Khi đó chỉ có thao tác cộng trên đoạn, ta duy trì nhãn $Add$ biểu thị giá trị được cộng thêm của đoạn hiện tại, nhãn này có thể giải quyết bài toán $\max$ trên đoạn. Tiếp theo xét $\max$ lịch sử trên đoạn. Ta định nghĩa nhãn $Pre$, ý nghĩa của nhãn này là: trong chu kỳ tồn tại của nhãn này, giá trị lớn nhất lịch sử của nhãn $Add$.

Định nghĩa này có thể hơi mơ hồ. Vì vậy trước tiên ta giải thích về chu kỳ tồn tại của nhãn. Một nhãn sẽ trải qua quá trình như sau:

1.  Được tạo ra tại nút $u$.
2.  Trong lúc nút $u$ tiếp nhận một số nhãn mới, gộp chung với các nhãn mới đó (chỉ các nhãn cùng loại).
3.  Nhãn của nút $u$ được đẩy xuống cho các con của $u$, nhãn của $u$ bị xóa sạch.

Ta coi khoảng thời gian từ khi bắt đầu bước 1 cho đến trước bước 3 chính là chu kỳ tồn tại của nhãn tại nút $u$. Khi hai nhãn gộp lại thành một nhãn, thì chu kỳ tồn tại của chúng cũng sẽ gộp lại (tức là lấy thời điểm tạo sớm hơn làm mốc bắt đầu chu kỳ tồn tại). Một cách nói tương đương là khoảng thời gian từ lần cuối cùng nhãn của nút này được đẩy xuống cho đến thời điểm hiện tại.

Tại sao phải định nghĩa chu kỳ tồn tại? Dựa vào khái niệm này, ta có thể chứng minh: trong chu kỳ tồn tại của nhãn tại một nút, các nút con của nó đều không xảy ra bất kỳ thay đổi nào và vẫn giữ nguyên trạng thái trước chu kỳ tồn tại này. Lý do rất đơn giản, vì trong khoảng thời gian này bạn không hề đẩy nhãn xuống.

Từ đó, bạn có thể đảm bảo rằng giá trị lớn nhất lịch sử của $Add$ trong chu kỳ tồn tại của nhãn hiện tại có thể được dùng để cập nhật lên nhãn và thông tin của các nút con. Bởi vì nhãn và thông tin của các nút con trong khoảng thời gian này đều chưa từng thay đổi. Vì vậy khi ta đẩy nhãn của $u$ xuống cho con $s$ của nó, không khó để nhận thấy:

$$
Pre_s=\max(Pre_s,Pre_u+Add_s),Add_s=Add_u+Add_s
$$

Việc cập nhật thông tin cũng tương tự, chỉ cần dùng nhãn tương ứng để cập nhật là được.

Tiếp theo, ta xét đến thao tác 1.

Thao tác gán trên đoạn sẽ biến tất cả các số thành cùng một số. Sau đó, dù là cộng trừ trên đoạn hay gán trên đoạn, các số trong toàn bộ đoạn vẫn giống hệt nhau (trừ khi bạn kết thúc chu kỳ tồn tại của nhãn hiện tại và đẩy nhãn xuống). Vì vậy ta có thể coi mọi nhãn sau lần gán trên đoạn đầu tiên đều là nhãn gán trên đoạn. Nói cách khác, chu kỳ tồn tại của một nhãn đại khái chia làm hai giai đoạn:

1.  Gộp một số nhãn thao tác cộng trừ, chưa từng tiếp nhận nhãn gán.
2.  Nhãn của thao tác gán, không còn cái gọi là nhãn cộng trừ nữa (nhãn cộng trừ được chuyển hóa thành nhãn gán).

Từ đó ta tách nhãn $Pre$ của nút này thành $(P_1,P_2)$. $P_1$ biểu thị nhãn cộng trừ lớn nhất ở giai đoạn thứ nhất; $P_2$ biểu thị nhãn gán lớn nhất ở giai đoạn thứ hai. Sử dụng phương pháp tương tự, ta có thể thực hiện đẩy nhãn và cập nhật thông tin cho chúng. Độ phức tạp thời gian là $O(m\log n)$ (bài toán này không có thao tác lấy cực trị trên đoạn với $x$ đâu nhé\~).

```cpp
--8<-- "docs/ds/code/seg-beats/seg-beats_3.cpp"
```
