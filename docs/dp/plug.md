## Định nghĩa

Một số bài toán [Quy hoạch động trạng thái](./state.md) yêu cầu chúng ta lưu trữ thông tin về tính liên thông của trạng thái. Chúng ta thường gọi một cách hình tượng lớp bài toán này là Plug DP (Quy hoạch động đầu nối) hoặc Quy hoạch động nén trạng thái liên thông. Ví dụ như đếm số đường đi Hamilton trên đồ thị lưới, tìm số cách tô màu đen trắng bàn cờ sao cho các ô cùng màu tạo thành một thành phần liên thông, hay đếm số cây khung của một số đồ thị đặc biệt, v.v. Những bài toán này thường đòi hỏi phải mã hóa tính liên thông của trạng thái và phân tích sự thay đổi của tính liên thông trong quá trình chuyển trạng thái.

## Giới thiệu

### Phủ quân domino và Quy hoạch động đường bao

Ôn cũ để biết mới, trước khi bắt đầu học Plug DP, chúng ta hãy cùng nhìn lại một bài toán kinh điển.

???+ note "Bài tập ví dụ [「HDU 1400」Mondriaan’s Dream](https://acm.hdu.edu.cn/showproblem.php?pid=1400)"
    Tóm tắt đề bài: Phủ kín bàn cờ $N\times M$ bằng các quân domino $1\times 2$ hoặc $2\times 1$, hỏi có bao nhiêu cách phủ.

Khi kích thước $n$ hoặc $m$ không lớn, dạng bài toán này có thể giải bằng [Quy hoạch động trạng thái](./state.md). Chia giai đoạn theo từng hàng, gọi $dp(i,s)$ là số cách phủ khi đã xét qua $i$ hàng đầu tiên và trạng thái của hàng thứ $i$ là $s$. Ở đây mỗi bit của trạng thái $s$ có thể biểu diễn xem vị trí này đã bị hàng trên phủ hay chưa.

![domino](./images/domino.svg)

Một cách chia giai đoạn khác là quy hoạch động theo từng ô, hay còn gọi là Quy hoạch động đường bao (Contour Line DP). $dp(i,j,s)$ biểu diễn số cách phủ khi đã xét đến hàng $i$ cột $j$, và trạng thái trên đường bao hiện tại là $s$.

Mặc dù trong quy hoạch động theo từng ô, trạng thái của chúng ta tăng thêm một chiều, nhưng độ phức tạp thời gian của mỗi bước chuyển trạng thái giảm xuống còn $O(1)$, nên tổng độ phức tạp thời gian không đổi. Ta dùng $f_0$ để biểu diễn trạng thái ở giai đoạn hiện tại, $f_1$ để biểu diễn trạng thái ở giai đoạn tiếp theo, $u = f_0(s)$ biểu diễn giá trị hàm đang xét, khi đó ta có công thức chuyển trạng thái như sau:

```cpp
if (s >> j & 1) {       // Nếu đã bị phủ
  f1[s ^ 1 << j] += u;  // Không đặt
} else {                // Nếu chưa bị phủ
  if (j != m - 1 && (!(s >> j + 1 & 1))) f1[s ^ 1 << j + 1] += u;  // Đặt ngang
  f1[s ^ 1 << j] += u;  // Đặt dọc
}
```

Quan sát thấy công thức cho trường hợp không đặt và đặt dọc ở đây có thể gộp lại thành một.

??? note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <iostream>
    using namespace std;
    constexpr int N = 11;
    long long f[2][1 << N], *f0, *f1;
    int n, m;
    
    int main() {
      while (cin >> n >> m && n) {
        f0 = f[0];
        f1 = f[1];
        fill(f1, f1 + (1 << m), 0);
        f1[0] = 1;
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < m; ++j) {
            swap(f0, f1);
            fill(f1, f1 + (1 << m), 0);
    #define u f0[s]
            for (int s = 0; s < 1 << m; ++s)
              if (u) {
                if (j != m - 1 && (!(s >> j & 3)))
                  f1[s ^ 1 << j + 1] += u;  // Đặt ngang
                f1[s ^ 1 << j] += u;        // Đặt dọc hoặc không đặt
              }
          }
        }
        cout << f1[0] << endl;
      }
    }
    ```

??? note "Bài tập [「SRM 671. Div 1 900」BearDestroys](https://archive.topcoder.com/ProblemStatement/pm/14069)"
    Tóm tắt đề bài: Cho ma trận kích thước $n\times m$, mỗi ô có ký tự `E` hoặc `S`.
    Đối với một ma trận, có một quy tắc tính điểm như sau. Duyệt từng ô theo thứ tự ưu tiên hàng (row-major), nếu ô này trước đó đã bị quân domino chiếm thì bỏ qua (skip).
    Ngược lại, thử đặt một quân domino. Nếu hướng đặt quân domino nằm ngoài ma trận hoặc bị quân domino khác chiếm thì đặt thất bại, chuyển sang hướng còn lại hoặc bỏ qua.
    Nếu là `E` thì ưu tiên đặt quân domino $1\times 2$,
    nếu là `S` thì ưu tiên đặt quân domino $2\times 1$.
    Điểm của một ma trận là số lượng quân domino đặt được cuối cùng.
    Hỏi tổng điểm của tất cả $2^{nm}$ ma trận có thể có.

### Thuật ngữ

Giai đoạn (Stage): Thứ tự thực thi của quy hoạch động, kết quả của giai đoạn sau chỉ phụ thuộc vào kết quả của giai đoạn trước (tính không hậu hiệu). Nhiều bài toán DP có nhiều cách chia giai đoạn. Ví dụ trong bài toán Knapsack, ta thường có thể chia giai đoạn theo từng vật phẩm hoặc theo dung lượng túi (tùy xem vòng lặp ngoài duyệt gì trước). Còn trong bài toán phủ domino, ta có thể chia giai đoạn theo đặc trưng như hàng, cột, từng ô hoặc đường chéo.

Đường bao (Contour line): Đường phân cách giữa các trạng thái đã quyết định và các trạng thái chưa quyết định.

![contour line](./images/contour_line.svg)

Đầu nối (Plug): Việc tồn tại đầu nối theo một hướng nào đó của một ô biểu thị ô này liên thông với ô kề cạnh theo hướng đó.

![plug](./images/plug.svg)

## Mô hình đường đi

### Nhiều chu trình

#### Ví dụ

???+ note "Bài tập ví dụ [「HDU 1693」Eat the Trees](https://acm.hdu.edu.cn/showproblem.php?pid=1693)"
    Tóm tắt đề bài: Tìm số cách dùng một số chu trình để phủ kín bàn cờ $N\times M$, một số vị trí có chướng ngại vật.

Nói một cách chặt chẽ, bài toán nhiều chu trình không thuộc về Plug DP, bởi vì ta chỉ cần làm giống bài toán phủ domino ở trên: lưu xem đầu nối có tồn tại hay không, sau đó ghép cặp để hợp nhất và sinh ra các đầu nối là được.

Chú ý, với bàn cờ có chiều rộng $m$, độ rộng của đường bao là $m+1$, vì nó bao gồm $m$ đầu nối trên và $1$ đầu nối trái. Sau khi duyệt xong một hàng, đầu nối trái ở tận cùng bên phải thường là trạng thái không hợp lệ, đồng thời ta cần bổ sung đầu nối trái đầu tiên cho hàng tiếp theo, do đó cần điều chỉnh trạng thái đường bao hiện tại, thường bằng cách dịch trái toàn bộ trạng thái, gọi là cuộn `roll()`.

??? note "Mã nguồn bài tập ví dụ"
    ```cpp
    --8<-- "docs/dp/code/plug/plug_1.cpp"
    ```

#### Bài tập

??? note "Bài tập [「ZOJ 3466」The Hive II](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?problemSetProblemId=91827368730)"
    Tóm tắt đề bài: Tương tự bài trên, nhưng các ô là hình lục giác.

### Một chu trình

#### Ví dụ

???+ note "Bài tập ví dụ [「Andrew Stankevich Contest 16 - Problem F」Pipe Layout](https://codeforces.com/gym/100220)"
    Tóm tắt đề bài: Tìm số cách dùng duy nhất một chu trình để phủ kín bàn cờ $N\times M$.

Trong cách biểu diễn trạng thái ở trên, mỗi khi ta hợp nhất một cặp đầu nối liên thông, ta sẽ tạo ra một chu trình độc lập. Vì vậy trong bài toán này, ta còn cần phân biệt tính liên thông giữa các đầu nối (đã xuất hiện rồi!). Điều này đòi hỏi phải lưu thêm thông tin về tính liên thông trong mã hóa trạng thái.

#### Mã hóa trạng thái

Các phương pháp mã hóa thông thường gồm có biểu diễn ngoặc và biểu diễn tối tiểu. Ở đây ta tập trung giới thiệu biểu diễn tối tiểu vì tính tổng quát cao hơn. Ta dùng một mảng số nguyên độ dài $m+1$ để lưu trạng thái của từng đầu nối trên đường bao, $0$ biểu thị không có đầu nối, và quy ước dùng cùng một số để đánh dấu các đầu nối liên thông với nhau.

Khi đó hai cách mã hóa dưới đây biểu diễn cùng một trạng thái:

-   `0 3 1 0 1 3`
-   `0 1 2 0 2 1`

Ta ánh xạ tất cả các trạng thái giống nhau về dạng biểu diễn có thứ tự từ điển nhỏ nhất (biểu diễn tối tiểu), ví dụ trong trường hợp trên thì `0 1 2 0 2 1` là một biểu diễn tối tiểu.

Ta dùng mảng `b[]` để biểu diễn trạng thái các đầu nối trên đường bao. `bb[]` biểu diễn giá trị nhỏ nhất mà mỗi số được ánh xạ tới khi mã hóa biểu diễn tối tiểu. Chú ý $0$ biểu thị đầu nối không tồn tại, không thể bị ánh xạ thành giá trị khác.

??? note "Cài đặt"
    ```cpp
    int b[M + 1], bb[M + 1];
    
    int encode() {
      int s = 0;
      memset(bb, -1, sizeof(bb));
      int bn = 1;
      bb[0] = 0;
      for (int i = m; i >= 0; --i) {
    #define bi bb[b[i]]
        if (!~bi) bi = bn++;
        s <<= offset;
        s |= bi;
      }
      return s;
    }
    
    void decode(int s) {
      REP(i, m + 1) {
        b[i] = s & mask;
        s >>= offset;
      }
    }
    ```

Các đầu nối luôn xuất hiện theo cặp và biến mất theo cặp. Do đó trạng thái như `0 1 2 0 1 2` là không hợp lệ. Các trạng thái hợp lệ tạo thành một dãy ngoặc đúng, trên thực tế tập các trạng thái hợp lệ có thể rất thưa thớt.

#### Bảng băm tự cài đặt

Trong một số bài toán [Quy hoạch động trạng thái](./state.md), các trạng thái hợp lệ có thể rất thưa thớt (như bài toán này). Để tối ưu độ phức tạp thời gian và không gian, có thể dùng bảng băm (Hash Table) để lưu các trạng thái DP hợp lệ. Thí sinh C++ có thể dùng [std::unordered\_map](http://www.cplusplus.com/reference/unordered_map/unordered_map/), tất nhiên cũng có thể tự cài đặt trực tiếp để đóng gói luôn cả hàm chuyển trạng thái vào bên trong.

???+ note "Cài đặt"
    ```cpp
    constexpr int MaxSZ = 16796, Prime = 9973;
    
    struct hashTable {
      int head[Prime], next[MaxSZ], sz;
      int state[MaxSZ];
      long long key[MaxSZ];
    
      void clear() {
        sz = 0;
        memset(head, -1, sizeof(head));
      }
    
      void push(int s) {
        int x = s % Prime;
        for (int i = head[x]; ~i; i = next[i]) {
          if (state[i] == s) {
            key[i] += d;
            return;
          }
        }
        state[sz] = s, key[sz] = d;
        next[sz] = head[x];
        head[x] = sz++;
      }
    
      void roll() { REP(i, sz) state[i] <<= offset; }
    } H[2], *H0, *H1;
    ```

Trong đoạn mã trên:

-   `MaxSZ` biểu thị cận trên của số trạng thái hợp lệ, có thể ước lượng hoặc tiền xử lý để tìm ra giá trị khá chính xác.
-   `Prime` là một số nguyên tố lớn nhỏ hơn `MaxSZ`.
-   `head[]` con trỏ nút đầu danh sách liên kết.
-   `next[]` con trỏ đến trạng thái kế tiếp.
-   `state[]` trạng thái của nút.
-   `key[]` khóa (giá trị) của nút, trong bài này là số cách.
-   `clear()` hàm khởi tạo, tương tự như danh sách kề tự cài đặt, ta chỉ cần khởi tạo con trỏ nút đầu.
-   `push()` hàm chuyển trạng thái, trong đó `d` là một biến toàn cục (viết tắt cho tiện), biểu thị lượng tăng thêm do mỗi lần chuyển trạng thái mang lại. Nếu tìm thấy thì `+=`, ngược lại thì tạo một nút mới có trạng thái `s` và khóa `d`.
-   `roll()` sau khi duyệt hết một hàng, cuộn đường bao.

Về phân tích độ phức tạp của bảng băm, cũng như sự khác biệt giữa băm mở (open hashing) và băm đóng (closed hashing), có thể tham khảo chương về bảng băm trong [《算法导论》 (CLRS)](../contest/resources.md#sách).

#### Chuyển trạng thái

???+ note "Cài đặt"
    ```cpp
    REP(ii, H0->sz) {
      decode(H0->state[ii]);         // Lấy trạng thái ra và giải mã
      d = H0->key[ii];               // Lấy lượng tăng thêm delta
      int lt = b[j], up = b[j + 1];  // Đầu nối trái, đầu nối trên
      bool dn = i != n - 1, rt = j != m - 1;  // Đầu nối dưới, đầu nối phải
      if (lt && up) {    // Nếu cả trái và trên đều có đầu nối
        if (lt == up) {  // Đến từ cùng một thành phần liên thông
          if (i == n - 1 && j == m - 1) {  // Chỉ ở ô cuối cùng mới được phép hợp
                                           // nhất để đóng chu trình.
            push(j, 0, 0);
          }
        } else {  // Ngược lại, bắt buộc phải hợp nhất hai thành phần liên thông
                  // này, vì bài toán yêu cầu phủ bằng một chu trình
          REP(i, m + 1) if (b[i] == lt) b[i] = up;
          push(j, 0, 0);
        }
      } else if (lt || up) {  // Nếu có một đầu nối ở trái hoặc trên
        int t = lt | up;      // Lấy đầu nối đó
        if (dn) {             // Nếu có thể kéo dài xuống dưới
          push(j, t, 0);
        }
        if (rt) {  // Nếu có thể kéo dài sang phải
          push(j, 0, t);
        }
      } else {  // Nếu cả trái và trên đều không có đầu nối
        if (dn && rt) {  // Sinh ra một cặp đầu nối mới
          push(j, m, m);
        }
      }
    }
    ```

??? note "Mã nguồn bài tập ví dụ"
    ```cpp
    --8<-- "docs/dp/code/plug/plug_2.cpp"
    ```

#### Bài tập

??? note "Bài tập [「Ural 1519」Formula 1](https://acm.timus.ru/problem.aspx?space=1&num=1519)"
    Tóm tắt đề bài: Tìm số cách dùng một chu trình để phủ kín bàn cờ $N\times M$, một số vị trí có chướng ngại vật.

??? note "Bài tập [「USACO 5.4.4」Betsy's Tours](https://hydro.ac/d/USACO/p/USACO544)"
    Tóm tắt đề bài: Một ma trận vuông $N\times N$ ($N\le 7$), tìm tổng số đường đi bắt đầu từ góc trên bên trái, kết thúc tại góc dưới bên trái và đi qua mỗi ô đúng một lần. Tuy là một đường đi, nhưng vì điểm đầu và điểm cuối cố định nên có thể chuyển về bài toán một chu trình.

??? note "Bài tập [「POJ 1739」Tony's Tour](http://poj.org/problem?id=1739)"
    Tóm tắt đề bài: Một bàn cờ $N\times M$, tìm tổng số đường đi bắt đầu từ góc dưới bên trái, kết thúc tại góc dưới bên phải và đi qua tất cả các ô, một số vị trí có chướng ngại vật.

??? note "Bài tập [「USACO 6.1.1」Postal Vans](https://vjudge.net/problem/UVALive-2738)"
    Tóm tắt đề bài: Tìm số cách dùng một chu trình có hướng phủ kín bàn cờ $4\times N$, cần dùng số lớn.

??? note "Bài tập [「HNOI 2007」神奇游乐园](https://www.luogu.com.cn/problem/P3190)"
    Tóm tắt đề bài: Cho một đồ thị lưới $n\times m$, mỗi ô có một trọng số, tìm một chu trình bất kỳ sao cho tổng trọng số các ô đi qua là lớn nhất.

??? note "Bài tập [「ProjectEuler 393」Migrating ants](https://projecteuler.net/problem=393)"
    Tóm tắt đề bài: Dùng nhiều chu trình phủ kín ma trận vuông $n\times n$, mỗi cách phủ có $m$ chu trình đóng góp $2^m$ vào đáp án, tính tổng đóng góp của tất cả các cách phủ.

### Một đường đi

#### Ví dụ

???+ note "Bài tập ví dụ [「ZOJ 3213」Beautiful Meadow](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?page=22&problemSetProblemId=91827367895)"
    Tóm tắt đề bài: Một ma trận $N\times M$ ($N,M\le 8$), mỗi ô có một trọng số, tìm một đường đi sao cho tổng trọng số các ô trên đường đi là lớn nhất.

Đây là bài toán chuẩn về một đường đi. Trong bài toán một đường đi, trạng thái được mã hóa còn tồn tại các đầu nối độc lập không thể ghép cặp. Cần xét thêm việc sinh ra, hợp nhất và biến mất của các đầu nối độc lập trong hàm chuyển trạng thái. Việc sinh ra và biến mất một đầu nối độc lập tương ứng với một đầu mút của đường đi, do đó sự kiện loại này không thể xảy ra quá hai lần (một lần sinh một lần mất, hoặc hai lần sinh một lần hợp nhất), nếu không kết quả cuối cùng chắc chắn sẽ xuất hiện nhiều thành phần liên thông.

Ta cần lưu thêm tổng số lần sự kiện loại này xảy ra trong trạng thái; có thể mã hóa thông tin này trực tiếp vào trạng thái (chú ý khi điều chỉnh đường bao, thông tin phụ này không cần cuộn theo), hoặc thêm một chiều vào bên ngoài mảng `hashTable`. Trong chương trình mẫu dưới đây, ta chọn cách thứ hai.

#### Chuyển trạng thái

???+ note "Cài đặt"
    ```cpp
    REP(i, n) {
      REP(j, m) {
        checkMax(ans, A[i][j]);  // Cần xử lý riêng trường hợp đường đi chỉ có 1 ô
        if (!A[i][j])
          continue;  // Nếu có chướng ngại vật thì bỏ qua, chú ý lúc này mảng trạng
                     // thái không cần cuộn
        swap(H0, H1);
        REP(c, 3)
        H1[c].clear();  // c biểu thị tổng số lần sự kiện sinh và biến mất xảy ra,
                        // tối đa không quá 2 lần
        REP(c, 3) REP(ii, H0[c].sz) {
          decode(H0[c].state[ii]);
          d = H0[c].key[ii] + A[i][j];
          int lt = b[j], up = b[j + 1];
          bool dn = A[i + 1][j], rt = A[i][j + 1];
          if (lt && up) {
            if (lt == up) {  // Trong bài toán một đường đi, ta không thể hợp nhất
                             // hai đầu nối giống nhau.
              // Cannot deploy here...
            } else {  // Có khả năng một trong hai đầu nối tham gia hợp nhất là đầu
                      // nối độc lập, nhưng cũng có thể xử lý bằng cùng đoạn mã này
              REP(i, m + 1) if (b[i] == lt) b[i] = up;
              push(c, j, 0, 0);
            }
          } else if (lt || up) {
            int t = lt | up;
            if (dn) {
              push(c, j, t, 0);
            }
            if (rt) {
              push(c, j, 0, t);
            }
            // Trường hợp một đầu nối biến mất: nếu là đầu nối độc lập thì nghĩa là
            // kết thúc, nếu là đầu nối xuất hiện theo cặp thì tương đương với việc
            // sinh ra một đầu nối độc lập, dù thuộc loại sự kiện nào đều cần tăng c
            // thêm 1.
            if (c < 2) {
              push(c + 1, j, 0, 0);
            }
          } else {
            d -= A[i][j];
            H1[c].push(H0[c].state[ii]);
            d += A[i][j];  // Bỏ qua việc sinh đầu nối, bài này không yêu cầu phủ
                           // toàn bộ
            if (dn && rt) {  // Sinh ra một cặp đầu nối
              push(c, j, m, m);
            }
            if (c < 2) {  // Sinh ra một đầu nối độc lập
              if (dn) {
                push(c + 1, j, m, 0);
              }
              if (rt) {
                push(c + 1, j, 0, m);
              }
            }
          }
        }
      }
      REP(c, 3) H1[c].roll();  // Kết thúc một hàng, điều chỉnh đường bao
    }
    ```

??? note "Mã nguồn bài tập ví dụ"
    ```cpp
    --8<-- "docs/dp/code/plug/plug_3.cpp"
    ```

#### Bài tập

??? note "Bài tập [「BZOJ 2310」ParkII](https://hydro.ac/p/bzoj-P2310)"
    Tóm tắt đề bài: Bàn cờ $m\times n$, mỗi ô có một trọng số, tìm một đường đi sao cho tổng trọng số các ô đi qua là lớn nhất.

??? note "Bài tập [「NOI 2010 Day2」旅行路线](https://www.luogu.com.cn/problem/P1933)"
    Tóm tắt đề bài: Bàn cờ $n\times m$, mỗi ô trên bàn cờ có trọng số 0 hoặc 1 là T\[x]\[y], yêu cầu tìm một đường đi phủ hết các ô thỏa mãn:
    
    -   Ô thứ i được thăm là (x, y) thỏa mãn T\[x]\[y]= L\[i]
    -   Một đầu mút của đường đi nằm trên biên của bàn cờ
    
    Tính số cách đi hợp lệ.

## Mô hình tô màu

Ngoài mô hình đường đi, còn một lớp mô hình phổ biến khác yêu cầu tô màu bàn cờ, trong đó các ô kề nhau cùng màu được xem là liên thông. Trong các bài toán dạng đường đi, khi chuyển trạng thái ta duyệt hướng của đường đi hiện tại, còn trong các bài toán dạng tô màu, ta duyệt màu sắc được tô cho ô hiện tại. Trong mô hình tô màu, số nút có cùng tính liên thông trong trạng thái có thể nhiều hơn hai. Tuy nhiên nhìn chung cách làm vẫn tương tự nhau. Chúng ta hãy cùng xem một bài toán kinh điển.

### Ví dụ 「UVa 10572」Black & White

???+ note "Bài tập ví dụ [「UVa 10572」Black & White](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1513)"
    Tóm tắt đề bài: Trong bàn cờ $N\times M$, tô màu đen trắng cho các ô chưa được tô màu, yêu cầu toàn bộ vùng màu đen và toàn bộ vùng màu trắng đều liên thông, và không có hình vuông con $2\times 2$ nào có tất cả các ô cùng màu (ví dụ trường hợp trong hình dưới là không hợp lệ). Tính số cách tô màu hợp lệ và dựng một cách tô hợp lệ.
    
    ![black\_and\_white1](./images/black_and_white1.svg)

### Mã hóa trạng thái

Trước tiên ta xét cách mã hóa trạng thái. Nếu không xét tính liên thông, bài toán trở thành [SGU 197. Nice Patterns Strike Back](https://codeforces.com/problemsets/acmsguru/problem/99999/197), không khó để giải trực tiếp bằng [Quy hoạch động trạng thái](./state.md). Bây giờ ta cần thể hiện đồng thời thông tin màu sắc và tính liên thông trong trạng thái. Xét trạng thái của mỗi vị trí trên đường bao, cứ mỗi `Offset` bit nhị phân mô tả một vị trí trên đường bao; vì chỉ có hai màu đen và trắng, ta dùng tính chẵn lẻ của bit thấp nhất để biểu diễn màu sắc, phần còn lại biểu diễn tính liên thông.

Xét các ô phía trên hàng đầu tiên và bên trái cột đầu tiên, để tránh phải xử lý trường hợp đặc biệt, ta có thể đưa thêm màu thứ ba để phân biệt chúng. Ở đây ta nhận thấy thông tin liên thông của các trạng thái biên này chắc chắn bằng 0, nên không cần mã hóa thêm màu thứ ba.

Trong bài toán đường đi, đường bao của chúng ta gồm $m$ đầu nối trên và $1$ đầu nối trái. Trong bài này, vì ta còn phải kiểm tra xem hình vuông con $2\times 2$ có góc dưới bên phải là ô hiện tại có hợp lệ hay không, nên cần lưu màu của ô góc trên bên trái, do đó độ dài đường bao vẫn là $m+1$.

Cách mã hóa này vẫn giữ lại khá nhiều thông tin dư thừa (các vùng liên thông chắc chắn cùng màu, và ô góc trên bên trái chỉ cần thông tin màu mà không cần tính liên thông), nhưng vì đã dùng bảng băm và biểu diễn tối tiểu nên ảnh hưởng đến độ phức tạp thời gian không lớn; để giảm áp lực lập trình, ta không tách nhỏ thêm nữa.

Trong trường hợp nhiều thành phần liên thông nhất (ví dụ hàng đầu tiên xen kẽ đen trắng), thông tin liên thông của mỗi đầu nối đều khác nhau, do đó ta cần $4$ bit nhị phân để lưu tính liên thông, cộng thêm thông tin màu sắc, `Offset` của bài này là $5$ bit.

???+ note "Cài đặt"
    ```cpp
    constexpr int Offset = 5, Mask = (1 << Offset) - 1;
    int c[N + 2];
    int b[N + 2], bb[N + 3];
    
    T_state encode() {
      T_state s = 0;
      memset(bb, -1, sizeof(bb));
      int bn = 1;
      bb[0] = 0;
      for (int i = m; i >= 0; --i) {
    #define bi bb[b[i]]
        if (!~bi) bi = bn++;
        s <<= Offset;
        s |= (bi << 1) | c[i];
      }
      return s;
    }
    
    void decode(T_state s) {
      REP(i, m + 1) {
        b[i] = s & Mask;
        c[i] = b[i] & 1;
        b[i] >>= 1;
        s >>= Offset;
      }
    }
    ```

### Bảng băm tự cài đặt

Vì cần dựng lại một phương án bất kỳ, bảng băm ở đây ta cần thêm một trường `pre[]` để lưu một trạng thái tiền nhiệm bất kỳ ở giai đoạn trước của mỗi trạng thái.

???+ note "Cài đặt"
    ```cpp
    constexpr int Prime = 9979, MaxSZ = 1 << 20;
    
    template <class T_state, class T_key>
    struct hashTable {
      int head[Prime];
      int next[MaxSZ], sz;
      T_state state[MaxSZ];
      T_key key[MaxSZ];
      int pre[MaxSZ];
    
      void clear() {
        sz = 0;
        memset(head, -1, sizeof(head));
      }
    
      void push(T_state s, T_key d, T_state u) {
        int x = s % Prime;
        for (int i = head[x]; ~i; i = next[i]) {
          if (state[i] == s) {
            key[i] += d;
            return;
          }
        }
        state[sz] = s, key[sz] = d, pre[sz] = u;
        next[sz] = head[x], head[x] = sz++;
      }
    
      void roll() { REP(ii, sz) state[ii] <<= Offset; }
    };
    
    hashTable<T_state, T_key> _H, H[N][N], *H0, *H1;
    ```

### Dựng phương án

Với các thông tin trên, ta có thể dễ dàng dựng lại phương án. Đầu tiên duyệt các trạng thái trong bảng băm hiện tại, nếu số lượng thành phần liên thông không vượt quá $2$, thì cộng dồn vào số cách. Nếu số cách khác $0$, ta dùng mảng `pre` truy ngược lại để dựng phương án; chú ý ở cuối mỗi hàng vì ta đã thực hiện thao tác `Roll()`, nên màu sắc cần lấy từ `c[j+1]`.

???+ note "Cài đặt"
    ```cpp
    void print() {
      T_key z = 0;
      int u;
      REP(i, H1->sz) {
        decode(H1->state[i]);
        if (*max_element(b + 1, b + m + 1) <= 2) {
          z += H1->key[i];
          u = i;
        }
      }
      cout << z << endl;
      if (z) {
        DWN(i, n, 0) {
          B[i][m] = 0;
          DWN(j, m, 0) {
            decode(H[i][j].state[u]);
            int cc = j == m - 1 ? c[j + 1] : c[j];
            B[i][j] = cc ? 'o' : '#';
            u = H[i][j].pre[u];
          }
        }
        REP(i, n) puts(B[i]);
      }
      puts("");
    }
    ```

### Chuyển trạng thái

Ta ký hiệu:

-   `cc` màu của ô đang được tô hiện tại
-   `lf` màu của ô bên trái
-   `up` màu của ô bên trên
-   `lu` màu của ô góc trên bên trái

Ta dùng $-1$ để biểu thị màu không tồn tại. Tiếp theo xét việc chuyển trạng thái, có tất cả ba trường hợp: hợp nhất, kế thừa và sinh mới:

???+ note "Chuyển trạng thái - Mã nguồn"
    ```cpp
    void trans(int i, int j, int u, int cc) {
      decode(H0->state[u]);
      int lf = j ? c[j - 1] : -1, lu = b[j] ? c[j] : -1,
          up = b[j + 1] ? c[j + 1] : -1;  // Không có màu cũng là một loại màu!
      if (lf == cc && up == cc) {         // Hợp nhất
        if (lu == cc) return;  // Trường hợp hình vuông 2x2 cùng màu
        int lf_b = b[j - 1], up_b = b[j + 1];
        REP(i, m + 1) if (b[i] == up_b) { b[i] = lf_b; }
        b[j] = lf_b;
      } else if (lf == cc || up == cc) {  // Kế thừa
        if (lf == cc)
          b[j] = b[j - 1];
        else
          b[j] = b[j + 1];
      } else {  // Sinh mới
        if (i == n - 1 && j == m - 1 && lu == cc)
          return;  // Xử lý trường hợp đặc biệt
        b[j] = m + 2;
      }
      c[j] = cc;
      if (!ok(i, j, cc))
        return;  // Kiểm tra xem có tạo thành thành phần liên thông khép kín gây
                 // không hợp lệ hay không
      H1->push(encode(), H0->key[u], u);
    }
    ```

Đối với trường hợp cuối cùng cần lưu ý: nếu đã tạo ra một vùng liên thông khép kín, thì ta không được dùng màu của nó để tô nữa, nếu không màu đó sẽ xuất hiện hai thành phần liên thông. Dường như ta cần lưu thêm sự kiện này, có thể tham khảo cách làm trong [「ZOJ 3213」Beautiful Meadow](#ví-dụ_2) bằng cách mở thêm một chiều để ghi nhận sự kiện. Tuy nhiên lợi dụng tính đặc thù của bài này, ta cũng có thể xử lý riêng (special-case).

???+ note "Xử lý trường hợp đặc biệt - Mã nguồn"
    ```cpp
    bool ok(int i, int j, int cc) {
      if (cc == c[j + 1]) return true;
      int up = b[j + 1];
      if (!up) return true;
      int c1 = 0, c2 = 0;
      REP(i, m + 1) if (i != j + 1) {
        if (b[i] ==
            b[j + 1]) {  // Cùng tính liên thông thì màu chắc chắn giống nhau
          assert(c[i] == c[j + 1]);
        }
        if (c[i] == c[j + 1] && b[i] == b[j + 1]) ++c1;
        if (c[i] == c[j + 1]) ++c2;
      }
      if (!c1) {  // Nếu sẽ tạo ra một thành phần liên thông khép kín mới
        if (c2) return false;  // Nếu trên đường bao vẫn còn màu giống vậy
        if (i < n - 1 || j < m - 2) return false;
      }
      return true;
    }
    ```

Phân tích sâu hơn trường hợp thành phần liên thông biến mất. Sau mỗi lần tô màu một ô, nếu không có ô nào khác liên thông với ô phía trên nó, thì sẽ hình thành một thành phần liên thông khép kín. Sự kiện này chỉ có thể xảy ra ở hai cột cuối cùng của hàng cuối cùng, nếu không về sau để tránh xuất hiện khối $2\times 2$ cùng màu, màu này chắc chắn sẽ phải xuất hiện lại một lần nữa, ngoại trừ trường hợp dưới đây:

    2 2
    o#
    #o

Ta xử lý riêng trường hợp này, như vậy trong bài toán này ta có thể lười biếng một chút mà không cần lưu xem trước đó đã sinh ra thành phần liên thông khép kín hay chưa.

??? note "Mã nguồn bài tập ví dụ"
    ```cpp
    --8<-- "docs/dp/code/plug/plug_4.cpp"
    ```

### Bài tập

??? note "Bài tập [「Topcoder SRM 312. Div1 Hard」CheapestIsland](https://archive.topcoder.com/ProblemStatement/pm/6482)"
    Tóm tắt đề bài: Cho một đồ thị bàn cờ, mỗi ô có một trọng số, tìm thành phần liên thông có tổng trọng số nhỏ nhất.

??? note "Bài tập [「JLOI 2009」神秘的生物](https://www.luogu.com.cn/problem/P3886)"
    Tóm tắt đề bài: Cho một đồ thị bàn cờ, mỗi ô có một trọng số, tìm thành phần liên thông có tổng trọng số lớn nhất.

??? note "Bài tập [「AtCoder Beginner Contest 211. Problem E」Red Polyomino](https://atcoder.jp/contests/abc211/tasks/abc211_e)"
    Tóm tắt đề bài: Cho một đồ thị bàn cờ kích thước $N\times N$, mỗi ô ban đầu có màu đen hoặc trắng. Bạn có thể chọn đúng $K$ ô màu trắng và tô chúng thành màu đỏ, hỏi có bao nhiêu cách tô sao cho các ô màu đỏ tạo thành một thành phần liên thông.

## Mô hình đồ thị

???+ note "Bài tập ví dụ [「NOI 2007 Day2」生成树计数](https://www.luogu.com.cn/problem/P2109)"
    Tóm tắt đề bài: Đếm số cây khung của một lớp đồ thị đặc biệt, trong đó mỗi đỉnh có cạnh nối với đúng $k$ đỉnh đứng trước nó.

???+ note "Bài tập ví dụ [「2015 ACM-ICPC Asia Shenyang Regional Contest - Problem E」Efficient Tree](https://acm.hdu.edu.cn/showproblem.php?pid=5513)"
    Tóm tắt đề bài: Cho một đồ thị lưới $N\times M$, cùng trọng số các cạnh giữa các ô kề 4 hướng.
    Đối với một cây khung, điểm của mỗi đỉnh là 1+\[có một cạnh nối lên trên]+\[có một cạnh nối sang trái].
    Điểm của cây khung là tích điểm của tất cả các đỉnh.
    
    Bạn cần tìm: tổng trọng số cạnh của cây khung nhỏ nhất (MST), và tổng điểm của tất cả các cây khung nhỏ nhất.
    ($n\le 800,m\le 7$)

## Thực chiến

### Ví dụ

???+ note "Bài tập ví dụ [「HDU 4113」Construct the Great Wall](https://acm.hdu.edu.cn/showproblem.php?pid=4113)"
    Tóm tắt đề bài: Trên bàn cờ $N\times M$, dựng một chu trình để ngăn cách tất cả các ký tự `x` và `o`.

Có một lớp bài toán Plug DP yêu cầu chúng ta xây dựng một bức tường trên bàn cờ để ngăn cách một số phần tử nhất định. Ta có thể gọi là bài toán xây tường; lớp bài toán này vừa có thể xem như mô hình tô màu, vừa có thể xem như mô hình đường đi.

![greatwall](./images/greatwall.svg)

Trong bài này, nếu xem như mô hình tô màu, không chỉ cần xét thêm chu vi của vùng tô màu, mà còn phải kiểm tra trường hợp không hợp lệ do chạm nhau ở góc (Hình 2). Ngoài ra khác với [「UVa 10572」Black & White](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1513), bài này yêu cầu bức tường bao phải là đa giác đơn, do đó hình chữ Hồi (hình lồng nhau) dưới đây là không hợp lệ.

    3 3
    ooo
    oxo
    ooo

Vì vậy ta sử dụng mô hình đường đi, đưa về bài toán [Một chu trình](#một-chu-trình) để xử lý.

Ta thực hiện DP dọc theo các giao điểm của bàn cờ (do đó chiều dài và chiều rộng cần tăng thêm $1$). Mỗi lần chuyển trạng thái, cần đảm bảo tất cả các ô `x` nằm ngoài chu trình và tất cả các ô `o` nằm trong chu trình. Do đó ta còn cần duy trì xem vị trí hiện tại có nằm bên trong chu trình hay không. Có thể thêm một chiều trạng thái để lưu thông tin này, hoặc trực tiếp đếm tính chẵn lẻ của số lần xuất hiện đầu nối dưới trước vị trí này trên đường bao (phương pháp tia / ray-casting).

??? note "Mã nguồn bài tập ví dụ"
    ```cpp
    #include <cstring>
    #include <iostream>
    using namespace std;
    #define REP(i, n) for (int i = 0; i < n; ++i)
    
    template <class T>
    bool checkMin(T &a, const T b) {
      return b < a ? a = b, true : false;
    }
    
    constexpr int N = 10, M = N;
    constexpr int offset = 3, mask = (1 << offset) - 1;
    int n, m;
    int d;
    constexpr int INF = 0x3f3f3f3f;
    int b[M + 1], bb[M + 1];
    
    int encode() {
      int s = 0;
      memset(bb, -1, sizeof(bb));
      int bn = 1;
      bb[0] = 0;
      for (int i = m; i >= 0; --i) {
    #define bi bb[b[i]]
        if (!~bi) bi = bn++;
        s <<= offset;
        s |= bi;
      }
      return s;
    }
    
    void decode(int s) {
      REP(i, m + 1) {
        b[i] = s & mask;
        s >>= offset;
      }
    }
    
    constexpr int MaxSZ = 16796, Prime = 9973;
    
    struct hashTable {
      int head[Prime], next[MaxSZ], sz;
      int state[MaxSZ];
      int key[MaxSZ];
    
      void clear() {
        sz = 0;
        memset(head, -1, sizeof(head));
      }
    
      void push(int s) {
        int x = s % Prime;
        for (int i = head[x]; ~i; i = next[i]) {
          if (state[i] == s) {
            checkMin(key[i], d);
            return;
          }
        }
        state[sz] = s, key[sz] = d;
        next[sz] = head[x];
        head[x] = sz++;
      }
    
      void roll() { REP(i, sz) state[i] <<= offset; }
    } H[2], *H0, *H1;
    
    char A[N + 1][M + 1];
    
    void push(int i, int j, int dn, int rt) {
      b[j] = dn;
      b[j + 1] = rt;
      if (A[i][j] != '.') {
        bool bad = A[i][j] == 'o';
        REP(jj, j + 1) if (b[jj]) bad ^= 1;
        if (bad) return;
      }
      H1->push(encode());
    }
    
    int solve() {
      cin >> n >> m;
      int ti, tj;
      REP(i, n) {
        scanf("%s", A[i]);
        REP(j, m) if (A[i][j] == 'o') ti = i, tj = j;
        A[i][m] = '.';
      }
      REP(j, m + 1) A[n][j] = '.';
      ++n, ++m, ++ti, ++tj;
      H0 = H, H1 = H + 1;
      H1->clear();
      d = 0;
      H1->push(0);
      int z = INF;
      REP(i, n) {
        REP(j, m) {
          swap(H0, H1);
          H1->clear();
          REP(ii, H0->sz) {
            decode(H0->state[ii]);
            d = H0->key[ii] + 1;
            int lt = b[j], up = b[j + 1];
            bool dn = i != n - 1, rt = j != m - 1;
            if (lt && up) {
              if (lt == up) {
                int cnt = 0;
                REP(i, m + 1) if (b[i])++ cnt;
                if (cnt == 2 && i == ti && j == tj) {
                  checkMin(z, d);
                }
              } else {
                REP(i, m + 1) if (b[i] == lt) b[i] = up;
                push(i, j, 0, 0);
              }
            } else if (lt || up) {
              int t = lt | up;
              if (dn) {
                push(i, j, t, 0);
              }
              if (rt) {
                push(i, j, 0, t);
              }
            } else {
              --d;
              push(i, j, 0, 0);
              ++d;
              if (dn && rt) {
                push(i, j, m, m);
              }
            }
          }
        }
        H1->roll();
      }
      if (z == INF) z = -1;
      return z;
    }
    
    int main() {
      int T;
      cin >> T;
      for (int Case = 1; Case <= T; ++Case) {
        printf("Case #%d: %d\n", Case, solve());
      }
    }
    ```

### Bài tập

??? note "Bài tập [「SCOI 2011」地板](https://www.luogu.com.cn/problem/P3272)"
    Tóm tắt đề bài: Trên bàn cờ $r\times c$ có một số vị trí đặt chướng ngại vật, hỏi có bao nhiêu cách dùng các viên gạch hình chữ L để lát kín tất cả các ô không có chướng ngại vật.

??? note "Bài tập [「HDU 4796」Winter's Coming](https://acm.hdu.edu.cn/showproblem.php?pid=4796)"
    Tóm tắt đề bài: Trong bàn cờ $N\times M$, tô các ô chưa được tô màu bằng ba màu đen, trắng, xám, yêu cầu tất cả vùng đen và vùng trắng đều liên thông, đồng thời vùng đen và vùng trắng lần lượt liên thông với biên trên và biên dưới của bàn cờ, và vùng đen với vùng trắng không được kề nhau. Mỗi ô có một chi phí tương ứng, tìm một cách tô màu sao cho tổng chi phí của vùng màu xám là nhỏ nhất.
    
    ![4796](./images/4796.jpg)

??? note "Bài tập [「ZOJ 2125」Rocket Mania](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?page=11&problemSetProblemId=91827365624)"
    Tóm tắt đề bài: Trên bản đồ $9\times6$, mỗi ô chứa một loại ống dẫn (dạng `-`,`T`,`L`,`+` hoặc trống), có thể xoay ống dẫn các góc 0°, 90°, 180°, 270°. Hỏi tối đa có thể có bao nhiêu hàng có biên phải liên thông với biên trái của hàng thứ X thông qua các ống dẫn.

??? note "Bài tập [「ZOJ 2126」Rocket Mania Plus](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?page=11&problemSetProblemId=91827365625)"
    Tóm tắt đề bài: Trên bản đồ $9\times6$, mỗi ô chứa một loại ống dẫn (dạng `-`,`T`,`L`,`+` hoặc trống), có thể xoay ống dẫn các góc 0°, 90°, 180°, 270°. Hỏi tối đa có thể có bao nhiêu hàng có biên phải liên thông với biên trái thông qua các ống dẫn.

??? note "Bài tập [「World Finals 2009/2010 Harbin」Channel](https://qoj.ac/problem/13134)"
    Tóm tắt đề bài: Trên một bản đồ ô vuông, `.` biểu thị đất trống, `#` biểu thị đá. Tìm một đường đi dài nhất thỏa mãn:
    
    1.  Điểm xuất phát ở góc trên bên trái, điểm kết thúc ở góc dưới bên phải.
    2.  Không được đi qua đá.
    3.  Bản thân đường đi không được tạo thành vòng theo nghĩa liên thông 8 hướng (tức là không được tiếp xúc kể cả ở góc).

??? note "Bài tập [「HDU 3958」Tower Defence](https://acm.hdu.edu.cn/showproblem.php?pid=3958)"
    Tóm tắt đề bài: Có thể chuyển về bài toán tìm đường đi dài nhất từ $\mathit{S}$ đến $\mathit{T}$ không tự chạm nhau, được phép chạm ở góc.

??? note "Bài tập [「UVa 10531」Maze Statistics](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=1472)"
    Tóm tắt đề bài: Cho một đồ thị $N\times M$, mỗi ô có xác suất độc lập $\mathit{p}$ trở thành chướng ngại vật. Bạn cần đi từ góc trên bên trái đến góc dưới bên phải mê cung. Tính xác suất để mỗi ô trở thành chướng ngại vật trong một **mê cung có lời giải (tức là điểm đầu và điểm cuối liên thông 4 hướng)**. ($N \le 5$, $M \le 6$)

??? note "Bài tập [「Aizu 2452」Pipeline Plans](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=2452)"
    Tóm tắt đề bài: Hiện có tổng cộng 12 loại họa tiết gạch lát, số lượng mỗi loại gạch được cho trước. Yêu cầu lát lên một sàn nhà hình chữ nhật có thể xem như đồ thị lưới $R\times C$, mỗi ô lát một viên gạch, sao cho tâm của ô góc trên bên trái và tâm của ô góc dưới bên phải liên thông qua các đường vẽ trên họa tiết gạch. $(2 \le R \times C \le 15)$
    
    ![](./images/plug-tiles.svg)

??? note "Bài tập [「SDOI 2014」电路板](https://www.luogu.com.cn/problem/P3314)"
    Tóm tắt đề bài: Một bảng mạch $N\times M$, trên đó có một số vị trí là chướng ngại vật mà dây điện không thể đi qua. Cho $K$ cặp ô, yêu cầu mỗi cặp ô đều có dây điện nối với nhau, và các dây điện không được cắt nhau (cho phép một đường dây đi vào ô hiện tại từ biên trên và rời khỏi ô này từ biên trái, trong khi một đường dây khác đi vào ô từ biên dưới và đi ra từ biên phải). Xem dây điện là cạnh vô hướng, tìm độ dài dây điện ngắn nhất và số cách nối thỏa mãn yêu cầu.

??? note "Bài tập [「SPOJ CAKE3」Delicious Cake](https://www.spoj.com/problems/CAKE3)"
    Tóm tắt đề bài: Một chiếc bánh có thể xem như lưới $N\times M$, nay cắt chiếc bánh dọc theo các đường lưới thành nhiều miếng, hỏi có bao nhiêu cách cắt khác nhau. Hai cách cắt được xem là giống nhau khi và chỉ khi mọi miếng bánh được cắt ra đều có hình dạng giống nhau và nằm ở cùng một vị trí. ($\min(N,M) \le 5, \max(N,M) \le 130$)

## Ghi chú chương

Các bài toán Plug DP thường có độ khó cài đặt khá cao và xét trường hợp phức tạp, do đó thuộc về một [lĩnh vực tương đối kén người](https://github.com/OI-wiki/libs/blob/master/topic/7-%E7%8E%8B%E5%A4%A9%E6%87%BF-%E8%AE%BA%E5%81%8F%E9%A2%98%E7%9A%84%E5%8D%B1%E5%AE%B3.ppt) trong OI/ACM. Tài liệu kinh điển nhất về chủ đề này chắc chắn là bài luận văn đội tuyển quốc gia năm 2008 của [Trần Đan Kỳ (Danqi Chen)](https://www.cs.princeton.edu/~danqic/) — [基于连通性状态压缩的动态规划问题 (Các bài toán quy hoạch động dựa trên nén trạng thái liên thông)](https://github.com/AngelKitty/review_the_national_post-graduate_entrance_examination/tree/master/books_and_notes/professional_courses/data_structures_and_algorithms/sources/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2008%E8%AE%BA%E6%96%87%E9%9B%86/%E9%99%88%E4%B8%B9%E7%90%A6%E3%80%8A%E5%9F%BA%E4%BA%8E%E8%BF%9E%E9%80%9A%E6%80%A7%E7%8A%B6%E6%80%81%E5%8E%8B%E7%BC%A9%E7%9A%84%E5%8A%A8%E6%80%81%E8%A7%84%E5%88%92%E9%97%AE%E9%A2%98%E3%80%8B). Tiếp theo đó, vào năm 2011, `notonlysuccess` của HDU từng viết hai bài chuyên đề liên tiếp từ cơ bản đến nâng cao trên blog, cũng là một nguồn tài liệu hiếm có rất hay, tuy nhiên hiện nay cần tìm lại trên Web Archive.

-   [notonlysuccess, 【Chuyên đề】Plug DP](https://web.archive.org/web/20110815044829/http://www.notonlysuccess.com/?p=625)
-   [notonlysuccess, 【Bản đầy đủ】Plug DP](https://web.archive.org/web/20111007185146/http://www.notonlysuccess.com/?p=931)

### Phủ quân domino

[「HDU 1400」Mondriaan’s Dream](https://acm.hdu.edu.cn/showproblem.php?pid=1400) cũng xuất hiện trong [《算法竞赛入门经典训练指南》](../contest/resources.md#sách), như một bài tập ví dụ trong mục «Quy hoạch động trên đường bao». [Phủ quân domino (Domino tiling)](https://en.wikipedia.org/wiki/Domino_tiling) là một nhóm bài toán toán học rất kinh điển; chỉ cần sửa đổi nhẹ giới hạn dữ liệu là ta có thể thu được các bài toán con với độ khó khác nhau, đòi hỏi phải áp dụng những thuật toán khác nhau để giải quyết.

Khi giới hạn $m=2$, bài toán phủ quân domino tương đương với dãy Fibonacci. [《Concrete Mathematics》](https://www.csie.ntu.edu.tw/~r97002/temp/Concrete%20Mathematics%202e.pdf) đã sử dụng bài toán này để dẫn nhập dãy Fibonacci và áp dụng nhiều phương pháp để tìm ra nghiệm giải tích của nó.

Khi $m\le 10,n\le 10^9$, có thể tiền xử lý phương trình chuyển trạng thái thành dạng ma trận và sử dụng [nhân ma trận để tăng tốc](http://www.matrix67.com/blog/archives/276).

![domino\_v2\_transform\_matrix](./images/domino_v2_transform_matrix.svg)

Khi $n,m\le 100$, có thể dùng [FKT Algorithm](https://en.wikipedia.org/wiki/FKT_algorithm) để tính số lượng cặp ghép hoàn hảo của đồ thị phẳng tương ứng.

-   [「51nod 1031」骨牌覆盖](https://www.51nod.com/Html/Challenge/Problem.html#problemId=1031)
-   [「51nod 1033」骨牌覆盖 V2](https://www.51nod.com/Html/Challenge/Problem.html#problemId=1033)|[「Vijos 1194」Domino](https://vijos.org/p/1194)
-   [「51nod 1034」骨牌覆盖 V3](https://www.51nod.com/Html/Challenge/Problem.html#problemId=1034)|[「Ural 1594」Aztec Treasure](https://acm.timus.ru/problem.aspx?space=1&num=1594)
-   [Wolfram MathWorld, Chebyshev Polynomial of the Second Kind](https://mathworld.wolfram.com/ChebyshevPolynomialoftheSecondKind.html)

### Một đường đi

«Một đường đi» là một trường hợp đặc biệt của bài toán [Đường đi Hamilton (Hamiltonian Path)](https://en.wikipedia.org/wiki/Hamiltonian_path) trên [Đồ thị lưới (Grid Graph)](https://mathworld.wolfram.com/GridGraph.html). Bài toán quyết định của đường đi Hamilton là một thành viên quan trọng trong họ [NP-complete](https://en.wikipedia.org/wiki/NP-completeness).
