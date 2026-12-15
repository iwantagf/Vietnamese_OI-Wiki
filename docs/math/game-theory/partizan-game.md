Kiến thức tiên quyết: [Giới thiệu Lý thuyết trò chơi](./intro.md), [Trò chơi tổ hợp công bằng](./impartial-game.md)

Bài viết này thảo luận về [Trò chơi tổ hợp không công bằng](./intro.md#trò-chơi-tổ-hợp-không-công-bằng) (partizan game), tức là trò chơi tổ hợp mà tập nước đi tại một thế cờ phụ thuộc vào việc người nào đang đi.

Với trò chơi công bằng, định lý Sprague–Grundy cho phép thu gọn mọi thế cờ thành một số Nim duy nhất. Với trò chơi không công bằng, điều đó không còn đúng: hai người chơi có tập nước đi khác nhau nên một thế cờ có thể "nghiêng" về một phía. Lý thuyết trò chơi tổ hợp (combinatorial game theory, CGT) do John H. Conway, Elwyn R. Berlekamp và Richard K. Guy xây dựng cung cấp công cụ để phân tích loại trò chơi này: mỗi trò chơi được gán một **giá trị**, các giá trị này có thể cộng và so sánh với nhau, và nhiều giá trị chính là các số thực quen thuộc (số hữu tỉ nhị phân), ngoài ra còn có các giá trị "vô cùng bé" như $*$ hay $\uparrow$.

Bài viết trước tiên xây dựng ký hiệu và phân loại kết quả của trò chơi, sau đó định nghĩa tổng, phép so sánh và quan hệ bằng nhau giữa các trò chơi. Tiếp theo, bài viết giới thiệu các trò chơi có giá trị là số, các ví dụ kinh điển như Hackenbush xanh-đỏ và Cutcake, rồi đến các giá trị không phải số. Cuối cùng là các kỹ thuật cài đặt thường gặp trong lập trình thi đấu và bài tập ví dụ.

Trong toàn bài, nếu không có giải thích đặc biệt, mọi trò chơi đều là **trò chơi ngắn** (short game) theo **quy tắc thông thường** (normal play): chỉ có hữu hạn thế cờ, không có ván chơi dài vô hạn, và người không còn nước đi là người thua.

## Ký hiệu trò chơi

Hai người chơi được gọi là **Trái** (Left) và **Phải** (Right). Theo quy ước, Trái là người chơi "dương" (thường gắn với màu xanh, quân trắng, hoặc người chơi thứ nhất trong đề bài), Phải là người chơi "âm".

Tương tự như trong [Trò chơi tổ hợp công bằng](./impartial-game.md#ký-hiệu-trò-chơi), một thế cờ được mô tả hoàn toàn bởi các thế cờ mà nó có thể chuyển tới. Điểm khác biệt là bây giờ phải tách riêng nước đi của từng người.

???+ abstract "Ký hiệu trò chơi"
    Một trò chơi $G$ được viết là
    
    $$
    G = \{G^L \mid G^R\},
    $$
    
    trong đó $G^L$ chạy qua tập các **phương án của Trái** (Left options), tức các thế cờ Trái có thể chuyển tới bằng một nước đi, còn $G^R$ chạy qua tập các **phương án của Phải** (Right options).

Ký hiệu này không quy định ai là người đi tiếp theo: cùng một thế cờ $G$, nếu đến lượt Trái thì Trái chọn một $G^L$, nếu đến lượt Phải thì Phải chọn một $G^R$. Sau khi một người đi, lượt chuyển sang người còn lại.

Một vài trò chơi đơn giản nhất:

| Trò chơi | Ý nghĩa |
| --- | --- |
| $0 = \{\ \mid\ \}$ | Không ai có nước đi. Ai đến lượt thì thua. |
| $1 = \{0 \mid\ \}$ | Chỉ Trái có đúng một nước đi (tới $0$). |
| $-1 = \{\ \mid 0\}$ | Chỉ Phải có đúng một nước đi (tới $0$). |
| $* = \{0 \mid 0\}$ | Cả hai đều có thể đi tới $0$. Đây chính là Nim một đống với $1$ viên sỏi. |
| $2 = \{1 \mid\ \}$ | Trái có thể đi hai nước liên tiếp, Phải không có nước nào. |

Trò chơi công bằng là trường hợp đặc biệt mà ở mọi thế cờ, tập phương án của hai người trùng nhau. Ví dụ, số Nim $*n$ trong bài trước chính là $\{*0, *1, \cdots, *(n-1) \mid *0, *1, \cdots, *(n-1)\}$.

???+ example "Ví dụ: Domineering"
    Trên một bảng ô vuông, hai người chơi lần lượt đặt một quân domino che kín hai ô kề nhau còn trống. Trái chỉ được đặt domino **dọc**, Phải chỉ được đặt domino **ngang**. Ai không đặt được nữa thì thua.
    
    -   Bảng $1\times 1$: không ai đặt được, giá trị là $0$.
    -   Bảng $2\times 1$ (hai hàng, một cột): chỉ Trái đặt được một domino dọc, giá trị là $\{0\mid\ \} = 1$.
    -   Bảng $1\times 2$ (một hàng, hai cột): giá trị là $\{\ \mid 0\} = -1$.
    -   Bảng $3\times 1$: Trái đặt một domino dọc, còn lại một ô trống, giá trị là $\{0\mid\ \} = 1$.
    -   Bảng $2\times 2$: Trái đặt domino dọc vào một cột, cột còn lại là bảng $2\times 1$ có giá trị $1$; tương tự cho Phải. Vậy giá trị là $\{1 \mid -1\}$.
    
    Domineering là một trò chơi không công bằng điển hình: tại cùng một thế cờ, hai người có các nước đi hoàn toàn khác nhau.

## Phân loại kết quả

Trong trò chơi công bằng, chỉ có hai loại thế cờ: tất thắng và tất bại cho người đi trước. Với trò chơi không công bằng, kết quả còn phụ thuộc vào ai đi trước, nên có bốn khả năng.

???+ abstract "Lớp kết quả"
    Mỗi trò chơi ngắn $G$ thuộc đúng một trong bốn **lớp kết quả** (outcome class) sau:
    
    | Lớp | Tên gọi | Trái đi trước | Phải đi trước |
    | --- | --- | --- | --- |
    | $\mathcal L$ | Trái thắng (Left wins) | Trái thắng | Trái thắng |
    | $\mathcal R$ | Phải thắng (Right wins) | Phải thắng | Phải thắng |
    | $\mathcal N$ | Người đi trước thắng (Next player wins) | Trái thắng | Phải thắng |
    | $\mathcal P$ | Người đi sau thắng (Previous player wins) | Phải thắng | Trái thắng |

Với trò chơi công bằng, chỉ có hai lớp $\mathcal N$ và $\mathcal P$ xuất hiện, khớp với khái niệm trạng thái $\mathcal N$ và $\mathcal P$ trong bài trước.

Lớp kết quả có thể xác định đệ quy giống như phân tích trạng thái tất thắng, tất bại trên đồ thị trò chơi:

-   Trái đi trước thắng khi và chỉ khi tồn tại một $G^L$ mà ở đó Trái thắng khi Phải đi trước, tức là $G^L \in \mathcal L\cup\mathcal P$.
-   Phải đi trước thắng khi và chỉ khi tồn tại một $G^R$ mà ở đó Phải thắng khi Trái đi trước, tức là $G^R \in \mathcal R\cup\mathcal P$.

Kết hợp hai điều kiện trên ta được bảng sau:

| | Có $G^L\in\mathcal L\cup\mathcal P$ | Không có $G^L\in\mathcal L\cup\mathcal P$ |
| --- | --- | --- |
| **Có $G^R\in\mathcal R\cup\mathcal P$** | $\mathcal N$ | $\mathcal R$ |
| **Không có $G^R\in\mathcal R\cup\mathcal P$** | $\mathcal L$ | $\mathcal P$ |

???+ example "Ví dụ"
    -   $0 \in \mathcal P$: ai đến lượt cũng không đi được.
    -   $1 \in \mathcal L$: nếu Trái đi trước, Trái đi tới $0$ và Phải thua; nếu Phải đi trước, Phải không có nước đi.
    -   $-1 \in \mathcal R$, đối xứng với trường hợp trên.
    -   $* \in \mathcal N$: ai đi trước cũng đi tới $0$ và thắng.
    -   $\{1 \mid -1\} \in \mathcal N$: Trái đi trước thì đi tới $1\in\mathcal L$, Phải đi trước thì đi tới $-1\in\mathcal R$.

### Cài đặt: tìm lớp kết quả bằng tìm kiếm

Khi số thế cờ đủ nhỏ, ta có thể trực tiếp ghi nhớ hai giá trị cho mỗi thế cờ: "Trái đi trước có thắng không" và "Phải đi trước có thắng không". Hai hàm này gọi đệ quy lẫn nhau.

???+ note "Cài đặt: lớp kết quả của Domineering"
    ```cpp
    #include <iostream>
    #include <unordered_map>
    
    // Domineering trên bảng m x n (m * n <= 25): Trái đặt domino dọc, Phải đặt
    // domino ngang. Trạng thái là bitmask các ô đã bị chiếm.
    int m, n;
    std::unordered_map<unsigned, bool> memoL, memoR;
    
    bool leftFirstWins(unsigned s);
    bool rightFirstWins(unsigned s);
    
    // Trái đi trước có thắng không?
    bool leftFirstWins(unsigned s) {
      auto it = memoL.find(s);
      if (it != memoL.end()) return it->second;
      bool win = false;
      for (int i = 0; i + 1 < m && !win; ++i)
        for (int j = 0; j < n && !win; ++j) {
          unsigned a = 1u << (i * n + j), b = 1u << ((i + 1) * n + j);
          if (!(s & a) && !(s & b) && !rightFirstWins(s | a | b)) win = true;
        }
      return memoL[s] = win;
    }
    
    // Phải đi trước có thắng không?
    bool rightFirstWins(unsigned s) {
      auto it = memoR.find(s);
      if (it != memoR.end()) return it->second;
      bool win = false;
      for (int i = 0; i < m && !win; ++i)
        for (int j = 0; j + 1 < n && !win; ++j) {
          unsigned a = 1u << (i * n + j), b = 1u << (i * n + j + 1);
          if (!(s & a) && !(s & b) && !leftFirstWins(s | a | b)) win = true;
        }
      return memoR[s] = win;
    }
    
    char outcome() {
      memoL.clear();
      memoR.clear();
      bool l = leftFirstWins(0), r = rightFirstWins(0);
      if (l && r) return 'N';
      if (l) return 'L';
      if (r) return 'R';
      return 'P';
    }
    
    int main() {
      for (m = 1; m <= 4; ++m) {
        for (n = 1; n <= 4; ++n) std::cout << outcome() << ' ';
        std::cout << '\n';
      }
    }
    ```
    
    Kết quả (hàng thứ $m$, cột thứ $n$ là lớp kết quả của bảng $m\times n$):
    
    ```text
    P R R R
    L N N R
    L N N R
    L L L N
    ```
    
    Có thể thấy bảng $n\times m$ luôn có lớp kết quả "đối xứng" với bảng $m\times n$ (đổi vai $\mathcal L$ và $\mathcal R$), vì xoay bảng $90^\circ$ tương đương với đổi vai hai người chơi.

Cách làm này chỉ dùng được khi toàn bộ trò chơi đủ nhỏ. Trong các bài toán thực tế, trò chơi thường là **tổng** của nhiều trò chơi con độc lập, và số thế cờ của tổng tăng theo cấp số nhân. Đó là lúc cần đến lý thuyết dưới đây.

## Tổng, phép đối và phép so sánh

### Tổng của trò chơi

Định nghĩa tổng tương tự như với trò chơi công bằng[^more-sums]: hai trò chơi diễn ra song song, mỗi lượt người chơi chọn đúng một trò chơi con để đi một nước.

???+ note "Tổng của trò chơi"
    Tổng của $G$ và $H$ là
    
    $$
    G + H = \{G^L + H,\ G + H^L \mid G^R + H,\ G + H^R\}.
    $$

Nói cách khác, phương án của Trái trong $G+H$ là đi một nước của Trái trong $G$ (giữ nguyên $H$), hoặc đi một nước của Trái trong $H$ (giữ nguyên $G$); tương tự cho Phải. Phép cộng có tính giao hoán và kết hợp, và $G + 0 = G$ (theo nghĩa đồng nhất về cấu trúc).

### Phép đối

???+ note "Trò chơi đối"
    Trò chơi **đối** (negative) của $G$ là trò chơi thu được khi đổi vai hai người chơi:
    
    $$
    -G = \{-G^R \mid -G^L\}.
    $$

Ví dụ $-1 = \{\ \mid 0\}$ đúng là đối của $1 = \{0\mid\ \}$, còn $-* = \{-0\mid -0\} = *$. Với trò chơi công bằng thì luôn có $-G = G$. Với Domineering, $-G$ chính là bảng $G$ xoay $90^\circ$.

Ta viết $G - H$ thay cho $G + (-H)$.

### Phép so sánh

Ý tưởng then chốt là: một trò chơi "tốt cho Trái" khi Trái thắng được nó ngay cả khi phải nhường Phải đi trước.

???+ abstract "Quan hệ thứ tự"
    Định nghĩa
    
    -   $G \ge 0$ khi và chỉ khi Trái thắng $G$ khi Phải đi trước, tức là $G\in\mathcal L\cup\mathcal P$;
    -   $G \le 0$ khi và chỉ khi Phải thắng $G$ khi Trái đi trước, tức là $G\in\mathcal R\cup\mathcal P$;
    -   $G \ge H$ khi và chỉ khi $G - H \ge 0$;
    -   $G = H$ khi và chỉ khi $G\ge H$ và $H \ge G$, tức là $G - H \in \mathcal P$.

Từ đó, bốn lớp kết quả tương ứng với bốn quan hệ giữa $G$ và $0$:

| Quan hệ | Lớp kết quả | Ý nghĩa |
| --- | --- | --- |
| $G > 0$ | $\mathcal L$ | Trái thắng |
| $G < 0$ | $\mathcal R$ | Phải thắng |
| $G = 0$ | $\mathcal P$ | Người đi sau thắng |
| $G \parallel 0$ | $\mathcal N$ | Người đi trước thắng |

Ở đây $G\parallel H$ (đọc là $G$ **không so sánh được** hay **mờ** (fuzzy, confused) với $H$) nghĩa là cả $G\ge H$ lẫn $H\ge G$ đều không đúng. Như vậy, khác với số thực, các trò chơi chỉ tạo thành một **thứ tự bộ phận** (partial order). Ta cũng dùng ký hiệu $G \lhd H$ cho "$G < H$ hoặc $G\parallel H$" (tức là không có $G\ge H$), và $G \rhd H$ cho "$G > H$ hoặc $G\parallel H$".

Quan hệ $=$ định nghĩa như trên có ý nghĩa thực sự là "thay thế được cho nhau":

???+ note "Định lý"
    1.  $G - G = 0$ với mọi trò chơi $G$.
    2.  $G = H$ khi và chỉ khi với mọi trò chơi $X$, $G + X$ và $H + X$ thuộc cùng một lớp kết quả.
    3.  Nếu $G = G'$ thì $G + H = G' + H$. Nếu $G\ge 0$ và $H\ge 0$ thì $G+H\ge 0$.
    4.  Các trò chơi ngắn, sau khi đồng nhất các trò chơi bằng nhau, tạo thành một **nhóm Abel có thứ tự bộ phận** với phép cộng, phần tử không là $0$ và phần tử đối của $G$ là $-G$.

??? note "Chứng minh ý 1 và một phần ý 3"
    **Ý 1.** Trong $G - G = G + (-G)$, người đi sau chỉ cần dùng **chiến thuật bắt chước** (mirror strategy, hay còn gọi là chiến thuật Tweedledum–Tweedledee): mỗi khi đối thủ đi một nước trong một thành phần, ta đi nước tương ứng trong thành phần còn lại. Chẳng hạn, nếu Trái đi từ $G$ tới $G^L$ thì Phải đi từ $-G$ tới $-G^L$ (đây là một phương án của Phải trong $-G$ theo định nghĩa phép đối). Sau mỗi cặp nước đi, thế cờ lại có dạng $K - K$. Vì trò chơi hữu hạn, người đi trước sẽ là người hết nước đi trước. Vậy $G - G\in\mathcal P$, tức là $G - G = 0$.
    
    **Ý 3 (phần sau).** Giả sử $G\ge 0$ và $H\ge 0$, xét $G + H$ với Phải đi trước. Trái áp dụng chiến thuật thắng khi Phải đi trước của $G$ trong thành phần $G$, và của $H$ trong thành phần $H$: mỗi khi Phải đi trong thành phần nào, Trái trả lời trong chính thành phần đó. Như vậy trong mỗi thành phần Trái luôn có nước trả lời, nên Phải là người hết nước đi trước.
    
    Từ ý 1 và ý 3 suy ra các ý còn lại. Chẳng hạn với ý 2: nếu $G=H$ và $H + X\ge 0$ thì $G + X = (G - H) + (H + X) \ge 0$ (cần thêm tính chất "cộng thêm một trò chơi bằng $0$ không đổi lớp kết quả", được chứng minh tương tự bằng chiến thuật trả lời trong cùng thành phần). Chiều ngược lại lấy $X = -H$.

Ý 2 là lý do toàn bộ lý thuyết hoạt động: muốn biết kết quả của một tổng lớn, ta có thể thay từng thành phần bằng một trò chơi **bằng** nó nhưng đơn giản hơn, rồi mới tính.

### Tiêu chí so sánh đệ quy

Định nghĩa $G\ge H$ qua $G - H\ge 0$ có thể viết lại thành một điều kiện đệ quy trực tiếp trên các phương án, rất tiện cho việc cài đặt:

???+ abstract "Tiêu chí so sánh"
    $G\ge H$ khi và chỉ khi **không** tồn tại $G^R$ nào thỏa mãn $G^R \le H$, và **không** tồn tại $H^L$ nào thỏa mãn $G \le H^L$.

Thật vậy, $G - H \ge 0$ nghĩa là Phải đi trước trong $G - H$ thì thua, tức là mọi nước đi của Phải đều dẫn tới thế cờ mà Trái (đi trước) thắng. Các nước đi của Phải trong $G - H$ có dạng $G^R - H$ hoặc $G - H^L$; "Trái đi trước thắng" ở thế cờ $K$ nghĩa là không có $K\le 0$. Vậy điều kiện là không có $G^R - H\le 0$ và không có $G - H^L \le 0$.

???+ note "Cài đặt: so sánh hai trò chơi"
    Đoạn mã sau biểu diễn mỗi trò chơi như một nút trong DAG, và cài đặt phép cộng cùng phép so sánh theo đúng các định nghĩa ở trên. Độ phức tạp là hàm mũ theo kích thước trò chơi, nên chỉ dùng để thử nghiệm với các trò chơi nhỏ, kiểm chứng giả thuyết hoặc đánh bảng.
    
    ```cpp
    #include <functional>
    #include <iostream>
    #include <map>
    #include <vector>
    
    // Biểu diễn trò chơi ngắn dưới dạng các nút trong một DAG: mỗi nút lưu danh
    // sách chỉ số các phương án của Trái và của Phải.
    struct Game {
      std::vector<int> L, R;
    };
    
    std::vector<Game> g;
    std::map<std::pair<int, int>, bool> memo;
    
    int make(std::vector<int> L, std::vector<int> R) {
      g.push_back({L, R});
      return (int)g.size() - 1;
    }
    
    // G >= H khi và chỉ khi không có G^R <= H và không có H^L >= G.
    bool ge(int a, int b) {
      auto key = std::make_pair(a, b);
      auto it = memo.find(key);
      if (it != memo.end()) return it->second;
      bool res = true;
      for (int r : g[a].R)
        if (ge(b, r)) res = false;  // G^R <= H
      for (int l : g[b].L)
        if (res && ge(l, a)) res = false;  // H^L >= G
      return memo[key] = res;
    }
    
    // Tổng G + H, tạo nút mới (có ghi nhớ để không nổ số nút).
    std::map<std::pair<int, int>, int> sumMemo;
    
    int add(int a, int b) {
      auto key = std::make_pair(a, b);
      auto it = sumMemo.find(key);
      if (it != sumMemo.end()) return it->second;
      std::vector<int> L, R;
      for (int l : g[a].L) L.push_back(add(l, b));
      for (int l : g[b].L) L.push_back(add(a, l));
      for (int r : g[a].R) R.push_back(add(r, b));
      for (int r : g[b].R) R.push_back(add(a, r));
      int id = make(L, R);
      return sumMemo[key] = id;
    }
    
    const char* compare(int a, int b) {
      bool x = ge(a, b), y = ge(b, a);
      if (x && y) return "=";
      if (x) return ">";
      if (y) return "<";
      return "||";
    }
    
    int main() {
      int zero = make({}, {});
      int one = make({zero}, {});
      int star = make({zero}, {zero});
      int half = make({zero}, {one});
      int up = make({zero}, {star});
      std::cout << "1/2 + 1/2 ? 1  : " << compare(add(half, half), one) << '\n';
      std::cout << "*         ? 0  : " << compare(star, zero) << '\n';
      std::cout << "* + *     ? 0  : " << compare(add(star, star), zero) << '\n';
      std::cout << "up        ? 0  : " << compare(up, zero) << '\n';
      std::cout << "up        ? *  : " << compare(up, star) << '\n';
      std::cout << "up + *    ? 0  : " << compare(add(up, star), zero) << '\n';
      std::cout << "up        ? 1/2: " << compare(up, half) << '\n';
    }
    ```
    
    Kết quả:
    
    ```text
    1/2 + 1/2 ? 1  : =
    *         ? 0  : ||
    * + *     ? 0  : =
    up        ? 0  : >
    up        ? *  : ||
    up + *    ? 0  : ||
    up        ? 1/2: <
    ```
    
    Ý nghĩa của các trò chơi `half` và `up` sẽ được giải thích ở các mục sau.

### Rút gọn trò chơi

Vì có thể thay một trò chơi bằng một trò chơi bằng nó, ta muốn tìm dạng đơn giản nhất. Có hai phép rút gọn cơ bản:

-   **Loại bỏ phương án bị trội** (dominated option): nếu $G$ có hai phương án của Trái $G^{L_1}\le G^{L_2}$ thì có thể bỏ $G^{L_1}$ mà giá trị của $G$ không đổi, vì Trái không bao giờ cần chọn phương án kém hơn. Tương tự, nếu $G^{R_1}\ge G^{R_2}$ thì có thể bỏ $G^{R_1}$.
-   **Đi tắt qua phương án khả nghịch** (reversible option): nếu một phương án của Trái $G^{L_1}$ có một phương án của Phải $G^{L_1R_1}$ thỏa mãn $G^{L_1R_1}\le G$, thì có thể thay $G^{L_1}$ bằng toàn bộ các phương án của Trái của $G^{L_1R_1}$. Trực giác: nếu Trái đi tới $G^{L_1}$, Phải sẽ lập tức trả lời bằng $G^{L_1R_1}$ (một thế cờ không tốt hơn $G$ đối với Trái), nên ta có thể coi như Trái đi thẳng tới các phương án tiếp theo. Trường hợp cho Phải được định nghĩa đối xứng.

???+ note "Định lý dạng chính tắc"
    Mỗi trò chơi ngắn bằng đúng một trò chơi không còn phương án bị trội và phương án khả nghịch nào (ở mọi thế cờ con). Trò chơi đó gọi là **dạng chính tắc** (canonical form) của $G$. Hai trò chơi bằng nhau khi và chỉ khi chúng có cùng dạng chính tắc.

Các chương trình tính toán CGT như CGSuite tính giá trị trò chơi bằng cách đưa về dạng chính tắc. Trong lập trình thi đấu, ta hiếm khi phải cài đặt đầy đủ thuật toán này; thay vào đó, các bài toán thường được thiết kế sao cho giá trị của từng thành phần thuộc một tập nhỏ đã biết (thường là các số), có thể đánh bảng hoặc tìm quy luật.

## Số

### Số nguyên

Trò chơi $n = \{n-1\mid\ \}$ với $n$ nguyên dương có nghĩa là Trái có đúng $n$ nước đi "dự trữ", còn Phải không có nước nào. Tương tự $-n = \{\ \mid -(n-1)\}$. Ta có thể kiểm tra rằng phép cộng các trò chơi này khớp với phép cộng số nguyên, ví dụ $1 + 1 = 2$ và $2 + (-1) = 1$. Nói cách khác, **một số nguyên dương $n$ là lợi thế $n$ nước đi của Trái**.

Đây là ví dụ cho thấy vì sao trò chơi không công bằng khác trò chơi công bằng: trong trò chơi công bằng $* + * = 0$, nhưng $1 + 1 = 2 \neq 0$.

### Số hữu tỉ nhị phân

Xét trò chơi $\{0\mid 1\}$. Nó dương vì nếu Phải đi trước, Phải phải đi tới $1$ và Trái thắng; nếu Trái đi trước, Trái đi tới $0$ và Phải thua. Nhưng nó nhỏ hơn $1$, vì trong $\{0\mid 1\} - 1$, ai đi trước cũng thua. Hơn nữa, có thể kiểm tra trực tiếp (chẳng hạn bằng chương trình ở trên) rằng

$$
\{0\mid 1\} + \{0\mid 1\} = 1.
$$

Vì vậy, ta đặt $\{0\mid 1\} = \frac12$. Tổng quát hơn, với $m$ lẻ và $k\ge 1$:

$$
\frac{m}{2^k} = \left\{\frac{m-1}{2^k}\ \middle|\ \frac{m+1}{2^k}\right\}.
$$

Ví dụ $\frac14 = \{0\mid\frac12\}$, $\frac34 = \{\frac12\mid 1\}$, $\frac32 = \{1\mid 2\}$, $-\frac12 = \{-1\mid 0\}$. Các số dạng $m/2^k$ được gọi là **số hữu tỉ nhị phân** (dyadic rational). Phép cộng và so sánh các trò chơi này khớp hoàn toàn với phép cộng và so sánh số hữu tỉ thông thường.

???+ abstract "Số"
    Một trò chơi $G$ được gọi là một **số** (number) nếu mọi phương án của nó đều là số, và mọi phương án của Trái đều nhỏ hơn mọi phương án của Phải: $G^L < G^R$ với mọi $G^L, G^R$.

Mọi số trong trò chơi ngắn đều bằng một số hữu tỉ nhị phân. Lớp số này mở rộng ra trò chơi vô hạn chính là **số siêu thực** (surreal number) của Conway, bao gồm cả số thực lẫn các số vô cùng lớn, vô cùng bé. Trong lập trình thi đấu, ta chỉ cần quan tâm tới số hữu tỉ nhị phân.

### Định lý đơn giản nhất

Làm thế nào để biết giá trị của một trò chơi như $\{1\mid 4\}$ hay $\{\frac12\mid\frac58\}$? Câu trả lời là định lý sau, công cụ quan trọng nhất để tính giá trị các trò chơi dạng số.

???+ note "Định lý đơn giản nhất (Simplicity Theorem)"
    Cho $G = \{G^L\mid G^R\}$. Nếu tồn tại số $x$ thỏa mãn $G^L \lhd x$ với mọi $G^L$ và $x\lhd G^R$ với mọi $G^R$, thì $G$ bằng số **đơn giản nhất** thỏa mãn điều kiện đó.
    
    Đặc biệt, nếu mọi phương án đều là số và $a = \max G^L < b = \min G^R$ (quy ước $a=-\infty$ nếu không có $G^L$, $b=+\infty$ nếu không có $G^R$), thì $G$ là số đơn giản nhất nằm **thực sự** giữa $a$ và $b$.

Ở đây "đơn giản nhất" được hiểu như sau:

1.  Nếu khoảng $(a, b)$ chứa số nguyên, thì số đơn giản nhất là số nguyên có **giá trị tuyệt đối nhỏ nhất** trong khoảng.
2.  Nếu không, đó là số hữu tỉ nhị phân $m/2^k$ có $k$ **nhỏ nhất** trong khoảng (với $k$ nhỏ nhất như vậy, số này là duy nhất).

???+ example "Ví dụ"
    -   $\{1\mid 4\} = 2$: các số nguyên trong $(1,4)$ là $2, 3$, chọn $2$.
    -   $\{-3\mid 5\} = 0$, $\{\ \mid\ \} = 0$, $\{-2\mid\ \} = 0$, $\{3\mid\ \} = 4$.
    -   $\{0\mid\frac14\} = \frac18$: trong $(0, \frac14)$ không có số nào mẫu $2$ hoặc $4$, số mẫu $8$ duy nhất là $\frac18$.
    -   $\{\frac12\mid\frac58\} = \frac{9}{16}$.
    -   $\{\frac14\mid\frac34\}=\frac12$.

??? note "Cài đặt: số đơn giản nhất trong một khoảng"
    Số đơn giản nhất trong khoảng mở $(a,b)$ tương ứng với việc đi xuống cây nhị phân của các số hữu tỉ nhị phân (cây Stern–Brocot phiên bản nhị phân): bắt đầu từ $0$, tiến từng bước nguyên tới khi rơi vào khoảng hoặc vượt qua nó, sau đó chia đôi bước nhảy. Với $a < b$ đều là số hữu tỉ nhị phân, có thể tính trực tiếp như sau (dùng `long double` cho gọn, khi cần chính xác tuyệt đối nên dùng phân số với mẫu là lũy thừa của $2$):
    
    ```cpp
    // Số đơn giản nhất nằm thực sự trong (a, b), a < b.
    long double simplest(long double a, long double b) {
      if (a < 0 && b > 0) return 0;
      if (b <= 0) return -simplest(-b, -a);
      // bây giờ 0 <= a < b
      long double n = floorl(a) + 1;
      if (n < b) return n;  // có số nguyên trong khoảng
      for (long double step = 0.5;; step /= 2) {
        long double x = floorl(a / step) * step + step;  // bội nhỏ nhất của step > a
        if (x < b) return x;
      }
    }
    ```

### Số là trò chơi "lạnh"

Một tính chất quan trọng của số là: **đi một nước trong một số luôn có hại cho người đi**. Cụ thể, nếu $x$ là một số thì $x^L < x < x^R$: Trái đi trong $x$ sẽ làm giá trị giảm, Phải đi trong $x$ sẽ làm giá trị tăng. Từ đó suy ra hai hệ quả rất hữu ích.

???+ note "Hệ quả 1: tổng các số"
    Nếu $G = x_1 + x_2 + \cdots + x_n$ với mọi $x_i$ là số, thì $G$ là số bằng tổng thông thường $x_1 + \cdots + x_n$, và:
    
    -   nếu tổng $> 0$, Trái thắng bất kể ai đi trước;
    -   nếu tổng $< 0$, Phải thắng bất kể ai đi trước;
    -   nếu tổng $= 0$, người đi sau thắng.

???+ note "Hệ quả 2: Định lý tránh số (Number Avoidance Theorem)"
    Giả sử $x$ là một số và $G$ không bằng một số nào. Nếu Trái có nước đi thắng trong $G + x$, thì Trái có nước đi thắng dạng $G^L + x$. Điều tương tự đúng cho Phải.

Nói cách khác, chừng nào vẫn còn thành phần không phải là số, người chơi không bao giờ cần đi trong các thành phần là số.

## Các trò chơi kinh điển có giá trị là số

### Hackenbush xanh-đỏ

???+ abstract "Hackenbush xanh-đỏ (Blue-Red Hackenbush)"
    Cho một đồ thị vẽ trên mặt đất, mỗi cạnh có màu xanh hoặc đỏ, một số đỉnh nằm trên mặt đất. Trái lần lượt xóa một cạnh **xanh**, Phải lần lượt xóa một cạnh **đỏ**. Sau mỗi lần xóa, mọi cạnh không còn nối với mặt đất (qua một đường đi) cũng bị xóa theo. Ai không còn cạnh để xóa thì thua.

Mọi thế cờ Hackenbush xanh-đỏ đều là số. Các thành phần tách rời trên mặt đất là các trò chơi con độc lập, nên giá trị của cả thế cờ là tổng giá trị các thành phần.

Trường hợp đơn giản nhất là **chuỗi** (string): một đường thẳng gồm các cạnh nối tiếp nhau, cạnh đầu tiên chạm đất.

-   Chuỗi gồm $n$ cạnh xanh có giá trị $n$: Trái có đúng $n$ nước đi (xóa từ trên xuống), Phải không có nước nào. Tương tự, $n$ cạnh đỏ có giá trị $-n$.
-   Chuỗi xanh-đỏ (cạnh xanh chạm đất, cạnh đỏ ở trên): Trái có thể xóa cạnh xanh, làm mất cả chuỗi, đi tới $0$; Phải có thể xóa cạnh đỏ, đi tới chuỗi một cạnh xanh có giá trị $1$. Vậy giá trị là $\{0\mid 1\} = \frac12$.

???+ note "Quy tắc Berlekamp cho chuỗi Hackenbush"
    Xét chuỗi có màu các cạnh, tính từ mặt đất lên, là $c_1, c_2, \dots, c_k$. Giả sử $n$ cạnh đầu tiên cùng màu với $c_1$ và cạnh thứ $n+1$ (nếu có) khác màu. Khi đó giá trị của chuỗi là
    
    $$
    \pm n + \sum_{i=1}^{k-n} \frac{\varepsilon_{n+i}}{2^i},
    $$
    
    trong đó dấu $\pm$ là $+$ nếu $c_1$ xanh và $-$ nếu $c_1$ đỏ, còn $\varepsilon_j = +1$ nếu cạnh $j$ xanh và $-1$ nếu cạnh $j$ đỏ.

Nói cách khác: đoạn cùng màu đầu tiên đóng góp phần nguyên, sau đó mỗi cạnh tiếp theo lần lượt đóng góp $\pm\frac12, \pm\frac14, \pm\frac18,\dots$ (dấu theo màu của cạnh).

??? note "Chứng minh"
    Quy nạp theo độ dài chuỗi. Gọi $v(s)$ là giá trị theo công thức. Xóa cạnh thứ $j$ làm mất mọi cạnh từ $j$ trở lên, còn lại tiền tố $c_1\dots c_{j-1}$.
    
    Với chuỗi chỉ gồm một màu thì kết quả hiển nhiên. Xét chuỗi có đổi màu, giả sử $c_1$ xanh (trường hợp đỏ đối xứng). Theo giả thiết quy nạp, giá trị các tiền tố được tính theo công thức. Quan sát rằng khi thêm cạnh thứ $j > n$ vào tiền tố, giá trị thay đổi đúng $\pm 2^{-(j-n)}$, các bước nhảy giảm dần nên dãy giá trị các tiền tố (từ độ dài $n$ trở đi) "hội tụ" về $v(s)$. Từ đó:
    
    -   Phương án của Trái tốt nhất là xóa cạnh xanh cao nhất, đi tới tiền tố lớn nhất nhỏ hơn $v(s)$; phương án của Phải tốt nhất là xóa cạnh đỏ cao nhất, đi tới tiền tố nhỏ nhất lớn hơn $v(s)$.
    -   Gọi hai giá trị đó là $a < v(s) < b$. Có thể kiểm tra rằng $v(s)$ là số có mẫu số nhỏ nhất trong $(a,b)$ (các tiền tố có mẫu số không vượt quá mẫu số của $v(s)$ chia $2$), nên theo định lý đơn giản nhất, giá trị của chuỗi là $v(s)$.

???+ example "Ví dụ"
    Ký hiệu `B` là cạnh xanh, `R` là cạnh đỏ, viết từ mặt đất lên.
    
    | Chuỗi | Giá trị |
    | --- | --- |
    | `BRR` | $1-\frac12-\frac14 = \frac14$ |
    | `BRB` | $1-\frac12+\frac14 = \frac34$ |
    | `BBR` | $2 - \frac12 = \frac32$ |
    | `RBBR` | $-1+\frac12+\frac14-\frac18 = -\frac38$ |
    | `BRRBRB` | $1-\frac12-\frac14+\frac18-\frac1{16}+\frac1{32} = \frac{11}{32}$ |

???+ note "Cài đặt: giá trị chuỗi Hackenbush"
    ```cpp
    #include <iostream>
    #include <string>
    
    // Giá trị của một chuỗi Hackenbush xanh-đỏ, s[0] là cạnh nối với mặt đất.
    // Kết quả là phân số num / 2^k (độ dài chuỗi không quá 62).
    struct Dyadic {
      long long num;
      int k;  // mẫu số là 2^k
    };
    
    Dyadic hackenbushString(const std::string& s) {
      if (s.empty()) return {0, 0};
      int n = 0;
      while (n < (int)s.size() && s[n] == s[0]) ++n;
      int rest = (int)s.size() - n;
      // Nhân mọi thứ với 2^rest để làm việc với số nguyên.
      long long num = (s[0] == 'B' ? n : -n) * (1LL << rest);
      for (int i = 0; i < rest; ++i) {
        long long w = 1LL << (rest - 1 - i);  // (1 / 2^(i+1)) * 2^rest
        num += s[n + i] == 'B' ? w : -w;
      }
      int k = rest;
      while (k > 0 && num % 2 == 0) num /= 2, --k;  // rút gọn
      return {num, k};
    }
    
    int main() {
      for (std::string s : {"B", "RR", "BR", "BRR", "BRB", "BBR", "RBBR", "BRRBRB"}) {
        Dyadic v = hackenbushString(s);
        std::cout << s << ": " << v.num << "/" << (1LL << v.k) << '\n';
      }
    }
    ```
    
    Kết quả:
    
    ```text
    B: 1/1
    RR: -2/1
    BR: 1/2
    BRR: 1/4
    BRB: 3/4
    BBR: 3/2
    RBBR: -3/8
    BRRBRB: 11/32
    ```
    
    Khi chuỗi dài hơn $62$ cạnh, phần đóng góp của các cạnh sau rất nhỏ nhưng vẫn có thể ảnh hưởng tới dấu của tổng (chẳng hạn khi phần nguyên của tổng bằng $0$). Khi đó cần dùng số nguyên lớn, hoặc so sánh tổng theo từng "bit" từ cao xuống thấp.

Với cây Hackenbush xanh-đỏ, giá trị vẫn có thể tính bằng cách gộp dần từ lá lên, nhưng cần định lý đơn giản nhất ở mỗi bước. Với đồ thị tổng quát, việc tính giá trị Hackenbush xanh-đỏ là bài toán NP-khó.

### Cutcake

???+ abstract "Cutcake"
    Có một số miếng bánh hình chữ nhật kích thước nguyên, được kẻ ô $1\times 1$. Ở mỗi lượt, người chơi chọn một miếng bánh và cắt nó thành hai miếng theo một đường kẻ ô. Trái chỉ được cắt theo **chiều dọc** (chia chiều rộng $w$ thành $a + (w-a)$), Phải chỉ được cắt theo **chiều ngang** (chia chiều cao $h$ thành $b + (h - b)$). Ai không cắt được nữa thì thua.

Một miếng $w\times 1$ chỉ có Trái cắt được, và Trái cắt được đúng $w-1$ lần bất kể cắt thế nào, nên giá trị là $w-1$. Tương tự, miếng $1\times h$ có giá trị $-(h-1)$. Trường hợp tổng quát được cho bởi công thức sau.

???+ note "Giá trị Cutcake"
    Giá trị của miếng bánh $w\times h$ là một số nguyên. Nếu $w\ge h$ và $2^k\le h < 2^{k+1}$ thì
    
    $$
    v(w, h) = \left\lfloor \frac{w}{2^k} \right\rfloor - 1,
    $$
    
    và đối xứng, nếu $h\ge w$ và $2^k\le w<2^{k+1}$ thì $v(w,h) = -\left(\left\lfloor \dfrac{h}{2^k}\right\rfloor - 1\right)$.
    
    Tương đương: chia đôi (làm tròn xuống) đồng thời cả $w$ và $h$ cho đến khi một trong hai bằng $1$; nếu $h=1$ thì giá trị là $w-1$, ngược lại là $-(h-1)$.

??? note "Ý tưởng chứng minh"
    Quy nạp theo $w + h$. Mọi phương án đều là tổng của hai miếng bánh nhỏ hơn, theo giả thiết quy nạp đều là số nguyên. Với $w\ge h$, có thể chứng minh phương án tốt nhất của Trái là cắt gần chính giữa, cho giá trị $v(\lfloor w/2\rfloor, h) + v(\lceil w/2\rceil, h)$, còn phương án tốt nhất của Phải là cắt gần chính giữa theo chiều cao. Sau đó áp dụng định lý đơn giản nhất cho khoảng giữa hai giá trị này.

Ví dụ: $v(4, 3) = \lfloor 4/2\rfloor - 1 = 1$, $v(3, 5) = -(\lfloor 5/2\rfloor - 1) = -1$, $v(2,2) = 0$, $v(8, 3) = 3$.

Vì giá trị mỗi miếng bánh là số nguyên, một thế cờ gồm nhiều miếng bánh có giá trị bằng tổng, và kết luận được rút ra từ [Hệ quả 1](#số-là-trò-chơi-lạnh).

## Các giá trị không phải số

Không phải trò chơi nào cũng là số. Phần này giới thiệu một số giá trị thường gặp nhất.

### Sao $*$

Như đã thấy, $* = \{0\mid 0\} \parallel 0$ và $* + * = 0$. Tuy không so sánh được với $0$, $*$ lại "rất nhỏ": với mọi số dương $x$ ta có $-x < * < x$. Thật vậy, trong $x - *$ (với $x>0$), nếu Trái đi trước, Trái đi trong $-*$ tới $x>0$ và thắng; nếu Phải đi trước, Phải đi trong $-*$ thì để lại $x > 0$, còn đi trong $x$ thì có hại cho Phải, và theo định lý tránh số, Trái thắng.

Tổng quát hơn, các số Nim $*n$ trong trò chơi công bằng đều là các trò chơi không công bằng đặc biệt, và $*m + *n = *(m\oplus n)$ vẫn đúng.

Một trò chơi dạng $x + *$ với $x$ là số thường được viết gọn là $x*$. Ví dụ $\{1\mid 1\} = 1*$.

### Mũi tên lên $\uparrow$

Đặt

$$
\uparrow\ = \{0\mid *\},\qquad \downarrow\ = -\uparrow\ = \{*\mid 0\}.
$$

Trò chơi $\uparrow$ ("up") có các tính chất bất ngờ:

-   $\uparrow\ > 0$: nếu Trái đi trước, Trái đi tới $0$ và thắng; nếu Phải đi trước, Phải đi tới $*$, Trái đi tiếp tới $0$ và thắng.
-   $\uparrow\ < x$ với mọi số dương $x$: $\uparrow$ là một giá trị **vô cùng bé** (infinitesimal) dương.
-   $\uparrow\ \parallel *$, và $\uparrow + * = \{0, *\mid 0\} \parallel 0$.
-   $\Uparrow\ = \uparrow + \uparrow > 0$, và $\Uparrow + * > 0$.

Các giá trị vô cùng bé như $*$, $\uparrow$ xuất hiện rất thường xuyên khi phân tích các trò chơi cụ thể. Ví dụ, trong Domineering, bảng hình chữ L nhất định có giá trị $*$; trong trò chơi Toads and Frogs, các thế cờ nhỏ có giá trị như $\frac12$, $*$, $\uparrow$, $\pm1$,...

### Trò chơi "nóng": công tắc

Trò chơi $\pm x = \{x\mid -x\}$ với $x > 0$ được gọi là một **công tắc** (switch). Ví dụ, bảng Domineering $2\times 2$ có giá trị $\pm1$. Ở đây ai đi trước đều được lợi lớn: Trái đi trước thì được $x$, Phải đi trước thì được $-x$. Ta có $\pm x\in\mathcal N$ và $\pm x + \pm x = 0$.

Trái ngược với số (đi một nước là có hại), trong các trò chơi như $\pm x$ việc được đi trước là một lợi thế. Những trò chơi như vậy được gọi là trò chơi **nóng** (hot game). Lý thuyết **nhiệt độ** (temperature theory) đo mức độ "nóng" này: nhiệt độ của $\{x\mid -x\}$ là $x$, và trong một tổng gồm nhiều trò chơi nóng, một chiến lược gần tối ưu là luôn đi trong thành phần nóng nhất. Phần này nằm ngoài phạm vi bài viết, độc giả quan tâm có thể đọc thêm trong các tài liệu tham khảo.

## Phương pháp giải bài tập

Khi gặp một bài toán trò chơi không công bằng trong lập trình thi đấu, có thể thử theo các bước sau:

1.  **Nếu trạng thái đủ nhỏ**: tìm kiếm có ghi nhớ trực tiếp hai giá trị "Trái đi trước thắng", "Phải đi trước thắng" như ví dụ Domineering ở trên.
2.  **Nếu trò chơi là tổng của nhiều thành phần độc lập**: viết chương trình (có thể là chương trình trâu như mục [Tiêu chí so sánh đệ quy](#tiêu-chí-so-sánh-đệ-quy)) để tính giá trị của các thành phần nhỏ, rồi tìm quy luật. Thường thì mỗi thành phần có giá trị là số hữu tỉ nhị phân (dùng định lý đơn giản nhất), hoặc thuộc một tập nhỏ các giá trị như $x$, $x*$, $\uparrow$, $\downarrow$.
3.  **Nếu mọi thành phần đều là số**: cộng các giá trị lại và xét dấu. Chú ý độ chính xác: nên biểu diễn giá trị dưới dạng phân số với mẫu là lũy thừa của $2$ thay vì số thực dấu phẩy động.
4.  **Nếu có thêm các thành phần $*$**: tổng có dạng $x + \underbrace{*+\dots+*}_{c}$, tức là $x$ nếu $c$ chẵn và $x*$ nếu $c$ lẻ. Khi $x\neq 0$ thì dấu của $x$ quyết định người thắng; khi $x = 0$ thì người đi sau thắng nếu $c$ chẵn và người đi trước thắng nếu $c$ lẻ.

## Bài tập ví dụ

???+ example "Cắt bánh (dạng HDU 3544 Alice's Game)"
    Có $n$ miếng bánh, miếng thứ $i$ có kích thước $w_i\times h_i$ ($1\le w_i, h_i\le 10^9$). Trái và Phải chơi Cutcake trên các miếng bánh này, Trái đi trước. Hỏi ai thắng?

??? note "Lời giải"
    Theo công thức giá trị Cutcake, mỗi miếng bánh là một số nguyên, tính được trong $O(\log\min(w_i, h_i))$. Theo Hệ quả 1, Trái (đi trước) thắng khi và chỉ khi tổng các giá trị **lớn hơn** $0$; nếu tổng bằng $0$ thì người đi sau, tức Phải, thắng.
    
    Khi làm bài HDU 3544, cần đọc kỹ đề để xác định người đi trước cắt theo chiều nào, và đổi vai $w$, $h$ cho phù hợp.
    
    ```cpp
    #include <iostream>
    
    // Giá trị Cutcake của miếng bánh w x h: Trái cắt chia chiều w, Phải cắt chia
    // chiều h.
    long long cutcake(long long w, long long h) {
      while (w > 1 && h > 1) w >>= 1, h >>= 1;
      return h == 1 ? w - 1 : -(h - 1);
    }
    
    int main() {
      int n;
      std::cin >> n;
      long long sum = 0;
      for (int i = 0; i < n; ++i) {
        long long w, h;
        std::cin >> w >> h;
        sum += cutcake(w, h);
      }
      // Trái đi trước: thắng khi và chỉ khi tổng > 0.
      std::cout << (sum > 0 ? "Left" : "Right") << '\n';
    }
    ```

???+ example "Rừng Hackenbush xanh-đỏ"
    Có $n$ chuỗi Hackenbush xanh-đỏ, chuỗi thứ $i$ được cho bởi một xâu gồm các ký tự `B` và `R` có độ dài không quá $60$. Trái (xóa cạnh xanh) đi trước. Hỏi ai thắng?

??? note "Lời giải"
    Tính giá trị từng chuỗi theo quy tắc Berlekamp dưới dạng $\mathit{num}/2^{60}$ (quy đồng về cùng mẫu $2^{60}$), cộng lại bằng số nguyên $128$ bit (`__int128`) để tránh tràn số. Trái đi trước thắng khi và chỉ khi tổng lớn hơn $0$.

???+ example "Một trò chơi có giá trị không phải số"
    Xét trò chơi $G = \uparrow + \uparrow + *$. Ai thắng khi Trái đi trước? Khi Phải đi trước?

??? note "Lời giải"
    Như đã nêu ở trên, $\Uparrow + * > 0$, nên $G\in\mathcal L$: Trái thắng bất kể ai đi trước. Có thể kiểm chứng điều này bằng chương trình so sánh ở mục [Tiêu chí so sánh đệ quy](#tiêu-chí-so-sánh-đệ-quy). Lưu ý rằng $\uparrow + *\parallel 0$ (người đi trước thắng), nên việc thêm một $\uparrow$ đã làm thay đổi kết quả.

## Bài tập luyện tập

-   [HDU 3544 Alice's Game](https://acm.hdu.edu.cn/showproblem.php?pid=3544)
-   [Codeforces 1033 G. Chip Game](https://codeforces.com/problemset/problem/1033/G)
-   [AtCoder ABC 229 H. Advance or Eat](https://atcoder.jp/contests/abc229/tasks/abc229_h)
-   [Luogu P4225 \[Trại huấn luyện Thanh Hoa 2017\] Toads and Frogs](https://www.luogu.com.cn/problem/P4225)

## Tài liệu tham khảo và chú thích

-   [Combinatorial game theory - Wikipedia](https://en.wikipedia.org/wiki/Combinatorial_game_theory)
-   [Partisan game - Wikipedia](https://en.wikipedia.org/wiki/Partisan_game)
-   [Hackenbush - Wikipedia](https://en.wikipedia.org/wiki/Hackenbush)
-   [Surreal number - Wikipedia](https://en.wikipedia.org/wiki/Surreal_number)
-   [Domineering - Wikipedia](https://en.wikipedia.org/wiki/Domineering)
-   [CGSuite - Combinatorial Game Suite](https://www.cgsuite.org/)
-   Conway, John H. On numbers and games. AK Peters/CRC Press, 2000.
-   Berlekamp, Elwyn R., John H. Conway, and Richard K. Guy. Winning ways for your mathematical plays, volume 1-4. AK Peters/CRC Press, 2001-2004.
-   Albert, Michael H., Richard J. Nowakowski, and David Wolfe. Lessons in play: an introduction to combinatorial game theory. AK Peters/CRC Press, 2007.
-   Siegel, Aaron N. Combinatorial game theory. American Mathematical Society, 2013.

[^more-sums]: Cũng như trong [Trò chơi tổ hợp công bằng](./impartial-game.md), "tổng" ở đây là **tổng tách rời** (disjunctive sum) theo quy tắc thông thường. Các cách tổ hợp trò chơi khác được thảo luận trong Chương 14 của cuốn sách Conway, John H. On numbers and games.
