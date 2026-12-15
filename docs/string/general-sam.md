## Kiến thức tiên quyết

General Suffix Automaton dựa trên các kiến thức sau đây:

-   [Trie](./trie.md)
-   [Suffix Automaton (SAM)](./sam.md)

Vui lòng đảm bảo bạn đã nắm rất vững hai kiến thức trên trước khi đọc bài viết này, đặc biệt là có hiểu biết nhất định về **liên kết hậu tố (suffix link)** trong **Suffix Automaton**.

## Giới thiệu

### Nguồn gốc

General Suffix Automaton (Suffix Automaton tổng quát) là một cấu trúc được Lưu Nghiên Dịch (Liu Yanyi) đề xuất trong luận văn đội tuyển quốc gia năm 2015 *"Mở rộng Suffix Automaton trên cây Trie"* (*后缀自动机在字典树上的拓展*), tức là dựng trực tiếp Suffix Automaton trên cây Trie.

> Phần lớn các bài toán string có thể xử lý bằng Suffix Automaton đều có thể mở rộng lên cây Trie. —— Lưu Nghiên Dịch

### Quy ước

Tham khảo [Quy ước về string](./basic.md)

Số lượng string là $k$, tức là $S_1, S_2, S_3 \dots S_k$

Quy ước nút gốc của cây Trie và General Suffix Automaton là nút số $0$

### Tổng quan

Suffix Automaton (SAM) là một công cụ mạnh mẽ để xử lý các bài toán về substring của một string đơn lẻ.

Trong khi đó, General Suffix Automaton (GSA) tích hợp Suffix Automaton vào cây Trie để giải quyết các bài toán về substring trên nhiều string.

## Các cách dựng General Suffix Automaton giả (Pseudo-GSA) phổ biến

1.  Nối trực tiếp nhiều string lại bằng các ký tự đặc biệt rồi mới dựng SAM.
2.  Với mỗi string, lặp lại việc dựng trên cùng một SAM, trước mỗi lần dựng thì đặt lại con trỏ `last` về 0.

Cách 1 và cách 2 cài đặt đơn giản, và khi làm bài tập thường có thể đạt được tính đúng đắn tương đương với General Suffix Automaton. Vì vậy trên mạng nhiều người hay chọn cách viết này, ví dụ trong ứng dụng cuối cùng của bài viết Suffix Automaton đã sử dụng cách 1 [（Liên kết gốc）](./sam.md).

Tuy nhiên dù là cách 1 hay cách 2, độ phức tạp thời gian của chúng đều khá rủi ro.

## Xây dựng General Suffix Automaton

Theo mô tả trong bài báo gốc, trước tiên cần dựng cây Trie trên nhiều string, sau đó dựa trên cây Trie để xây dựng General Suffix Automaton.

### Sử dụng cây Trie

Trước tiên cần tạo một cây Trie cho nhiều string, điều này không khó, nếu bạn đã nắm vững kiến thức tiên quyết thì có thể dựng xong rất nhanh. Ở đây để thống nhất mã nguồn trong ngữ cảnh bài viết, chúng tôi đưa ra một đoạn mã cây Trie mẫu.

??? note "Cài đặt"
    ```cpp
    constexpr int MAXN = 2000000;
    constexpr int CHAR_NUM = 30;
    
    struct Trie {
      int next[MAXN][CHAR_NUM];  // Chuyển trạng thái
      int tot;                   // Tổng số nút: [0, tot)
    
      void init() { tot = 1; }
    
      int insertTrie(int cur, int c) {
        if (next[cur][c]) return next[cur][c];
        return next[cur][c] = tot++;
      }
    
      void insert(const string &s) {
        int root = 0;
        for (auto ch : s) root = insertTrie(root, ch - 'a');
      }
    };
    ```

Ở đây chúng ta thu được một cây Trie được xây dựng dựa trên mảng `next`.

### Xây dựng Suffix Automaton

Nếu chúng ta coi trực tiếp một cái cây như vậy là một Suffix Automaton, ta có thể rút ra kết luận sau:

-   Với nút `i`, giá trị `len[i]` của nó bằng độ sâu của nó trong cây Trie.
-   Sắp xếp Topo trên cây Trie sẽ thu được một dãy `len` không giảm. Kết quả của BFS cũng tương tự.

Trong khi đó, việc xây dựng Suffix Automaton thông thường có thể xem như liên tục chèn các giá trị `len` tăng nghiêm ngặt với hiệu bằng $1$. Do đó, ta có thể lấy kết quả sắp xếp Topo của cây Trie làm hàng đợi, rồi lần lượt chèn vào Suffix Automaton theo thứ tự này.

Vì trên Suffix Automaton thông thường, giá trị `len` của nút trước đó là một giá trị cố định, tức là `len` của nút `last`. Nhưng trong General Suffix Automaton, hàng đợi chèn vào là một dãy số tăng không nghiêm ngặt. Vì vậy đối với mỗi giá trị, `last` của nó phải là đã biết và cố định, trên cây Trie đó chính là nút cha của nó.

Trong cây Trie đã xây dựng sẵn một Suffix Automaton xấp xỉ, chỉ cần xử lý nhất định cấu trúc của nó là có thể chuyển hóa thành General Suffix Automaton. Cụ thể, cập nhật từng nút theo thứ tự hàng đợi nói trên.

Chỉ cần sửa đổi nhẹ thao tác chèn của SAM là có thể thu được thao tác cập nhật cho mỗi điểm.

Lưu ý, việc chèn được thực hiện theo thứ tự `len` không giảm, do đó khi sao chép dữ liệu sau khi `clone`, không được sao chép dữ liệu có `len` nhỏ hơn `len` hiện tại.

### Quy trình

Theo logic trên, toàn bộ quá trình xây dựng có thể mô tả thành các bước sau:

1.  Chèn tất cả các string vào cây Trie.
2.  Bắt đầu BFS từ nút gốc của cây Trie, ghi lại thứ tự cũng như nút cha của mỗi nút.
3.  Lần lượt theo thứ tự dãy BFS thu được, tiến hành dựng cho từng nút ngay trên cây Trie ban đầu, chú ý không được thao tác với dữ liệu có `len` nhỏ hơn `len` hiện tại.

### Chứng minh số lượng thao tác là tuyến tính

Do chỉ xử lý dãy thu được từ BFS, có thể đảm bảo mọi nút trên cây Trie chỉ được đi qua đúng một lần.

Xét trường hợp xấu nhất khi số nút của cây Trie là nhiều nhất, tức là hai string bất kỳ không có tiền tố chung nào, khi đó số lượng nút là $\sum_{i=1}^{k}|S_i|$, tức là tổng độ dài của tất cả các string.

Trong khi đó độ phức tạp của thao tác cập nhật Suffix Automaton đã được chứng minh trong bài [Suffix Automaton](./sam.md).

Vì vậy có thể chứng minh độ phức tạp trong trường hợp xấu nhất của nó là tuyến tính.

Còn thông thường, độ phức tạp trung bình của Pseudo-GSA tương đương với độ phức tạp trường hợp xấu nhất của GSA; khi đối mặt với lượng lớn string, hiệu năng của Pseudo-GSA kém xa so với General Suffix Automaton chuẩn.

### Cài đặt

Chỉ cần sửa đổi nhẹ hàm chèn là có thể thu được hàm cần thiết:

??? note "Code tham khảo"
    ```cpp
    struct GSA {
      int len[MAXN];             // Độ dài nút
      int link[MAXN];            // Liên kết hậu tố, link
      int next[MAXN][CHAR_NUM];  // Chuyển trạng thái
      int tot;                   // Tổng số nút: [0, tot)
    
      int insertSAM(int last, int c) {
        int cur = next[last][c];
        len[cur] = len[last] + 1;
        int p = link[last];
        while (p != -1) {
          if (!next[p][c])
            next[p][c] = cur;
          else
            break;
          p = link[p];
        }
        if (p == -1) {
          link[cur] = 0;
          return cur;
        }
        int q = next[p][c];
        if (len[p] + 1 == len[q]) {
          link[cur] = q;
          return cur;
        }
        int clone = tot++;
        for (int i = 0; i < CHAR_NUM; ++i)
          next[clone][i] = len[next[q][i]] != 0 ? next[q][i] : 0;
        len[clone] = len[p] + 1;
        while (p != -1 && next[p][c] == q) {
          next[p][c] = clone;
          p = link[p];
        }
        link[clone] = link[q];
        link[cur] = clone;
        link[q] = clone;
        return cur;
      }
    
      void build() {
        queue<pair<int, int>> q;
        for (int i = 0; i < CHAR_NUM; ++i)
          if (next[0][i]) q.push({i, 0});
        while (!q.empty()) {
          auto item = q.front();
          q.pop();
          auto last = insertSAM(item.second, item.first);
          for (int i = 0; i < CHAR_NUM; ++i)
            if (next[last][i]) q.push({i, last});
        }
      }
    };
    ```

-   Do thứ tự thu được qua toàn bộ quá trình BFS khiến nút cha luôn thay đổi, nên không cần phải lưu con trỏ `last`.
-   Trong thao tác chèn, `int cur = next[last][c];` có sự khác biệt với `int cur = tot++;` của Suffix Automaton thông thường, vì nút chúng ta chèn đã được hoàn thành trong cấu trúc cây rồi, nên chỉ cần lấy trực tiếp ra là được.
-   Trong phần sao chép dữ liệu sau khi `clone`, có phép kiểm tra `next[clone][i] = len[next[q][i]] != 0 ? next[q][i] : 0;`. Điều này có chút khác biệt so với việc gán trực tiếp `next[clone][i] = next[q][i];` ở Suffix Automaton thông thường, ở đây là để tránh cập nhật các giá trị có `len` lớn hơn nút hiện tại. Do `len` trong mảng chỉ được gán khi và chỉ khi giá trị này đã được BFS duyệt qua và chèn vào Suffix Automaton.

## Tính chất

1.  Cấu trúc của General Suffix Automaton nhất quán với Suffix Automaton, phần lớn các tính chất trên Suffix Automaton đều có hiệu lực trên General Suffix Automaton ([Tính chất của Suffix Automaton](./sam.md)).
2.  Sau khi General Suffix Automaton được dựng xong, thông thường cấu trúc cây Trie sẽ bị phá hủy, tức là thường không thể dùng General Suffix Automaton để giải quyết các bài toán cây Trie nữa. Tất nhiên cũng có thể chọn chuẩn bị không gian gấp đôi để dựng Suffix Automaton trên một vùng không gian khác.

## Ứng dụng

### Số lượng substring phân biệt trong tất cả các string { #số-lượng-chuỗi-con-phân-biệt-trong-tất-cả-các-chuỗi }

Có thể suy ra theo tính chất của Suffix Automaton: số lượng substring kết thúc tại điểm $i$ bằng $len[i] - len[link[i]]$.

Vì vậy có thể duyệt tất cả các nút rồi tính tổng để thu được kết quả.

Bài tập ví dụ: [【Mẫu】General Suffix Automaton (SAM tổng quát)](https://www.luogu.com.cn/problem/P6139)

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/general-sam/general-sam_1.cpp"
    ```

### Substring chung dài nhất giữa nhiều string { #chuỗi-con-chung-dài-nhất-giữa-nhiều-chuỗi }

Chúng ta cần tạo cho mỗi nút một mảng `flag` có độ dài $k$ (trong bài này chỉ cần là mảng đánh dấu, nếu cần tìm số lượng của substring này thì cần đổi thành mảng đếm).

Khi chèn string vào cây Trie, đếm tất cả các nút và lưu vào mảng tương ứng với string hiện tại.

Sau đó duyệt theo thứ tự `len` giảm dần, thông qua liên kết hậu tố (suffix link) để gộp `flag` của nút hiện tại với các nút khác.

Duyệt tất cả các nút, tìm một nút có `len` lớn nhất và thỏa mãn với mọi `k`, giá trị `flag` của nó đều khác $0$, giá trị $len$ của nút này chính là đáp án.

Bài tập ví dụ: [SPOJ Longest Common Substring II](https://www.spoj.com/problems/LCS2/)

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/general-sam/general-sam_2.cpp"
    ```
