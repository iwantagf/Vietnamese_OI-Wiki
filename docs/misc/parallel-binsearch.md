## Giới thiệu

Trong các kỳ thi tin học, có một số bài toán có thể giải quyết bằng phương pháp tìm kiếm nhị phân. Tuy nhiên, khi bài toán có nhiều truy vấn và việc tìm kiếm nhị phân trực tiếp cho mỗi truy vấn có thể dẫn đến TLE (quá thời gian), ta sẽ sử dụng **Tìm kiếm nhị phân song song (Parallel Binary Search)**. Ý tưởng cốt lõi của tìm kiếm nhị phân song song là giải quyết nhiều truy vấn cùng một lúc (do đó đây là một thuật toán ngoại tuyến - offline).

Các bài toán có thể giải quyết bằng tìm kiếm nhị phân song song cần thỏa mãn các tính chất sau[^ref1]:

1.  Đáp án của truy vấn có tính chất tìm kiếm nhị phân được (tính đơn điệu).
2.  **Đóng góp của các thao tác sửa đổi vào việc kiểm tra đáp án là độc lập lẫn nhau**, các thao tác sửa đổi không ảnh hưởng lẫn nhau.
3.  Nếu một thao tác sửa đổi có đóng góp vào việc kiểm tra đáp án, thì đóng góp đó là một giá trị xác định, không phụ thuộc vào tiêu chuẩn kiểm tra.
4.  Đóng góp thỏa mãn tính chất giao hoán, kết hợp và có tính cộng (additivity).
5.  Bài toán cho phép sử dụng thuật toán ngoại tuyến (offline).

## Giải thích

Gọi $[l,r]$ là miền giá trị của đáp án, và $[L,R]$ là miền xác định của đáp án (tức là khi tìm đáp án chỉ xét các thao tác và truy vấn có chỉ số nằm trong đoạn $[L,R]$, trong đó đáp án của các truy vấn nằm trong $[l,r]$).

-   Trước tiên, ta lưu tất cả các thao tác vào một mảng **theo thứ tự thời gian**, sau đó bắt đầu chia để trị.
-   Ở mỗi tầng chia để trị, sử dụng cấu trúc dữ liệu (thường là Cây chỉ số nhị phân - Fenwick Tree / BIT) để thống kê mối quan hệ giữa đáp án của truy vấn hiện tại và $mid$.
-   Dựa vào mối quan hệ giữa đáp án truy vấn được và $mid$ (nhỏ hơn hoặc bằng $mid$ và lớn hơn $mid$), chia dãy thao tác đang xử lý thành hai phần $q1$ và $q2$, rồi đệ quy xử lý từng phần.
-   Khi $l=r$, ta đã tìm được đáp án; chỉ cần ghi nhận đáp án và trả về.

Cần lưu ý rằng trong quá trình tìm kiếm nhị phân song song, nếu miền giá trị đang xử lý hiện tại là $[l,r]$, thì những truy vấn có phạm vi đáp án cuối cùng không nằm trong $[l,r]$ sẽ được xử lý ở những thời điểm khác.

## Quá trình thực hiện

???+ tip "Ghi chú"
    1.  Để dễ đọc, code trong bài viết có thể không sử dụng cách viết phổ biến trong các kỳ thi thực tế.
    2.  Nếu thấy một đoạn code nào khó hiểu, hãy tham khảo giải thích của các bài toán trước đó, vì để tiết kiệm dung lượng nên những nội dung đã giải thích sẽ không được nhắc lại.

Bắt đầu từ tìm kiếm nhị phân thông thường:

### Truy vấn phần tử nhỏ thứ k toàn cục

???+ note "Bài 1"
    Tìm số nhỏ thứ $k$ trong một dãy số.

??? note "Lời giải"
    Tất nhiên có thể sắp xếp trực tiếp. Còn nếu dùng phương pháp tìm kiếm nhị phân thì sao? Ta có thể dùng cấu trúc dữ liệu để ghi lại có bao nhiêu số trong mỗi khoảng giá trị, sau đó dùng tìm kiếm nhị phân để đoán giá trị và dùng cấu trúc dữ liệu để kiểm tra.

???+ note "Bài 2"
    Thực hiện nhiều truy vấn tìm số nhỏ thứ $k$ trong một dãy số.

??? note "Lời giải"
    Ta có thể tìm kiếm nhị phân một lần cho mỗi truy vấn; tuy nhiên, ta cũng có thể gộp tất cả các truy vấn lại để tìm kiếm nhị phân cùng nhau.
    
    Trước hết hãy xét bản chất của tìm kiếm nhị phân: giả sử cần đoán một số trong khoảng $[l,r]$, sau khi đoán sẽ biết là đoán quá lớn, quá nhỏ hay vừa đúng. Tất nhiên có thể duyệt từ $l$ đến $r$, nhưng phương pháp tối ưu hơn là tìm kiếm nhị phân: đoán đáp án là $m = \lfloor\frac{l + r}{2}\rfloor$, sau đó kiểm tra tính đúng đắn của $m$, rồi điều chỉnh cận. Làm như vậy độ phức tạp cho mỗi truy vấn là $O(\log n)$, nếu số lượng truy vấn là $q$, thì độ phức tạp thời gian là $O(q\log n)$.
    
    Quay lại bài toán, đối với tất cả các truy vấn hiện tại, ta có thể đoán đáp án của tất cả chúng đều là $mid$, sau đó lần lượt kiểm tra xem đáp án của từng truy vấn là nhỏ hơn hoặc bằng $mid$ hay lớn hơn $mid$, và chia các truy vấn thành hai phần (không lớn hơn / lớn hơn), rồi tiếp tục tìm kiếm nhị phân cho từng phần. Chú ý: nếu đáp án của một truy vấn lớn hơn $mid$, thì trước khi đẩy nó sang nửa bên phải cần cập nhật giá trị $k$ của nó, tức là nếu trong dãy số hiện tại có $t$ số nhỏ hơn hoặc bằng $mid$, thì sau khi phân chia, truy vấn thực chất đang tìm số nhỏ thứ $k - t$ ở khoảng bên phải. Nếu một phần có $l = r$, thì kết thúc tìm kiếm nhị phân cho phần này. Sử dụng kiến thức về Cây phân đoạn (Segment Tree), mỗi lần ta chia toàn bộ khoảng $[1,n]$ mà đáp án có thể rơi vào (giả sử đã rời rạc hóa) thành nhiều phần, quá trình phân chia như vậy thực hiện tổng cộng $O(\log n)$ lần, mỗi lần phân chia sẽ thao tác trên toàn bộ dãy thao tác một lần. Nếu độ phức tạp thời gian để thao tác trên toàn bộ dãy và hỗ trợ các truy vấn tương ứng là $O(T)$, thì độ phức tạp thời gian của tìm kiếm nhị phân song song là $O(T\log n)$.

??? note "Code tham khảo"
    ```cpp
    struct Query {
      int id, k;  // chỉ số của truy vấn này, giá trị k của truy vấn này
    };
    
    int ans[N], a[N];  // ans[i] biểu thị đáp án của truy vấn có chỉ số i, a là dãy số ban đầu
    int val[N], cnt[N];  // sau khi rời rạc hóa, lưu giá trị tương ứng và số lần xuất hiện (giả sử đã xử lý xong)
    
    // Trả về số lượng các số trong dãy ban đầu có giá trị nằm trong [l,r]
    int check(int l, int r) {
      int res = 0;
      for (int i = l; i <= r; i++) {
        res += cnt[i];
      }
      return res;
    }
    
    // Tìm kiếm nhị phân song song
    void solve(int l, int r, vector<Query> q) {
      int m = (l + r) / 2;
      if (l == r) {
        for (unsigned i = 0; i < q.size(); i++) ans[q[i].id] = val[l];
        return;
      }
      vector<Query> q1, q2;
      int t = check(l, m);
      for (unsigned i = 0; i < q.size(); i++) {
        if (q[i].k <= t)
          q1.push_back(q[i]);
        else
          q[i].k -= t, q2.push_back(q[i]);
      }
      solve(l, m, q1), solve(m + 1, r, q2);
      return;
    }
    ```

### Truy vấn phần tử nhỏ thứ k trên đoạn

???+ note "Bài 3"
    Thực hiện nhiều truy vấn tìm số nhỏ thứ $k$ trong một đoạn của dãy số.

??? note "Lời giải"
    Khi liên quan đến truy vấn trên một đoạn cho trước, việc tiếp tục tìm kiếm nhị phân theo cách trước đó sẽ làm độ phức tạp thời gian của hàm `check` bùng nổ. Ta vẫn xét mối quan hệ giữa truy vấn và điểm giữa $m$ của miền giá trị: nếu trong đoạn truy vấn có $t$ số nhỏ hơn hoặc bằng $m$, và ta đang hỏi số nhỏ thứ $k$ trong đoạn, thì khi $k \leq t$, đáp án phải nhỏ hơn hoặc bằng $m$; ngược lại, đáp án phải lớn hơn $m$ (chú ý vấn đề cận biên). Ở đây cần ghi nhận số lượng các số nhỏ hơn hoặc bằng một giá trị chỉ định trong một đoạn, tức là cập nhật điểm và tính tổng đoạn, có thể dùng Cây chỉ số nhị phân (Fenwick Tree / BIT) để xử lý nhanh. Để tăng hiệu quả, chỉ thống kê các số trong dãy có giá trị nằm trong miền giá trị $[l,r]$, tức là trước khi đệ quy tiếp, không chỉ chia các truy vấn mà còn chia các số đang xử lý thành hai nửa theo miền giá trị.

??? note "Code tham khảo (phần chính)"
    ```cpp
    struct Num {
      int p, x;
    };  // phần tử ở vị trí thứ p trong dãy số có giá trị là x
    
    struct Query {
      int l, r, k, id;
    };  // một truy vấn có chỉ số id, hỏi số nhỏ thứ k trong đoạn [l,r]
    
    int ans[N];
    void add(int p, int x);  // Fenwick Tree, cộng thêm x vào vị trí p
    int query(int p);        // Fenwick Tree, tính tổng trên đoạn [1,p]
    void clear();            // Fenwick Tree, làm rỗng
    
    void solve(int l, int r, vector<Num> a, vector<Query> q)
    // a chứa các số trong dãy đã cho có giá trị thuộc miền [l,r]
    {
      int m = (l + r) / 2;
      if (l == r) {
        for (unsigned i = 0; i < q.size(); i++) ans[q[i].id] = l;
        return;
      }
      vector<Num> a1, a2;
      vector<Query> q1, q2;
      for (unsigned i = 0; i < a.size(); i++)
        if (a[i].x <= m)
          a1.push_back(a[i]), add(a[i].p, 1);
        else
          a2.push_back(a[i]);
      for (unsigned i = 0; i < q.size(); i++) {
        int t = query(q[i].r) - query(q[i].l - 1);
        if (q[i].k <= t)
          q1.push_back(q[i]);
        else
          q[i].k -= t, q2.push_back(q[i]);
      }
      clear();
      solve(l, m, a1, q1), solve(m + 1, r, a2, q2);
      return;
    }
    ```

Dưới đây là cách viết theo phong cách thi đấu sử dụng tìm kiếm nhị phân song song cho bài [【Mẫu】Cây phân đoạn bền bỉ 2](https://www.luogu.com.cn/problem/P3834).

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/parallel-binsearch/parallel-binsearch_1.cpp"
    ```

### Truy vấn phần tử nhỏ thứ k trên đoạn có cập nhật

???+ note "Bài 4 ([Dynamic Rankings](https://www.luogu.com.cn/problem/P2617))"
    Cho một dãy số, cần hỗ trợ cập nhật điểm (sửa đổi một phần tử) và truy vấn số nhỏ thứ $k$ trên một đoạn.

??? note "Lời giải"
    Thao tác sửa đổi có thể hiểu trực tiếp là xóa một số khỏi dãy ban đầu rồi thêm một số mới vào. Để thuận tiện, ta gọi chung truy vấn và sửa đổi là «thao tác». Do các thao tác sau phụ thuộc vào các thao tác trước đó, không thể tách riêng việc thống kê và xử lý truy vấn như Bài 3, nên ta có thể lưu tất cả các thao tác vào một mảng, dùng cờ đánh dấu để phân biệt loại và lần lượt xử lý từng thao tác. Để dễ xử lý trên Cây chỉ số nhị phân (Fenwick Tree), thao tác sửa đổi có thể tách thành thao tác xóa và thao tác chèn.
    
    **Tối ưu**
    
    1.  Nhận thấy mỗi lần phân loại các thao tác chỉ làm thay đổi thứ tự của chúng, nên có thể thao tác trực tiếp trên mảng gốc. Cụ thể khi cài đặt, trong quá trình tìm kiếm nhị phân, ta thay thế hai mảng $q, a$ lưu các thao tác bằng một mảng toàn cục lớn; thông tin ghi nhận khi tìm kiếm nhị phân trở thành $L, R$, tức là các thao tác đang xử lý nằm trên đoạn nào của mảng toàn cục. Sử dụng các mảng tạm để ghi lại kết quả phân loại hiện tại, trước khi đệ quy tiếp thì ghi ngược thông tin từ mảng tạm về mảng gốc.
    2.  Việc làm rỗng hoàn toàn Cây chỉ số nhị phân mỗi lần sẽ khiến độ phức tạp thời gian bùng nổ; có thể ghi lại các vị trí vừa sửa đổi khi dùng Cây chỉ số nhị phân (điều này đã được thực hiện thông qua mảng tạm ở mục 1), sau khi kết thúc lượt xử lý hiện tại thì cộng $-1$ vào các vị trí cũ để xóa nhanh.
    3.  Thao tác khởi tạo dãy số ban đầu có thể đơn giản hóa thành các thao tác chèn.

??? note "Code tham khảo (phần chính)"
    ```cpp
    struct Opt {
      int x, y, k, type, id;
      // Đối với truy vấn, type = 1, x, y là hai đầu mút trái phải của đoạn, k là tìm số nhỏ thứ k
      // Đối với sửa đổi, type = 0, x là vị trí sửa đổi, y là giá trị sau khi sửa đổi,
      // k biểu thị thao tác hiện tại là chèn (1) hay xóa (-1), dùng khi cập nhật Fenwick Tree.
      // id lưu chỉ số ban đầu của mỗi thao tác, vì thứ tự thao tác sẽ bị xáo trộn khi tìm kiếm nhị phân
    };
    
    Opt q[N], q1[N], q2[N];
    // q là tất cả các thao tác,
    // Trong quá trình tìm kiếm nhị phân, các thao tác chia sang trái lưu vào q1, chia sang phải lưu vào q2.
    int ans[N];
    void add(int p, int x);
    int query(int p);  // Các hàm Fenwick Tree, ý nghĩa xem Bài 3
    
    void solve(int l, int r, int L, int R)
    // Miền giá trị hiện tại là [l,r], đoạn thao tác đang xử lý là [L,R]
    {
      if (l > r || L > R) return;
      int cnt1 = 0, cnt2 = 0, m = (l + r) / 2;
      // cnt1, cnt2 lần lượt là số thao tác chia sang trái và chia sang phải
      if (l == r) {
        for (int i = L; i <= R; i++)
          if (q[i].type == 1) ans[q[i].id] = l;
        return;
      }
      for (int i = L; i <= R; i++)
        if (q[i].type == 1) {  // Là truy vấn: tiến hành phân loại
          int t = query(q[i].y) - query(q[i].x - 1);
          if (q[i].k <= t)
            q1[++cnt1] = q[i];
          else
            q[i].k -= t, q2[++cnt2] = q[i];
        } else
          // Là sửa đổi: cập nhật Fenwick Tree & phân loại
          if (q[i].y <= m)
            add(q[i].x, q[i].k), q1[++cnt1] = q[i];
          else
            q2[++cnt2] = q[i];
      for (int i = 1; i <= cnt1; i++)
        if (q1[i].type == 0) add(q1[i].x, -q1[i].k);  // Làm rỗng Fenwick Tree
      for (int i = 1; i <= cnt1; i++) q[L + i - 1] = q1[i];
      for (int i = 1; i <= cnt2; i++)
        q[L + cnt1 + i - 1] = q2[i];  // Gộp các phần tử từ mảng tạm trở lại mảng gốc
      solve(l, m, L, L + cnt1 - 1), solve(m + 1, r, L + cnt1, R);
      return;
    }
    ```

### Tối ưu cho dãy tĩnh

???+ note "Bài 5 ([【Mẫu】Cây phân đoạn bền bỉ 2](https://www.luogu.com.cn/problem/P3834))"
    Cho một dãy số, truy vấn số nhỏ thứ $k$ trên một đoạn.

??? note "Lời giải"
    Độ phức tạp của cây lồng cây (Segment Tree trong Fenwick Tree) và tìm kiếm nhị phân song song khi giải bài toán tìm số nhỏ thứ $k$ trên đoạn có cập nhật đều là $O(n \log^2 n)$. Tuy nhiên, bài toán tìm số nhỏ thứ $k$ trên đoạn tĩnh có thể giải bằng Cây phân đoạn bền bỉ (Persistent Segment Tree) với độ phức tạp thời gian $O(n \log n)$, trong khi hầu hết các code tìm kiếm nhị phân song song giải bài toán này đều có độ phức tạp thời gian $O(n \log^2 n)$, đối mặt với nguy cơ TLE khi dữ liệu lớn (ở đây mặc định miền giá trị cùng bậc với độ dài dãy số; trường hợp miền giá trị không cùng bậc có thể chuyển về cùng bậc thông qua rời rạc hóa).
    
    **Tối ưu**
    
    1.  Ở mỗi vòng phân chia, nếu trong dãy hiện tại có $t$ số nhỏ hơn hoặc bằng $mid$, thì sau khi phân chia, truy vấn thực chất đang hỏi số nhỏ thứ $k - t$ ở khoảng bên phải, do đó các truy vấn được chia sang khoảng bên phải đã bị sửa đổi. Nếu miền giá trị ban đầu của đáp án là $[L,R]$, và miền giá trị của đáp án ở một lần phân chia là $[l,r]$, thì đối với các truy vấn tham gia lần phân chia này, ảnh hưởng của mọi giá trị trong $[L,l)$ đối với chúng đã được loại bỏ từ trước đó.
    2.  Do cần làm cho mỗi vòng phân chia chỉ liên quan đến miền giá trị đáp án hiện tại $[l,r]$, Cây chỉ số nhị phân cần phải được nạp lại và làm rỗng nhiều lần.
    
    Vậy nếu việc phân chia không chỉ liên quan đến miền giá trị đáp án hiện tại thì sao?
    
    Từ đó ta có thể thu được một phương pháp tối ưu liên quan đến toàn bộ dãy số: duy trì một con trỏ $pos$ theo dõi giá trị $mid$ (tâm chia để trị) của mỗi vòng phân chia, đặt giá trị tại các chỉ số tương ứng với mọi phần tử $\leq pos$ trong Cây chỉ số nhị phân thành $1$, các vị trí còn lại trong Cây chỉ số nhị phân là $0$. Trước mỗi lần phân chia, di chuyển $pos$ và cập nhật Cây chỉ số nhị phân. Số lần di chuyển của con trỏ $pos$ cùng bậc với $n \log n$. Khi phân chia, với mỗi truy vấn ta tra cứu giá trị của đoạn tương ứng trong Cây chỉ số nhị phân, nếu thỏa mãn thì chia sang khoảng bên trái, ngược lại chia sang khoảng bên phải, **không cần sửa đổi truy vấn**.
    
    Vì cần theo dõi tâm chia để trị, ta phải để $pos$ cập nhật chính xác Cây chỉ số nhị phân. Trước khi tìm kiếm nhị phân song song, sắp xếp dãy số theo giá trị phần tử và ghi lại chỉ số tương ứng của phần tử đó; khi con trỏ di chuyển, thực hiện cập nhật tương ứng trên Cây chỉ số nhị phân tại các chỉ số này. Đối với phần lớn các bài toán **có thể giải bằng tìm kiếm nhị phân song song và không có thao tác sửa đổi**, đều có thể áp dụng tối ưu này để giảm đáng kể số lần sử dụng cấu trúc dữ liệu.
    
    Do giảm bớt rất nhiều thao tác nạp và làm rỗng Cây chỉ số nhị phân, việc áp dụng tối ưu này thường cải thiện rõ rệt hiệu suất của tìm kiếm nhị phân song song (ngay cả khi chỉ là tối ưu hằng số); trên bài toán tìm giá trị nhỏ thứ $k$ trên đoạn tĩnh, hiệu suất không hề thua kém Cây phân đoạn bền bỉ vốn có độ phức tạp thời gian tốt hơn. Chú ý rằng bài toán tìm giá trị nhỏ thứ $k$ trên đoạn tĩnh cũng tồn tại cách cài đặt tìm kiếm nhị phân song song với độ phức tạp thời gian $O(n \log n)$.

??? note "Code tham khảo (phần chính)"
    ```cpp
    struct Query {
      int i, l, r, k;
    };  // Truy vấn thứ i hỏi giá trị nhỏ thứ k trên đoạn [l,r]
    
    Query s[200005], t1[200005], t2[200005];
    int n, m, cnt, pos, p[200005], ans[200005];
    pair<int, int> a[200005];
    
    void add(int x, int y);  // Fenwick Tree: cộng y vào vị trí x
    int sum(int x);          // Fenwick Tree: tổng tiền tố trên đoạn [1,x]
    
    // Các truy vấn đang xử lý là [l,r], miền giá trị đáp án là [ql,qr]
    void overall_binary(int l, int r, int ql, int qr) {
      if (l > r) return;
      if (ql == qr) {
        for (int i = l; i <= r; i++) ans[s[i].i] = ql;
        return;
      }
      int cnt1 = 0, cnt2 = 0, mid = (ql + qr) >> 1;
      // Theo dõi tâm chia để trị, coi như các giá trị trong [1,pos] đã được nạp vào Fenwick Tree
      while (pos <= n - 1 && a[pos + 1].first <= mid)
        add(a[pos + 1].second, 1), ++pos;
      while (pos >= 1 && a[pos].first > mid) add(a[pos].second, -1), --pos;
    
      for (int i = l; i <= r; i++) {
        int now = sum(s[i].r) - sum(s[i].l - 1);
        if (s[i].k <= now)
          t1[++cnt1] = s[i];
        else
          t2[++cnt2] = s[i];  // Chú ý: không được sửa đổi thông tin truy vấn
      }
      for (int i = 1; i <= cnt1; i++) s[l + i - 1] = t1[i];
      for (int i = 1; i <= cnt2; i++) s[l + cnt1 + i - 1] = t2[i];
    
      overall_binary(l, l + cnt1 - 1, ql, mid);
      overall_binary(l + cnt1, r, mid + 1, qr);
    }
    
    int main() {
      scanf("%d%d", &n, &m);
      for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i].first);
        a[i].second = i;
        p[++cnt] = a[i].first;
      }
      sort(a + 1, a + n + 1);  // Sắp xếp dãy để rời rạc hóa
      sort(p + 1, p + n + 1);
      cnt = unique(p + 1, p + n + 1) - p - 1;
      for (int i = 1; i <= n; i++)
        a[i].first = lower_bound(p + 1, p + cnt + 1, a[i].first) - p;
      // Lược bỏ phần đọc truy vấn
      overall_binary(1, m, 1, cnt);
      for (int i = 1; i <= n; i++) printf("%d\n", p[ans[i]]);
      return 0;
    }
    ```

### Phần tử đứng trước và đứng sau trên đoạn

???+ note "Bài 6"
    Thực hiện nhiều truy vấn tìm phần tử đứng trước (số lớn nhất nhỏ hơn hẳn $k$) hoặc phần tử đứng sau (số nhỏ nhất lớn hơn hẳn $k$) của $k$ trong một đoạn của dãy số, đảm bảo luôn tồn tại số như vậy.

??? note "Lời giải"
    Lấy phần tử đứng trước làm ví dụ, phương pháp thường dùng cấu trúc dữ liệu để giải quyết bài toán này là trước tiên truy vấn xem trong đoạn có bao nhiêu số nhỏ hơn hẳn $k$ (giả sử số lượng là $x$), sau đó truy vấn số nhỏ thứ $x$ trong đoạn. Với phần tử đứng sau thì truy vấn xem trong đoạn có bao nhiêu số không lớn hơn $k$ (số lượng là $x$), rồi truy vấn số nhỏ thứ $x+1$ trong đoạn.
    
    Xét việc dùng tìm kiếm nhị phân song song để giải quyết bài toán này: tìm kiếm nhị phân song song là một thuật toán ngoại tuyến (offline) giải hiệu quả bài toán tìm phần tử nhỏ thứ $k$ trên đoạn, còn [Chia để trị CDQ](./cdq-divide.md) có thể giải hiệu quả bài toán tìm thứ hạng trong đoạn theo cách ngoại tuyến. Chạy một lần chia để trị CDQ trước để tìm thứ hạng, sau đó có thể dùng tìm kiếm nhị phân song song để thu được phần tử đứng trước và phần tử đứng sau trong đoạn.
    
    Bài toán này cũng có thể giải ngoại tuyến trong một lần bằng chia để trị CDQ lồng Cây phân đoạn (Segment Tree), nhưng hiệu suất kém hơn nhiều so với việc chạy hai lần gồm chia để trị CDQ + tìm kiếm nhị phân song song.

### Xây dựng dãy đơn điệu

???+ note "Bài 7 ([Sequence](https://www.luogu.com.cn/problem/P4597))"
    Cho một dãy số, mỗi thao tác có thể cộng $+1$ hoặc trừ $1$ vào một số nào đó. Yêu cầu biến đổi dãy số thành dãy đơn điệu không giảm, đồng thời dãy số sau khi sửa đổi chỉ được xuất hiện các số đã có trước khi sửa đổi, in ra số thao tác tối thiểu.

??? note "Lời giải"
    Dạng bài này cũng có thể giải bằng Quy hoạch động (DP) hoặc tham lam hoàn tác (regret greedy).
    
    Với điều kiện tối thiểu hóa số thao tác, luôn tồn tại một phương án sao cho mọi số trong dãy cuối cùng đều là những số đã tồn tại trong dãy trước khi sửa đổi; kết luận này có thể chứng minh bằng quy nạp toán học. Do đề bài không yêu cầu thông tin về dãy cuối cùng, bài toán quy về việc tìm số thao tác tối thiểu.
    
    Vì yêu cầu dãy cuối cùng đơn điệu không giảm, ta có thể sử dụng tìm kiếm nhị phân song song. Mỗi vòng tìm kiếm nhị phân song song xác định miền giá trị cho đoạn $[l,r]$ của dãy cuối cùng, lúc này miền giá trị của đáp án là $[ql,qr]$. Đặt $mid=\lfloor\frac{ql + qr}{2}\rfloor$, khi bắt đầu mỗi vòng tìm kiếm nhị phân, mặc định phân chia tất cả các số vào $[mid+1,qr]$ (số lượng phần tử chia vào $[ql,mid]$ được đặt là $0$), chi phí ban đầu được đặt là số thao tác để đưa toàn bộ đoạn $[l,r]$ về giá trị $mid+1$. Lần lượt duyệt qua các số $i$ trong đoạn $[l,r]$ và tính tổng số thao tác để đưa đoạn $[l,i]$ về $mid$ và đoạn $[i+1,r]$ về $mid+1$; nếu tốt hơn số thao tác trước đó thì cập nhật số thao tác tối thiểu và số lượng phần tử sẽ chia vào $[ql,mid]$.
    
    Quá trình phân chia đã đảm bảo tính đơn điệu của dãy cuối cùng không bị phá vỡ, đồng thời vì mỗi lần đều lấy số thao tác nhỏ nhất, nên các số được chia vào khoảng bên trái cuối cùng chọn $mid$ chắc chắn tối ưu hơn chọn $mid+1$; do đó dãy thu được từ tìm kiếm nhị phân song song chắc chắn là dãy đơn điệu không giảm và có số thao tác tối thiểu. Chỉ cần tính số thao tác và in ra kết quả.

??? note "Code tham khảo (phần chính)"
    ```cpp
    int a[500005], ans[500005];  // a: dãy ban đầu, ans: dãy được xây dựng
    
    void overall_binary(int l, int r, int ql, int qr) {
      if (l > r) return;
      if (ql == qr) {
        for (int i = l; i <= r; i++) ans[i] = ql;
        return;
      }
      int cnt = 0,
          mid = ql + ((qr - ql) >> 1);  // Mặc định ban đầu điền mid+1, chia hết sang khoảng bên phải
      long long res = 0ll, sum = 0ll;
      for (int i = l; i <= r; i++) sum += abs(a[i] - (mid + 1));
      res = sum;
      for (int i = l; i <= r;
           i++) {  // Thử đổi [l,i] từ mid+1 thành mid và chia sang khoảng bên trái
        sum -= abs(a[i] - (mid + 1));
        sum += abs(a[i] - mid);
        if (sum < res) cnt = i - l + 1, res = sum;  // Phát hiện [l,i] lấy mid tối ưu hơn, cập nhật
      }
      overall_binary(l, l + cnt - 1, ql, mid);
      overall_binary(l + cnt, r, mid + 1, qr);
    }
    ```

### Bài tập tham khảo

-   [「Đội tuyển Quốc gia」Phép nhân ma trận (矩阵乘法)](https://www.luogu.com.cn/problem/P1527)
-   [「POI2011 R3 Day2」Mưa sao băng (Meteors)](https://loj.ac/p/2169)
-   [Cây cân bằng nhị bức (二逼平衡树)](https://loj.ac/p/106)
-   [\[BalticOI 2004\] Sequence Dãy số](https://www.luogu.com.cn/problem/P4331)

## Tài liệu tham khảo và chú thích

-   Hứa Hạo Nhiên (许昊然). Bàn sơ lược về một vài lời giải phi cổ điển cho các bài toán cấu trúc dữ liệu (浅谈数据结构题的几个非经典解法). [Tuyển tập bài viết thành viên dự tuyển đội tuyển quốc gia Olympic Tin học Trung Quốc năm 2013](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2013%E8%AE%BA%E6%96%87%E9%9B%86.pdf).

[^ref1]: Hứa Hạo Nhiên (许昊然). Bàn sơ lược về một vài lời giải phi cổ điển cho các bài toán cấu trúc dữ liệu (浅谈数据结构题的几个非经典解法). [Tuyển tập bài viết thành viên dự tuyển đội tuyển quốc gia Olympic Tin học Trung Quốc năm 2013](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2013%E8%AE%BA%E6%96%87%E9%9B%86.pdf).