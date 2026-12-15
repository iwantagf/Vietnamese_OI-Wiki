author: HeRaNO, Ir1d, konnyakuxzy, ksyx, Xeonacid, konnyakuxzy, greyqz, sshwy, y-kx-b

## Giới thiệu

???+ note "[「SDOI2011」Chiến tranh tiêu hao](https://www.luogu.com.cn/problem/P2495)"
    Trong một cuộc chiến tranh, chiến trường bao gồm $n$ hòn đảo và $n-1$ cây cầu, đảm bảo giữa hai hòn đảo bất kỳ có duy nhất một đường đi nối chúng. Hiện tại, quân ta đã trinh sát được tổng hành dinh của quân địch nằm ở hòn đảo số $1$, hơn nữa chúng không còn đủ nguồn năng lượng để duy trì chiến đấu, chiến thắng của quân ta đã ở ngay trước mắt. Biết rằng trên $k$ hòn đảo khác có nguồn năng lượng dồi dào, để ngăn quân địch tiếp cận nguồn năng lượng, nhiệm vụ của quân ta là phá hủy một số cây cầu sao cho quân địch không thể đi tới bất kỳ hòn đảo nào có nguồn năng lượng dồi dào. Do chất liệu và kết cấu của các cây cầu khác nhau nên chi phí phá hủy từng cây cầu cũng khác nhau; quân ta muốn đạt được mục tiêu đồng thời tổng chi phí là nhỏ nhất.
    
    Bộ phận trinh sát còn phát hiện quân địch có một cỗ máy thần bí. Ngay cả sau khi quân ta cắt đứt toàn bộ nguồn năng lượng, chúng vẫn có thể sử dụng cỗ máy đó. Hiệu ứng của cỗ máy không chỉ sửa chữa toàn bộ các cây cầu mà quân ta đã phá hủy, mà còn phân bố lại ngẫu nhiên nguồn tài nguyên (nhưng có thể đảm bảo rằng tài nguyên sẽ không được phân bố lên hòn đảo số $1$). Tuy nhiên, bộ phận trinh sát cũng phát hiện cỗ máy này chỉ có thể sử dụng tối đa $m$ lần, vì vậy chúng ta chỉ cần hoàn thành tốt nhiệm vụ ở mỗi lần là được.
    
    Với tất cả các test, $2\le n\le 2.5\times 10^5,1\le m\le 5\times 10^5,\sum k_i\le 5\times 10^5,1\le k_i\le n-1$.

### Cách làm naive { #cách-làm-ngây-thơ }

Trong bài toán trên, nếu số đỉnh của cây ít, ta có thể chạy DP trực tiếp.

Trước tiên, ta gọi các đỉnh được chọn trong một truy vấn nào đó là —— **「đỉnh quan trọng」**.

Đặt $Dp(i)$ biểu thị —— **chi phí nhỏ nhất** để đỉnh $i$ không liên thông với bất kỳ đỉnh quan trọng nào trong cây con của nó.

Đặt $w(a,b)$ là trọng số của cạnh nối giữa $a$ và $b$.

Khi đó, duyệt các đỉnh con $v$ của $i$:

-   Nếu $v$ không phải đỉnh quan trọng: $Dp(i)=Dp(i) + \min \{Dp(v),w(i,v)\}$;
-   Nếu $v$ là đỉnh quan trọng: $Dp(i)=Dp(i) + w(i,v)$.

Rất tốt, như vậy ta thu được một đoạn code có độ phức tạp $O(nq)$.

Nghe có vẻ rất thú vị.

### Cách làm tối ưu

Ta không khó để nhận ra —— thực ra rất nhiều đỉnh là vô dụng. Lấy hình dưới đây làm ví dụ:

![vtree-1](images/vtree-tree.svg)

Nếu các đỉnh quan trọng ta chọn là:

![vtree-2](images/vtree-key-vertex.svg)

Trong hình chỉ có hai đỉnh màu đỏ là **đỉnh quan trọng**, còn tất cả các đỉnh khác đều là 「đỉnh không quan trọng」.

Bài toán này chỉ cần đảm bảo các đỉnh màu đỏ không thể đi tới đỉnh số $1$ là được.

Quan sát cho thấy —— cây con bên phải của đỉnh số $1$ (mặc dù trên thực tế có thể có nhiều cây con, nhưng ở đây chỉ có hai cây con nên tạm gọi như vậy) không hề có đỉnh màu đỏ nào, **vì vậy không cần thiết phải DP trên nó**.

Quan sát điều kiện đề bài cho, tổng số đỉnh màu đỏ (đỉnh quan trọng) có cùng bậc với $n$, tức là trên thực tế trong một truy vấn, các đỉnh màu đỏ rất thưa thớt so với toàn bộ cây. Vì vậy, nếu ta có thể khiến độ phức tạp chỉ phụ thuộc vào tổng số đỉnh màu đỏ thì thật tuyệt.

Do đó, ta cần **cô đọng thông tin, thu gọn cả một cây lớn thành một cây nhỏ**.

## Cây ảo (Virtual Tree)

Từ đây ta dẫn ra khái niệm **「Cây ảo」 (Virtual Tree)**.

Trước tiên hãy nhìn một cách trực quan xem cây ảo có hình dạng như thế nào.

Trong hình dưới đây, các đỉnh màu đỏ là các đỉnh quan trọng mà ta chọn. Cả đỉnh màu đỏ và màu đen đều là các đỉnh trong cây ảo. Các cạnh màu đen là các cạnh trong cây ảo.

![vtree-3](images/vtree-vtree1.svg)

![vtree-4](images/vtree-vtree2.svg)

![vtree-5](images/vtree-vtree3.svg)

![vtree-6](images/vtree-vtree4.svg)

Vì LCA của hai đỉnh quan trọng bất kỳ cũng cần lưu giữ thông tin quan trọng, nên ta cần giữ lại LCA của chúng; do đó trong cây ảo không nhất thiết chỉ có các đỉnh quan trọng.

Không khó nhận thấy quan hệ tổ tiên - hậu duệ trong cây ảo sẽ không hề thay đổi (tức là sẽ không xảy ra chuyện kỳ quặc như ban đầu $a$ là tổ tiên của $b$ rồi sau đó $a$ lại biến thành hậu duệ của $b$).

Nhưng ta không thể duyệt trâu $O(k^2)$ để tìm tất cả LCA, nên không khó để nghĩ ra —— trước tiên sắp xếp các đỉnh quan trọng theo thứ tự DFS, sau đó với hai đỉnh quan trọng liền kề nhau sau khi sắp xếp (liền kề nghĩa là hiệu tuyệt đối của chỉ số trong dãy đã sắp xếp bằng 1), ta tìm LCA của chúng rồi thêm vào cây ảo.

Việc cấp bách của chúng ta lúc này là làm thế nào để dựng cây ảo.

Trước khi đưa ra phương án, ta xác nhận một sự thật —— trong cây ảo, chỉ cần đảm bảo quan hệ tổ tiên - hậu duệ không thay đổi thì có thể tùy ý thêm đỉnh vào.

Nói cách khác, ngay cả khi thêm toàn bộ các đỉnh của cây gốc vào cây ảo cũng sẽ không dẫn đến WA (mặc dù sẽ dẫn đến TLE).

Vì vậy, để thuận tiện, trước tiên ta có thể thêm đỉnh số $1$ vào cây ảo mà không làm ảnh hưởng đến đáp án.

### Quá trình dựng thứ nhất: Sắp xếp hai lần + Nối cạnh bằng LCA

Vì LCA của nhiều cặp đỉnh có thể trùng nhau nên ta không thể thêm nó vào cây ảo nhiều lần.

Một phương pháp rất trực quan là:

-   Sắp xếp các đỉnh quan trọng theo thứ tự DFS;
-   Duyệt một lượt, tìm LCA của hai đỉnh quan trọng liền kề bất kỳ và loại bỏ trùng lặp;
-   Sau đó dựng cây dựa trên quan hệ tổ tiên - hậu duệ trong cây gốc.

Về mặt cài đặt cụ thể, trên **dãy đỉnh quan trọng**, duyệt **hai số liền kề nhau**, lần lượt tìm LCA của từng cặp và thêm vào dãy $A$.

Do tính chất của thứ tự DFS, lúc này dãy $A$ đã chứa **tất cả các đỉnh trong cây ảo**, nhưng có thể bị trùng lặp.

Vì vậy, ta sắp xếp dãy $A$ theo thứ tự DFS **tăng dần và loại bỏ các phần tử trùng nhau**.

Cuối cùng, trên dãy $A$, duyệt **hai chỉ số đỉnh liền kề nhau** $x,y$, tìm LCA của chúng và nối cạnh giữa $\operatorname{LCA}(x,y)$ với $y$, thế là cây ảo đã được dựng xong.

Tại sao việc nối $\operatorname{LCA}(x,y)$ và $y$ lại đảm bảo không trùng lặp và không bỏ sót?

??? note "Chứng minh"
    Nếu $x$ là tổ tiên của $y$, thì nối thẳng cạnh từ $x$ đến $y$. Vì thứ tự DFS đảm bảo thứ tự DFS của $x$ và $y$ là liền kề nhau nên trên đường đi từ $x$ đến $y$ không có đỉnh quan trọng nào khác.
    
    Nếu $x$ không phải là tổ tiên của $y$, thì coi $\operatorname{LCA}(x,y)$ như tổ tiên của $y$; theo trường hợp trên cũng có thể chứng minh được trên đường đi từ $\operatorname{LCA}(x,y)$ đến đỉnh $y$ sẽ không có đỉnh quan trọng nào khác.
    
    Do đó, việc nối $\operatorname{LCA}(x,y)$ và $y$ sẽ không bị bỏ sót và cũng không bị trùng lặp.
    
    Ngoài ra, đỉnh đầu tiên không được nối từ đỉnh nào phía trên liệu có ảnh hưởng gì không? Vì đỉnh đầu tiên chắc chắn là gốc của cây này nên sẽ không có ảnh hưởng gì, và tổng số cạnh vừa đúng bằng $m-1$.

Vì cần ít nhất hai đỉnh thật mới có thể tạo ra một đỉnh ảo, cộng thêm một đỉnh gốc, nên số đỉnh của cây ảo tối đa gấp đôi số đỉnh thật.

Độ phức tạp thời gian là $O(m\log n)$, trong đó $m$ là số đỉnh quan trọng, $n$ là tổng số đỉnh.

#### Cài đặt

```cpp
int dfn[MAXN];
int h[MAXN], m, a[MAXN], len;  // Lưu trữ các đỉnh quan trọng

bool cmp(int x, int y) {
  return dfn[x] < dfn[y];  // Sắp xếp theo thứ tự DFS
}

void build_virtual_tree() {
  sort(h + 1, h + m + 1, cmp);  // Sắp xếp các đỉnh quan trọng theo thứ tự DFS
  for (int i = 1; i < m; ++i) {
    a[++len] = h[i];
    a[++len] = lca(h[i], h[i + 1]);  // Chèn LCA
  }
  a[++len] = h[m];
  sort(a + 1, a + len + 1,
       cmp);  // Sắp xếp tất cả các đỉnh trên cây ảo theo thứ tự DFS
  len = unique(a + 1, a + len + 1) - a - 1;  // Loại bỏ trùng lặp
  for (int i = 1, lc; i < len; ++i) {
    lc = lca(a[i], a[i + 1]);
    conn(lc, a[i + 1]);  // Nối cạnh, nếu có trọng số cạnh thì là distance(lc,
                         // a[i + 1])
  }
}
```

Thực ra chỉ cần như vậy là đủ để dựng một cây ảo rồi.

### Quá trình dựng thứ hai: Sử dụng ngăn xếp đơn điệu

Làm thế nào để dựng cây ảo bằng ngăn xếp đơn điệu (Monotonic Stack)?

Trước tiên xác định mục tiêu: dùng ngăn xếp đơn điệu để duy trì một chuỗi (chain) trên cây ảo.

Tức là hai đỉnh liền kề trong một ngăn xếp cũng liền kề nhau trên cây ảo, hơn nữa ngăn xếp tăng dần từ đáy lên đỉnh ngăn xếp (tức là thứ tự DFS của các đỉnh trong ngăn xếp tăng dần), nói trắng ra là cha của một đỉnh chính là đỉnh nằm ngay dưới nó trong ngăn xếp.

Trước tiên ta thêm đỉnh $1$ vào ngăn xếp.

Sau đó tiếp tục thêm các đỉnh quan trọng theo thứ tự DFS tăng dần.

Nếu LCA của đỉnh hiện tại và đỉnh ở đầu ngăn xếp chính là đỉnh ở đầu ngăn xếp, thì điều đó chứng tỏ chúng nằm trên cùng một chuỗi. Vì vậy chỉ cần đẩy thẳng đỉnh hiện tại vào ngăn xếp là được.

![vtree-7](./images/vtree-add1.svg)

Nếu LCA của đỉnh hiện tại và đỉnh ở đầu ngăn xếp không phải là đỉnh ở đầu ngăn xếp:

![vtree-8](./images/vtree-add2.svg)

Lúc này, chuỗi mà ngăn xếp đơn điệu đang duy trì là:

![vtree-9](./images/vtree-add3.svg)

Còn ta cần biến chuỗi đó thành:

![vtree-10](./images/vtree-add4.svg)

Vậy ta chỉ cần lấy (pop) các đỉnh được đánh dấu bằng nét đứt ra khỏi ngăn xếp, và trước khi lấy ra đừng quên nối cạnh tới cha của nó trong cây ảo.

![vtree-11](./images/vtree-add5.svg)

Nếu sau khi lấy ra mà thấy đầu ngăn xếp không phải là LCA thì phải đẩy LCA vào ngăn xếp.

Sau đó đẩy đỉnh hiện tại vào ngăn xếp là xong.

Dưới đây là một ví dụ cụ thể. Giả sử ta muốn dựng cây ảo cho các đỉnh 4, 6 và 7 của cây dưới đây:

![vtree-12](./images/vtree-construction1.svg)

Các bước thực hiện như sau:

-   Sắp xếp 3 đỉnh quan trọng $6,4,7$ theo thứ tự DFS, thu được dãy $[4,6,7]$.
-   Đẩy $1$ vào ngăn xếp.

![vtree-13](./images/vtree-construction2.svg)

Ta dùng đỉnh màu đỏ để biểu thị các đỉnh đang ở trong ngăn xếp, đỉnh màu xanh ngọc để biểu thị các đỉnh đã được lấy ra khỏi ngăn xếp.

-   Lấy phần tử đầu tiên trong dãy làm đỉnh hiện tại, tức là $4$. Sau đó xem phần tử đầu ngăn xếp, là $1$. Tìm LCA của $1$ và $4$: $LCA(1,4)=1$.
-   Nhận thấy $LCA(1,4)=$ phần tử đầu ngăn xếp, chứng tỏ chúng nằm trên một chuỗi của cây ảo, nên đẩy thẳng đỉnh hiện tại $4$ vào ngăn xếp, ngăn xếp hiện tại là $4,1$.

![vtree-14](./images/vtree-construction3.svg)

-   Lấy phần tử thứ hai trong dãy làm đỉnh hiện tại, là $6$. Sau đó xem phần tử đầu ngăn xếp, là $4$. Tìm LCA của $6$ và $4$: $LCA(6,4)=1$.
-   Nhận thấy $LCA(6,4)\neq$ phần tử đầu ngăn xếp, bước vào giai đoạn kiểm tra.
-   Giai đoạn kiểm tra: nhận thấy thứ tự DFS của đỉnh đầu ngăn xếp $4$ lớn hơn $LCA(6,4)$, nhưng thứ tự DFS của đỉnh lớn thứ hai (đỉnh nằm ngay dưới đỉnh đầu ngăn xếp) là $1$ lại bằng thứ tự DFS của LCA (thực chất thứ tự DFS bằng nhau nghĩa là hai đỉnh trùng nhau), chứng tỏ LCA đã được đẩy vào ngăn xếp rồi, vì vậy nối thẳng cạnh $1\to4$, tức là cạnh từ LCA đến đỉnh đầu ngăn xếp. Đồng thời lấy $4$ ra khỏi ngăn xếp.

![vtree-15](./images/vtree-construction4.svg)

-   Kết thúc giai đoạn kiểm tra, đẩy $6$ vào ngăn xếp, ngăn xếp hiện tại là $6,1$.

![vtree-16](./images/vtree-construction5.svg)

-   Lấy phần tử thứ ba trong dãy làm đỉnh hiện tại, là $7$. Sau đó xem phần tử đầu ngăn xếp, là $6$. Tìm LCA của $7$ và $6$: $LCA(7,6)=3$.
-   Nhận thấy $LCA(7,6)\neq$ phần tử đầu ngăn xếp, bước vào giai đoạn kiểm tra.
-   Giai đoạn kiểm tra: nhận thấy thứ tự DFS của đỉnh đầu ngăn xếp $6$ lớn hơn $LCA(7,6)$, nhưng thứ tự DFS của đỉnh lớn thứ hai (đỉnh nằm ngay dưới đỉnh đầu ngăn xếp) là $1$ lại nhỏ hơn LCA, chứng tỏ LCA chưa từng được đẩy vào ngăn xếp, vì vậy nối thẳng cạnh $3\to6$, tức là cạnh từ LCA đến đỉnh đầu ngăn xếp. Lấy $6$ ra khỏi ngăn xếp, đồng thời đẩy $LCA(6,7)$ vào ngăn xếp.
-   Kết thúc giai đoạn kiểm tra, đẩy $7$ vào ngăn xếp, ngăn xếp hiện tại là $1,3,7$.

![vtree-17](./images/vtree-construction6.svg)

-   Nhận thấy cả 3 đỉnh trong dãy đều đã được đẩy vào ngăn xếp, thoát vòng lặp.
-   Lúc này trong ngăn xếp còn lại 3 đỉnh: $1,3,7$, rất rõ ràng chúng nằm trên cùng một chuỗi, nên nối thẳng các cạnh: $1\to3$ và $3\to7$.
-   Cây ảo đã dựng xong rồi!

![vtree-18](./images/vtree-construction7.svg)

Tiếp theo ta xóa đi những đỉnh chưa từng được đẩy vào ngăn xếp (các đỉnh không có màu xanh ngọc), cây ảo tương ứng sẽ trông như thế này:

![vtree-19](./images/vtree-construction8.svg)

Khi cài đặt có rất nhiều chi tiết cần chú ý, chẳng hạn khi dùng danh sách kề để lưu cây ảo thì cần làm rỗng danh sách kề. Nhưng xóa toàn bộ danh sách kề trực tiếp sẽ rất chậm, vì vậy chỉ cần **khi đẩy một phần tử chưa từng vào ngăn xếp lên ngăn xếp, làm rỗng danh sách kề tương ứng của phần tử đó**.

Độ phức tạp thời gian cũng là $O(m\log n)$ (do có bước sắp xếp), trong đó $m$ là số đỉnh quan trọng, $n$ là tổng số đỉnh.

#### Cài đặt

Code C++ để dựng cây ảo đại khái trông như thế này:

???+ note "Cài đặt mã nguồn"
    ```cpp
    bool cmp(const int x, const int y) { return id[x] < id[y]; }
    
    void build() {
      sort(h + 1, h + k + 1, cmp);
      sta[top = 1] = 1, g.sz = 0, g.head[1] = -1;
      // Đẩy đỉnh 1 vào ngăn xếp, làm rỗng danh sách kề của đỉnh 1, đặt số cạnh của
      // danh sách kề bằng 0
      for (int i = 1, l; i <= k; ++i)
        if (h[i] != 1) {
          // Nếu đỉnh 1 là đỉnh quan trọng thì không thêm trùng lặp
          l = lca(h[i], sta[top]);
          // Tính LCA của đỉnh hiện tại và đỉnh đầu ngăn xếp
          if (l != sta[top]) {
            // Nếu LCA khác phần tử đầu ngăn xếp, chứng tỏ đỉnh hiện tại không nằm
            // trên chuỗi đang lưu trong ngăn xếp
            while (id[l] < id[sta[top - 1]])
              // Khi thứ tự DFS của đỉnh lớn thứ hai lớn hơn thứ tự DFS của LCA
              g.push(sta[top - 1], sta[top]), top--;
            // Nối và lấy ra khỏi ngăn xếp phần chuỗi không trùng với chuỗi chứa
            // đỉnh hiện tại
            if (id[l] > id[sta[top - 1]])
              // Nếu LCA khác đỉnh lớn thứ hai (dấu lớn hơn ở đây thực chất không
              // khác gì dấu khác)
              g.head[l] = -1, g.push(l, sta[top]), sta[top] = l;
            // Chứng tỏ LCA là lần đầu vào ngăn xếp, làm rỗng danh sách kề của nó,
            // sau khi nối cạnh thì bỏ đỉnh đầu ngăn xếp và đẩy LCA vào ngăn xếp
            else
              g.push(l, sta[top--]);
            // Chứng tỏ LCA chính là đỉnh lớn thứ hai, lấy thẳng đỉnh đầu ngăn xếp
            // ra
          }
          g.head[h[i]] = -1, sta[++top] = h[i];
          // Đỉnh hiện tại chắc chắn là lần đầu vào ngăn xếp, làm rỗng danh sách kề
          // và đẩy vào ngăn xếp
        }
      for (int i = 1; i < top; ++i)
        g.push(sta[i], sta[i + 1]);  // Nối nốt chuỗi cuối cùng còn lại
      return;
    }
    ```

Thế là chúng ta đã học được cách dựng cây ảo rồi!

Đối với bài toán Chiến tranh tiêu hao này, chỉ cần chạy trực tiếp DP đã nêu ở phần đầu trên cây ảo là được; ta đã dùng cây ảo để loại bỏ những đỉnh không quan trọng vô dụng! Vẫn xét tất cả các đỉnh con $v$ của $i$:

-   Nếu $v$ không phải đỉnh quan trọng: $Dp(i)=Dp(i) + \min \{Dp(v),w(i,v)\}$
-   Nếu $v$ là đỉnh quan trọng: $Dp(i)=Dp(i) + w(i,v)$

Thế là bài toán này đã được giải quyết rất đơn giản.

## Bài tập đề xuất

-   [「SDOI2011」Chiến tranh tiêu hao](https://www.luogu.com.cn/problem/P2495)
-   [「HEOI2014」Đại công trình](https://www.luogu.com.cn/problem/P4103)
-   [CF613D Kingdom and its Cities](http://codeforces.com/contest/613/problem/D/)
-   [「HNOI2014」Cây thế giới](https://www.luogu.com.cn/problem/P3233)
