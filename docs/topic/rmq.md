## Giới thiệu

RMQ là viết tắt của Range Maximum/Minimum Query trong tiếng Anh, biểu thị truy vấn giá trị lớn nhất (nhỏ nhất) trên đoạn.

Trong các mô tả tiếp theo, mặc định kích thước mảng ban đầu là $n$, số lần truy vấn là $m$.

Trong các mô tả tiếp theo, mặc định cách ký hiệu độ phức tạp thời gian là $O(A) \sim O(B)$, trong đó $O(A)$ biểu thị độ phức tạp thời gian tiền xử lý, còn $O(B)$ biểu thị độ phức tạp thời gian cho một lần truy vấn.

## Ngăn xếp đơn điệu

Do **OI Wiki** đã có phần mô tả cho nội dung này, bài viết này chỉ đưa ra [liên kết](../ds/monotonic-stack.md). Phần này không trình bày thêm.

Độ phức tạp thời gian $O(m\log m) \sim O(\log n)$, độ phức tạp không gian $O(n)$.

## Sparse Table (Bảng thưa)

Do **OI Wiki** đã có phần mô tả cho nội dung này, bài viết này chỉ đưa ra [liên kết](../ds/sparse-table.md). Phần này không trình bày thêm.

Độ phức tạp thời gian $O(n\log n) \sim O(1)$, độ phức tạp không gian $O(n\log n)$.

## Segment Tree { #segment-tree-cây-phân-đoạn }

Do **OI Wiki** đã có phần mô tả cho nội dung này, bài viết này chỉ đưa ra [liên kết](../ds/seg.md). Phần này không trình bày thêm.

Độ phức tạp thời gian $O(n) \sim O(\log n)$, độ phức tạp không gian $O(n)$.

## Four Russians

Four Russians là một thuật toán dựa trên Sparse Table do bốn nhà khoa học máy tính người Nga đề xuất.

Trên nền tảng của Sparse Table, cải tiến mà thuật toán Four Russians thực hiện là chia khối (block) dãy số.

Cụ thể, ta chia mảng gốc — gọi là mảng A — thành các khối có kích thước $S$, tổng cộng $n/S$ khối.

Với mỗi khối, ta tiền xử lý giá trị nhỏ nhất của các phần tử trong khối, lập một mảng B có độ dài $n/S$, và dùng Sparse Table để tiền xử lý mảng B.

Đồng thời, ta cũng dựng một Sparse Table cho từng khối riêng lẻ của mảng A.

Khi truy vấn, có thể chia đoạn cần hỏi thành không quá 1 đoạn các khối liên tiếp trên mảng B và không quá 2 đoạn liên tiếp nằm bên trong các khối nguyên vẹn của mảng A. Các bài toán con này đều có thể giải bằng truy vấn đoạn trên Sparse Table.

Khi $S=\log n$, độ phức tạp tiền xử lý đạt tối ưu, bằng $O((n / \log n)\log n+(n / \log n)\times\log n\times\log \log n)=O(n\log \log n)$.

Độ phức tạp thời gian $O(n\log \log n) \sim O(1)$, độ phức tạp không gian $O(n\log \log n)$.

Tất nhiên, do khi truy vấn phải chạy qua ba Sparse Table nên hằng số của cách cài đặt này khá lớn.

??? note "Một số cải tiến thuật toán nhỏ"
    Nếu hai đầu mút của truy vấn thuộc hai khối khác nhau trong mảng A, truy vấn bên trong khối chính là truy vấn tiền tố hoặc hậu tố của từng khối.
    
    Hiển nhiên có thể tiền xử lý đáp án của các truy vấn này trong độ phức tạp thời gian $O(n)$.
    
    Như vậy, mỗi lần truy vấn chỉ cần tra Sparse Table tối đa một lần.

??? note "Một số cải tiến thuật toán thực dụng hơn"
    Do thuật toán Four Russians dựa trên Sparse Table, mà các kỳ thi thuật toán thường không có yêu cầu khắt khe đến mức đó về độ phức tạp thời gian, nên thông thường đều có thể thay thế bằng Sparse Table, ít thực dụng trong thi đấu. Ở đây cung cấp một thuật toán cải tiến thực dụng hơn trong các kỳ thi thuật toán.
    
    Ta đặt kích thước khối là $\sqrt n$, sau đó tiền xử lý RMQ của các tiền tố và hậu tố trong mỗi khối, rồi tiền xử lý trực tiếp RMQ giữa hai khối nguyên vẹn liên tiếp bất kỳ, độ phức tạp thời gian là $O(n)$.
    
    Khi truy vấn, nếu đầu mút trái và phải không nằm trong cùng một khối, ta có thể lấy trực tiếp trong thời gian $O(1)$ giá trị RMQ hậu tố của khối chứa đầu mút trái, RMQ các khối nguyên vẹn liên tiếp giữa đầu mút trái và phải, và RMQ tiền tố của khối chứa đầu mút phải; đáp án chính là giá trị cực trị trong ba giá trị đó.
    
    Nếu đầu mút trái và phải nằm trong cùng một khối, có thể tính trực tiếp RMQ giữa hai điểm với độ phức tạp thời gian $O(\sqrt n)$; nhưng kỳ vọng hai đầu mút của một truy vấn nằm cùng một khối là $O(\frac{\sqrt n}{n})$, nên độ phức tạp thời gian của phương pháp này là kỳ vọng $O(n)$.
    
    Trong các kỳ thi thuật toán, ta không cần quá lo lắng người ra đề sẽ đánh rớt thuật toán này, vì ta có thể tinh chỉnh ngẫu nhiên kích thước khối dựa trên $\sqrt n$, giúp tránh phần lớn trường hợp tệ nhất trên bộ dữ liệu được sinh cố ý cho một kích thước khối cố định. Hơn nữa nếu người ra đề muốn đánh rớt phương pháp này thì thuật toán vét cạn thông thường có khi lại qua được.
    
    Đây là một thuật toán có độ phức tạp thời gian kỳ vọng đạt cận dưới, đồng thời độ khó cài đặt và hằng số thuật toán đều nhỏ, do đó khá thực dụng trong các kỳ thi thuật toán.
    
    Cách làm trên tham khảo từ lời giải bài [P3793 Yuno cứu ông nội](https://www.luogu.com.cn/problem/P3793).

## ±1 RMQ

Nếu dãy số thỏa mãn hai phần tử liền kề hơn kém nhau đúng 1, bài toán RMQ trên dãy số này có thể gọi là ±1 RMQ; dựa vào tính chất này có thể cải tiến thuật toán Four Russians để đạt độ phức tạp thời gian $O(n) \sim O(1)$ và độ phức tạp không gian $O(n)$.

Do nút thắt cổ chai của thuật toán Four Russians nằm ở bài toán RMQ trong nội bộ khối, ta tập trung thảo luận cách tối ưu bài toán RMQ trong khối.

Vì hiệu giữa hai số liền kề là $\pm 1$, nên khi cố định giá trị ở đầu mút trái, số lượng các loại dãy bên phải có độ dài không quá $\log n$ là $\sum_{i=1}^{\log n} 2^{i-1}$, và biểu thức này hiển nhiên không vượt quá $n$.

Điều này gợi ý rằng ta có thể tiền xử lý giá trị của (giá trị nhỏ nhất $-$ phần tử đầu tiên) cho tất cả không quá $n$ trường hợp đó.

Khi tiền xử lý, tính hiệu giữa hai số liền kề trong cùng một khối và biểu diễn bằng nhị phân.

Khi truy vấn, tìm biểu diễn nhị phân tương ứng với đoạn cần hỏi và tra bảng để ra đáp án.

Như vậy đã tối ưu được độ phức tạp thời gian tiền xử lý của Four Russians xuống còn $O(n)$.

## Ứng dụng của Cartesian Tree trong RMQ

Những bạn chưa biết về Cartesian Tree vui lòng xem trang [Cartesian Tree](../ds/cartesian-tree.md).

![](../ds/images/cartesian-tree-1.svg)

Không khó để nhận thấy, giá trị min/max giữa hai điểm trên dãy gốc chính bằng trọng số của LCA của hai nút đó trên Cartesian Tree. Dựa vào điểm này, ta có thể giải RMQ thông qua việc tìm LCA giữa hai nút trên cây trong $O(n) \sim O(1)$. Thuật toán LCA trên cây $O(n) \sim O(1)$ đã được mô tả trong [LCA - RMQ chuẩn](../graph/lca.md#rmq-chuẩn), ở đây không trình bày lại.

Tóm lại, ứng dụng của Cartesian Tree trong RMQ là chuyển bài toán RMQ thông thường thành bài toán LCA, từ đó chuyển thành bài toán ±1 RMQ để giải với độ phức tạp thời gian $O(n) \sim O(1)$. Tất nhiên do số bước chuyển đổi nhiều nên hằng số của RMQ $O(n) \sim O(1)$ khá lớn.

Nếu dữ liệu ngẫu nhiên, còn có thể tìm trực tiếp trên Cartesian Tree. Khi đó độ phức tạp thời gian kỳ vọng là $O(n) \sim O(\log n)$, và khi sử dụng thực tế, hằng số của thuật toán này thường rất nhỏ.

### Bài tập ví dụ [Luogu P3865【Mẫu】Sparse Table](https://www.luogu.com.cn/problem/P3865)

## Thuật toán RMQ tuyến tính dựa trên nén trạng thái (Bitmask)

### Yêu cầu ẩn

-   Độ dài dãy $n$ thỏa mãn $\log_2{n} \leq 64$.

### Kiến thức tiên quyết

-   [Sparse Table](../ds/sparse-table.md)

-   Các phép toán bit cơ bản

-   Cực trị tiền tố và hậu tố

### Nguyên lý thuật toán

Chia dãy gốc $A[1\cdots n]$ thành $O(\frac{n}{\log_2{n}})$ khối, mỗi khối có độ dài $O(\log_2{n})$.

> Nghe nói khi đặt độ dài khối là $1.5\times \log_2{n}$ thì hằng số khá nhỏ.

Ghi lại giá trị lớn nhất của mỗi khối và dùng Sparse Table để duy trì giá trị lớn nhất giữa các khối, độ phức tạp $O(n)$.

Ghi lại giá trị lớn nhất tiền tố và hậu tố của từng vị trí trong khối: $Pre[1\cdots n], Sub[1\cdots n]$ ($Pre[i]$ là giá trị lớn nhất từ $A[i]$ đến đầu khối chứa nó), độ phức tạp $O(n)$.

Nếu $l,r$ cần truy vấn nằm trên hai khối khác nhau, gọi lần lượt là khối thứ $bl,br$, thì giá trị lớn nhất là số lớn nhất trong ba giá trị: giá trị lớn nhất giữa các khối $[bl+1,br-1]$, $Sub[l]$ và $Pre[r]$.

Vấn đề hiện tại là xử lý thế nào nếu $l,r$ nằm trong cùng một khối.

Đưa lần lượt $A[1\cdots r]$ vào ngăn xếp đơn điệu, lưu chỉ số và giá trị sao cho giá trị giảm dần từ đáy lên đỉnh ngăn xếp, khi đó giá trị lớn nhất trong $A[l,r]$ là giá trị đầu tiên tính từ đáy ngăn xếp lên mà có chỉ số $p \geq l$.

Do $A[p]$ là giá trị lớn nhất trong $A[l,r]$, nên khi đưa $A[p]$ vào, các phần tử $A[l\cdots p-1]$ đều bị đẩy ra, và khi đưa $A[p+1\cdots r]$ vào thì không thể đẩy $A[p]$ ra.

Nếu dùng $0/1$ để biểu thị mỗi số có đang nằm trong ngăn xếp hay không, ta có thể nén trạng thái bằng số nguyên, khi đó $p$ là vị trí bit $1$ đầu tiên từ bit thứ $l$ trở đi.

Vì kích thước khối là $O(\log_2{n})$, nên tối đa không quá $64$ bit, có thể lưu gọn trong một số nguyên (đây chính là lý do của điều kiện ẩn).

??? note "Mã tham khảo"
    ```cpp
    #include <algorithm>
    #include <cmath>
    #include <cstdio>
    
    constexpr int MAXN = 1e5 + 5;
    constexpr int MAXM = 20;
    
    struct RMQ {
      int N, A[MAXN];
      int blockSize;
      int S[MAXN][MAXM], Pow[MAXM], Log[MAXN];
      int Belong[MAXN], Pos[MAXN];
      int Pre[MAXN], Sub[MAXN];
      int F[MAXN];
    
      void buildST() {
        int cur = 0, id = 1;
        Pos[0] = -1;
        for (int i = 1; i <= N; ++i) {
          S[id][0] = std::max(S[id][0], A[i]);
          Belong[i] = id;
          if (Belong[i - 1] != Belong[i])
            Pos[i] = 0;
          else
            Pos[i] = Pos[i - 1] + 1;
          if (++cur == blockSize) {
            cur = 0;
            ++id;
          }
        }
        if (N % blockSize == 0) --id;
        Pow[0] = 1;
        for (int i = 1; i < MAXM; ++i) Pow[i] = Pow[i - 1] * 2;
        for (int i = 2; i <= id; ++i) Log[i] = Log[i / 2] + 1;
        for (int i = 1; i <= Log[id]; ++i) {
          for (int j = 1; j + Pow[i] - 1 <= id; ++j) {
            S[j][i] = std::max(S[j][i - 1], S[j + Pow[i - 1]][i - 1]);
          }
        }
      }
    
      void buildSubPre() {
        for (int i = 1; i <= N; ++i) {
          if (Belong[i] != Belong[i - 1])
            Pre[i] = A[i];
          else
            Pre[i] = std::max(Pre[i - 1], A[i]);
        }
        for (int i = N; i >= 1; --i) {
          if (Belong[i] != Belong[i + 1])
            Sub[i] = A[i];
          else
            Sub[i] = std::max(Sub[i + 1], A[i]);
        }
      }
    
      void buildBlock() {
        static int S[MAXN], top;
        for (int i = 1; i <= N; ++i) {
          if (Belong[i] != Belong[i - 1])
            top = 0;
          else
            F[i] = F[i - 1];
          while (top > 0 && A[S[top]] <= A[i]) F[i] &= ~(1 << Pos[S[top--]]);
          S[++top] = i;
          F[i] |= (1 << Pos[i]);
        }
      }
    
      void init() {
        for (int i = 1; i <= N; ++i) scanf("%d", &A[i]);
        blockSize = log2(N) * 1.5;
        buildST();
        buildSubPre();
        buildBlock();
      }
    
      int queryMax(int l, int r) {
        int bl = Belong[l], br = Belong[r];
        if (bl != br) {
          int ans1 = 0;
          if (br - bl > 1) {
            int p = Log[br - bl - 1];
            ans1 = std::max(S[bl + 1][p], S[br - Pow[p]][p]);
          }
          int ans2 = std::max(Sub[l], Pre[r]);
          return std::max(ans1, ans2);
        } else {
          return A[l + __builtin_ctz(F[r] >> Pos[l])];
        }
      }
    } R;
    
    int M;
    
    int main() {
      scanf("%d%d", &R.N, &M);
      R.init();
      for (int i = 0, l, r; i < M; ++i) {
        scanf("%d%d", &l, &r);
        printf("%d\n", R.queryMax(l, r));
      }
      return 0;
    }
    ```

### Bài tập luyện tập

[\[BJOI 2020\] Phong ấn](https://loj.ac/problem/3298): SAM + RMQ
