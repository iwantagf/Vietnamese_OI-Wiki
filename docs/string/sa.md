## Một số quy ước

Các định nghĩa liên quan đến string vui lòng tham khảo [Cơ bản về string](./basic.md).

Chỉ số của string bắt đầu từ $1$.

Độ dài của string $s$ là $n$.

"Hậu tố $i$" dùng để chỉ hậu tố bắt đầu từ ký tự thứ $i$, khi lưu trữ dùng $i$ để đại diện cho hậu tố $s[i\dots n]$ của string $s$.

## Suffix Array là gì?

Suffix Array chủ yếu liên quan đến hai mảng: $sa$ và $rk$.

Trong đó, $sa[i]$ biểu diễn chỉ số của hậu tố nhỏ thứ $i$ sau khi sắp xếp tất cả các hậu tố, cũng chính là Suffix Array được nói đến, phần sau còn gọi là mảng chỉ số $sa$;

$rk[i]$ biểu diễn thứ hạng (rank) của hậu tố $i$, là mảng phụ trợ quan trọng, phần sau còn gọi là mảng thứ hạng $rk$.

Hai mảng này thỏa mãn tính chất: $sa[rk[i]]=rk[sa[i]]=i$.

### Giải thích

Ví dụ minh họa Suffix Array:

[![](./images/sa1.svg)][2]

## Làm thế nào để tính Suffix Array?

### Cách làm O(n^2logn)

Dùng trực tiếp `sort` để sắp xếp mảng chứa toàn bộ các string hậu tố. Việc sắp xếp cần $O(n\log n)$ lần so sánh string, mỗi lần so sánh string tốn $O(n)$ lần so sánh ký tự, do đó độ phức tạp thời gian của việc sắp xếp là $O(n^2\log n)$.

### Cách làm O(nlog^2n)

Cách làm này sử dụng tư tưởng Binary Lifting (nhân đôi).

Đầu tiên, sắp xếp tất cả các substring độ dài $1$ của string $s$, tức là từng ký tự, để thu được mảng chỉ số $sa_1$ và mảng thứ hạng $rk_1$ sau khi sắp xếp.

Quá trình nhân đôi:

1.  Dùng thứ hạng của hai substring độ dài $1$, tức là $rk_1[i]$ và $rk_1[i+1]$, làm từ khóa thứ nhất và thứ hai để sắp xếp, ta có thể sắp xếp mọi substring độ dài $2$ của string $s$: $\{s[i\dots \min(i+1, n)]\ |\ i \in [1,\ n]\}$, thu được $sa_2$ và $rk_2$;

2.  Sau đó dùng thứ hạng của hai substring độ dài $2$, tức là $rk_2[i]$ và $rk_2[i+2]$, làm từ khóa thứ nhất và thứ hai để sắp xếp mọi substring độ dài $4$ của string $s$: $\{s[i\dots \min(i+3, n)]\ |\ i \in [1,\ n]\}$, thu được $sa_4$ và $rk_4$;

3.  Tiếp tục nhân đôi như vậy, dùng thứ hạng của các substring độ dài $w/2$, tức là $rk_{w/2}[i]$ và $rk_{w/2}[i+w/2]$, làm từ khóa thứ nhất và thứ hai để sắp xếp mọi substring độ dài $w$ của string $s$: $s[i\dots \min(i+w-1,\ n)]$, thu được $sa_w$ và $rk_w$. Trong đó, tương tự quy tắc sắp xếp theo thứ tự từ điển, khi $i+w/2>n$, $rk_{w/2}[i+w/2]$ được coi là vô cùng nhỏ;

4.  $rk_w[i]$ chính là thứ hạng của substring $s[i\dots i + w - 1]$, như vậy khi $w \geqslant n$, mảng chỉ số $sa_w$ thu được chính là Suffix Array mà ta cần.

#### Quá trình

Hình minh họa sắp xếp nhân đôi:

[![](./images/sa2.svg)][2]

Hiển nhiên quá trình nhân đôi tốn $O(\log n)$ bước, mỗi bước nhân đôi dùng `sort` để sắp xếp các substring có độ phức tạp thời gian là $O(n\log n)$, mỗi lần so sánh substring cần so sánh $2$ giá trị;

Ngoài ra, mỗi bước nhân đôi sau khi sắp xếp bằng `sort` xong còn có thao tác cập nhật $rk$ với độ phức tạp thời gian $O(n)$, nhưng so với $O(n\log n)$ thì có thể bỏ qua;

Vì vậy độ phức tạp thời gian của thuật toán này là $O(n\log^2n)$.

??? note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    
    using namespace std;
    
    constexpr int N = 1000010;
    
    char s[N];
    int n, w, sa[N], rk[N << 1], oldrk[N << 1];
    
    // Để tránh truy cập rk[i+w] gây tràn mảng, cấp phát mảng kích thước gấp đôi.
    // Tất nhiên cũng có thể kiểm tra tràn mảng trước khi truy cập, nhưng cấp phát
    // gấp đôi tiện hơn.
    
    int main() {
      int i, p;
    
      scanf("%s", s + 1);
      n = strlen(s + 1);
      for (i = 1; i <= n; ++i) sa[i] = i, rk[i] = s[i];
    
      for (w = 1; w < n; w <<= 1) {
        sort(sa + 1, sa + n + 1, [](int x, int y) {
          return rk[x] == rk[y] ? rk[x + w] < rk[y + w] : rk[x] < rk[y];
        });  // Ở đây sử dụng lambda
        memcpy(oldrk, rk, sizeof(rk));
        // Do khi tính rk thì rk cũ sẽ bị ghi đè, nên cần sao chép một bản trước
        // Nếu hai xâu con giống nhau, rk tương ứng của chúng cũng cần giống nhau,
        // vì vậy cần loại bỏ trùng lặp
        for (p = 0, i = 1; i <= n; ++i) {
          if (oldrk[sa[i]] == oldrk[sa[i - 1]] &&
              oldrk[sa[i] + w] == oldrk[sa[i - 1] + w]) {
            rk[sa[i]] = p;
          } else {
            rk[sa[i]] = ++p;
          }
        }
      }
    
      for (i = 1; i <= n; ++i) printf("%d ", sa[i]);
    
      return 0;
    }
    ```

### Cách làm O(nlogn)

Trong cách làm $O(n\log^2n)$ vừa rồi, một lần sắp xếp tốn $O(n\log n)$, nếu có thể sắp xếp trong $O(n)$ thì có thể tính Suffix Array trong $O(n\log n)$.

Kiến thức tiên quyết: [Sắp xếp đếm (Counting Sort)](../basic/counting-sort.md), [Sắp xếp theo cơ số (Radix Sort)](../basic/radix-sort.md).

Do trong quá trình tính Suffix Array, từ khóa sắp xếp là thứ hạng có miền giá trị là $O(n)$, hơn nữa đây là sắp xếp hai từ khóa, ta có thể sử dụng sắp xếp theo cơ số để tối ưu xuống $O(n)$.

??? note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    
    using namespace std;
    
    constexpr int N = 1000010;
    
    char s[N];
    int n, sa[N], rk[N << 1], oldrk[N << 1], id[N], cnt[N];
    
    int main() {
      int i, m, p, w;
    
      scanf("%s", s + 1);
      n = strlen(s + 1);
      m = 127;
      for (i = 1; i <= n; ++i) ++cnt[rk[i] = s[i]];
      for (i = 1; i <= m; ++i) cnt[i] += cnt[i - 1];
      for (i = n; i >= 1; --i) sa[cnt[rk[i]]--] = i;
      memcpy(oldrk + 1, rk + 1, n * sizeof(int));
      for (p = 0, i = 1; i <= n; ++i) {
        if (oldrk[sa[i]] == oldrk[sa[i - 1]]) {
          rk[sa[i]] = p;
        } else {
          rk[sa[i]] = ++p;
        }
      }
    
      for (w = 1; w < n; w <<= 1, m = n) {
        // Sắp xếp đếm theo từ khóa thứ hai: id[i] + w
        memset(cnt, 0, sizeof(cnt));
        memcpy(id + 1, sa + 1,
               n * sizeof(int));  // id lưu một bản sao của sa, thực chất tương
                                  // đương với oldsa
        for (i = 1; i <= n; ++i) ++cnt[rk[id[i] + w]];
        for (i = 1; i <= m; ++i) cnt[i] += cnt[i - 1];
        for (i = n; i >= 1; --i) sa[cnt[rk[id[i] + w]]--] = id[i];
    
        // Sắp xếp đếm theo từ khóa thứ nhất: id[i]
        memset(cnt, 0, sizeof(cnt));
        memcpy(id + 1, sa + 1, n * sizeof(int));
        for (i = 1; i <= n; ++i) ++cnt[rk[id[i]]];
        for (i = 1; i <= m; ++i) cnt[i] += cnt[i - 1];
        for (i = n; i >= 1; --i) sa[cnt[rk[id[i]]]--] = id[i];
    
        memcpy(oldrk + 1, rk + 1, n * sizeof(int));
        for (p = 0, i = 1; i <= n; ++i) {
          if (oldrk[sa[i]] == oldrk[sa[i - 1]] &&
              oldrk[sa[i] + w] == oldrk[sa[i - 1] + w]) {
            rk[sa[i]] = p;
          } else {
            rk[sa[i]] = ++p;
          }
        }
      }
    
      for (i = 1; i <= n; ++i) printf("%d ", sa[i]);
    
      return 0;
    }
    ```

### Một số tối ưu hằng số

Nếu bạn nộp đoạn code trên lên [LOJ #111: Sắp xếp hậu tố](https://loj.ac/problem/111):

![](./images/sa3.png)

Đó là bởi vì hằng số của đoạn code trên thực sự rất lớn.

#### Không cần sắp xếp đếm cho từ khóa thứ hai

Hãy suy nghĩ về bản chất của việc sắp xếp từ khóa thứ hai: thực ra chỉ là đưa những $sa[i]$ vượt quá phạm vi string (tức là $sa[i] + w > n$) lên đầu mảng $sa$, sau đó đưa những phần tử còn lại vào theo đúng thứ tự ban đầu:

```cpp
int cur = 0;
for (int i = n - w + 1; i <= n; i++) id[++cur] = i;
for (int i = 1; i <= n; i++)
  if (sa[i] > w) id[++cur] = sa[i] - w;
```

#### Tối ưu miền giá trị của sắp xếp đếm

Mỗi lần cập nhật $rk$, ta đều tính ra một giá trị $p$, giá trị $p$ này chính là miền giá trị của $rk$, chỉ cần đổi miền giá trị thành nó là được.

#### Nếu các thứ hạng đều khác nhau thì có thể sinh trực tiếp Suffix Array

Xét mảng $rk$ mới, nếu miền giá trị của nó là $[1,n]$ thì mọi thứ hạng đều khác nhau, lúc này không cần sắp xếp nữa.

??? note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    
    using namespace std;
    
    constexpr int N = 1000010;
    
    char s[N];
    int n;
    int m, p, rk[N * 2], oldrk[N], sa[N * 2], id[N], cnt[N];
    
    int main() {
      scanf("%s", s + 1);
      n = strlen(s + 1);
      m = 128;
    
      for (int i = 1; i <= n; i++) cnt[rk[i] = s[i]]++;
      for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
      for (int i = n; i >= 1; i--) sa[cnt[rk[i]]--] = i;
    
      for (int w = 1;; w <<= 1, m = p) {  // m = p chính là tối ưu miền giá trị
        int cur = 0;
        for (int i = n - w + 1; i <= n; i++) id[++cur] = i;
        for (int i = 1; i <= n; i++)
          if (sa[i] > w) id[++cur] = sa[i] - w;
    
        memset(cnt, 0, sizeof(cnt));
        for (int i = 1; i <= n; i++) cnt[rk[i]]++;
        for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
        for (int i = n; i >= 1; i--) sa[cnt[rk[id[i]]]--] = id[i];
    
        p = 0;
        memcpy(oldrk, rk, sizeof(oldrk));
        for (int i = 1; i <= n; i++) {
          if (oldrk[sa[i]] == oldrk[sa[i - 1]] &&
              oldrk[sa[i] + w] == oldrk[sa[i - 1] + w])
            rk[sa[i]] = p;
          else
            rk[sa[i]] = ++p;
        }
    
        if (p == n) break;  // Khi p = n thì không cần sắp xếp nữa
      }
    
      for (int i = 1; i <= n; i++) printf("%d ", sa[i]);
    
      return 0;
    }
    ```

### Cách làm O(n)

Trong các bài toán thông thường, cách tính Suffix Array bằng phương pháp nhân đôi với hằng số nhỏ là hoàn toàn đủ dùng, các phần khác ngoài việc tính Suffix Array cũng thường có độ phức tạp $O(n\log n)$, nên việc giải Suffix Array bằng phương pháp nhân đôi sẽ không trở thành nút thắt cổ chai.

Nhưng nếu gặp những bài toán đặc biệt, bài có giới hạn thời gian chặt, hoặc bạn muốn hướng tới thời gian chạy nhanh hơn, thì cần học các phương pháp tính Suffix Array trong $O(n)$.

#### SA-IS

Có thể tham khảo [Sắp xếp cảm ứng (Induced Sorting) và thuật toán SA-IS](https://riteme.site/blog/2016-6-19/sais.html), ngoài ra [trang bình luận](https://github.com/riteme/riteme.github.io/issues/28) của nó cũng có giá trị tham khảo.

#### DC3

Có thể tham khảo [\[2009\] Suffix Array — Công cụ mạnh mẽ để xử lý string by. La Tuệ Khiên][2].

## Ứng dụng của Suffix Array

### Tìm vị trí dịch vòng nhỏ nhất

Nhân đôi string $S$ thành $SS$ là có thể chuyển về bài toán sắp xếp hậu tố.

Bài tập ví dụ: [「JSOI2007」Mã hóa ký tự](https://www.luogu.com.cn/problem/P4051).

### Tìm kiếm substring trong string { #tìm-kiếm-xâu-con-trong-xâu-ký-tự }

Nhiệm vụ là tìm kiếm string mẫu $S$ trong string chính $T$ theo thời gian thực (online). Online có nghĩa là ta đã biết trước string chính $T$, nhưng chỉ khi truy vấn mới biết string mẫu $S$. Ta có thể dựng trước Suffix Array của $T$, sau đó tìm kiếm substring $S$. Nếu substring $S$ xuất hiện trong $T$, nó chắc chắn là tiền tố của một số hậu tố của $T$. Vì tất cả các hậu tố đã được sắp xếp, ta có thể tìm kiếm nhị phân $S$ trên mảng $p$. Độ phức tạp thời gian để so sánh substring $S$ với hậu tố hiện tại là $O(|S|)$, do đó độ phức tạp thời gian để tìm substring là $O(|S|\log |T|)$. Lưu ý, nếu substring đó xuất hiện nhiều lần trong $T$, mọi lần xuất hiện đều nằm kề nhau trong mảng $p$. Do đó số lần xuất hiện có thể tìm được bằng cách tìm kiếm nhị phân thêm một lần nữa, và việc in ra vị trí của từng lần xuất hiện cũng rất dễ dàng.

### Lấy ký tự từ đầu hoặc cuối string để tối thiểu hóa thứ tự từ điển { #lấy-ký-tự-từ-đầu-hoặc-cuối-xâu-để-tối-thiểu-hóa-thứ-tự-từ-điển }

Bài tập ví dụ: [「USACO07DEC」Best Cow Line](https://www.luogu.com.cn/problem/P2870).

Đề bài: Cho một string, mỗi lần lấy một ký tự từ đầu hoặc cuối để ghép thành string mới, hỏi string có thứ tự từ điển nhỏ nhất trong tất cả các string có thể tạo thành.

??? note "Lời giải"
    Cách làm vét cạn là mỗi lần tốn tối đa $O(n)$ để phán đoán hiện tại nên lấy ở đầu hay ở cuối (tức là so sánh string thu được khi lấy ở đầu với string đảo ngược thu được khi lấy ở cuối), chỉ cần tối ưu quá trình phán đoán này là được.
    
    Do cần so sánh độ lớn trong tập hợp gồm các hậu tố của string gốc và các hậu tố của string đảo ngược, ta có thể nối string đảo ngược vào sau string gốc, chèn thêm ở giữa một ký tự chưa từng xuất hiện (như `#`, trong code có thể dùng trực tiếp ký tự rỗng), rồi tính Suffix Array là có thể hoàn thành phán đoán này trong $O(1)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/sa/sa_1.cpp"
    ```

## Mảng height

### LCP (Tiền tố chung dài nhất)

LCP của hai string $S$ và $T$ là giá trị $x$ lớn nhất ($x\le \min(|S|, |T|)$) sao cho $S_i=T_i\ (\forall\ 1\le i\le x)$.

Trong phần dưới đây, $lcp(i,j)$ biểu diễn (độ dài) tiền tố chung dài nhất của hậu tố $i$ và hậu tố $j$.

### Định nghĩa mảng height

$height[i]=lcp(sa[i],sa[i-1])$, tức là tiền tố chung dài nhất của hậu tố đứng thứ $i$ và hậu tố đứng ngay trước nó.

$height[1]$ có thể coi là $0$.

### Một bổ đề cần thiết để tính mảng height trong O(n)

$height[rk[i]]\ge height[rk[i-1]]-1$

???+ note "Chứng minh"
    Khi $height[rk[i-1]]\le1$, bất đẳng thức trên hiển nhiên đúng (vế phải nhỏ hơn hoặc bằng $0$).
    
    Khi $height[rk[i-1]]>1$:
    
    Theo định nghĩa của $height$, ta có $lcp(sa[rk[i-1]], sa[rk[i-1]-1]) = height[rk[i-1]] > 1$.
    
    Vì hậu tố $i-1$ và hậu tố $sa[rk[i-1]-1]$ có tiền tố chung dài nhất độ dài $height[rk[i-1]]$,
    
    ta có thể biểu diễn tiền tố chung dài nhất này là $aA$. (Trong đó $a$ là một ký tự, $A$ là string có độ dài $height[rk[i-1]]-1$, khác rỗng)
    
    Khi đó hậu tố $i-1$ có thể biểu diễn là $aAD$, hậu tố $sa[rk[i-1]-1]$ có thể biểu diễn là $aAB$. ($B < D$, $B$ có thể là string rỗng, $D$ khác rỗng)
    
    Suy ra thêm, hậu tố $i$ có thể biểu diễn là $AD$, và tồn tại hậu tố ($sa[rk[i-1]-1]+1$) có dạng $AB$.
    
    Vì hậu tố $sa[rk[i]-1]$ có thứ hạng ngay trước hậu tố $sa[rk[i]]$ tức là hậu tố $i$, mà $AB < AD$.
    
    Do đó $AB \leqslant$ hậu tố $sa[rk[i]-1] < AD$, hiển nhiên hậu tố $i$ và hậu tố $sa[rk[i]-1]$ có tiền tố chung $A$.
    
    Từ đó có thể suy ra $lcp(i,sa[rk[i]-1])$ ít nhất là $height[rk[i-1]]-1$, tức là $height[rk[i]]\ge height[rk[i-1]]-1$.

### Cài đặt code tính mảng height trong O(n)

Lợi dụng bổ đề trên để tính trực tiếp:

```cpp
for (i = 1, k = 0; i <= n; ++i) {
  if (rk[i] == 0) continue;
  if (k) --k;
  while (s[i + k] == s[sa[rk[i] - 1] + k]) ++k;
  height[rk[i]] = k;
}
```

$k$ không vượt quá $n$, giảm tối đa $n$ lần, nên tăng tối đa $2n$ lần, tổng độ phức tạp là $O(n)$.

## Ứng dụng của mảng height

### Tiền tố chung dài nhất của hai substring { #tiền-tố-chung-dài-nhất-của-hai-xâu-con }

$lcp(sa[i],sa[j])=\min\{height[i+1..j]\}$

Hiểu trực quan: nếu $height$ luôn lớn hơn một số nào đó, thì bấy nhiêu vị trí đầu tiên luôn không thay đổi; ngược lại, do các hậu tố đã được sắp xếp, không thể nào thay đổi rồi lại quay trở lại giống như cũ được.

Chứng minh chặt chẽ có thể tham khảo [\[2004\] Suffix Array by. Từ Trí Lỗi][1].

Có định lý này rồi, việc tìm tiền tố chung dài nhất của hai substring được đưa về [bài toán RMQ](../topic/rmq.md).

### So sánh thứ tự từ điển của hai substring trong một string { #so-sánh-thứ-tự-từ-điển-của-hai-xâu-con-trong-một-xâu }

Giả sử cần so sánh quan hệ thứ tự giữa $A=S[a..b]$ và $B=S[c..d]$.

Nếu $lcp(a, c)\ge\min(|A|, |B|)$ thì $A<B\iff |A|<|B|$.

Ngược lại, $A<B\iff rk[a]< rk[c]$.

### Số lượng substring phân biệt { #số-lượng-xâu-con-phân-biệt }

Substring chính là tiền tố của hậu tố, vì vậy có thể duyệt qua từng hậu tố, tính tổng số tiền tố, rồi trừ đi phần bị trùng.

"Tổng số tiền tố" chính là số lượng substring, bằng $n(n+1)/2$.

Nếu duyệt các hậu tố theo thứ tự đã sắp xếp, số substring mới được thêm vào mỗi lần chính là phần tiền tố còn lại sau khi bỏ đi LCP với hậu tố đứng trước. Những tiền tố này chắc chắn là mới, nếu không sẽ vi phạm tính chất $lcp(sa[i],sa[j])=\min\{height[i+1..j]\}$. Chỉ có những tiền tố này là mới, vì phần LCP đã được tính khi duyệt hậu tố trước đó rồi.

Vậy đáp án là:

$\frac{n(n+1)}{2}-\sum\limits_{i=2}^nheight[i]$

### Độ dài lớn nhất của substring xuất hiện ít nhất k lần { #độ-dài-lớn-nhất-của-xâu-con-xuất-hiện-ít-nhất-k-lần }

Bài tập ví dụ: [「USACO06DEC」Milk Patterns](https://www.luogu.com.cn/problem/P2852).

??? note "Lời giải"
    Xuất hiện ít nhất $k$ lần có nghĩa là sau khi sắp xếp hậu tố, có ít nhất $k$ hậu tố liên tiếp nhận substring này làm tiền tố chung.
    
    Vì vậy, tìm giá trị nhỏ nhất của mỗi $k-1$ phần tử $height$ liên tiếp, rồi lấy giá trị lớn nhất trong các giá trị nhỏ nhất đó chính là đáp án.
    
    Có thể giải trong $O(n)$ bằng hàng đợi đơn điệu, nhưng dùng các cách khác cũng đủ để AC.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/sa/sa_2.cpp"
    ```

### Có tồn tại substring nào xuất hiện ít nhất hai lần không chồng lấn trong string văn bản không { #có-tồn-tại-xâu-con-nào-xuất-hiện-ít-nhất-hai-lần-không-chồng-lấn-trong-xâu-văn-bản-không }

Có thể chặt nhị phân độ dài $|s|$ của string mục tiêu, chia mảng $h$ thành các đoạn liên tiếp có LCP lớn hơn hoặc bằng $|s|$, dùng RMQ để tìm chỉ số lớn nhất và nhỏ nhất xuất hiện trong mỗi đoạn, nếu khoảng cách giữa hai chỉ số này thỏa mãn điều kiện, thì chắc chắn có string độ dài $|s|$ xuất hiện hai lần không chồng lấn.

### Các substring giống nhau liên tiếp { #các-xâu-con-giống-nhau-liên-tiếp }

Ta có thể duyệt độ dài $|s|$ của string liên tiếp, chia toàn bộ string thành các khối kích thước $|s|$, thực hiện truy vấn LCP và LCS cho đầu của hai khối kề nhau, chi tiết xem tại [\[2009\] Suffix Array — Công cụ mạnh mẽ để xử lý string][2].

Bài tập ví dụ: [「NOI2016」Tách string xuất sắc](https://loj.ac/p/2083).

### Kết hợp với DSU

Một số bài toán yêu cầu bạn chia Suffix Array thành các đoạn liên tiếp có độ dài LCP lớn hơn hoặc bằng một giá trị nào đó, tức là chia mảng $h$ thành các đoạn liên tiếp có giá trị nhỏ nhất lớn hơn hoặc bằng một giá trị nào đó và thống kê đáp án cho mỗi đoạn. Nếu có nhiều truy vấn, ta có thể xử lý các truy vấn offline. Khi giá trị cho trước giảm dần đơn điệu, số lượng đoạn thỏa mãn điều kiện luôn ít đi, và đoạn mới đều được tạo thành từ việc nối hai hoặc nhiều đoạn cũ, hơn nữa giá trị $h$ ở phần nằm giữa các đoạn cũ trong đoạn mới đều bằng giá trị vừa giảm tới này. Ta chỉ cần duy trì một DSU (Disjoint Set Union), mỗi lần gộp hai đoạn kề nhau lại và duy trì thông tin thống kê là được.

Bài toán kinh điển: [「NOI2015」Đại hội thử rượu](https://uoj.ac/problem/131)

### Kết hợp với Segment Tree { #kết-hợp-với-cây-phân-đoạn-segment-tree }

Một số bài toán yêu cầu tìm một số lượng phần tử đầu tiên thỏa mãn điều kiện, mà các phần tử này lại nằm trong một đoạn trên thứ tự sắp xếp hậu tố. Lúc này ta có thể dùng tính chất của sắp xếp trộn (Merge Sort) để gộp thông tin của hai nút, sử dụng Segment Tree để duy trì và truy vấn đáp án trên đoạn.

### Kết hợp với Ngăn xếp đơn điệu (Monotonic Stack)

Bài tập ví dụ: [「AHOI2013」Khác biệt](https://loj.ac/problem/2377)

??? note "Lời giải"
    Hai hạng tử đầu tiên trong tổng rất dễ xử lý, bằng $n(n-1)(n+1)/2$ (mỗi hậu tố xuất hiện $n-1$ lần, tổng độ dài các hậu tố là $n(n+1)/2$), mấu chốt là hạng tử cuối cùng, tức là LCP từng đôi một của các hậu tố.
    
    Ta biết $lcp(i,j)=k$ tương đương với $\min\{height[i+1..j]\}=k$. Vì vậy, có thể tính $lcp(i,j)$ như đóng góp vào đáp án của $\min\{x|i+1\le x\le j, height[x]=lcp(i,j)\}$.
    
    Xét xem đóng góp của mỗi vị trí vào đáp án là LCP của những cặp hậu tố nào: thực chất chính là chọn một hậu tố trong số các hậu tố liên tiếp bên trái nó có $height$ lớn hơn nó, và chọn một hậu tố trong số các hậu tố liên tiếp bên phải nó có $height$ không nhỏ hơn nó. Thứ này có thể tính bằng [Ngăn xếp đơn điệu](../ds/monotonic-stack.md).
    
    Phần ngăn xếp đơn điệu tương tự như [Luogu P2659 Dãy đẹp](https://www.luogu.com.cn/problem/P2659) và [Phương pháp đường treo (Hoverline)](../misc/hoverline.md).

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/sa/sa_3.cpp"
    ```

Bài toán tương tự: [「HAOI2016」Tìm ký tự giống nhau](https://loj.ac/problem/2064).

## Bài tập

-   [UVa 760 - DNA Sequencing](http://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=701)
-   [UVa 1223 - Editor](http://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=3664)
-   [Codechef - Tandem](https://www.codechef.com/problems/TANDEM)
-   [Codechef - Substrings and Repetitions](https://www.codechef.com/problems/ANUSAR)
-   [Codechef - Entangled Strings](https://www.codechef.com/problems/TANGLED)
-   [Codeforces - Martian Strings](http://codeforces.com/problemset/problem/149/E)
-   [Codeforces - Little Elephant and Strings](http://codeforces.com/problemset/problem/204/E)
-   [SPOJ - Ada and Terramorphing](http://www.spoj.com/problems/ADAPHOTO/)
-   [SPOJ - Ada and Substring](http://www.spoj.com/problems/ADASTRNG/)
-   [UVa - 1227 - The longest constant gene](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=3668)
-   [SPOJ - Longest Common Substring](http://www.spoj.com/problems/LCS/en/)
-   [UVa 11512 - GATTACA](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=2507)
-   [QOJ 11240 - Suffixes and Palindromes](https://qoj.ac/problem/11240)
-   [GYM - Por Costel and the Censorship Committee](http://codeforces.com/gym/100923/problem/D)
-   [UVa 1254 - Top 10](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3695)
-   [UVa 12191 - File Recover](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3343)
-   [UVa 12206 - Stammering Aliens](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=3358)
-   [Codechef - Jarvis and LCP](https://www.codechef.com/problems/INSQ16F)
-   [Luogu P8617 - Mẫu lặp lại](https://www.luogu.com.cn/problem/P8617)
-   [UVa 11107 - Life Forms](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=2048)
-   [UVa 12974 - Exquisite Strings](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=862&page=show_problem&problem=4853)
-   [UVa 10526 - Intellectual Property](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=1467)
-   [UVa 12338 - Anti-Rhyme Pairs](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=3760)
-   [DevSkills Reconstructing Blue Print of Life](https://devskill.com/CodingProblems/ViewProblem/328)
-   [UVa 12191 - File Recover](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3343)
-   [SPOJ - Suffix Array](http://www.spoj.com/problems/SARRAY/)
-   [Gym 102470J - Stammering Aliens](https://codeforces.com/gym/102470/problem/J)
-   [SPOJ - LCS2](http://www.spoj.com/problems/LCS2/)
-   [Codeforces - Fake News (hard)](http://codeforces.com/contest/802/problem/I)
-   [SPOJ - Longest Commong Substring](http://www.spoj.com/problems/LONGCS/)
-   [SPOJ - Lexicographical Substring Search](http://www.spoj.com/problems/SUBLEX/)
-   [Codeforces - Forbidden Indices](http://codeforces.com/contest/873/problem/F)
-   [Codeforces - Tricky and Clever Password](http://codeforces.com/contest/30/problem/E)
-   [Gym 101470B - Circle of digits](https://codeforces.com/gym/101470/problem/B)

## Tài liệu tham khảo

Các phần trên trang này (được thêm vào ở [4070a9b](https://github.com/OI-wiki/OI-wiki/pull/950/commits/4070a9b3db8576db16c74d3ec33806ad10476eef)) chủ yếu được dịch từ bài viết [Суффиксный массив](http://e-maxx.ru/algo/suffix_array) và bản dịch tiếng Anh của nó là [Suffix Array](https://cp-algorithms.com/string/suffix-array.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.

Tài liệu nghiên cứu:

1.  [\[2004\] Suffix Array by. Từ Trí Lỗi][1]

2.  [\[2009\] Suffix Array — Công cụ mạnh mẽ để xử lý string by. La Tuệ Khiên][2]

[1]: https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2004%E8%AE%BA%E6%96%87%E9%9B%86/%E8%AE%B8%E6%99%BA%E7%A3%8A--%E5%90%8E%E7%BC%80%E6%95%B0%E7%BB%84.pdf "[2004] Suffix Array by. Từ Trí Lỗi"

[2]: https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2009%E8%AE%BA%E6%96%87%E9%9B%86/11.%E7%BD%97%E7%A9%97%E9%AA%9E%E3%80%8A%E5%90%8E%E7%BC%80%E6%95%B0%E7%BB%84%E2%80%94%E2%80%94%E5%A4%84%E7%90%86%E5%AD%97%E7%AC%A6%E4%B8%B2%E7%9A%84%E6%9C%89%E5%8A%9B%E5%B7%A5%E5%85%B7%E3%80%8B/%E5%90%8E%E7%BC%80%E6%95%B0%E7%BB%84%E2%80%94%E2%80%94%E5%A4%84%E7%90%86%E5%AD%97%E7%AC%A6%E4%B8%B2%E7%9A%84%E6%9C%89%E5%8A%9B%E5%B7%A5%E5%85%B7.pdf "[2009] Suffix Array — Công cụ mạnh mẽ để xử lý xâu ký tự by. La Tuệ Khiên"
