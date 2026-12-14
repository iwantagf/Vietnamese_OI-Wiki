author: countercurrent-time, StudyingFather

IOI từ thế kỷ trước đã xuất hiện bài tương tác. Mặc dù trong những năm gần đây bài tương tác ít xuất hiện ở các kỳ thi cấp thấp hơn cấp tỉnh, nhưng trong năm 2019, chuỗi kỳ thi NOI liên tiếp xuất hiện hai bài tương tác là 《P5208\[WC2019]I 君的商店》 và 《P5473\[NOI2019]I 君的探险》, điều này có thể báo hiệu rằng bài tương tác đang quay trở lại với chuỗi kỳ thi NOI.

Bài tương tác không đòi hỏi nhiều kiến thức thuật toán nền tảng, thường cũng không có giới hạn thời gian quá khắt khe; mức độ tối ưu của chương trình thường chỉ phụ thuộc vào giới hạn số lần tương tác. Vì vậy khi học bài tương tác, nên luyện tập theo độ khó tăng dần. Nếu muốn rèn luyện tư duy thuật toán chứ không chỉ đơn thuần học thuộc thuật toán, thì việc giải các bài tương tác là một phương pháp rất tốt. Dù bài tương tác thường ít yêu cầu kiến thức thuật toán sẵn có, nhưng vẫn nên nắm vững một số thuật toán ở mức nâng cao và cấp tỉnh trước khi thử sức, bởi khi đó tư duy thuật toán và nền tảng kiến thức đã đạt đến một mức độ nhất định. Phần giới thiệu cơ bản về bài tương tác có thể tham khảo tại [Giới thiệu dạng bài - Bài tương tác](./problems.md#bài-toán-tương-tác) trên **OI Wiki**.

Các lỗi đặc thù của bài tương tác:

-   Sau mỗi lần xuất dữ liệu, thí sinh đều phải xả bộ đệm (flush buffer), nếu không sẽ gây ra lỗi Idleness limit exceeded (ILE). Ngoài ra, nếu đề bài có nhiều bộ test và chương trình có thể biết trước đáp án khi chưa đọc hết dữ liệu, vẫn phải đọc hết toàn bộ dữ liệu đó, nếu không cũng sẽ gây ra lỗi ILE do rối loạn luồng nhập (có thể gửi nhiều truy vấn cùng lúc, rồi nhận câu trả lời cho tất cả truy vấn đó một lần). Đồng thời cố gắng không sử dụng nhập nhanh (fast I/O).
-   Nếu chương trình truy vấn quá số lần cho phép, trên Codeforces sẽ trả về kết quả Wrong Answer (tuy nhiên hệ thống chấm sẽ ghi rõ nguyên nhân Wrong Answer), còn trên UVa sẽ trả về kết quả Protocol Limit Exceeded (PLE).
-   Nếu chương trình sai định dạng tương tác, UVa sẽ trả về kết quả Protocol Violation (PV).

Việc nhập xuất ở bài tương tác khá rườm rà, nên tách riêng thành các hàm nhập và hàm xuất.

Trong khi thi, nếu người ra đề cung cấp sẵn file header `grader` (dùng để debug bài tương tác kiểu grader) hoặc chương trình `checker` (dùng để debug bài tương tác qua stdio), việc debug bài tương tác sẽ tương đối đơn giản, bởi vì việc sinh test đối chiếu (stress test) cho bài tương tác khó hơn nhiều so với bài thông thường. Nếu không có `testlib.h`, một thư viện tương tác stdio cho bài có nhiều chi tiết tương tác thường dài khoảng 3KB code, cộng thêm 3KB cho trình đối chiếu, sẽ mất ít nhất một tiếng để cài đặt. Tuy nhiên, dù có công cụ debug hay không, việc debug code bài tương tác thường đòi hỏi thí sinh phải tự mô phỏng lại quá trình tương tác với chương trình; do đó bài tương tác yêu cầu thí sinh thiết kế được chương trình chất lượng cao, cố gắng làm đúng ngay từ lần đầu, đồng thời có khả năng kiểm tra lỗi tĩnh (static debugging) tốt.

Bài tập ví dụ:

-   [CF679A Bear and Prime 100](https://codeforces.com/problemset/problem/679/A)
-   [CF843B Interactive LowerBound](https://codeforces.com/problemset/problem/843/B)
-   [UOJ206\[APIO2016\]Gap](http://uoj.ac/problem/206)
-   [CF750F New Year and Finding Roots](https://codeforces.com/problemset/problem/750/F)
-   [UVa12731 太空站之谜 Mysterious Space Station](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=823&page=show_problem&problem=4584)

## CF679A Bear and Prime 100

Mỗi số nguyên tố đều có đúng hai ước, vì vậy ta chỉ cần duyệt trực tiếp các ước của số cần đoán. Do giới hạn tối đa 20 lần hỏi, và khi thử phân tích thừa số nguyên tố cho các số lớn (như 92) ta thấy cần duyệt tối đa đến các số nguyên tố không vượt quá $\lfloor\frac{n}{2}\rfloor$. Vì vậy trước tiên ta sàng các số nguyên tố trong phạm vi 50, rồi hỏi lần lượt tất cả các số đó.

Do bài này khá dễ viết trình đối chiếu, ta có thể thử toàn bộ các số trong miền giá trị. Ta sẽ phát hiện chương trình không xử lý đúng được bình phương của một số nguyên tố. Vì thế ta cần thêm các bình phương của 2, 3, 5, 7 là 4, 9, 25, 49 vào danh sách, tổng cộng có 19 số, thỏa mãn yêu cầu đề bài.

??? note "Mã tham khảo"
    ```cpp
    #include <cstdio>
    constexpr int prime[] = {2,  3,  4,  5,  7,  9,  11, 13, 17, 19,
                             23, 25, 29, 31, 37, 41, 43, 47, 49};
    int cnt = 0;
    char res[5];
    
    int main() {
      for (int i : prime) {
        printf("%d\n", i);
        fflush(stdout);
        scanf("%s", res);
        if (res[0] == 'y' && ++cnt == 2) return printf("composite"), 0;
      }
      printf("prime");
      return 0;
    }
    ```

## CF843B Interactive LowerBound

Danh sách liên kết có tối đa $5 \times 10 ^ 4$ phần tử, nhưng ta chỉ được hỏi tối đa $1999$ lần, và mỗi lần chỉ biết được phần tử đứng ngay sau nó, nên cách duyệt thông thường toàn bộ danh sách là bất khả thi. Để tiến gần trực tiếp đến vị trí phần tử mục tiêu chỉ có một cách: chọn điểm ngẫu nhiên.

Với trường hợp $n < 2000$ ta duyệt trực tiếp; khi $n \ge 2000$, ta chọn ngẫu nhiên 1000 điểm, lúc này khoảng cách kỳ vọng giữa các điểm là rất nhỏ, ta chỉ cần bắt đầu duyệt xuôi từ giá trị lớn nhất nhỏ hơn $x$, có thể chứng minh trước khi chạm tới điểm được chọn tiếp theo thì ta đã tìm ra đáp án. Trong quá trình duyệt, hễ gặp phần tử lớn hơn hoặc bằng $x$ là có thể dừng ngay.

Mặc dù ý tưởng tổng thể đơn giản, nhưng trên thực tế, nếu chưa từng học qua các thuật toán ngẫu nhiên không hoàn hảo như tôi luyện mô phỏng (Simulated Annealing), việc nghĩ ra hướng này có thể khá khó khăn.

Đồng thời vì Codeforces có cơ chế hack, nhiều người cố tình đánh sập các bài nộp không khởi tạo random seed, nên trước hàm `random_shuffle()` cần gọi `srand((size_t)new char)`.

??? note "Mã tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstdlib>
    constexpr int N = 50005;
    int n, start, x;
    int a[N];
    
    int main() {
      scanf("%d%d%d", &n, &start, &x);
      if (n < 2000) {
        int ans = 2e9;
        for (int i = 1; i <= n; i++) {
          printf("? %d\n", i), fflush(stdout);
          int val, next;
          scanf("%d%d", &val, &next);
          if (val >= x) ans = std::min(ans, val);
        }
        if (ans == 2e9) ans = -1;
        printf("! %d", ans), fflush(stdout);
      } else {
        srand((size_t) new char);
        int p = start, ans = 0;
        for (int i = 1; i <= n; i++) a[i] = i;
        std::random_shuffle(a + 1, a + n + 1);
        for (int i = 1; i <= 1000; i++) {
          printf("? %d\n", a[i]), fflush(stdout);
          int val, next;
          scanf("%d%d", &val, &next);
          if (val < x && val > ans) p = a[i], ans = val;
        }
        while (p != -1 && ans < x) {
          printf("? %d\n", p), fflush(stdout);
          int val, next;
          scanf("%d%d", &val, &next);
          ans = val;
          p = next;
        }
        if (ans < x) ans = -1;
        printf("! %d", ans), fflush(stdout);
      }
      return 0;
    }
    ```

## UOJ206\[APIO2016]Gap

Chia thành hai subtask để phân tích:

1.  Giới hạn số lần truy vấn.

    Xét lần truy vấn đầu tiên. Vì ban đầu ta chưa biết bất kỳ số nào, nên ta cần hỏi trên đoạn $[1, 10 ^ {18}]$ để thu được giá trị lớn nhất và nhỏ nhất.

    Do giới hạn số lần truy vấn vừa đúng bằng $\frac{N + 1}{2}$, ta nghĩ đến cách làm sao để mỗi lần đều thu được các giá trị chưa từng lấy trước đó, như vậy sẽ thu được toàn bộ dãy số trong phạm vi số lần cho phép. Cách làm rất đơn giản: sau mỗi lần truy vấn $[s, t]$, gọi hai giá trị nhận được là $mn, mx$, thì lần tiếp theo ta truy vấn $[mn + 1, mx - 1]$.

2.  Giới hạn kích thước đoạn truy vấn.

    Vì đề bài yêu cầu tổng số lượng phần tử nằm trong các đoạn truy vấn không được vượt quá $3N$, nên ta phải tối thiểu hóa các đoạn truy vấn. Cách ở trên không còn dùng được nữa vì tổng số phần tử trong các đoạn truy vấn của nó có quy mô $O(N ^ 2)$. Ta có thể nghĩ đến chặt nhị phân miền giá trị, nhưng cách này không đáng tin cậy, trường hợp xấu nhất có thể bị ép lên tới $O(N ^ 2)$. Do đó ta cần một phương pháp phân hoạch miền giá trị hiệu quả hơn, tránh hỏi lặp lại các điểm trong đoạn truy vấn gây lãng phí lượt hỏi.

    Nhận thấy đáp án không thể nhỏ hơn $\lfloor\frac{a_n - a_1}{N - 1}\rfloor$, nên ta có thể chia miền giá trị theo bước nhảy này: đặt $i$ ban đầu là 0, $ans$ ban đầu là giá trị trên, mỗi lần hỏi $[i, i + ans]$ và cập nhật $ans$, sau đó tăng $i$ thêm bước nhảy $ans$.

    Tuy nhiên cách này lại không phù hợp với subtask 1, vì trong trường hợp xấu nhất có thể có rất nhiều đoạn hỏi mà không chứa bất kỳ số nào.

??? note "Mã tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    
    #include "gap.h"
    
    long long findGap(int T, int N) {
      static long long a[100005] = {}, ans = 0;
      long long s = 0, t = 1e18, s1, t1;
      if (T == 1) {
        int l = 1, r = N;
        while (l <= r) {
          MinMax(s, t, &s1, &t1);
          a[l++] = s1, a[r--] = t1;
          s = s1 + 1, t = t1 - 1;
        }
        for (int i = 2; i <= N; i++) ans = std::max(ans, a[i] - a[i - 1]);
      } else if (T == 2) {
        MinMax(s, t, &s1, &t1);
        ans = (t1 - s1) / (N - 1);
        long long l = s1 + 1, r = t1, last = s1;
        for (long long i = l; i <= r;) {
          MinMax(i, i + ans, &s1, &t1);
          i += ans + 1;
          if (s1 != -1) ans = std::max(ans, s1 - last), last = t1;
        }
      }
      return ans;
    }
    ```

## CF750F New Year and Finding Roots

Nhìn thấy ràng buộc khắt khe $h \le 7$, số lần hỏi $\le 16$, ta cần tận dụng tối đa thông tin thu được từ mỗi lần truy cập một cách hết sức chặt chẽ.

Khi $h \le 4$ ta có thể duyệt vét cạn trực tiếp. Tuy nhiên khi $h > 4$ cần một thuật toán duyệt thật hiệu quả.

Chọn điểm ngẫu nhiên không phải cách hay, vì chọn ngẫu nhiên không thể biết mình đã đủ gần nút gốc hay chưa, và nếu chỉ chọn ngẫu nhiên đơn thuần, xác suất chạm trúng nút gốc ít nhất một lần là $1 - (\frac{2 ^ h - 2}{2 ^ h - 1})$, ngay cả khi loại bỏ trường hợp chọn trùng thì xác suất gặp nút gốc vẫn rất nhỏ.

Do $1 \le k \le 3$ và ta không biết hướng nào gần nút gốc hơn, nên ta xét trường hợp xấu nhất: khi $k = 3$, hai hướng duyệt đầu tiên đều đi xa khỏi nút gốc, chỉ có hướng thứ ba mới đi về phía nút gốc. Vì vậy ta bắt buộc phải duyệt theo cả ba hướng.

Xét hai phương pháp duyệt là BFS và DFS. Vì cây tìm kiếm của BFS có thể rất lớn, ta ưu tiên xét DFS. Dĩ nhiên, nếu ta biết được độ sâu hiện tại, và độ sâu hiện tại đủ nhỏ sao cho kích thước cây tìm kiếm trong phạm vi độ sâu đó nhỏ hơn hoặc bằng số lượt hỏi còn lại, ta có thể dùng trực tiếp BFS.

Biết được độ sâu của nút hiện tại cũng như hướng đang duyệt sẽ mang lại lợi thế rất lớn. Tuy nhiên việc biết được hiện tại đang đi về phía nút gốc hay nút lá là điều rất khó. Nếu dùng DFS, chỉ khi đi tới nút gốc ($k = 2$) hoặc nút lá ($k = 1$) ta mới biết được hướng đi hiện tại. Vì vậy ta cần cố gắng xác định độ sâu nút hiện tại, và không thể áp dụng các cách kiểu tìm kiếm sâu dần (IDDFS) để dừng giữa chừng khi đang duyệt.

Xét một nút xuất phát ngẫu nhiên, xuất phát từ nút này có thể gặp trường hợp xấu nhất nêu trên.

Nếu $k = 1$, ta biết ngay độ sâu của nút hiện tại.

Nếu $k = 2$, thì nút hiện tại chính là nút gốc.

Nếu $k = 3$, ta tiến hành DFS theo cả ba hướng. Nhận thấy trong đó có hai hướng đi thẳng xuống nút lá nên độ dài đường duyệt bằng nhau; hướng còn lại đi về phía nút gốc, nhưng giữa đường có thể vô tình rẽ nhầm xuống hướng nút lá nên độ dài đường duyệt sẽ lớn hơn. Lúc này ta có thể tính ra độ sâu của nút hiện tại.

Khi $k = 1$ hoặc $k = 3$, ta xét đường duyệt dài hơn. Ta có thể xác định nút có độ sâu nhỏ nhất trên đường đi đó (chắc chắn nhỏ hơn độ sâu của nút xuất phát). Nếu ta đánh dấu các nút đã thăm để không duyệt lại, thì từ nút này trở đi chỉ còn duy nhất một hướng có thể duyệt. Dù hướng này vẫn có thể đi tiếp xuống nút lá, nhưng trên đường đi đó chắc chắn lại tồn tại nút có độ sâu nhỏ hơn điểm xuất phát hiện tại, và ta có thể lặp lại các bước trên từ nút đó.

Tất nhiên, khi xét trường hợp xấu nhất của $h = 7$ (mỗi lần chỉ đi lên phía nút gốc đúng 1 bước rồi lại đi thẳng xuống nút lá), ta thấy nếu chỉ dùng DFS, trường hợp xấu nhất cần $\frac{(1 + 7) \times 7}{2} = 28$ lần hỏi. Nhưng vì ta đã biết độ sâu của nút xuất phát, nên ta tính được độ sâu của mọi nút đã duyệt, và dựa vào phân tích về BFS ở đầu bài để quyết định xem có thể BFS trực tiếp từ nút có độ sâu nhỏ nhất hay không.

Khi đó, ta tính được trường hợp xấu nhất cần 17 lần. Vì vậy ta nghĩ đến việc bỏ bớt một nút khỏi cây tìm kiếm (do DFS chỉ duyệt mù nên ta xét BFS): tức là khi thực hiện BFS với độ sâu $k$, cây tìm kiếm có tối đa $2 ^ k - 1$ nút, có thể cần $2 ^ k - 1$ lần hỏi mới xác định được nút nào có đúng 2 đỉnh kề. Nhưng nếu ta đã hỏi $2 ^ k - 2$ nút trong số đó mà vẫn chưa thấy, thì nút cuối cùng chắc chắn là nút gốc.

Khi đó lời giải tối ưu cho trường hợp xấu nhất là: với $h = 7$, bắt đầu DFS từ nút lá, mỗi lần chỉ đi lên phía nút gốc 1 bước rồi đi thẳng xuống nút lá; sau 10 lần hỏi, nút có độ sâu nhỏ nhất đã biết đang ở độ sâu 4; do đã biết nút cha của nó, ta BFS trực tiếp từ nút cha này (cây tìm kiếm có độ sâu 3, số nút là $2 ^ 3 - 1 = 7$). Khi BFS hỏi xong $2 ^ 3 - 2 = 6$ lần, ta xác định được nút cuối cùng trên cây BFS chính là nút gốc.

Như vậy thuật toán của chúng ta khớp vừa khít giới hạn tối đa 16 lần trong trường hợp xấu nhất.

??? note "Mã tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <queue>
    #include <vector>
    using namespace std;
    constexpr int N = 256 + 5;
    int T, h, chance;
    bool ok;
    vector<int> to[N], path;
    
    bool read(int x) {
      if (to[x].empty()) {
        printf("? %d\n", x), fflush(stdout);
        int k, t;
        scanf("%d", &k);
        if (k == 0) exit(0);
        for (int i = 0; i < k; i++) {
          scanf("%d", &t);
          to[x].push_back(t);
        }
        if (k == 2) {
          printf("! %d\n", x), fflush(stdout);
          return ok = true;
        }
        chance--;
      }
      return false;
    }
    
    bool dfs(int x) {
      if (to[x].empty()) path.push_back(x);
      if (read(x)) return true;
      for (int i : to[x])
        if (to[i].empty()) return dfs(i);
      return false;
    }
    
    void bfs(int s, int k) {
      queue<int> q;
      for (int i : to[s])
        if (to[i].empty()) q.push(i);
      for (int i = 1; i < k; i++) {
        int x = q.front();
        q.pop();
        if (read(x)) return;
        for (int j : to[x])
          if (to[j].empty()) q.push(j);
      }
      for (int i = 1; i < k; i++) {
        int x = q.front();
        q.pop();
        if (read(x)) return;
      }
      printf("! %d\n", q.front()), fflush(stdout);
    }
    
    int main() {
      for (scanf("%d", &T); T--;) {
        ok = false;
        for (int i = 0; i < N; i++) to[i].clear();
        chance = 16;
        scanf("%d", &h);
        if (h == 0) exit(0);
        vector<int> long_path;
        if (read(1)) continue;
        int root, dep;
        if (to[1].size() == 1)
          root = 1, dep = h;
        else {
          for (int i : to[1]) {
            path.clear();
            if (dfs(i)) break;
            if (path.size() > long_path.size()) swap(path, long_path);
          }
          if (ok) continue;
          dep = h - (path.size() + long_path.size()) / 2;
          root = long_path.at((long_path.size() - (h - dep)) - 1);
        }
        while ((1 << (dep - 1)) - 2 > chance) {
          path.clear();
          if (dfs(root)) break;
          dep = h - (h - dep + path.size()) / 2;
          root = path.at((path.size() - (h - dep)) - 1);
        }
        if (!ok) bfs(root, 1 << (dep - 2));
      }
      return 0;
    }
    ```

## UVa12731 太空站之谜 Mysterious Space Station

Vì phản hồi duy nhất là khi di chuyển có đụng tường hay không, nên ta cần cho robot đi càng sát tường càng tốt trong điều kiện không bị lạc, điều này có một số lợi ích sau:

-   Khi đi sát tường, rất dễ biết mình có đụng tường hay không, thu được tối đa thông tin.
-   Các ô sát tường đều là những ô không xuất hiện cổng dịch chuyển, giúp tránh việc robot bị lạc.

Do đó, nếu biết robot có thể đang ở một vị trí nào đó sát tường, ta có thể dùng [「Quy tắc một tay bám tường」](https://en.wikipedia.org/wiki/Maze_solving_algorithm) để kiểm chứng xem nó có thực sự ở vị trí đó hay không. Theo nguyên lý tô-pô, trong một mê cung có tường bao hai bên, nếu đi vào từ cửa vào và luôn dùng một tay chạm vào cùng một bên tường thì chắc chắn sẽ tìm được lối ra. Vì tường trong bài này là khép kín, nên chỉ cần đi dọc theo con đường sát tường là đảm bảo quay lại được điểm xuất phát mà không đụng tường. Ngoài ra, do con đường sát tường là chu trình kín lớn nhất trên bản đồ, trong code thực tế ta không cần cố tình đi đụng tường để chắc chắn robot đang ở sát tường mà có thể đánh dấu sẵn đường sát tường trên bản đồ. Hơn nữa hễ đụng tường là phải lập tức đi lùi theo đường cũ để vừa tránh robot bị lạc vừa giảm số bước đi.

Từ đó, ta suy ra phương pháp thử-sai để xác định robot có đang ở một ô cụ thể hay không: cho robot đi tới con đường sát tường mà không bước vào ô chưa biết hoặc cổng dịch chuyển đã biết, rồi đi một vòng quanh con đường sát tường đó. Nếu trong quá trình này không đụng tường, có thể khẳng định robot thực sự đang ở ô đó.

Ta có thể áp dụng cách trên: ban đầu đánh dấu tất cả các ô chưa biết trên bản đồ, sau đó duyệt từ trên xuống dưới, từ trái sang phải để kiểm tra từng ô chưa biết xem có phải cổng dịch chuyển hay không. Ta có thể đi tới phía trên ô chưa biết, rồi đi xuống, sang trái. Sau đó dùng phương pháp trên kiểm tra xem robot có đang ở bên trái ô chưa biết hay không. Nếu không, chứng tỏ robot không ở vị trí lẽ ra phải tới, tức ô chưa biết đó chính là cổng dịch chuyển.

Sau khi tìm được các ô cổng dịch chuyển thì cần xác định cặp ghép của $2k$ ô này, cách làm thực tế cũng rất đơn giản: chỉ cần ghép cặp vét cạn là được. Vì $k \le 5$, nên tối đa chỉ cần $9 + 7 + 5 + 3$ lần thử-sai. Để so sánh, việc kiểm tra toàn bộ các ô chưa biết trên bản đồ tối đa cần $121 - 40$ lần thử-sai.

Hiện tại đoạn code dưới đây chỉ qua được bài mirror trên UOJ: [#247.【Rujia Liu's Present 7】Mysterious Space Station](http://uoj.ac/problem/247), mà không qua được bài gốc trên UVa. Sau khi sửa code chuẩn của Lưu Nhữ Giai trên UOJ vẫn không thể qua được UVa, và tạm thời cũng không liên lạc được với Lưu Nhữ Giai. Vì vậy đoạn code dưới đây lấy chuẩn theo UOJ.

Tuy nhiên chất lượng code chuẩn của Lưu Nhữ Giai vẫn cao hơn rất nhiều so với đoạn code dưới đây, có thể xem [code chuẩn đã qua bài mirror trên UOJ](http://uoj.ac/submission/105789) ngay trên UOJ. Trên cùng một bộ test, số lần di chuyển mà code chuẩn sử dụng ít hơn rất nhiều.

??? note "Mã tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    #include <queue>
    #include <stack>
    
    #define Wall 0
    #define Unknown 1
    #define Space 2
    #define Gate 3
    #define Path 4
    
    const int N = 20;
    const int dir[8][2] = {{0, 1},  {1, 0}, {0, -1}, {-1, 0},
                           {-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
    const char dirs[5] = "ESWN";
    int n, m, k;
    int a[N][N], id[N][N];
    
    struct point {
      int x, y;
    
      point(int x = 0, int y = 0) : x(x), y(y) {}
    
      bool operator==(const point& tmp) const { return x == tmp.x && y == tmp.y; }
    
      bool operator!=(const point& tmp) const { return !(*this == tmp); }
    
      point side(int d) const { return point(x + dir[d][0], y + dir[d][1]); }
    
      int check(int d) { return a[x + dir[d][0]][y + dir[d][1]]; }
    
      int id() { return ::id[x][y]; }
    } start;
    
    std::vector<std::pair<point, int>> path;
    std::pair<point, point> ans[N];
    std::pair<point, bool> vis[N];
    
    bool walk(int d) {
      printf("MoveRobot %c\n", dirs[d]);
      fflush(stdout);
      int ret;
      scanf("%d", &ret);
      return ret;
    }
    
    bool walk(int d, std::stack<int>& st) {
      if (walk(d)) {
        st.push(d);
        return true;
      }
      return false;
    }
    
    bool read() {
      if (scanf("%d%d%d", &n, &m, &k) != 3) return false;
      if (n == 0) return false;
      memset(a, 0, sizeof(a));
      for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
          char c;
          std::cin >> c;
          if (c == 'S') start = point(i, j);
          if (c == '*')
            a[i][j] = Wall;
          else
            a[i][j] = Unknown;
        }
      return true;
    }
    
    void answer() {
      for (int i = 0; i < k; i++)
        printf("Answer %d %d\n", ans[i].first.id(), ans[i].second.id());
      fflush(stdout);
    }
    
    // Quy tắc một tay bám tường, vì Path sát tường là chu trình kín cực đại nên chỉ cần trong quá trình
    // đi dọc theo Path không gặp chướng ngại vật là được
    void wall_follower_init(point x, int last, int wallside, point s) {
      if (x == s && !path.empty()) return;
      if (x.check(wallside) == Path) {
        path.push_back(std::make_pair(x, wallside));
        wall_follower_init(x.side(wallside), wallside, last ^ 2, s);
      } else if (x.check(last) == Wall) {
        for (int i = 0; i < 4; i++)
          if (i != (last ^ 2) && x.check(i) != Wall) {
            path.push_back(std::make_pair(x, i));
            wall_follower_init(x.side(i), i, last, s);
            return;
          }
      } else {
        path.push_back(std::make_pair(x, last));
        wall_follower_init(x.side(last), last, wallside, s);
      }
    }
    
    void init() {
      int cnt = 1;
      for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
          if (a[i][j] == Unknown) {
            id[i][j] = cnt++;
            for (int k = 0; k < 8; k++)
              if (point(i, j).check(k) == Wall) {
                a[i][j] = Path;
                break;
              }
          } else
            id[i][j] = 0;
        }
      path.clear();
      int wallside = 0, last = 0;
      for (int i = 0; i < 4; i++)
        if (start.check(i) == Wall) {
          wallside = i;
          break;
        }
      for (int i = 0; i < 4; i++)
        if (start.check(i) == Path && i != (wallside ^ 2)) {
          last = i;
          break;
        }
      wall_follower_init(start, last, wallside, start);
    }
    
    void undo(std::stack<int>& st) {
      while (!st.empty()) walk(st.top() ^ 2), st.pop();
    }
    
    bool wall_follower(point x) {
      std::stack<int> st;
      bool ok = true;
      int i = 0;
      while (i < path.size() && path[i].first != x) i++;
      for (int j = i; ok && j < path.size(); j++) {
        if (walk(path[j].second))
          st.push(path[j].second);
        else
          ok = false;
      }
      for (int j = 0; ok && j < i; j++) {
        if (walk(path[j].second))
          st.push(path[j].second);
        else
          ok = false;
      }
      if (!ok) undo(st);
      return ok;
    }
    
    // Xác định bản thân hiện đang ở x, dùng phương pháp "dò đá qua sông",
    // chỉ cần đi dọc theo hướng tránh được chướng ngại vật, ô chưa biết và cổng dịch chuyển tới Path là được.
    // Dùng khi tìm cổng dịch chuyển và ghép cặp cổng dịch chuyển
    void bfs(point s, point t, std::vector<int>& v) {
      static int map[N][N] = {};
      memset(map, -1, sizeof(map));
      std::queue<point> q;
      map[s.x][s.y] = 4;
      q.push(s);
      while (!q.empty()) {
        point x = q.front();
        q.pop();
        if (x == t) break;
        for (int i = 0; i < 4; i++) {
          point y = x.side(i);
          if ((x.check(i) == Path || x.check(i) == Space) && map[y.x][y.y] == -1) {
            map[y.x][y.y] = i;
            q.push(y);
          }
        }
      }
      for (point x = t; x != s; x = x.side(map[x.x][x.y] ^ 2)) {
        v.push_back(map[x.x][x.y]);
      }
      std::reverse(v.begin(), v.end());
    }
    
    bool move(point s, point t, std::stack<int>& st) {  // Dùng khi đến gần cổng dịch chuyển
      static std::vector<int> v;
      v.clear();
      bfs(s, t, v);
      for (int i : v)
        if (!walk(i, st)) return false;
      return true;
    }
    
    // Di chuyển về phía tường nhanh nhất có thể
    bool make_sure(point x, int last) {
      if (a[x.x][x.y] == Path) return wall_follower(x);
      for (int i = 0; i < 4; i++)
        if ((x.check(i) == Path || x.check(i) == Space) && i != (last ^ 2)) {
          if (!walk(i)) return false;
          bool ret = make_sure(x.side(i), i);
          walk(i ^ 2);
          return ret;
        }
      return false;
    }
    
    void find_gate() {
      int cnt = 0;
      std::stack<int> st;
      for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
          if (cnt == k * 2 && a[i][j] == Unknown)
            a[i][j] = Space;
          else if (a[i][j] == Unknown) {
            bool ok = true;
            if (!move(start, point(i - 1, j), st))
              ok = false;
            else if (!walk(1, st))
              ok = false;
            else if (!walk(2, st))
              ok = false;
            else if (!make_sure(point(i, j - 1), -1))
              ok = false;
            if (!ok) {
              vis[cnt++] = std::make_pair(point(i, j), false);
              a[i][j] = Gate;
              for (int k = 0; k < 8; k++) {
                point y = point(i, j).side(k);
                if (point(i, j).check(k) == Unknown) a[y.x][y.y] = Space;
              }
            } else
              a[i][j] = Space;
            undo(st);
          }
    }
    
    void make_gate_pair() {
      int cnt = 0;
      std::stack<int> st;
      for (int i = 0; i < k * 2; i++)
        if (!vis[i].second)
          for (int j = 0; !vis[i].second && j < k * 2; j++)
            if (j != i && !vis[j].second) {
              bool ok = true;
              if (!move(start, vis[i].first.side(2), st))
                ok = false;
              else if (!walk(0, st))
                ok = false;
              else if (!make_sure(vis[j].first.side(0), -1))
                ok = false;
              if (ok) {
                ans[cnt++] = std::make_pair(vis[i].first, vis[j].first);
                vis[i].second = vis[j].second = true;
              }
              undo(st);
            }
    }
    
    int main() {
      while (read()) {
        init();
        find_gate();
        make_gate_pair();
        answer();
      }
      return 0;
    }
    ```

## Bài tập luyện tập

-   [Kỳ thi chuyên đề bài tương tác của Lưu Nhữ Giai (Rujia Liu's Present 7) có chất lượng rất cao, rất đáng để làm thử.](https://onlinejudge.org/contests/328-9976a2e2/)
-   [P5473\[NOI2019\]I 君的探险](https://www.luogu.com.cn/problem/P5473)
-   [P5208\[WC2019\]I 君的商店](https://www.luogu.com.cn/problem/P5208)

## Tài liệu tham khảo và đọc thêm

-   [Cài đặt tính năng bài tương tác cho online judge bằng pipe trên Linux](https://www.cnblogs.com/tsreaper/p/pipe-interactive.html)
