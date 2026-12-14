author: StudyingFather, Backl1ght, countercurrent-time, Ir1d, greyqz, MicDZ, ouuan

## Dạng bài

Giả sử $n=m$, khi đó đối với bài toán truy vấn đoạn trên dãy, nếu từ đáp án của $[l,r]$ có thể mở rộng trong $O(1)$ sang đáp án của $[l-1,r],[l+1,r],[l,r+1],[l,r-1]$ (tức các đoạn kề với $[l,r]$), thì có thể tính được đáp án của tất cả các truy vấn trong độ phức tạp $O(n\sqrt{n})$.

## Giải thích

Lưu ngoại tuyến (offline) rồi sắp xếp, xử lý lần lượt từng truy vấn, chuyển trực tiếp (vét cạn) từ đáp án của đoạn trước sang đáp án của đoạn tiếp theo (chỉ cần dịch chuyển từng bước một).

## Phương pháp sắp xếp

Đối với đoạn $[l,r]$, sắp xếp tăng dần với khóa chính là chỉ số khối chứa $l$, và khóa phụ là $r$.

## Cài đặt

```cpp
void move(int pos, int sign) {
  // update nowAns
}

void solve() {
  BLOCK_SIZE = int(ceil(pow(n, 0.5)));
  sort(queries, queries + m);
  for (int i = 0; i < m; ++i) {
    const query &q = queries[i];
    while (l > q.l) move(--l, 1);
    while (r < q.r) move(++r, 1);
    while (l < q.l) move(l++, -1);
    while (r > q.r) move(r--, -1);
    ans[q.id] = nowAns;
  }
}
```

## Phân tích độ phức tạp

Các trường hợp dưới đây được xét với giả thiết $n$ và $m$ cùng bậc.

Đầu tiên là bước chia khối và sắp xếp, bước này có độ phức tạp thời gian là $O(\sqrt{n}\cdot\sqrt{n}\log\sqrt{n}+n\log n)=O(n\log n)$.

Tiếp theo là phần tinh túy của Mo's Algorithm, dưới đây chúng ta sẽ dùng phương pháp toán cấp hai dễ hiểu để chứng minh độ phức tạp thời gian của nó là $O(n\sqrt{n})$.

???+ note "Chứng minh"
    Chứng minh: Gọi giá trị lớn nhất của $L$ trong mỗi khối là $\max_1,\max_2,\max_3, \cdots , \max_{\lceil\sqrt{n}\rceil}$.
    
    Từ lần sắp xếp đầu tiên, ta biết $\max_1 \le \max_2 \le \cdots \le \max_{\lceil\sqrt{n}\rceil}$.
    
    Hiển nhiên, độ phức tạp thời gian để tính trực tiếp truy vấn đầu tiên cho mỗi khối là $O(n)$.
    
    Xét trường hợp tệ nhất, trong mỗi khối, giá trị lớn nhất của $R$ đều là $n$, và mỗi thao tác thay đổi đều phải dịch chuyển $L$ từ $\max_{i - 1}$ đến $\max_i$ hoặc từ $\max_i$ về $\max_{i - 1}$.
    
    Xét $R$: Vì $R$ đã được sắp xếp trong cùng một khối, nên độ phức tạp thời gian để dịch chuyển hết $R$ trong cùng một khối là $O(n)$. Đối với tất cả các khối sẽ là $O(n\sqrt{n})$.
    
    Trọng tâm phân tích $L$: Vì mỗi lần thay đổi có độ phức tạp thời gian là $O(\max_i-\max_{i-1})$, nên trong cùng một khối độ phức tạp thời gian là $O(\sqrt{n}\cdot(\max_i-\max_{i-1}))$.
    
    Cộng độ phức tạp thời gian của $L$ qua tất cả các khối lại, ta thu được:
    
    Tổng độ phức tạp thời gian đối với $L$ là
    
    $$
    \begin{aligned}
    & O(\sqrt{n}(\max{}_1-1)+\sqrt{n}(\max{}_2-\max{}_1)+\sqrt{n}(\max{}_3-\max{}_2)+\cdots+\sqrt{n}(\max{}_{\lceil\sqrt{n}\rceil}-\max{}_{\lceil\sqrt{n}\rceil-1})) \\
    = \phantom{} & O(\sqrt{n}\cdot(\max{}_1-1+\max{}_2-\max{}_1+\max{}_3-\max{}_2+\cdots+\max{}_{\lceil\sqrt{n}\rceil-1}-\max{}_{\lceil\sqrt{n}\rceil-2}+\max{}_{\lceil\sqrt{n}\rceil}-\max{}_{\lceil\sqrt{n}\rceil-1})) \\
    = \phantom{} & O(\sqrt{n}\cdot(\max{}_{\lceil\sqrt{n}\rceil}-1))\\
    \end{aligned}
    $$
    
    (Tổng sai phân / rút gọn nối tiếp)
    
    Theo đề bài, $\max_{\lceil\sqrt{n}\rceil}$ lớn nhất là $n$, nên tổng độ phức tạp thời gian của $L$ trong trường hợp tệ nhất là $O(n\sqrt{n})$.

Tổng hợp lại, độ phức tạp thời gian của Mo's Algorithm là $O(n\sqrt{n})$.

Tuy nhiên đối với các giá trị khác của $m$, ví dụ $m<n$, cách chia khối cần thay đổi để trở nên tối ưu hơn.

Chia khối như thế nào?

Ta đặt độ dài khối là $S$, khi đó với bất kỳ số lượng truy vấn nào nằm trong cùng một khối, quãng đường dịch chuyển của $R$ tối đa là $n$, có tổng cộng $\displaystyle \frac{n}{S}$ khối, nên tổng số lần dịch chuyển là $\displaystyle \frac{n^2}{S}$. Việc dịch chuyển $L$ có thể vượt qua biên khối (và trong khối), nên còn phải cộng thêm độ phức tạp $mS$, tổng độ phức tạp là $\displaystyle O\left(\frac{n^2}{S}+mS\right)$. Ta muốn giá trị này nhỏ nhất có thể, tức là làm cho hai số hạng này gần bằng nhau nhất, nhận thấy chọn $S$ bằng $\displaystyle \frac{n}{\sqrt{m}}$ là tối ưu, khi đó độ phức tạp là $\displaystyle O\left(\frac{n^2}{\displaystyle \frac{n}{\sqrt{m}}}+m\left(\frac{n}{\sqrt{m}}\right)\right)=O(n\sqrt{m})$.

Thực tế, nếu thiết lập độ dài khối không chính xác, độ phức tạp thời gian của Mo's Algorithm sẽ bị ảnh hưởng rất lớn. Ví dụ, nếu $m$ cùng bậc với $\sqrt n$, và độ dài khối bị đặt nhầm thành $\sqrt n$, thì có thể dễ dàng tạo ra một bộ test khiến độ phức tạp thời gian của nó là $O(n \sqrt n)$ thay vì $O(n^{5/4})$ như đúng lý thuyết.

Mo's Algorithm trông có vẻ rất "trâu" (vét cạn), phần lớn là vì phương pháp chia khối và sắp xếp của Mo's Algorithm trông khá thô sơ. Ta sẽ nghĩ đến việc sắp xếp tất cả các đoạn bằng một phương pháp tinh tế hơn. Một cách là xem mỗi đoạn $[l, r]$ như một điểm $(l, r)$ trên mặt phẳng, rồi dựng cây khung nhỏ nhất (MST) theo khoảng cách Manhattan cho tất cả các điểm, mỗi lần chuyển đáp án giữa các truy vấn dọc theo các cạnh của cây khung nhỏ nhất Manhattan đó. Cách này trông có vẻ có thể cải thiện độ phức tạp thời gian của Mo's Algorithm, nhưng thực chất cận trên độ phức tạp thời gian của phương pháp chia khối sắp xếp truy vấn đã là tối ưu rồi.

Giả sử $n, m$ cùng bậc và $n$ là số chính phương. Ta xét các đoạn có dạng $[a \sqrt n, b \sqrt n](1 \le a, b \le \sqrt n)$, có tổng cộng $n$ đoạn như vậy. Nếu xem tất cả các đoạn là các điểm trên mặt phẳng, thì khoảng cách Manhattan giữa hai điểm chính là chi phí chuyển đổi giữa hai đoạn, hơn nữa khoảng cách Manhattan nhỏ nhất giữa hai đoạn bất kỳ là $\sqrt n$, nên độ phức tạp thời gian tối thiểu để xử lý tất cả các truy vấn là $O(n \sqrt n)$. Cách xây dựng bộ test cho các trường hợp khác cũng tương tự.

Mo's Algorithm còn có một đặc điểm nữa: khi $n$ không đổi, $m$ càng lớn thì chi phí chuyển đổi trung bình cho mỗi truy vấn càng nhỏ. Một số thuật toán ngoại tuyến (offline) khác cũng có đặc điểm tương tự (như thuật toán Tarjan tìm LCA), nhưng chi phí chuyển đổi trung bình của Mo's Algorithm thay đổi theo $m$ là rõ rệt nhất.

## Bài tập ví dụ & Mã nguồn

???+ note "Bài tập ví dụ [「Đội tuyển Quốc gia」Tất của Tiểu Z (小 Z 的袜子)](https://www.luogu.com.cn/problem/P1494)"
    Tóm tắt đề bài:
    
    Cho một dãy $\{c_i\}$ độ dài $n$. Hiện có $m$ truy vấn, mỗi lần cho hai số $l,r$, chọn ngẫu nhiên hai số ở hai vị trí khác nhau trong đoạn từ $l$ đến $r$, tính xác suất để hai số đó bằng nhau.

### Quá trình

Ý tưởng: Bài tập mẫu của Mo's Algorithm.

Với đoạn $[l,r]$, sắp xếp tăng dần với khóa chính là chỉ số khối chứa $l$, khóa phụ là $r$.

Sau đó bắt đầu tính đáp án từ truy vấn đầu tiên của dãy, truy vấn đầu tiên được tính trực tiếp bằng vét cạn với độ phức tạp $O(n)$, các truy vấn sau tính đáp án dựa trên truy vấn trước đó.

Cách làm cụ thể:

Với đoạn $[i,i]$, do đoạn chỉ có một phần tử nên ta dễ dàng biết ngay đáp án. Sau đó từng bước tiến từ đoạn hiện tại (đã biết đáp án) sang đoạn tiếp theo.

Ta đặt $col[i]$ biểu thị số lần xuất hiện hiện tại của màu $i$, $ans$ biểu thị hiện tại có bao nhiêu cách ghép cặp hợp lệ (có bao nhiêu cách chọn được một đôi tất cùng màu). Sau đó mỗi lần dịch chuyển sẽ cập nhật đáp án: giả sử màu hiện tại là $k$, nếu là mở rộng đoạn thì $ans$ cộng thêm $\dbinom{col[k]+1}{2}-\dbinom{col[k]}{2}$; nếu là thu hẹp thì $ans$ trừ đi $\dbinom{col[k]}{2}-\dbinom{col[k]-1}{2}$. Đáp án của truy vấn này chính là $\displaystyle \frac{ans}{\dbinom{r-l+1}{2}}$.

Ở đây có một tối ưu: $\displaystyle \dbinom{a}{2}=\frac{a (a-1)}{2}$.

Do đó $\displaystyle \dbinom{a+1}{2}-\dbinom{a}{2}=\frac{(a+1) a}{2}-\frac{a (a-1)}{2}=\frac{a}{2}\cdot (a+1-a+1)=\frac{a}{2}\cdot 2=a$.

Vì vậy $\dbinom{col[k]+1}{2}-\dbinom{col[k]}{2}=col[k]$.

Tổng độ phức tạp thuật toán: $O(n\sqrt{n} )$

Trong đoạn mã dưới đây `deno` biểu thị mẫu số của đáp án (denominator), `nume` biểu thị tử số (numerator), `sqn` biểu thị kích thước khối: $\sqrt{n}$, `arr` là mảng đầu vào, `node` là struct lưu truy vấn, `tab` là dãy truy vấn (sau khi sắp xếp), `col` giống như mô tả ở trên.

**Chú ý: Do có `++l` và `--r`, thứ tự của 4 vòng lặp while dịch chuyển đoạn trong đoạn mã dưới đây rất quan trọng, không được tùy ý thay đổi vị trí tương đối giữa chúng.**

??? note "Thảo luận về vị trí của bốn vòng lặp"
    Quá trình dịch chuyển đoạn của Mo's Algorithm tương đương với việc thêm các phần tử trong $[1,r]$ và xóa các phần tử trong $[1,l-1]$. Do đó,
    
    -   Đối với trường hợp $l\le r$, các phần tử trong $[1,l-1]$ tương đương với bị thêm một lần rồi lại bị xóa một lần, các phần tử trong $[l,r]$ được thêm một lần, các phần tử trong $[r+1,+\infty)$ chưa được thêm vào. Đoạn này là đoạn hợp lệ.
    -   Đối với trường hợp $l=r+1$, các phần tử trong $[1,r]$ tương đương với bị thêm một lần rồi lại bị xóa một lần, các phần tử trong $[r+1,+\infty)$ chưa được thêm vào. Lúc này đoạn này biểu thị đoạn rỗng.
    -   Đối với trường hợp $l>r+1$, khi đó các phần tử trong $[r+1,l-1]$ (đoạn này khác rỗng) bị xóa một lần nhưng chưa từng được thêm vào, do đó số lần được thêm của phần tử này là số âm.
    
    Vì vậy, nếu tại một thời điểm nào đó xuất hiện trường hợp $l>r+1$, sẽ tồn tại phần tử có số lần thêm là số âm. Điều này sẽ gây ra vấn đề trong một số bài toán, ví dụ nếu ta dùng một `set` để duy trì tất cả các số trong đoạn, sẽ gặp phải lỗi «cần xóa phần tử không tồn tại trong `set`».
    
    Bốn vòng lặp while trong mã nguồn có tổng cộng $4!=24$ hoán vị. Không mất tính tổng quát, giả sử vòng lặp đầu tiên dùng để thao tác đầu mút trái, ta có $12$ hoán vị dưới đây ($12$ hoán vị còn lại là đối xứng). Bảng dưới đây liệt kê tính đúng đắn của 12 cách viết này, đồng thời đưa ra phản ví dụ cho các cách viết sai.
    
    | Thứ tự vòng lặp   | Tính đúng đắn | Phản ví dụ hoặc ghi chú      |
    | ----------------- | ------------- | ---------------------------- |
    | `l--,l++,r--,r++` | Sai           | $l<r<l'<r'$                  |
    | `l--,l++,r++,r--` | Sai           | $l<r<l'<r'$                  |
    | `l--,r--,l++,r++` | Sai           | $l<r<l'<r'$                  |
    | `l--,r--,r++,l++` | Đúng          | Chứng minh khá phức tạp      |
    | `l--,r++,l++,r--` | Đúng          |                              |
    | `l--,r++,r--,l++` | Đúng          |                              |
    | `l++,l--,r--,r++` | Sai           | $l<r<l'<r'$                  |
    | `l++,l--,r++,r--` | Sai           | $l<r<l'<r'$                  |
    | `l++,r++,l--,r--` | Sai           | $l<r<l'<r'$                  |
    | `l++,r++,r--,l--` | Sai           | $l<r<l'<r'$                  |
    | `l++,r--,l--,r++` | Sai           | $l<r<l'<r'$                  |
    | `l++,r--,r++,l--` | Sai           | $l<r<l'<r'$                  |
    
    Trong toàn bộ 24 hoán vị chỉ có 6 cách là đúng, trong đó có 2 cách chứng minh khá phức tạp, ở đây chỉ đưa ra chứng minh cho 4 cách.
    
    Đặc điểm chung của 4 cách viết đúng này là: hai bước đầu tiên mở rộng đoạn trước (`l--` hoặc `r++`), hai bước sau mới thu hẹp đoạn (`l++` hoặc `r--`). Viết như vậy, hai bước đầu là mở rộng đoạn nên có thể duy trì $l\le r+1$; sau khi thực hiện xong hai bước đầu, chắc chắn $l\le l'\le r'\le r$ luôn thỏa mãn, tiếp tục thực hiện hai bước sau chỉ thu hẹp đoạn về $[l',r']$, vẫn luôn có $l\le r+1$, do đó cách viết này là đúng.

### Cài đặt

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/misc/code/mo-algo/mo-algo_1.cpp"
    ```

## Tối ưu hóa Mo's Algorithm thông thường

### Quá trình

Ta hãy xem bộ dữ liệu dưới đây:

```text
// Giả sử kích thước khối là 2
1 1
2 100
3 1
4 100
```

Mô phỏng bằng tay một chút có thể thấy, số lần dịch chuyển con trỏ r vào khoảng 300 lần. Sau khi xử lý xong khối thứ nhất, $l = 2, r = 100$, lúc này chỉ cần dịch chuyển con trỏ l hai lần là có thể thu được đáp án của truy vấn thứ tư, nhưng ta lại dịch chuyển con trỏ r về 1 để lấy đáp án truy vấn thứ ba, rồi lại dịch chuyển đến 100 để lấy đáp án truy vấn thứ tư, như vậy tốn thêm hơn chín mươi lần dịch chuyển con trỏ. Ta tối ưu chỗ này như thế nào? Ở đây ta sẽ dùng đến sắp xếp chẵn lẻ.

Sắp xếp chẵn lẻ là gì? Sắp xếp chẵn lẻ tức là đối với các truy vấn thuộc khối lẻ, r được sắp xếp tăng dần; đối với các truy vấn thuộc khối chẵn, r được sắp xếp giảm dần. Như vậy con trỏ r của chúng ta sau khi xử lý xong bài toán của khối lẻ này, sẽ xử lý các truy vấn của khối chẵn trên đường quay về, rồi lại tiến về phía n để xử lý truy vấn của khối lẻ tiếp theo, tối ưu được số lần dịch chuyển của con trỏ r. Trong trường hợp thông thường, tối ưu hóa này có thể giúp chương trình nhanh hơn khoảng 30%.

### Cài đặt

Mã nguồn sắp xếp:

=== "Viết gọn"
    ```cpp
    // clang-format off
    // Ở đây có một chi tiết nhỏ sẽ nói ở dưới
    int unit; // Kích thước khối
    struct node {
      int l, r, id;
      bool operator < (const node &x) const {
        return l / unit == x.l / unit ? (r == x.r ? 0 : ((l / unit) & 1) ^ (r < x.r)) : l < x.l;
      }
    };
    ```

=== "Viết thông thường"
    ```cpp
    struct node {
      int l, r, id;
    
      bool operator<(const node &x) const {
        if (l / unit != x.l / unit) return l < x.l;
        // Chú ý hai dòng dưới không được viết nhỏ hơn (lớn hơn) hoặc bằng, nếu không sẽ bị lỗi (xem chi tiết nhỏ ở bên dưới)
        if ((l / unit) & 1) return r < x.r;
        return r > x.r;
      }
    };
    ```

???+ warning "Chi tiết nhỏ"
    Nếu sử dụng `sort` để so sánh hai struct, không được xuất hiện trường hợp $a < b$ và $b < a$ đồng thời đúng, nếu không sẽ bị lỗi thực thi (Runtime Error), xem chi tiết tại [Các lỗi thường gặp](../contest/common-mistakes.md#lỗi-dẫn-đến-re-lỗi-thực-thi).

Đối với phiên bản viết gọn, nếu không có trường hợp đặc biệt `r == x.r`, khi l thuộc cùng một khối lẻ và r bằng nhau, sẽ xảy ra vấn đề trong chi tiết nhỏ ở trên (hãy tự mô phỏng bằng tay); đối với phiên bản viết thông thường, nếu viết thành nhỏ hơn (lớn hơn) hoặc bằng, thì cũng sẽ xảy ra vấn đề tương tự.

## Tài liệu tham khảo

-   [Ghi chú học tập Mo's Algorithm | Sengxian's Blog](https://blog.sengxian.com/algorithms/mo-s-algorithm)
