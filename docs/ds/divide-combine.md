## Bài toán về đoạn

Chúng ta bắt đầu bằng một bài toán nhẹ nhàng:

> Cho một hoán vị từ $1$ đến $n$, ta gọi một khoảng có miền giá trị liên tiếp là một đoạn. Hỏi số lượng đoạn của một hoán vị. Ví dụ, các đoạn của $\{5 ,3 ,4, 1 ,2\}$ gồm: $[1,1],[2,2],[3,3],[4,4],[5,5],[2,3],[4,5],[1,3],[2,5],[1,5]$.

Nhìn vào bài toán này, có cảm giác cần phải duy trì tập hợp miền giá trị của các khoảng, độ phức tạp có vẻ không thân thiện lắm. Segment Tree có thể truy vấn xem một khoảng nào đó có phải là đoạn hay không, nhưng lại khó thống kê được số lượng đoạn.

Ở đây chúng ta giới thiệu một cấu trúc dữ liệu kỳ diệu — Cây phân-hợp (Divide-Combine Tree)!

## Đoạn liên tiếp

Trước khi giới thiệu cây phân-hợp, hãy đặt ra một số điều kiện tiên quyết. Do định nghĩa trong bài giảng của LCA hơi khó hiểu, để người đọc dễ tiếp thu hơn, dưới đây sẽ đưa ra một số định nghĩa không quá chặt chẽ về mặt hình thức (nhưng dễ hiểu hơn).

### Hoán vị và đoạn liên tiếp

**Hoán vị**: Định nghĩa một hoán vị $P$ bậc $n$ là một dãy có kích thước $n$, sao cho $P_i$ nhận tất cả các giá trị $1,2,\cdots,n$. Nói một cách hình thức hơn, hoán vị $P$ bậc $n$ là một tập hợp có thứ tự thỏa mãn:

1.  $|P|=n$.
2.  $\forall i,P_i\in[1,n]$.
3.  $\nexists i,j\in[1,n],P_i=P_j$.

    **Đoạn liên tiếp**: Đối với hoán vị $P$, định nghĩa đoạn liên tiếp $(P,[l,r])$ biểu thị một khoảng $[l,r]$ sao cho miền giá trị của $P_{l\sim r}$ là liên tiếp. Nói một cách hình thức hơn, đối với hoán vị $P$, đoạn liên tiếp biểu thị một khoảng $[l,r]$ thỏa mãn:

$$
(\nexists\ x,z\in[l,r],y\notin[l,r],\ P_x<P_y<P_z)
$$

Đặc biệt, khi $l>r$, ta coi đây là một đoạn liên tiếp rỗng, ký hiệu là $(P,\varnothing)$.

Gọi tập hợp tất cả các đoạn liên tiếp của hoán vị $P$ là $I_P$, và quy ước $(P,\varnothing)\in I_P$.

### Các phép toán trên đoạn liên tiếp

Đoạn liên tiếp phụ thuộc vào định nghĩa khoảng và miền giá trị, do đó có thể định nghĩa các phép toán giao, hợp, hiệu trên chúng.

Định nghĩa $A=(P,[a,b]),B=(P,[x,y])$, với $A,B\in I_P$. Khi đó quan hệ và phép toán giữa các đoạn liên tiếp có thể được biểu diễn như sau:

1.  $A\subseteq B\iff x\le a\wedge b\le y$.
2.  $A=B\iff a=x\wedge b=y$.
3.  $A\cap B=(P,[\max(a,x),\min(b,y)])$.
4.  $A\cup B=(P,[\min(a,x),\max(b,y)])$.
5.  $A\setminus B=(P,\{i|i\in[a,b]\wedge i\notin[x,y]\})$.

Thực chất các phép toán này chỉ là phép giao, hợp, hiệu tập hợp thông thường áp dụng lên khoảng mà thôi.

### Tính chất của đoạn liên tiếp

Một số tính chất hiển nhiên của đoạn liên tiếp. Ta định nghĩa $A,B\in I_P,A \cap B \neq \varnothing,A \notin B,B \notin A$, khi đó ta có $A\cup B,A\cap B,A\setminus B,B\setminus A\in I_P$.

Chứng minh? Bản chất của phép chứng minh chính là các phép toán giao, hợp, hiệu của tập hợp.

## Cây phân-hợp

Được rồi, bây giờ đi vào phần trọng tâm. Có lẽ bạn đã đoán ra, cây phân-hợp chính là một cái cây được tạo thành từ các đoạn liên tiếp. Nhưng cần biết rằng một hoán vị có thể có tới $O(n^2)$ đoạn liên tiếp, vì vậy chúng ta phải rút trích ra những đoạn liên tiếp cơ bản hơn để cấu thành nên cây phân-hợp.

### Đoạn nguyên thủy

Thực ra tên đầy đủ của định nghĩa này là **đoạn liên tiếp nguyên thủy**. Nhưng tác giả cho rằng gọi là đoạn nguyên thủy sẽ súc tích hơn.

Đối với hoán vị $P$, ta coi một đoạn nguyên thủy $M$ là đoạn trong tập $I_P$ sao cho không tồn tại đoạn liên tiếp nào giao với nó mà không chứa nó (hoặc bị nó chứa). Định nghĩa một cách hình thức, ta xét $X\in I_P$ thỏa mãn $\forall A\in I_P,\ X\cap A= (P,\varnothing)\vee X\subseteq A\vee A\subseteq X$.

Tập hợp tất cả các đoạn nguyên thủy là $M_P$. Hiển nhiên, $(P,\varnothing)\in M_P$.

Rõ ràng, giữa các đoạn nguyên thủy chỉ có quan hệ rời nhau hoặc bao hàm nhau. Hơn nữa, **một đoạn liên tiếp có thể được cấu thành từ vài đoạn nguyên thủy rời nhau**. Đoạn nguyên thủy lớn nhất chính là toàn bộ hoán vị ban đầu, nó bao hàm tất cả các đoạn nguyên thủy khác, do đó các đoạn nguyên thủy có thể tạo thành một cấu trúc dạng cây, gọi là **cây phân-hợp**. Nói một cách chặt chẽ hơn, cây phân-hợp của hoán vị $P$ được cấu thành từ **tất cả các đoạn nguyên thủy** của hoán vị $P$.

Nói suông nhiều định nghĩa như vậy mà không có hình minh họa thì không ổn. Xét hoán vị $P=\{9,1,10,3,2,5,7,6,8,4\}$. Cây phân-hợp cấu thành từ các đoạn nguyên thủy của nó như sau:

![p1](./images/div-com-1.svg)

Trong hình chúng ta chưa ghi chú rõ đoạn nguyên thủy. Mà trong hình **mỗi nút đều đại diện cho một đoạn nguyên thủy**. Chúng ta chỉ ghi chú miền giá trị của mỗi đoạn nguyên thủy. Ví dụ, đoạn nguyên thủy mà nút $[5,8]$ đại diện chính là $(P,[6,9])=\{5,7,6,8\}$. Từ đây nảy sinh một câu hỏi: **Nút phân và nút hợp là gì?**

### Nút phân và nút hợp

Ở đây chúng ta đưa ra định nghĩa trực tiếp trước, lát nữa sẽ thảo luận về tính đúng đắn của nó.

1.  **Khoảng miền giá trị**: Đối với một nút $u$, dùng $[u_l,u_r]$ để biểu thị khoảng miền giá trị của nút đó.
2.  **Dãy nút con**: Đối với một nút $u$ trên cây phân-hợp, giả sử các nút con của nó là một dãy **có thứ tự**, dãy này lấy các khoảng miền giá trị làm phần tử (một số đơn lẻ $x$ có thể hiểu là khoảng $[x,x]$). Ta gọi dãy này là dãy nút con, ký hiệu là $S_u$.
3.  **Hoán vị nút con**: Đối với một dãy nút con $S_u$, sau khi rời rạc hóa các phần tử của nó thành các số nguyên dương sẽ tạo thành một hoán vị gọi là hoán vị nút con. Ví dụ, đối với nút $[5,8]$, dãy nút con của nó là $\{[5,5],[6,7],[8,8]\}$, sắp xếp và đánh số các khoảng thì hoán vị nút con của nó là $\{1,2,3\}$; tương tự, hoán vị nút con của nút $[4,8]$ là $\{2,1\}$. Hoán vị nút con của nút $u$ ký hiệu là $P_u$.
4.  **Nút hợp**: Ta quy ước các nút có hoán vị nút con theo thứ tự tăng dần hoặc giảm dần là nút hợp. Nói một cách hình thức, nút thỏa mãn $P_u=\{1,2,\cdots,|S_u|\}$ hoặc $P_u=\{|S_u|,|S_u|-1,\cdots,1\}$ được gọi là nút hợp. **Nút lá không có hoán vị nút con, ta cũng coi nó là nút hợp**.
5.  **Nút phân**: Không phải nút hợp thì là nút phân.

Từ hình vẽ có thể thấy, chỉ có $[1,10]$ không phải là nút hợp. Vì hoán vị nút con của $[1,10]$ là $\{3,1,4,2\}$.

### Tính chất của nút phân và nút hợp

Tên gọi nút phân và nút hợp bắt nguồn từ tính chất của chúng. Trước hết ta có một tính chất rất hiển nhiên: đối với bất kỳ nút $u$ nào trong cây phân-hợp, hợp của các khoảng trong dãy nút con chính là khoảng miền giá trị của nút $u$. Tức là $\bigcup_{i=1}^{|S_u|}S_u[i]=[u_l,u_r]$.

Đối với một nút hợp $u$: bất kỳ **khoảng con** nào trong dãy nút con của nó đều tạo thành một **đoạn liên tiếp**. Nói một cách hình thức, $\forall S_u[l\sim r]$, ta có $\bigcup_{i=l}^rS_u[i]\in I_P$.

Đối với một nút phân $u$: bất kỳ khoảng con nào **có độ dài lớn hơn 1 (độ dài ở đây là số phần tử trong dãy nút con, không phải độ dài khoảng chỉ số)** trong dãy nút con của nó đều **không** tạo thành một **đoạn liên tiếp**. Nói một cách hình thức, $\forall S_u[l\sim r],l<r$, ta có $\bigcup_{i=l}^rS_u[i]\notin I_P$.

Tính chất của nút hợp không khó để chứng minh. Vì hoán vị nút con của nút hợp hoặc tăng dần, hoặc giảm dần, đồng thời các khoảng miền giá trị cũng nối tiếp nhau đầu cuối, do đó chỉ cần là một dãy con (khoảng) liên tiếp thì đều là một đoạn liên tiếp.

Đối với tính chất của nút phân có lẽ nhiều độc giả sẽ khó hiểu hơn: tại sao **bất kỳ** khoảng con nào có độ dài lớn hơn $1$ đều không tạo thành đoạn liên tiếp?

Sử dụng phương pháp phản chứng. Giả sử đối với một nút $u$, trong dãy nút con của nó có một khoảng **dài nhất** $S_u[l\sim r]$ tạo thành đoạn liên tiếp. Khi đó $A=\bigcup_{i=l}^rS_u[i]\in I_P$, điều này có nghĩa là $A$ là một đoạn nguyên thủy! (vì $A$ là đoạn dài nhất trong dãy nút con, nên không thể tìm được đoạn liên tiếp nào giao với nó mà không chứa nó). Như vậy bạn đã không sử dụng tất cả các đoạn nguyên thủy để dựng nên cây phân-hợp này. Mâu thuẫn.

### Dựng cây phân-hợp

Về việc dựng cây phân-hợp, LCA đã cung cấp một thuật toán tuyến tính [^ref1], dưới đây trình bày một thuật toán $O(n\log n)$ dễ hiểu hơn.

#### Phương pháp gia tăng

Chúng ta xét phương pháp gia tăng. Dùng một ngăn xếp để duy trì rừng phân-hợp được cấu thành từ $i-1$ phần tử đầu tiên. Ở đây cần **nhấn mạnh** rằng, rừng phân-hợp có nghĩa là tại mọi thời điểm, các nút trong ngăn xếp hoặc là nút phân, hoặc là nút hợp. Bây giờ xét nút hiện tại $P_i$.

1.  Đầu tiên ta kiểm tra xem nó có thể trở thành con của nút ở đỉnh ngăn xếp hay không, nếu có thể thì biến nó thành con của đỉnh ngăn xếp, rồi lấy đỉnh ngăn xếp ra làm nút hiện tại. Lặp lại quá trình trên cho đến khi ngăn xếp rỗng hoặc không thể trở thành con của đỉnh ngăn xếp.
2.  Nếu không thể trở thành con của đỉnh ngăn xếp, hãy xem có thể gộp một số nút liên tiếp ở đỉnh ngăn xếp lại thành một nút hay không (cách kiểm tra có thể gộp hay không sẽ trình bày ở sau), lấy nút sau khi gộp làm nút hiện tại.
3.  Lặp lại quá trình trên cho đến khi không thể thực hiện được nữa. Sau đó kết thúc bước gia tăng lần này, đẩy trực tiếp nút hiện tại vào ngăn xếp.

Tiếp theo chúng ta sẽ giải thích chi tiết.

#### Chiến lược cụ thể

Ta thấy rằng, nếu nút hiện tại có thể trở thành con của nút ở đỉnh ngăn xếp, thì nút ở đỉnh ngăn xếp chắc chắn là một nút hợp. Nếu là nút phân, thì sau khi gộp vào, nút phân này sẽ tồn tại một đoạn liên tiếp con, không thỏa mãn tính chất của nút phân. Do đó chắc chắn phải là nút hợp.

Nếu không thể trở thành con của nút ở đỉnh ngăn xếp, thì ta xem xét một số nút liên tiếp ở đỉnh ngăn xếp có thể gộp cùng nút hiện tại hay không. Đặt $l$ là đầu mút trái của khoảng chứa nút hiện tại. Ta tính $L_i$ biểu thị giá trị lớn nhất của đầu mút trái $< l$ trong số các đoạn liên tiếp có chỉ số đầu mút phải là $i$. Nút hiện tại là $P_i$, nút ở đỉnh ngăn xếp ký hiệu là $t$.

1.  Nếu $L_i$ không tồn tại, hiển nhiên nút hiện tại không thể gộp;
2.  Nếu $t_l=L_i$, thì đây là phép gộp hai nút, sau khi gộp sẽ tạo thành một **nút hợp**;
3.  Ngược lại, trong ngăn xếp chắc chắn tồn tại một nút $t'$ có đầu mút trái ${t'}_l=L_i$, khi đó chắc chắn có thể gộp từ nút hiện tại đến $t'$ để tạo thành một **nút phân**;

#### Kiểm tra khả năng gộp

Cuối cùng, ta xét cách xử lý $L_i$. Thực tế, một đoạn liên tiếp $(P,[l,r])$ tương đương với hiệu giữa giá trị lớn nhất và nhỏ nhất của khoảng bằng độ dài khoảng trừ đi $1$. Tức là:

$$
\max_{l\le i\le r}P_i-\min_{l\le i\le r}P_i=r-l
$$

Hơn nữa, vì $P$ là một hoán vị, nên đối với bất kỳ khoảng $[l,r]$ nào ta luôn có:

$$
\max_{l\le i\le r}P_i-\min_{l\le i\le r}P_i\ge r-l
$$

Do đó ta chỉ cần duy trì $\max_{l\le i\le r}P_i-\min_{l\le i\le r}P_i-(r-l)$, thì việc tìm một đoạn liên tiếp tương đương với việc truy vấn giá trị nhỏ nhất!

Với ý tưởng trên, không khó để nghĩ ra thuật toán sau. Ở lần gia tăng thứ $i$, ta duy trì một mảng $Q$ biểu thị hiệu giữa giá trị lớn nhất và nhỏ nhất của khoảng $[j,i]$ trừ đi độ dài cộng một. Tức là:

$$
Q_j=\max_{j\le k\le i}P_k-\min_{j\le k\le i}P_k-(i-j),\ \ 0<j<i
$$

Bây giờ ta muốn biết trong khoảng $1\sim i-1$ có tồn tại một $j$ nhỏ nhất sao cho $Q_j=0$ hay không. Điều này tương đương với việc tìm giá trị nhỏ nhất của $Q_{1\sim i-1}$. Giá trị $j$ nhỏ nhất tìm được chính là $L_i$. Nếu không có, thì $L_i=i$.

Nhưng khi lần gia tăng thứ $i$ kết thúc, ta cần cập nhật nhanh mảng $Q$ sang trạng thái $i+1$. Khoảng ban đầu từ $[j,i]$ biến thành $[j,i+1]$, nếu $P_{i+1}>\max$ hoặc $P_{i+1}<\min$ đều sẽ làm $Q_j$ thay đổi. Thay đổi như thế nào? Nếu $P_{i+1}>\max$, tương đương với việc ta trừ đi $\max$ khỏi $Q_j$ rồi cộng thêm $P_{i+1}$ là hoàn thành cập nhật $Q_j$; trường hợp $P_{i+1}<\min$ tương tự, tức là $Q_j=Q_j+\min-P_{i+1}$.

Vậy nếu đối với một khoảng $[x,y]$, thỏa mãn các khoảng $P_{x\sim i},P_{x+1\sim i},P_{x+2\sim i},\cdots,P_{y\sim i}$ đều có chung giá trị $\max$ thì sao? Bạn đã nhận ra rồi đấy, điều đó tương đương với việc ta thực hiện một thao tác cộng trên đoạn; tương tự, khi các khoảng $P_{x\sim i},P_{x+1\sim i},\cdots,P_{y\sim i}$ có chung giá trị $\min$ cũng là một thao tác cộng trên đoạn. Đồng thời, việc cập nhật $\max$ và $\min$ là độc lập với nhau, do đó có thể cập nhật riêng rẽ.

Vì vậy việc duy trì $Q$ có thể mô tả như sau:

1.  Tìm $j$ lớn nhất sao cho $P_{j}>P_{i+1}$, khi đó hiển nhiên đoạn số $P_{j+1\sim i}$ đều nhỏ hơn $P_{i+1}$, nên cần cập nhật giá trị lớn nhất cho $Q_{j+1\sim i}$. Do $P_{i},\max(P_i,P_{i-1}),\max(P_i,P_{i-1},P_{i-2}),\cdots,\max(P_i,P_{i-1},\cdots,P_{j+1})$ là dãy đơn điệu tăng (không nghiêm ngặt), nên với mỗi đoạn có cùng $\max$ ta có thể thực hiện cùng một cập nhật, tức là thao tác cộng trên đoạn.
2.  Cập nhật $\min$ tương tự.
3.  Trừ mỗi $Q_j$ đi $1$. Vì độ dài khoảng tăng thêm $1$.
4.  Truy vấn $L_i$: tức là truy vấn **chỉ số** chứa giá trị nhỏ nhất của $Q$.

Đúng vậy, ta có thể dùng Segment Tree để duy trì $Q$! Bây giờ còn một vấn đề nữa: làm sao tìm được các đoạn giống nhau sao cho $\max/\min$ của chúng đều giống nhau? Dùng ngăn xếp đơn điệu (Monotonic Stack) để duy trì! Duy trì hai ngăn xếp đơn điệu biểu thị $\max/\min$. Khi đó hiển nhiên, các khoảng có hai đầu mút là hai phần tử kề nhau trong ngăn xếp sẽ có cùng $\max/\min$, nên trong lúc duy trì ngăn xếp đơn điệu ta tiện tay cập nhật luôn Segment Tree là được.

Cách duy trì cụ thể xem trong mã nguồn.

Nói chay nhiều như vậy chắc các bạn cũng thấy mù mờ rồi, vậy thì xem hình minh họa trước nhé. Cảnh báo hình dài!

![p2](./images/div-com-2.svg)

### Cài đặt

Cuối cùng xin đưa ra đoạn mã cài đặt để tham khảo. Mã nguồn được lấy từ [Blog của Dami Bing (大米饼)](https://www.cnblogs.com/Paul-Guderian/p/11020708.html), có bổ sung thêm một số chú thích.

```cpp
#include <algorithm>
#include <cstdio>
using namespace std;
constexpr int N = 200010;

int n, m, a[N], st1[N], st2[N], tp1, tp2, rt;
int L[N], R[N], M[N], id[N], cnt, typ[N], bin[20], st[N], tp;

// Bài toán gốc của đoạn mã này là CERC2017 Intrinsic Interval
// Mảng a là hoán vị tương ứng trong bài toán gốc
// st1 và st2 lần lượt là hai ngăn xếp đơn điệu, tp1, tp2 là đỉnh ngăn xếp tương
// ứng, rt là gốc của cây phân-hợp Mảng L, R biểu thị đầu mút trái phải của nút
// trên cây phân-hợp, vai trò của mảng M đã được đề cập khi dựng cây id lưu số
// hiệu nút tương ứng với một vị trí trong hoán vị, typ dùng để đánh dấu nút
// phân hay nút hợp st là ngăn xếp lưu số hiệu các nút trên cây phân-hợp, tp là
// đỉnh ngăn xếp của nó
struct RMQ {  // Tiền xử lý RMQ (Max & Min)
  int lg[N], mn[N][17], mx[N][17];

  void chkmn(int& x, int y) {
    if (x > y) x = y;
  }

  void chkmx(int& x, int y) {
    if (x < y) x = y;
  }

  void build() {
    for (int i = bin[0] = 1; i < 20; ++i) bin[i] = bin[i - 1] << 1;
    for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;
    for (int i = 1; i <= n; ++i) mn[i][0] = mx[i][0] = a[i];
    for (int i = 1; i < 17; ++i)
      for (int j = 1; j + bin[i] - 1 <= n; ++j)
        mn[j][i] = min(mn[j][i - 1], mn[j + bin[i - 1]][i - 1]),
        mx[j][i] = max(mx[j][i - 1], mx[j + bin[i - 1]][i - 1]);
  }

  int ask_mn(int l, int r) {
    int t = lg[r - l + 1];
    return min(mn[l][t], mn[r - bin[t] + 1][t]);
  }

  int ask_mx(int l, int r) {
    int t = lg[r - l + 1];
    return max(mx[l][t], mx[r - bin[t] + 1][t]);
  }
} D;

// Duy trì L_i

struct SEG {  // Cây phân đoạn
#define ls (k << 1)
#define rs (k << 1 | 1)
  int mn[N << 1], ly[N << 1];  // Cộng trên đoạn; Giá trị nhỏ nhất trên đoạn

  void pushup(int k) { mn[k] = min(mn[ls], mn[rs]); }

  void mfy(int k, int v) { mn[k] += v, ly[k] += v; }

  void pushdown(int k) {
    if (ly[k]) mfy(ls, ly[k]), mfy(rs, ly[k]), ly[k] = 0;
  }

  void update(int k, int l, int r, int x, int y, int v) {
    if (l == x && r == y) {
      mfy(k, v);
      return;
    }
    pushdown(k);
    int mid = (l + r) >> 1;
    if (y <= mid)
      update(ls, l, mid, x, y, v);
    else if (x > mid)
      update(rs, mid + 1, r, x, y, v);
    else
      update(ls, l, mid, x, mid, v), update(rs, mid + 1, r, mid + 1, y, v);
    pushup(k);
  }

  int query(int k, int l, int r) {  // Truy vấn vị trí có giá trị 0
    if (l == r) return l;
    pushdown(k);
    int mid = (l + r) >> 1;
    if (!mn[ls])
      return query(ls, l, mid);
    else
      return query(rs, mid + 1, r);
    // Nếu không tồn tại vị trí 0 thì sẽ tự động trả về vị trí đang truy vấn
    // hiện tại
  }
} T;

int o = 1, hd[N], dep[N], fa[N][18];

struct Edge {
  int v, nt;
} E[N << 1];

void add(int u, int v) {  // Thêm cạnh vào cấu trúc cây
  E[o] = Edge{v, hd[u]};
  hd[u] = o++;
}

void dfs(int u) {
  for (int i = 1; bin[i] <= dep[u]; ++i) fa[u][i] = fa[fa[u][i - 1]][i - 1];
  for (int i = hd[u]; i; i = E[i].nt) {
    int v = E[i].v;
    dep[v] = dep[u] + 1;
    fa[v][0] = u;
    dfs(v);
  }
}

int go(int u, int d) {
  for (int i = 0; i < 18 && d; ++i)
    if (bin[i] & d) d ^= bin[i], u = fa[u][i];
  return u;
}

int lca(int u, int v) {
  if (dep[u] < dep[v]) swap(u, v);
  u = go(u, dep[u] - dep[v]);
  if (u == v) return u;
  for (int i = 17; ~i; --i)
    if (fa[u][i] != fa[v][i]) u = fa[u][i], v = fa[v][i];
  return fa[u][0];
}

// Kiểm tra xem khoảng hiện tại có phải là đoạn liên tiếp hay không
bool judge(int l, int r) { return D.ask_mx(l, r) - D.ask_mn(l, r) == r - l; }

// Dựng cây
void build() {
  for (int i = 1; i <= n; ++i) {
    // Ngăn xếp đơn điệu
    // Trên khoảng [st1[tp1-1]+1,st1[tp1]] giá trị nhỏ nhất chính là a[st1[tp1]]
    // Bây giờ đẩy nó ra khỏi ngăn xếp, nghĩa là phải cộng lại phần Min đã trừ
    // dư. Vị trí nút lá j của cây phân đoạn duy trì giá trị từ j đến i hiện tại
    // của Max{j,i}-Min{j,i}-(i-j) Phép cộng trên đoạn chỉ là một Tag. Mục đích
    // duy trì ngăn xếp đơn điệu là hỗ trợ cây phân đoạn cập nhật từ i-1 sang i.
    // Sau khi cập nhật sang i, chỉ cần truy vấn giá trị nhỏ nhất toàn cục là
    // biết có nghiệm hay không

    while (tp1 && a[i] <= a[st1[tp1]])  // Ngăn xếp đơn điệu tăng, duy trì Min
      T.update(1, 1, n, st1[tp1 - 1] + 1, st1[tp1], a[st1[tp1]]), tp1--;
    while (tp2 && a[i] >= a[st2[tp2]])
      T.update(1, 1, n, st2[tp2 - 1] + 1, st2[tp2], -a[st2[tp2]]), tp2--;

    T.update(1, 1, n, st1[tp1] + 1, i, -a[i]);
    st1[++tp1] = i;
    T.update(1, 1, n, st2[tp2] + 1, i, a[i]);
    st2[++tp2] = i;

    id[i] = ++cnt;
    L[cnt] = R[cnt] =
        i;  // L, R ở đây là đầu mút trái phải của khoảng tương ứng với nút
    int le = T.query(1, 1, n), now = cnt;
    while (tp && L[st[tp]] >= le) {
      if (typ[st[tp]] && judge(M[st[tp]], i)) {
        // Kiểm tra có thể trở thành con hay không, nếu được thì thực hiện
        R[st[tp]] = i, M[st[tp]] = L[now], add(st[tp], now), now = st[tp--];
      } else if (judge(L[st[tp]], i)) {
        typ[++cnt] = 1;  // Nút hợp chắc chắn được tạo ra theo cách này
        L[cnt] = L[st[tp]], R[cnt] = i, M[cnt] = L[now];
        // Mảng M ở đây lưu đầu mút trái của con ngoài cùng bên phải của nút,
        // dùng cho việc kiểm tra có thể làm con ở trên
        add(cnt, st[tp--]), add(cnt, now);
        now = cnt;
      } else {
        add(++cnt, now);  // Tạo một nút mới, thêm now làm con
        // Nếu bắt đầu từ nút hiện tại không thể tạo thành đoạn liên tiếp, thì
        // tiến hành gộp. Cho đến khi tìm thấy một nút có thể tạo thành đoạn
        // liên tiếp. Hơn nữa ta chắc chắn tìm được một nút như vậy.
        do add(cnt, st[tp--]);
        while (tp && !judge(L[st[tp]], i));
        L[cnt] = L[st[tp]], R[cnt] = i, add(cnt, st[tp--]);
        now = cnt;
      }
    }
    st[++tp] = now;  // Kết thúc gia tăng, đẩy nút hiện tại vào ngăn xếp

    T.update(1, 1, n, 1, i, -1);  // Vì đầu mút phải của khoảng dịch sang phải
                                  // một bước, nên toàn bộ -1
  }

  rt = st[1];  // Nút cuối cùng còn lại trong ngăn xếp là nút gốc
}

// Phân biệt lca là nút phân hay nút hợp, ở đây coi nút lá là nút phân
void query(int l, int r) {
  int x = id[l], y = id[r];
  int z = lca(x, y);
  if (typ[z] & 1)
    l = L[go(x, dep[x] - dep[z] - 1)], r = R[go(y, dep[y] - dep[z] - 1)];
  // Lý do xử lý riêng nút hợp ở đây là vì nút hợp này chưa chắc là đoạn liên
  // tiếp nhỏ nhất chứa l, r. Bởi vì các khoảng con của khoảng mà nút hợp đại
  // diện cũng đều là đoạn liên tiếp, mà ta chỉ cần một đoạn trong số đó là đủ.
  else
    l = L[z], r = R[z];
  printf("%d %d\n", l, r);
}

int main() {
  scanf("%d", &n);
  for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
  D.build();
  build();
  dfs(rt);
  scanf("%d", &m);
  for (int i = 1; i <= m; ++i) {
    int x, y;
    scanf("%d%d", &x, &y);
    query(x, y);
  }
  return 0;
}

// 20190612
// Cây phân-hợp
```

## Tài liệu tham khảo và liên kết

[Blog của Dami Bing (大米饼) -【Ghi chép học tập】Cây phân-hợp](https://www.cnblogs.com/Paul-Guderian/p/11020708.html)

[^ref1]: Lưu Thừa Áo (刘承奥). Cấu trúc dữ liệu đoạn liên tiếp đơn giản. Giao lưu trại viên WC2019.
