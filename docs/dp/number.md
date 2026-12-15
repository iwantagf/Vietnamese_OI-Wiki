Trang này sẽ giới thiệu ngắn gọn về Quy hoạch động chữ số (Digit DP).

## Giới thiệu

Chữ số (digit) là việc tách một số ra từng chữ số một theo hàng đơn vị, hàng chục, hàng trăm, hàng nghìn, v.v., để quan tâm đến chữ số ở mỗi hàng của nó. Nếu là số thập phân thì mỗi chữ số đều nằm trong khoảng 0\~9, các hệ cơ số khác có thể suy ra tương tự hệ thập phân.

Quy hoạch động chữ số (Digit DP): Dùng để giải quyết một lớp bài toán đặc thù, loại bài toán này khá dễ nhận biết, thường có các đặc điểm sau:

1.  Yêu cầu thống kê số lượng các số thỏa mãn một số điều kiện nhất định (tức mục đích cuối cùng là đếm);

2.  Các điều kiện này sau khi biến đổi có thể hiểu và kiểm tra bằng tư tưởng «chữ số»;

3.  Đầu vào sẽ cung cấp một khoảng số (đôi khi chỉ cung cấp cận trên) làm giới hạn thống kê;

4.  Cận trên rất lớn (ví dụ $10^{18}$), duyệt vét cạn để kiểm tra sẽ bị quá thời gian (TLE).

Nguyên lý cơ bản của Quy hoạch động chữ số:

Phương pháp đếm ngây thơ nhất là tăng dần từng 1 đơn vị từ nhỏ đến lớn. Nhưng khi số lượng chữ số nhiều, quá trình đếm có rất nhiều phần lặp lại. Ví dụ, quá trình đếm từ 7000 đến 7999, từ 8000 đến 8999, và từ 9000 đến 9999 rất giống nhau: chúng đều có 3 chữ số cuối biến đổi từ 000 đến 999, chỉ khác chữ số hàng nghìn. Do đó có thể gộp các quá trình này lại và lưu kết quả đếm vào một mảng dùng chung. Mảng này thiết lập trạng thái dựa trên yêu cầu cụ thể của bài toán, dùng truy hồi hoặc DP để chuyển trạng thái.

Trong Quy hoạch động chữ số thường sử dụng kỹ thuật đếm thông thường, chẳng hạn tách đáp án trong một đoạn thành hai phần trừ nhau (tức $\mathit{ans}_{[l, r]} = \mathit{ans}_{[0, r]}-\mathit{ans}_{[0, l - 1]}$).

Sau khi đã có mảng đáp án dùng chung, bước tiếp theo là thống kê đáp án. Việc thống kê đáp án có thể chọn tìm kiếm có nhớ hoặc vòng lặp truy hồi. Để thống kê không trùng không sót tất cả các đáp án không vượt quá giới hạn trên, cần duyệt từng chữ số từ hàng cao đến hàng thấp, rồi xét xem mỗi chữ số có thể điền những số nào, cuối cùng dùng mảng đáp án dùng chung để thống kê kết quả.

Tiếp theo chúng ta hãy cùng xem cụ thể một vài bài toán.

## Ví dụ 1

???+ note "Ví dụ 1 [Luogu P2602 数字计数 (Đếm chữ số)](https://www.luogu.com.cn/problem/P2602)"
    Tóm tắt đề bài: Cho hai số nguyên dương $a,b$, hỏi trong tất cả các số nguyên thuộc đoạn $[a,b]$, mỗi chữ số (digit) xuất hiện bao nhiêu lần.

### Phương pháp 1

#### Giải thích

Nhận thấy đối với các số có đủ $\mathit{i}$ chữ số, số lần xuất hiện của mọi chữ số là như nhau, do đó đặt mảng $\mathit{dp}_i$ là số lần xuất hiện của mỗi chữ số trong các số có đủ $i$ chữ số (lúc này tạm thời chưa xử lý chữ số 0 đứng đầu). Khi đó ta có $\mathit{dp}_i=10 \times \mathit{dp}_{i−1}+10^{i−1}$, trong hai phần này, phần đầu là đóng góp từ $i-1$ chữ số trước, phần sau là đóng góp từ chữ số thứ $i$.

Khi đã có mảng $\mathit{dp}$, ta xét cách thống kê đáp án. Tách cận trên theo từng chữ số, duyệt từ cao xuống thấp: khi không bám sát cận trên, các chữ số phía sau có thể lấy tùy ý; khi bám sát cận trên, phía sau chỉ có thể lấy từ $0$ đến cận trên, chia thành hai phần để tính đóng góp riêng. Cuối cùng xét chữ số 0 đứng đầu: khi chữ số thứ $i$ là chữ số $0$ đứng đầu, lúc này các chữ số từ $1$ đến $\mathit{i-1}$ cũng đều là $0$, tức là đã tính thừa phần đáp án điền đầy $i-1$ chữ số, cần phải trừ thêm phần này đi.

#### Cài đặt

???+ note "Code tham khảo"
    ```cpp
    #include <cstdio>
    using namespace std;
    constexpr int N = 15;
    using ll = long long;
    ll l, r, dp[N], mi[N];
    ll ans1[N], ans2[N];
    int a[N];
    
    void solve(ll n, ll *ans) {
      ll tmp = n;
      int len = 0;
      while (n) a[++len] = n % 10, n /= 10;
      for (int i = len; i >= 1; --i) {
        for (int j = 0; j < 10; j++) ans[j] += dp[i - 1] * a[i];
        for (int j = 0; j < a[i]; j++) ans[j] += mi[i - 1];
        tmp -= mi[i - 1] * a[i], ans[a[i]] += tmp + 1;
        ans[0] -= mi[i - 1];
      }
    }
    
    int main() {
      scanf("%lld%lld", &l, &r);
      mi[0] = 1ll;
      for (int i = 1; i <= 13; ++i) {
        dp[i] = dp[i - 1] * 10 + mi[i - 1];
        mi[i] = 10ll * mi[i - 1];
      }
      solve(r, ans1), solve(l - 1, ans2);
      for (int i = 0; i < 10; ++i) printf("%lld ", ans1[i] - ans2[i]);
      return 0;
    }
    ```

### Phương pháp 2

#### Giải thích

Bài này cũng có thể dùng tìm kiếm có nhớ. $\mathit{dp}_i$ biểu thị đáp án có $i$ chữ số khi không bám cận trên và không có chữ số 0 đứng đầu.

Xem chi tiết trong chú thích code.

#### Quá trình

???+ note "Code tham khảo"
    ```cpp
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    using namespace std;
    using ll = long long;
    constexpr int N = 50005;
    ll a, b;
    ll f[15], ksm[15], p[15], now[15];
    
    ll dfs(int u, int x, bool f0,
           bool lim) {  // u là số chữ số, f0 có chữ số 0 đứng đầu không, lim có bám
                        // sát cận trên không
      if (!u) {
        if (f0) f0 = false;
        return 0;
      }
      if (!lim && !f0 && (~f[u])) return f[u];
      ll cnt = 0;
      int lst = lim ? p[u] : 9;
      for (int i = 0; i <= lst; i++) {  // Duyệt chữ số sẽ điền ở hàng này
        if (f0 && i == 0)
          cnt += dfs(u - 1, x, 1, lim && i == lst);  // Xử lý chữ số 0 đứng đầu
        else if (i == x && lim && i == lst)
          cnt += now[u - 1] + 1 +
                 dfs(u - 1, x, 0,
                     lim && i == lst);  // Lúc này các chữ số trước đã duyệt đều bám
                                        // sát cận trên đã cho.
        else if (i == x)
          cnt += ksm[u - 1] + dfs(u - 1, x, 0, lim && i == lst);
        else
          cnt += dfs(u - 1, x, 0, lim && i == lst);
      }
      if ((!lim) && (!f0))
        f[u] = cnt;  // Chỉ khi không bám cận trên và không có chữ số 0 đứng đầu mới
                     // có thể ghi nhớ
      return cnt;
    }
    
    ll gans(ll d, int dig) {
      int len = 0;
      memset(f, -1, sizeof(f));
      while (d) {
        p[++len] = d % 10;
        d /= 10;
        now[len] = now[len - 1] + p[len] * ksm[len - 1];
      }
      return dfs(len, dig, 1, 1);
    }
    
    int main() {
      scanf("%lld%lld", &a, &b);
      ksm[0] = 1;
      for (int i = 1; i <= 12; i++) ksm[i] = ksm[i - 1] * 10ll;
      for (int i = 0; i < 9; i++) printf("%lld ", gans(b, i) - gans(a - 1, i));
      printf("%lld\n", gans(b, 9) - gans(a - 1, 9));
      return 0;
    }
    ```

## Ví dụ 2

???+ note "Ví dụ 2 [HDU 2089 不要 62 (Không có 62)](https://acm.hdu.edu.cn/showproblem.php?pid=2089)"
    Tóm tắt đề bài: Thống kê trong một khoảng có bao nhiêu số mà trong các chữ số không được có số 4 và cũng không được có hai chữ số 62 đứng liên tiếp.

### Giải thích

Để loại bỏ số 4, ta chỉ cần bỏ qua nó khi duyệt mà không cần ghi nhớ cho điều này. Loại bỏ 62 lại liên quan đến hai chữ số, chữ số đứng trước có phải là 6 hay không sẽ ảnh hưởng đến việc đếm, do đó cần dùng trạng thái để lưu số lượng cách chọn khác nhau. $\mathit{dp}_{\mathit{pos},\mathit{sta}}$ biểu thị trạng thái ở vị trí thứ $\mathit{pos}$ hiện tại và chữ số đứng trước có phải là 6 hay không; ở đây $\mathit{sta}$ chỉ cần nhận giá trị 0 và 1: trường hợp chữ số trước không phải là 6 có thể gộp chung thành một loại, không ảnh hưởng đến việc đếm.

### Cài đặt

???+ note "Code tham khảo"
    ```cpp
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    using namespace std;
    int x, y, dp[15][3], p[50];
    
    void pre() {
      memset(dp, 0, sizeof(dp));
      dp[0][0] = 1;
      for (int i = 1; i <= 10; i++) {
        dp[i][0] = dp[i - 1][0] * 9 - dp[i - 1][1];
        dp[i][1] = dp[i - 1][0];
        dp[i][2] = dp[i - 1][2] * 10 + dp[i - 1][1] + dp[i - 1][0];
      }
    }
    
    int cal(int x) {
      int cnt = 0, ans = 0, tmp = x;
      while (x) {
        p[++cnt] = x % 10;
        x /= 10;
      }
      bool flag = false;
      p[cnt + 1] = 0;
      for (int i = cnt; i; i--) {  // Duyệt các chữ số từ cao xuống thấp
        ans += p[i] * dp[i - 1][2];
        if (flag)
          ans += p[i] * dp[i - 1][0];
        else {
          if (p[i] > 4) ans += dp[i - 1][0];
          if (p[i] > 6) ans += dp[i - 1][1];
          if (p[i] > 2 && p[i + 1] == 6) ans += dp[i][1];
          if (p[i] == 4 || (p[i] == 2 && p[i + 1] == 6)) flag = true;
        }
      }
      return tmp - ans;
    }
    
    int main() {
      pre();
      while (~scanf("%d%d", &x, &y)) {
        if (!x && !y) break;
        if (x > y) swap(x, y);
        printf("%d\n", cal(y + 1) - cal(x));
      }
      return 0;
    }
    ```

## Ví dụ 3

???+ note "Ví dụ 3 [SCOI2009 windy 数 (Số windy)](https://loj.ac/problem/10165)"
    Tóm tắt đề bài: Cho một khoảng $[l,r]$, tìm số lượng các số trong đó thỏa mãn điều kiện **không chứa chữ số $0$ đứng đầu và hai chữ số kề nhau chênh lệch ít nhất $2$**.

### Giải thích

Trước tiên, ta chuyển bài toán về dạng đơn giản hơn. Đặt $\mathit{ans}_i$ biểu thị số lượng số thỏa mãn điều kiện trong đoạn $[1,i]$, khi đó đáp án cần tìm là $\mathit{ans}_r-\mathit{ans}_{l-1}$.

Đối với một số nhỏ hơn $n$, từ cao xuống thấp chắc chắn tồn tại một chữ số nào đó sao cho giá trị tại chữ số này nhỏ hơn giá trị tương ứng tại chữ số đó của $n$, còn tất cả các chữ số trước đó đều bằng với các chữ số của $n$.

Dựa vào đó, có thể định nghĩa $f(i,st,op)$ biểu thị số lượng số khi đang xét đến chữ số thứ $i$ từ cao xuống thấp, trạng thái của tiền tố hiện tại là $st$ và quan hệ lớn nhỏ giữa tiền tố với số đang xét là $op$ ($op=1$ nghĩa là bằng, $op=0$ nghĩa là nhỏ hơn). Trong bài toán này, chữ số bị cấm ở hàng hiện tại chỉ phụ thuộc vào chữ số hàng trước, nên trạng thái tiền tố chính là giá trị của chữ số hàng trước. Ở các bài toán khác, giá trị này có thể là: tổng các chữ số của tiền tố, $\gcd$ của tất cả các chữ số tiền tố, phần dư của tiền tố khi chia lấy dư cho một số nào đó, hoặc kết hợp hai hay nhiều yếu tố trong số đó.

Viết **phương trình chuyển trạng thái**: $f(i,st,op)=\sum_{k=1}^{\mathit{maxx}} f(i+1,k,op=1~ \operatorname{and}~ k=\mathit{maxx} )\quad (|\mathit{st}-k|\ge 2)$

Ở đây $k$ là giá trị của chữ số tiếp theo đang được duyệt, còn $\mathit{maxx}$ là giá trị lớn nhất có thể lấy ở hiện tại. Bởi vì nếu $\mathit{op}=1$, giá trị bạn chọn ở hàng này chắc chắn không được lớn hơn giá trị tại hàng đó của số đang xét, ngược lại thì không bị giới hạn.

Các tiền tố khác nhau chỉ cần có ba tham số của $f$ tương ứng giống nhau thì đáp án sẽ giống nhau. Để tránh tính lặp lại, có thể sử dụng [tìm kiếm có nhớ](./memo.md).

### Cài đặt

???+ note "Code tham khảo"
    ```cpp
    int dfs(int x, int st, int op)  // op=1 =; op=0 <
    {
      if (!x) return 1;
      if (!op && ~f[x][st]) return f[x][st];
      int maxx = op ? dim[x] : 9, ret = 0;
      for (int i = 0; i <= maxx; i++) {
        if (abs(st - i) < 2) continue;
        if (st == 11 && i == 0)
          ret += dfs(x - 1, 11, op & (i == maxx));
        else
          ret += dfs(x - 1, i, op & (i == maxx));
      }
      if (!op) f[x][st] = ret;
      return ret;
    }
    
    int solve(int x) {
      memset(f, -1, sizeof f);
      dim.clear();
      dim.push_back(-1);
      int t = x;
      while (x) {
        dim.push_back(x % 10);
        x /= 10;
      }
      return dfs(dim.size() - 1, 11, 1);
    }
    ```

## Ví dụ 4

???+ note "Ví dụ 4.[SPOJMYQ10](https://www.spoj.com/problems/MYQ10/en/)"
    Tóm tắt đề bài: Giả sử viết tay tất cả các số nguyên trong đoạn $[n,m]$, có bao nhiêu số trông giống hệt nhau khi nhìn trong gương? ($n,m<10^{44}, T<10^5$)

### Giải thích

Chú ý: Do hình ảnh phản chiếu qua gương được xét ở đây, chỉ có $0,1,8$ có ảnh qua gương là chính nó. Vì vậy, «giống hệt nhau» ở đây không phải là string đối xứng (palindrome) theo nghĩa truyền thống, mà là string đối xứng chỉ chứa $0,1,8$.

Thứ nhất, trong quá trình Quy hoạch động chữ số, rõ ràng chỉ có thể chọn $0,1,8$.

Thứ hai, do giá trị vượt quá phạm vi `long long`, nên $[n,m]=[1,m]-[1,n-1]$ không còn áp dụng được nữa (xử lý số lớn khá rườm rà), mà cần kiểm tra xem $n$ có hợp lệ không, suy ra: $[n,m]=[1,m]-[1,n]+\mathrm{check}(n)$.

Vấn đề soi gương đã giải quyết, vậy làm sao kiểm tra đối xứng?

Chúng ta cần dùng một mảng nhỏ để ghi lại các giá trị trước đó. Khi chưa vượt quá một nửa độ dài, chỉ cần không vượt quá cận trên là được; khi đã vượt quá một nửa độ dài, còn cần kiểm tra xem có bằng với chữ số «đối xứng gương» với nó hay không.

Cần lưu ý thêm rằng, ở phần ghi nhớ của bài này không thể dùng `memset`, nếu không sẽ dẫn đến quá thời gian (TLE).

### Cài đặt

???+ note "Code tham khảo"
    ```cpp
    int check(char cc[]) {  // Xử lý đặc biệt cho n
      int strc = strlen(cc);
      for (int i = 0; i < strc; ++i) {
        if (!(cc[i] == cc[strc - i - 1] &&
              (cc[i] == '1' || cc[i] == '8' || cc[i] == '0')))
          return 0ll;
      }
      return 1ll;
    }
    
    // now: vị trí hiện tại, eff: số chữ số có nghĩa, fulc: có bám sát cận trên toàn
    // bộ không, ful0: có toàn 0 không
    int dfs(int now, int eff, bool ful0, bool fulc) {
      if (now == 0) return 1ll;
      if (!fulc && f[now][eff][ful0] != -1)  // Ghi nhớ
        return f[now][eff][ful0];
    
      int res = 0, maxk = fulc ? dig[now] : 9;
      for (int i = 0; i <= maxk; ++i) {
        if (i != 0 && i != 1 && i != 8) continue;
        b[now] = i;
        if (ful0 && i == 0)  // Toàn bộ chữ số 0 đứng đầu
          res += dfs(now - 1, eff - 1, 1, 0);
        else if (now > eff / 2)  // Chưa qua nửa độ dài
          res +=
              dfs(now - 1, eff, 0, fulc && (dig[now] == i));  // Đã qua nửa độ dài
        else if (b[now] == b[eff - now + 1])
          res += dfs(now - 1, eff, 0, fulc && (dig[now] == i));
      }
      if (!fulc) f[now][eff][ful0] = res;
      return res;
    }
    
    char cc1[100], cc2[100];
    int strc, ansm, ansn;
    
    int get(char cc[]) {  // Đóng gói xử lý
      strc = strlen(cc);
      for (int i = 0; i < strc; ++i) dig[strc - i] = cc[i] - '0';
      return dfs(strc, strc, 1, 1);
    }
    
    scanf("%s%s", cc1, cc2);
    printf("%lld\n", get(cc2) - get(cc1) + check(cc1));
    ```

## Ví dụ 5

???+ note "Ví dụ 5.[P3311 数数 (Đếm số)](https://www.luogu.com.cn/problem/P3311)"
    Đề bài: Ta gọi một số nguyên dương $x$ là số may mắn nếu và chỉ nếu biểu diễn thập phân của nó không chứa bất kỳ phần tử nào trong tập hợp string chữ số $S$ làm substring. Ví dụ khi $S = \{22, 333, 0233\}$, $233233$ là số may mắn, còn $23332333$, $2023320233$, $32233223$ không phải là số may mắn. Cho $n$ và $S$, tính số lượng số may mắn không lớn hơn $n$. Đáp án lấy phần dư cho $10^9 + 7$.
    
    $1 \leq n<10^{1201}, 1 \leq m \leq 100, 1 \leq \sum_{i = 1}^m |s_i| \leq 1500, \min_{i = 1}^m |s_i| \geq 1$, trong đó $|s_i|$ biểu thị độ dài của string $s_i$. $n$ không có chữ số $0$ đứng đầu, nhưng $s_i$ có thể có chữ số $0$ đứng đầu.

### Giải thích

Coi số như một string, bài toán chuyển thành khớp nhiều mẫu (multi-pattern matching), có thể sử dụng AC Automaton. Trong Quy hoạch động chữ số thông thường, ta duyệt các chữ số từ cao xuống thấp trước, rồi duyệt xem mỗi chữ số điền gì; còn ở bài này, ta duyệt số chữ số đã điền, rồi duyệt xem lúc này đang dừng ở nút nào trên AC Automaton, sau đó từ nút hiện tại chuyển sang nút con của nó trên AC Automaton.

Đặt $f(i,j,0/1)$ biểu thị hiện tại đã điền $i$ chữ số từ cao xuống thấp (tức là đã đi qua $i$ cạnh trên AC Automaton), lúc này đang dừng ở nút có chỉ số $j$, và hiện tại có đang bám sát cận trên hay không.

Còn về điều kiện «không chứa» trong đề bài, chỉ cần đánh dấu vào các nút kết thúc của mỗi string mẫu trên AC Automaton, trong quá trình DP hễ gặp các nút kết thúc này thì bỏ qua là được.

Việc chuyển trạng thái rất dễ nghĩ, xem chi tiết ở phần hàm main trong code.

### Cài đặt

???+ note "Code tham khảo"
    ```cpp
    #include <cstdio>
    #include <cstring>
    #include <queue>
    using namespace std;
    using ll = long long;
    constexpr int N = 1505;
    constexpr int mod = 1000000007;
    int n, m;
    char s[N], c[N];
    int ch[N][10], fail[N], ed[N], tot, len;
    
    void insert() {
      int now = 0;
      int L = strlen(s);
      for (int i = 0; i < L; ++i) {
        if (!ch[now][s[i] - '0']) ch[now][s[i] - '0'] = ++tot;
        now = ch[now][s[i] - '0'];
      }
      ed[now] = 1;
    }
    
    queue<int> q;
    
    void build() {
      for (int i = 0; i < 10; ++i)
        if (ch[0][i]) q.push(ch[0][i]);
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = 0; i < 10; ++i) {
          if (ch[u][i]) {
            fail[ch[u][i]] = ch[fail[u]][i], q.push(ch[u][i]),
            ed[ch[u][i]] |= ed[fail[ch[u][i]]];
          } else
            ch[u][i] = ch[fail[u]][i];
        }
      }
      ch[0][0] = 0;
    }
    
    ll f[N][N][2], ans;
    
    void add(ll &x, ll y) { x = (x + y) % mod; }
    
    int main() {
      scanf("%s", c);
      n = strlen(c);
      scanf("%d", &m);
      for (int i = 1; i <= m; ++i) scanf("%s", s), insert();
      build();
      f[0][0][1] = 1;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= tot; ++j) {
          if (ed[j]) continue;
          for (int k = 0; k < 10; ++k) {
            if (ed[ch[j][k]]) continue;
            add(f[i + 1][ch[j][k]][0], f[i][j][0]);
            if (k < c[i] - '0') add(f[i + 1][ch[j][k]][0], f[i][j][1]);
            if (k == c[i] - '0') add(f[i + 1][ch[j][k]][1], f[i][j][1]);
          }
        }
      }
      for (int j = 0; j <= tot; ++j) {
        if (ed[j]) continue;
        add(ans, f[n][j][0]);
        add(ans, f[n][j][1]);
      }
      printf("%lld\n", ans - 1);
      return 0;
    }
    ```

Bài toán này giúp ích rất tốt cho việc hiểu nguyên lý của Quy hoạch động chữ số.

## Bài tập

[Ahoi2009 self 同类分布 (Phân bố đồng loại)](https://www.luogu.com.cn/problem/P4127)

[Luogu P3413 SAC#1 - 萌数 (Số Moe)](https://www.luogu.com.cn/problem/P3413)

[HDU 6148 Valley Number](https://acm.hdu.edu.cn/showproblem.php?pid=6148)

[CF55D Beautiful numbers](http://codeforces.com/problemset/problem/55/D)

[CF628D Magic Numbers](http://codeforces.com/problemset/problem/628/D)
