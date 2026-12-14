Trang này sẽ giới thiệu ngắn gọn về tìm kiếm nhị phân, chặt nhị phân kết quả, cũng như phương pháp tìm kiếm tam phân được phát triển từ phương pháp nhị phân.

## Tìm kiếm nhị phân

Tìm kiếm nhị phân (binary search), còn gọi là tìm kiếm chia đôi (half-interval search) hay tìm kiếm logarit (logarithmic search), là thuật toán tìm kiếm một phần tử trong một dãy đã được sắp xếp.

### Quá trình

Lấy ví dụ tìm kiếm một số trong mảng tăng dần.

Mỗi lần, thuật toán truy cập vào phần tử ở giữa của đoạn mảng hiện tại. Nếu phần tử ở giữa đúng bằng giá trị cần tìm thì kết thúc quá trình tìm kiếm; nếu phần tử ở giữa nhỏ hơn giá trị cần tìm, thì các phần tử bên trái đều không lớn hơn phần tử ở giữa nên không thể chứa phần tử cần tìm, chỉ cần tìm ở bên phải; tương tự nếu phần tử ở giữa lớn hơn giá trị cần tìm, chỉ cần tìm ở bên trái.

Cụ thể, giả sử mảng $a$ đánh chỉ số từ $1$, có độ dài $n$, cần tìm vị trí của số $x$. Gọi $l,r$ biểu thị rằng hiện tại chỉ xét các số có chỉ số $i$ trong mảng thỏa mãn $l\le i\le r$. Ban đầu, gán $l\gets1$, $r\gets n$. Mỗi lần truy cập phần tử ở giữa $a_{\textit{mid}}$, trong đó $\textit{mid}=\left\lfloor\dfrac{l+r}{2}\right\rfloor$, sau đó xét các trường hợp:

-   Nếu $a_{\textit{mid}}<x$, do mảng tăng dần nên các số có chỉ số nhỏ hơn hoặc bằng $\textit{mid}$ chắc chắn đều nhỏ hơn $x$, vì vậy chắc chắn không cần tìm ở các số này mà chỉ cần tìm các số có chỉ số lớn hơn $\textit{mid}$, tức là gán $l\gets \textit{mid}+1$, giữ nguyên $r$.
-   Nếu $a_{\textit{mid}}>x$, do mảng tăng dần nên các số có chỉ số lớn hơn hoặc bằng $\textit{mid}$ chắc chắn đều lớn hơn $x$, vì vậy chắc chắn không cần tìm ở các số này mà chỉ cần tìm các số có chỉ số nhỏ hơn $\textit{mid}$, tức là giữ nguyên $l$, gán $r\gets \textit{mid}-1$.
-   Nếu $a_{\textit{mid}}=x$, ta đã tìm thấy vị trí của số $x$, thuật toán kết thúc.

Nếu cho đến khi phạm vi xét trở nên rỗng, tức $l>r$, mà vẫn không tìm thấy vị trí của số $x$, điều đó có nghĩa là $x$ không nằm trong mảng $a$.

### Tính chất

#### Độ phức tạp thời gian

Độ phức tạp thời gian tốt nhất của tìm kiếm nhị phân là $O(1)$.

Độ phức tạp thời gian trung bình và tệ nhất của tìm kiếm nhị phân đều là $O(\log n)$. Vì thuật toán mỗi lần đều giảm một nửa khoảng cần tìm kiếm, nên để tìm phần tử mục tiêu trong mảng độ dài $n$, cần tối đa $O(\log n)$ lần so sánh.

#### Độ phức tạp không gian

Độ phức tạp không gian của tìm kiếm nhị phân phiên bản lặp là $O(1)$.

Độ phức tạp không gian của tìm kiếm nhị phân phiên bản đệ quy (không có khử đệ quy đuôi) là $O(\log n)$.

### Cài đặt

```cpp
int binary_search(int x, int l = 1, int r = n) {  // Tìm chỉ số của số x trong mảng tăng dần
  int ret = -1;                                   // Trả về -1 nếu không tìm thấy
  while (l <= r) {
    int mid = (l + r) >> 1;  // l + r có thể bị tràn số, xem chi tiết ở Note bên dưới
    if (a[mid] < x)
      l = mid + 1;
    else if (a[mid] > x)
      r = mid - 1;
    else {  // Kiểm tra bằng nhau sau cùng vì đa số trường hợp tìm kiếm là lớn hơn hoặc nhỏ hơn
      ret = mid;
      break;
    }
  }
  return ret;
}
```

???+ note "Note"
    -   Tham khảo [Tối ưu hóa trình biên dịch #Dịch bit thay cho phép nhân](../lang/optimizations.md#移位代替乘法), khi $s$ là số có dấu và đảm bảo được $s\ge 0$, `s >> 1` tốn ít lệnh hơn `s / 2`.
    
    -   Khi $l$ hoặc $r$ rất lớn, $l+r$ có thể bị tràn số. Nếu lúc đó $r-l$ không bị tràn số, có thể thay `(l + r) >> 1` trong code thành `l + ((r - l) >> 1)`.

???+ warning "Warning"
    Khi $s$ là số lẻ âm, kết quả của `s >> 1` và `s / 2` lệch nhau $1$, không giống nhau. Nguyên nhân là phép trước làm tròn về âm vô cùng (được đưa vào chuẩn từ C++20, trước đó phụ thuộc vào trình biên dịch), còn phép sau làm tròn về $0$. Xem chi tiết tại [Toán tử bit trong C++](../lang/op.md#位操作符). Do đó khi $l + r$ có thể âm, `(l + r) / 2` có thể lấy giá trị bằng $r$, dẫn đến **vòng lặp vô hạn** trong cách viết `r = mid`. Ví dụ khi $l = -1,~r = 0$, `(l + r) / 2` bằng $0$. Khi cài đặt code cần chú ý sự khác biệt này.

### bsearch

Hàm `bsearch` là cài đặt tìm kiếm nhị phân của thư viện chuẩn C, được định nghĩa trong `<stdlib.h>`. Trong thư viện chuẩn C++, hàm này được định nghĩa trong `<cstdlib>`. `qsort` và `bsearch` là hai hàm thuộc nhóm thuật toán duy nhất trong thư viện chuẩn ngôn ngữ C.

So với bốn tham số của `qsort` ([STL liên quan đến sắp xếp](./stl-sort.md)), hàm `bsearch` thêm vào bên trái nhất tham số "địa chỉ của phần tử cần tìm". Lý do truyền vào dưới dạng địa chỉ là để thuận tiện áp dụng trực tiếp cùng một hàm so sánh với `qsort`, từ đó thực hiện tìm kiếm ngay sau khi sắp xếp. Vì vậy tham số này không thể truyền trực tiếp giá trị cụ thể, mà phải lưu giá trị cần tìm vào một biến trước, rồi truyền địa chỉ của biến đó vào.

Do đó hàm `bsearch` có tổng cộng năm tham số: địa chỉ phần tử cần tìm, địa chỉ đầu mảng, số lượng phần tử, kích thước mỗi phần tử, quy tắc so sánh. Quy tắc so sánh vẫn được thực hiện thông qua việc chỉ định hàm so sánh, xem chi tiết tại [STL liên quan đến sắp xếp](./stl-sort.md).

Giá trị trả về của hàm `bsearch` là địa chỉ của phần tử tìm được, kiểu trả về là `void *`.

Chú ý: `bsearch` có hai điểm khác biệt so với `std::lower_bound` và `std::upper_bound` sẽ được giới thiệu bên dưới:

-   Khi có nhiều phần tử thỏa mãn điều kiện, hàm không quy định sẽ trả về phần tử nào trong số đó.
-   Khi không tìm thấy phần tử tương ứng, hàm sẽ trả về `NULL`.

Có thể dùng `lower_bound` để thực hiện chức năng gần như tương tự `bsearch` (chỉ cần xử lý riêng trường hợp không tìm thấy phần tử là có thể đạt được chức năng giống hệt), vì vậy các bài toán có thể vượt qua bằng `bsearch` cũng có thể đổi sang dùng `lower_bound`.

## Chặt nhị phân kết quả

Chặt nhị phân kết quả là thuật toán tận dụng tính chất có thứ tự tổng quát của đáp án bài toán (thường còn gọi là tính đơn điệu), sử dụng phương pháp tương tự tìm kiếm nhị phân để nhanh chóng tìm ra đáp án.

Nếu không có giải thích đặc biệt, chặt nhị phân kết quả thường ám chỉ chặt nhị phân kết quả trong phạm vi số nguyên, tức biết trước đáp án chắc chắn là số nguyên.

Các bài toán có thể áp dụng chặt nhị phân kết quả thường có dạng "tìm giá trị lớn nhất (nhỏ nhất) thỏa mãn điều kiện $P$", và có các tính chất sau:

1.  Nếu cho trước một số $x$ bất kỳ, dễ dàng kiểm tra xem $x$ có thỏa mãn điều kiện hay không;
2.  Có thể khoanh vùng một cận trên và cận dưới sơ bộ cho đáp án của bài toán, tức là có thể xác định $L$ và $R$ sao cho nếu đáp án $x$ tồn tại thì $x$ chắc chắn thỏa mãn $L\le x \le R$;
3.  Phạm vi giữa cận trên và cận dưới sơ bộ rất lớn, nếu duyệt từng giá trị một và kiểm tra sẽ bị quá thời gian (TLE);
4.  Điều kiện $P$ có tính chất có thứ tự tổng quát.

Giả sử tồn tại một hàm $f(x)$, $f(x)=1$ khi và chỉ khi $x$ thỏa mãn điều kiện $P$, ngược lại $f(x)=0$, thì có thể định nghĩa tính chất có thứ tự tổng quát của điều kiện $P$ theo cách sau:

-   Nếu với mọi $L\le i<j \le R$, $f(i)\le f(j)$, tức $f(x)$ đơn điệu không giảm. Khi viết các giá trị $f(i)$ với $i=L,\dots,R$ thành một dãy 01, nó có dạng `00...011...1`. Lúc này chặt nhị phân kết quả có thể tìm ra **giá trị nhỏ nhất** thỏa mãn điều kiện $P$.

-   Nếu với mọi $L \le i<j \le R$, $f(i)\ge f(j)$, tức $f(x)$ đơn điệu không tăng. Dãy 01 tương ứng có dạng `11...100...0`. Lúc này chặt nhị phân kết quả có thể tìm ra **giá trị lớn nhất** thỏa mãn điều kiện $P$.

Nói cách khác, tính chất có thứ tự thứ nhất nghĩa là: nếu biết $x$ thỏa mãn điều kiện $P$, thì mọi số lớn hơn $x$ chắc chắn đều thỏa mãn điều kiện $P$. Chặt nhị phân kết quả có thể tìm ra giá trị $x$ phù hợp với mô tả "các số nhỏ hơn nó đều không thỏa mãn điều kiện $P$, còn nó và các số lớn hơn nó đều thỏa mãn điều kiện $P$".

Còn tính chất có thứ tự thứ hai nghĩa là: nếu biết $x$ thỏa mãn điều kiện $P$, thì mọi số nhỏ hơn $x$ chắc chắn đều thỏa mãn điều kiện $P$. Chặt nhị phân kết quả có thể tìm ra giá trị $x$ phù hợp với mô tả "nó và các số nhỏ hơn nó đều thỏa mãn điều kiện $P$, còn các số lớn hơn nó đều không thỏa mãn điều kiện $P$".

### Quá trình

Lấy ví dụ dùng chặt nhị phân kết quả để tìm giá trị nhỏ nhất (lúc này thuật toán yêu cầu bài toán thỏa mãn tính chất có thứ tự thứ nhất đã nêu ở trên). Giả sử cận dưới và cận trên sơ bộ của đáp án là $L$ và $R$.

Gọi $l,r$ biểu thị rằng hiện tại có thể chắc chắn đáp án $x$ thỏa mãn $l \le x \le r$. Tương tự tìm kiếm nhị phân, ban đầu gán $l\gets L$, $r\gets R$. Mỗi lần ta kiểm tra xem $\textit{mid}=\left\lfloor\dfrac{l+r}{2}\right\rfloor$ có thỏa mãn điều kiện $P$ hay không, rồi xét các trường hợp:

-   Nếu $\textit{mid}$ không thỏa mãn điều kiện (tức $f(\textit{mid})$ bằng $0$), theo tính chất có thứ tự của bài toán, lúc này mọi số nhỏ hơn hoặc bằng $\textit{mid}$ đều không thỏa mãn điều kiện và đều không cần xét nữa, vì vậy gán $l\gets \textit{mid}+1$, giữ nguyên $r$.
-   Nếu $\textit{mid}$ thỏa mãn điều kiện (tức $f(\textit{mid})$ bằng $1$), theo tính chất có thứ tự của bài toán, lúc này mọi số lớn hơn hoặc bằng $\textit{mid}$ đều thỏa mãn điều kiện, nhưng vì đề bài yêu cầu giá trị nhỏ nhất nên mọi số lớn hơn $\textit{mid}$ không cần xét nữa, chỉ cần xét các số nhỏ hơn hoặc bằng $\textit{mid}$. Lúc này gán $r \gets \textit{mid}$, giữ nguyên $l$.

Khi phạm vi đáp án thỏa mãn $l=r$ (tức không còn thỏa mãn $l<r$), thuật toán kết thúc. Lúc này $l$ hoặc $r$ chính là đáp án.

Chú ý: nếu trong khoảng cận dưới và cận trên không tồn tại đáp án (tức thường gọi là vô nghiệm), mỗi lần truy vấn $f(\textit{mid})$ đều sẽ trả về $0$, do đó sau khi thuật toán kết thúc thì $l=r=R$ và $f(l)=0$. Vì vậy nếu cần kiểm tra vô nghiệm, chỉ cần kiểm tra thêm xem $f(l)$ có bằng $0$ hay không.

Tương tự tìm kiếm nhị phân, mỗi lần thuật toán đều giảm một nửa khoảng cần tìm kiếm, do đó độ phức tạp thời gian của thuật toán là $O(M \log (R-L+1))$, trong đó $M$ là độ phức tạp thời gian của mỗi lần kiểm tra xem $\textit{mid}$ có thỏa mãn điều kiện $P$ hay không.

### Cài đặt

Dựa theo mô tả thuật toán ở trên, ta có thể viết cài đặt như sau:

```cpp
// Tìm số nguyên x nhỏ nhất trong [L, R] thỏa mãn điều kiện P, yêu cầu L <= R
// Điều kiện P cần thỏa mãn tính chất có thứ tự thứ nhất, tức f(x) đơn điệu không giảm
// Trong cài đặt code, thông thường check(x) = f(x)
// Nếu trong đoạn không có nghiệm, trả về -1
int binary_search_min(int L, int R) {
  if (L > R) return -1;
  int l = L, r = R;
  while (l < r) {
    int mid = (l + r) >> 1;
    if (check(mid))  // f(mid) = 1, thỏa mãn điều kiện P
      r = mid;       // Đáp án nằm trong [l, mid]
    else
      l = mid + 1;  // Đáp án nằm trong [mid + 1, r]
  }
  // Lúc này l == r
  if (!check(l)) return -1;  // Kiểm tra vô nghiệm
  return l;
}
```

Khi dùng `-1` để biểu thị vô nghiệm, cần đảm bảo giá trị này không bị nhầm lẫn với đáp án hợp lệ.

### Chi tiết cài đặt

Khi xem lời giải của các bài tập, ta có thể bắt gặp một cách cài đặt khác:

```cpp
// Tìm số nguyên x nhỏ nhất trong [L, R] thỏa mãn check(x)
// Yêu cầu check đơn điệu không giảm trên [L, R]
// Nếu đoạn rỗng hoặc không có nghiệm trong đoạn, trả về -1
int binary_search_min(int L, int R) {
  if (L > R) return -1;
  int l = L, r = R;
  while (l <= r) {
    int mid = (l + r) >> 1;
    if (check(mid))
      r = mid - 1;
    else
      l = mid + 1;
  }

  if (l > R) return -1;
  return l;
}
```

Hai cách viết này tìm ra đáp án giống nhau, nhưng bất biến vòng lặp (loop invariant) mà chúng duy trì là khác nhau.

??? note "Tại sao cả hai cách viết đều tìm được giá trị khả thi nhỏ nhất?"
    Trước tiên giả sử $[L,R]$ khác rỗng và trong đoạn tồn tại đáp án, gọi số nhỏ nhất thỏa mãn điều kiện $P$ là $\textit{ans}$. Từ tính chất $f$ đơn điệu không giảm, trên đoạn ban đầu $[L,R]$ ta có
    
    $$
    f(x)=0\quad (x<\textit{ans}),\qquad
    f(x)=1\quad (x\ge \textit{ans}).
    $$
    
    **Cách viết `l < r` giữ đáp án nằm trong đoạn đóng.**
    
    Bất biến mà nó duy trì là
    
    $$
    l\le \textit{ans}\le r.
    $$
    
    Mỗi lần lấy $\textit{mid}=\left\lfloor\dfrac{l+r}{2}\right\rfloor$. Nếu $f(\textit{mid})=1$, thì $\textit{ans}\le\textit{mid}$, gán $r\gets\textit{mid}$; nếu $f(\textit{mid})=0$, thì $\textit{ans}>\textit{mid}$, gán $l\gets\textit{mid}+1$. Cả hai phép cập nhật đều bảo toàn bất biến.
    
    Khi $l<r$, ta có $l\le\textit{mid}<r$, nên mỗi lần lặp đều làm khoảng thu hẹp nghiêm ngặt. Khi vòng lặp kết thúc thì $l=r$, từ bất biến suy ra $\textit{ans}=l$.
    
    **Cách viết `l <= r` loại bỏ phần đã xác định, đáp án có thể nằm ở vị trí ngay sau biên phải.**
    
    Bất biến mà nó duy trì là: trong đoạn ban đầu $[L,R]$, mọi $x<l$ đều thỏa mãn $f(x)=0$, mọi $x>r$ đều thỏa mãn $f(x)=1$. Với tiền đề đáp án tồn tại, điều này có nghĩa là
    
    $$
    l\le \textit{ans}\le r+1.
    $$
    
    Nếu $f(\textit{mid})=1$, thì mọi $x\ge\textit{mid}$ trong đoạn ban đầu đều thỏa mãn $f(x)=1$, có thể gán $r\gets\textit{mid}-1$; nếu $f(\textit{mid})=0$, thì mọi $x\le\textit{mid}$ trong đoạn ban đầu đều thỏa mãn $f(x)=0$, có thể gán $l\gets\textit{mid}+1$.
    
    Mỗi lần lặp đều loại bỏ ít nhất một số nguyên khỏi khoảng đang tìm kiếm, nên vòng lặp cuối cùng sẽ kết thúc.
    
    Khi vòng lặp thực thi, ta có $l\le\textit{mid}\le r$. Nếu thực hiện $r\gets\textit{mid}-1$, biên phải mới thỏa mãn $r\ge l-1$; nếu thực hiện $l\gets\textit{mid}+1$, biên trái mới thỏa mãn $l\le r+1$. Do đó, bất kể dùng phép cập nhật nào, sau khi cập nhật đều có $l\le r+1$. Vòng lặp kết thúc khi $l>r$, kết hợp với tính chất biên số nguyên suy ra lúc này chắc chắn có $l=r+1$. Kết hợp tiếp với bất biến vị trí đáp án $l\le\textit{ans}\le r+1$, ta thu được $\textit{ans}=l$.
    
    Ở đây cần chú ý: khoảng đang tìm kiếm $[l,r]$ không nhất thiết luôn chứa đáp án. Ví dụ, nếu ở lượt hiện tại vừa khéo lấy $\textit{mid}=\textit{ans}$, sau khi thực hiện $r\gets\textit{mid}-1$ thì $\textit{ans}=r+1$. Lúc này tuy đáp án đã không còn nằm trong $[l,r]$, nhưng vẫn thỏa mãn bất biến $l\le\textit{ans}\le r+1$, nên không ảnh hưởng đến chứng minh tính đúng đắn ở trên.
    
    **Khi vô nghiệm, vị trí dừng của hai cách viết là khác nhau.**
    
    Đối với cách viết `l <= r`, nếu sau khi kết thúc vòng lặp có $l\le R$, do biên trái luôn thỏa mãn $l\ge L$ nên $l$ nằm trong đoạn ban đầu. Kết hợp với $l=r+1$ và bất biến "mọi $x>r$ trong đoạn ban đầu đều thỏa mãn $f(x)=1$", suy ra $f(l)=1$, vì thế không cần gọi lại `check(l)`.
    
    Nếu vô nghiệm, cuối cùng sẽ có $l=R+1$, đã vượt ra ngoài khoảng tìm kiếm ban đầu. Do ta chỉ yêu cầu `check` dùng được trong $[L,R]$, nên phải kiểm tra `l > R` trước, không thể gọi thẳng `check(l)` để phán đoán xem có nghiệm hay không.
    
    Còn đối với cách viết `l < r`, nhìn lại mô tả trước đó có thể thấy, nếu trong đoạn vô nghiệm thì cuối cùng $l=r=R$. Lúc này cần kiểm tra thêm xem `check(l)` có bằng $0$ hay không để phân biệt giữa đáp án là $R$ hay trong đoạn vô nghiệm.
    
    Tóm lại, với tiền đề $L\le R$ và $f$ đơn điệu không giảm trên $[L,R]$, cả hai cách viết đều có thể kết thúc sau hữu hạn lần lặp. Nếu trong đoạn tồn tại giá trị khả thi, cả hai cuối cùng đều thu được $l=\textit{ans}$, trả về số nguyên nhỏ nhất thỏa mãn điều kiện trong đoạn; nếu trong đoạn vô nghiệm, cách viết `l < r` phát hiện vô nghiệm thông qua `check(l)` sau khi kết thúc, còn cách viết `l <= r` phát hiện vô nghiệm thông qua `l > R` sau khi kết thúc, cả hai đều trả về dấu hiệu vô nghiệm đã quy ước. Đối với đoạn rỗng $L>R$, cả hai đoạn code đều trả về trực tiếp dấu hiệu vô nghiệm trước khi vào vòng lặp. Vì vậy, tuy hai cài đặt duy trì bất biến vòng lặp và vị trí dừng khác nhau, nhưng đều có thể truy vấn chính xác giá trị khả thi nhỏ nhất và trả về cùng một kết quả.

Hai cách viết này cho thấy tính đúng đắn của cài đặt nhị phân phụ thuộc vào sự phối hợp giữa ý nghĩa của biên, bất biến vòng lặp, điều kiện lặp và quy tắc cập nhật. Chỉ dựa vào việc các đầu mút của khoảng có được bao gồm hay không, hay vòng lặp dùng `l < r` hay `l <= r`, vẫn chưa đủ để kết luận một cách viết có đúng hay không.

Để chứng minh một cách viết đúng, cần xác nhận:

1.  Khởi tạo thỏa mãn bất biến vòng lặp.
2.  Mỗi lần cập nhật đều bảo toàn bất biến, đồng thời làm số lượng số nguyên trong khoảng đang tìm kiếm giảm nghiêm ngặt, từ đó đảm bảo vòng lặp cuối cùng sẽ kết thúc.
3.  Khi vòng lặp kết thúc, có thể xác định từ bất biến và điều kiện dừng rằng giá trị trả về chính là đáp án; nếu cho phép vô nghiệm, còn cần giải thích cách nhận biết trường hợp vô nghiệm.

Khi thảo luận về cách cài đặt, cần phân biệt rõ "khoảng vẫn đang chờ tìm kiếm" và "khoảng đảm bảo chứa đáp án cuối cùng": do điều kiện biên khác nhau, hai khoảng này không nhất thiết giống nhau, không thể yêu cầu đồng loạt rằng đáp án luôn phải nằm trong khoảng đang chờ tìm kiếm.

Dưới đây liệt kê một số cách viết phổ biến. Đều giả sử $L\le R$, bài toán thỏa mãn tính chất có thứ tự thứ nhất, và giá trị khả thi nhỏ nhất $\textit{ans}$ tồn tại. Vị trí của đáp án lấy theo cột "Bất biến vị trí đáp án".

| Cách viết                                                     | $l,r$ ban đầu   | Điều kiện lặp | $\textit{mid}$                            | Khi $f(\textit{mid})=1$ | Khi $f(\textit{mid})=0$ | Bất biến vị trí đáp án    | Khi kết thúc | Trả về |
| ------------------------------------------------------------- | --------------- | ------------- | ----------------------------------------- | ----------------------- | ----------------------- | ------------------------- | ------------ | ------ |
| Đoạn đóng $[l,r]$, loại bỏ phần đã xét                        | $l=L,\ r=R$     | $l\le r$      | $\left\lfloor\dfrac{l+r}{2}\right\rfloor$ | $r\gets\textit{mid}-1$  | $l\gets\textit{mid}+1$  | $l\le\textit{ans}\le r+1$ | $l=r+1$      | $l$    |
| Đoạn đóng $[l,r]$, giữ lại đáp án                             | $l=L,\ r=R$     | $l<r$         | $\left\lfloor\dfrac{l+r}{2}\right\rfloor$ | $r\gets\textit{mid}$    | $l\gets\textit{mid}+1$  | $l\le\textit{ans}\le r$   | $l=r$        | $l$    |
| Đoạn nửa mở $[l,r)$, loại bỏ phần đã xét                      | $l=L,\ r=R+1$   | $l<r$         | $\left\lfloor\dfrac{l+r}{2}\right\rfloor$ | $r\gets\textit{mid}$    | $l\gets\textit{mid}+1$  | $l\le\textit{ans}\le r$   | $l=r$        | $l$    |
| Đoạn nửa mở $(l,r]$, giữ lại đáp án                           | $l=L-1,\ r=R$   | $l+1<r$       | $\left\lfloor\dfrac{l+r}{2}\right\rfloor$ | $r\gets\textit{mid}$    | $l\gets\textit{mid}$    | $l<\textit{ans}\le r$     | $l+1=r$      | $r$    |
| Khoảng mở $(l,r)$, duy trì hai biên                           | $l=L-1,\ r=R+1$ | $l+1<r$       | $\left\lfloor\dfrac{l+r}{2}\right\rfloor$ | $r\gets\textit{mid}$    | $l\gets\textit{mid}$    | $l<\textit{ans}\le r$     | $l+1=r$      | $r$    |

Trong bảng còn có vài điểm cần giải thích thêm:

-   $[l, r)$ ở dòng 3 là khoảng đang chờ tìm kiếm, nhưng đáp án có thể vừa đúng bằng $r$.
-   Dòng 4 giữ đáp án nằm trong $(l, r]$, dựa vào biên phải ban đầu $R$ thỏa mãn $f(R) = 1$. Khi vòng lặp thực thi thì $r - l \ge 2$, vì vậy ở dòng 4 và 5 nếu đổi điểm giữa thành làm tròn lên cũng vẫn đúng.
-   $(l, r)$ ở dòng 5 biểu thị các vị trí vẫn đang chờ kiểm tra giữa hai biên. Có thể coi $L - 1$ ban đầu là lính canh ảo có giá trị 0, và $R + 1$ là lính canh ảo có giá trị 1. Vòng lặp chỉ gọi hàm kiểm tra bên trong đoạn ban đầu, không cần thực sự tính giá trị hàm tại các vị trí lính canh.
-   Nếu muốn xử lý trường hợp vô nghiệm: dòng 1, 3, 5 có thể kiểm tra thông qua việc giá trị trả về có bằng $R + 1$ hay không; dòng 2 cần kiểm tra $f(l)$; dòng 4 cần kiểm tra trước $f(R)$.

### Cực tiểu hóa giá trị lớn nhất và cực đại hóa giá trị nhỏ nhất

Các bài toán cực tiểu hóa giá trị lớn nhất và cực đại hóa giá trị nhỏ nhất là những bài toán điển hình có thể giải quyết bằng thuật toán chặt nhị phân kết quả.

Lấy bài toán cực tiểu hóa giá trị lớn nhất làm ví dụ. Thông thường mỗi phương án tương ứng với một tập hợp $S$ cần xét. Nếu yêu cầu trong tất cả các phương án, làm cho giá trị lớn nhất của các số trong tập $S$ tương ứng với phương án đó đạt cực tiểu, ta có thể chuyển đổi bài toán thành: tìm $k$ nhỏ nhất sao cho tồn tại phương án thỏa mãn $\max(S) \le k$.

Mà bài toán này lại có tính chất có thứ tự tổng quát: nếu tồn tại phương án thỏa mãn $\max(S) \le k$, thì với $i\ge k$, phương án đó cũng thỏa mãn $\max(S)\le i$. Do đó với $i \ge k$, tồn tại phương án thỏa mãn $\max(S) \le i$, cũng phù hợp với điều kiện đề bài. Vì vậy có thể giải quyết bằng chặt nhị phân kết quả. Bài toán cực đại hóa giá trị nhỏ nhất tương tự.

### Tìm kiếm nhị phân trong STL

#### std::lower\_bound và std::upper\_bound

Thư viện chuẩn C++ đã cài đặt sẵn:

-   Hàm tìm kiếm phần tử đầu tiên không nhỏ hơn giá trị cho trước [`std::lower_bound`](https://zh.cppreference.com/w/cpp/algorithm/lower_bound).
-   Hàm tìm kiếm phần tử đầu tiên lớn hơn giá trị cho trước [`std::upper_bound`](https://zh.cppreference.com/w/cpp/algorithm/upper_bound).

Cả hai đều được cài đặt bằng tìm kiếm nhị phân, nên trước khi gọi bắt buộc phải đảm bảo các phần tử đã có thứ tự (chú ý, thứ tự ở đây tính theo hàm so sánh bên dưới, không nhất thiết là thứ tự theo nghĩa toán học), như vậy bài toán tương ứng với cả hai mới thỏa mãn tính chất có thứ tự tổng quát (tức là đối với `std::lower_bound`, nếu $a_i$ không nhỏ hơn giá trị cho trước, thì các số sau $i$ cũng không nhỏ hơn giá trị cho trước; đối với `std::upper_bound`, nếu $a_i$ lớn hơn giá trị cho trước, thì các số sau $i$ cũng lớn hơn giá trị cho trước).

`std::lower_bound` và `std::upper_bound` đều có bốn tham số, lần lượt là:

-   `first`: [iterator](../lang/csl/iterator.md) bắt đầu của dãy, trỏ tới phần tử đầu tiên của dãy.
-   `last`: iterator kết thúc của dãy, trỏ tới **vị trí ngay sau** phần tử cuối cùng của dãy. Nói cách khác, nếu `last` là iterator hai chiều, thì `--last` trỏ tới phần tử cuối cùng của dãy.
-   `value`: giá trị cho trước.
-   `comp` (tùy chọn): hàm so sánh, tham khảo cách viết của hàm `sort`. Cần lưu ý `std::lower_bound` gọi theo dạng `comp(phần tử, value)`, còn `std::upper_bound` gọi theo dạng `comp(value, phần tử)`.

Giá trị trả về của cả hai đều là iterator trỏ tới phần tử thỏa mãn điều kiện, có cùng kiểu với kiểu truyền vào. Tức là, nếu truyền vào con trỏ mảng thì sẽ trả về con trỏ mảng tương ứng với phần tử thỏa mãn điều kiện. Nếu không tìm thấy phần tử nào thỏa mãn điều kiện, trả về `last`.

Cả hai đều được định nghĩa trong tệp tiêu đề `<algorithm>`.

???+ note "Ví dụ sử dụng"
    -   Trong mảng $a$ đánh chỉ số từ $1$, độ dài $n$, tìm số đầu tiên không nhỏ hơn $x$ trong đoạn chỉ số từ $l$ đến $r$ và lấy chỉ số của số đó: `lower_bound(a+l,a+r+1,x)-a`.
    -   Trong mảng $a$ đánh chỉ số từ $0$, độ dài $n$, tìm số đầu tiên lớn hơn $x$ (cần đảm bảo số này tồn tại) và lấy giá trị của số đó: `*upper_bound(a,a+n,x)`.
    -   Trong vector $a$ có độ dài $n$, tìm số đầu tiên không nhỏ hơn $x$ và lấy chỉ số của số đó (chú ý chỉ số của vector bắt đầu từ $0$): `lower_bound(a.begin(),a.end(),x)-a.begin()`.

???+ note "Về iterator"
    Các iterator bắt đầu và kết thúc nêu trên bắt buộc phải là ForwardIterator. Con trỏ mảng cũng như iterator của vector, set, map, string đều đáp ứng yêu cầu iterator này.

??? note "Về độ phức tạp thời gian của thuật toán"
    Trong cài đặt thư viện chuẩn libstdc++ mà GCC sử dụng, cả hai đều dùng `std::advance` để truy cập phần tử ở giữa. Điều này có nghĩa là chỉ khi iterator hỗ trợ truy cập ngẫu nhiên (chẳng hạn truyền vào mảng hoặc iterator của vector), độ phức tạp của hàm mới là $O(\log n)$. Nếu không hỗ trợ truy cập ngẫu nhiên (chẳng hạn set hoặc map), độ phức tạp của hàm là tổng độ phức tạp thời gian của mỗi lần truy vấn phần tử ở giữa (thường là tuyến tính). Ví dụ, trong set hoặc map, thực hiện thao tác tương tự `lower_bound(st.begin(),st.end(),val)` có độ phức tạp thời gian là $O(n)$. Lúc này nên đổi sang dùng hàm thành viên `st.lower_bound(val)`.

??? note "Sử dụng `bsearch` để cài đặt `std::lower_bound` và `std::upper_bound`"
    Do `bsearch` trả về `NULL` khi không tìm thấy phần tử (xem [bsearch](./binary.md#bsearch)), ví dụ khi tìm 3 trong dãy 1, 2, 4, 5, 6, việc cài đặt chức năng `lower_bound` bằng `bsearch` sẽ trở nên khó khăn.
    
    Khi dùng `bsearch` để cài đặt `std::lower_bound` và `std::upper_bound`, có thể tận dụng quy ước tham số của hàm so sánh: tham số thứ nhất trỏ tới phần tử cần tìm, tham số thứ hai trỏ tới phần tử trong mảng đang tìm. Vì vậy chỉ cần hàm so sánh biết được địa chỉ đầu mảng là có thể cài đặt được.
    
    ```cpp
    int A[100005];  // Mảng toàn cục ví dụ
    
    // compare so sánh giá trị được trỏ tới bởi hai con trỏ int: *p1 > *p2 trả về số dương,
    // bằng nhau trả về 0, nhỏ hơn trả về số âm
    int compare(const void*, const void*);
    
    // Tìm địa chỉ của phần tử đầu tiên không nhỏ hơn phần tử cần tìm
    int lower(const void* p1, const void* p2) {
      int* a = (int*)p1;
      int* b = (int*)p2;
      if ((b == A || compare(a, b - 1) > 0) && compare(a, b) > 0)
        return 1;
      else if (b != A && compare(a, b - 1) <= 0)
        return -1;  // Dùng phép trừ địa chỉ nên bắt buộc phải chỉ định kiểu phần tử
      else
        return 0;
    }
    
    // Tìm địa chỉ của phần tử đầu tiên lớn hơn phần tử cần tìm
    int upper(const void* p1, const void* p2) {
      int* a = (int*)p1;
      int* b = (int*)p2;
      if ((b == A || compare(a, b - 1) >= 0) && compare(a, b) >= 0)
        return 1;
      else if (b != A && compare(a, b - 1) < 0)
        return -1;  // Dùng phép trừ địa chỉ nên bắt buộc phải chỉ định kiểu phần tử
      else
        return 0;
    }
    ```
    
    Chú ý: nếu đáp án là vị trí sau phần tử cuối (chẳng hạn phần tử cần tìm lớn hơn mọi phần tử), phương pháp trên vẫn sẽ trả về `NULL`, cần xử lý riêng.
    
    Vì thí sinh OI hiện nay rất ít khi viết C thuần, và phương pháp này tác dụng hạn chế nên không phải trọng tâm. Khuyên người mới dùng trực tiếp các hàm `std::lower_bound` và `std::upper_bound` trong C++.

#### std::partition\_point

C++11 đã giới thiệu [`std::partition_point`](https://zh.cppreference.com/w/cpp/algorithm/partition_point). Tác dụng của nó là trong một dãy đã được phân hoạch (partitioned), dùng tìm kiếm nhị phân để định vị nhanh "điểm phân hoạch".

`std::partition_point` có ba tham số, lần lượt là:

-   `first`, `last`: giống như trên.
-   `p`: một [vị từ](../lang/csl/container.md#关联式容器) một ngôi. Đây là một đối tượng có thể gọi được (callable), hỗ trợ truyền vào một tham số $v$ và trả về giá trị boolean biểu thị $v$ có thỏa mãn điều kiện phân hoạch hay không.

Giả sử dãy truyền vào là $a$, thì hàm này trả về iterator của phần tử đầu tiên không thỏa mãn điều kiện phân hoạch, tức là trả về iterator trỏ tới phần tử có chỉ số $x$ nhỏ nhất thỏa mãn $p(a_x)$ bằng `false`.

Dãy này cần phải đã được phân hoạch, tức cần thỏa mãn tính chất có thứ tự tổng quát thứ hai đã nêu ở trên. Nói cách khác, nếu xếp kết quả $p(v)$ của mỗi phần tử $v$ trong dãy thành một dãy 01, thì dãy đó có dạng `11...100...0`, và hàm này trả về iterator tương ứng với số $0$ đầu tiên.

??? note "Mối quan hệ giữa `std::partition_point` với `std::lower_bound` và `std::upper_bound`"
    Thực ra, `std::lower_bound` và `std::upper_bound` là dạng đặc biệt của `std::partition_point`.
    
    Định nghĩa hàm `f` có code là: `bool f(int v) { return !(val <= v); }`. Truyền `f` làm vị từ vào `std::partition_point`, ta sẽ thu được kết quả giống như `std::lower_bound`. `std::upper_bound` tương tự.

### Chặt nhị phân kết quả trên số thực

Chặt nhị phân kết quả trên số thực, còn gọi là chặt nhị phân số thực dấu phẩy động (floating-point binary search), là một dạng của chặt nhị phân kết quả khi đáp án là số thực.

Khác với chặt nhị phân kết quả trên số nguyên, chặt nhị phân kết quả trên số thực thường không yêu cầu tìm ra đáp án chính xác tuyệt đối, mà tìm một giá trị xấp xỉ số thực đáp ứng yêu cầu độ chính xác cho trước.

#### Quá trình

Lấy ví dụ tìm giá trị nhỏ nhất. Giả sử cận dưới và cận trên sơ bộ của đáp án là $L$ và $R$. Ký hiệu $l,r$ biểu thị rằng hiện tại có thể chắc chắn đáp án $x$ thỏa mãn $l\le x\le r$. Ban đầu gán $l\gets L$, $r\gets R$. Mỗi lần lấy $\textit{mid}=\dfrac{l+r}{2}$ (chú ý, đây là phép toán số thực), kiểm tra xem $\textit{mid}$ có thỏa mãn điều kiện $P$ hay không:

-   Nếu $\textit{mid}$ thỏa mãn điều kiện, tương tự trường hợp số nguyên, gán $r\gets \textit{mid}$, giữ nguyên $l$.
-   Nếu $\textit{mid}$ không thỏa mãn điều kiện, tương tự trường hợp số nguyên, gán $l\gets \textit{mid}$, giữ nguyên $r$.

Điều cần lưu ý là, khác với chặt nhị phân kết quả trên số nguyên, chặt nhị phân kết quả trên số thực không thể thu hẹp khoảng thông qua `mid + 1` hoặc `mid - 1`, vì trong tập số thực không tồn tại phần tử liền kề; chỉ có thể gán biên bằng $\textit{mid}$, dựa vào việc độ dài khoảng liên tục giảm một nửa để tiệm cận đáp án.

Khi độ dài khoảng $r-l$ không vượt quá độ chính xác cho trước $\textit{eps}$, hoặc đạt đến số lần lặp định sẵn, thuật toán kết thúc. Lúc này $l$, $r$ hoặc $\dfrac{l+r}{2}$ đều có thể dùng làm giá trị xấp xỉ của đáp án (nếu yêu cầu giá trị trả về cuối cùng phải thỏa mãn điều kiện $P$, nên trả về $r$). Khi tìm giá trị lớn nhất, chỉ cần đảo ngược hướng của hai trường hợp trên: nếu $\textit{mid}$ thỏa mãn điều kiện thì gán $l\gets \textit{mid}$; ngược lại gán $r\gets \textit{mid}$ (tương ứng, nếu yêu cầu giá trị trả về cuối cùng thỏa mãn điều kiện $P$, nên trả về $l$).

Nếu dùng `while (r - l > eps)`, độ phức tạp thời gian của chặt nhị phân kết quả trên số thực là $O(M \log((R-L)/\textit{eps}))$. Nếu dùng số lần lặp cố định $k$, thì độ phức tạp thời gian là $O(Mk)$. Trong đó $M$ là độ phức tạp thời gian của mỗi lần kiểm tra xem $\textit{mid}$ có thỏa mãn điều kiện $P$ hay không. Do phép toán số thực tồn tại sai số dấu phẩy động, trong cài đặt thực tế thường không kiểm tra trực tiếp $l=r$, mà kiểm tra $r-l<\textit{eps}$, hoặc lặp trực tiếp một số lần cố định, chẳng hạn từ $60$ đến $100$ lần, để tránh vòng lặp vô hạn và đảm bảo độ chính xác.

#### Cài đặt

```cpp
double binary_search_iter(double L, double R) {  // Cài đặt với số lần lặp cố định
  double l = L, r = R;
  for (int i = 0; i < 100; ++i) {
    double mid = (l + r) / 2;
    if (check(mid))
      r = mid;
    else
      l = mid;
  }
  return r;
}

const double eps = 1e-7;  // Yêu cầu độ chính xác, thường lấy 1/100 độ chính xác đề bài yêu cầu hoặc nhỏ hơn

double binary_search_eps(double L, double R) {  // Cài đặt theo eps
  double l = L, r = R;
  while (r - l > eps) {
    double mid = (l + r) / 2;
    if (check(mid))
      r = mid;
    else
      l = mid;
  }
  return r;
}
```

???+ warning "Warning"
    `eps` không nên quá lớn, nếu không sẽ không đủ độ chính xác; cũng không nên quá nhỏ, nếu không có thể do sai số dấu phẩy động mà không đạt tới được dẫn đến vòng lặp vô hạn. Nếu phạm vi đáp án rất lớn hoặc yêu cầu độ chính xác rất cao, khuyến nghị dùng số lần lặp cố định thay vì `while (r - l > eps)`.

### Bài tập ví dụ

???+ note "[Luogu P1873 Cắt cây](https://www.luogu.com.cn/problem/P1873)"
    Người thợ đốn gỗ Mirko cần chặt $M$ mét gỗ. Đây là một công việc dễ dàng đối với Mirko vì anh ta có một chiếc máy đốn gỗ mới tinh tuyệt đẹp có thể đốn hạ cả khu rừng nhanh như cháy rừng. Tuy nhiên, Mirko chỉ được phép chặt một hàng cây duy nhất.
    
    Quá trình hoạt động của máy đốn gỗ của Mirko như sau: Mirko thiết lập một tham số chiều cao $H$ (mét), máy đốn gỗ sẽ nâng một lưỡi cưa khổng lồ lên độ cao $H$, và cưa đứt toàn bộ phần cây cao hơn $H$ (tất nhiên, phần cây không cao hơn $H$ mét sẽ được giữ nguyên). Mirko sẽ thu được phần cây bị cưa xuống.
    
    Ví dụ, nếu chiều cao của một hàng cây lần lượt là $20,~15,~10,~17$, Mirko nâng lưỡi cưa lên độ cao $15$ mét, sau khi cắt thì chiều cao còn lại của các cây sẽ là $15,~15,~10,~15$, và Mirko sẽ thu được $5$ mét gỗ từ cây thứ nhất, $2$ mét gỗ từ cây thứ tư, tổng cộng $7$ mét gỗ.
    
    Mirko rất quan tâm đến việc bảo vệ sinh thái, nên anh ta sẽ không chặt quá nhiều gỗ. Đây chính là lý do anh ta đặt lưỡi cưa của máy đốn gỗ ở mức cao nhất có thể. Nhiệm vụ của bạn là giúp Mirko tìm ra chiều cao nguyên lớn nhất $H$ của lưỡi cưa sao cho anh ta có thể thu được ít nhất $M$ mét gỗ. Tức là, nếu nâng lưỡi cưa cao thêm $1$ mét nữa, anh ta sẽ không thu được đủ $M$ mét gỗ.

??? note "Hướng giải quyết"
    Chúng ta có thể duyệt đáp án từ $0$ đến $10^9$, nhưng cách viết ngây thơ này chắc chắn không thể đạt điểm tối đa, vì duyệt từ $0$ đến $10^9$ quá tốn thời gian. Có thể tìm kiếm nhị phân các đáp án ứng viên trong $[0,~10^9]$, và kiểm tra tính khả thi của đáp án ứng viên (thường dùng phương pháp tham lam). **Đây chính là chặt nhị phân kết quả.**

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/basic/code/binary/binary_2.cpp"
    ```
    
    Xem xong đoạn code trên, hẳn bạn sẽ có hai thắc mắc:
    
    1.  Tại sao khoảng tìm kiếm lại là nửa đóng bên trái, nửa mở bên phải?
    
        Bởi vì khi tìm đến cuối cùng, nó sẽ như thế này (lấy ví dụ giá trị lớn nhất hợp lệ):
    
        ![](./images/binary-final-1.svg)
    
        Sau đó sẽ
    
        ![](./images/binary-final-2.svg)
    
        Giá trị nhỏ nhất hợp lệ thì ngược lại hoàn toàn.
    2.  Tại sao lại trả về giá trị bên trái?
    
        Tương tự như trên. Khi vòng lặp kết thúc thì $l+1=r$, `check(l)` đúng còn `check(r)` sai, do đó $l$ chính là giá trị lớn nhất hợp lệ.

## Tìm kiếm tam phân

### Giới thiệu

Phương pháp nhị phân có thể dùng để tìm xấp xỉ nghiệm của hàm số. Nếu cần tìm điểm cực trị của hàm đơn đỉnh (unimodal function), thông thường cần sử dụng phương pháp tìm kiếm tam phân (ternary search).

Mục này áp dụng quy ước đơn đỉnh nghiêm ngặt sau: đối với hàm $f(x)$ xác định trên $[l,r]$, nếu tồn tại $x^*\in[l,r]$ sao cho $f(x)$ đồng biến nghiêm ngặt trên $[l,x^*]$ và nghịch biến nghiêm ngặt trên $[x^*,r]$, thì $f(x)$ được gọi là hàm đơn đỉnh (unimodal function). Ở đây cả hai đoạn đều chứa $x^*$, nên $x^*$ là điểm cực đại duy nhất, còn $f(x^*)$ là giá trị lớn nhất.

??? note "Tại sao không tìm điểm cực trị bằng cách tìm nghiệm của đạo hàm?"
    Thứ nhất, tính đơn đỉnh không đảm bảo nghiệm của đạo hàm là duy nhất, và điểm có đạo hàm bằng 0 cũng chưa chắc là điểm cực đại. Ví dụ
    
    $$
    f(x)=\begin{cases}
      (x-1)^3+1,&0\le x<2,\\
      (3-x)^3+1,&2\le x\le 4.
    \end{cases}
    $$
    
    Nghiệm của $f'(x)$ là $x=1$ và $x=3$, trong khi giá trị lớn nhất của $f(x)$ lại đạt được tại $x=2$, nơi hàm không khả vi.
    
    Thứ hai, đối với một số hàm, quá trình và kết quả tính đạo hàm khá phức tạp, thậm chí không thể viết dưới dạng $y=f(x)$.
    
    Cuối cùng, trong một số bài toán, hàm đơn đỉnh cần tìm điểm cực trị không phải là một hàm đơn lẻ, mà là hàm thu được từ các phép toán đặc biệt trên nhiều hàm (như tìm giá trị lớn nhất của giá trị nhỏ nhất của nhiều hàm bậc nhất có tính đơn điệu không hoàn toàn giống nhau). Lúc này đạo hàm của hàm có thể là hàm phân mảnh, và tại một số điểm có thể không khả vi.

???+ warning "Lưu ý"
    Tìm kiếm tam phân vừa có thể tìm giá trị lớn nhất của hàm đơn đỉnh (lồi lên), vừa có thể tìm giá trị nhỏ nhất của hàm đơn đáy (lõm xuống). Để thuận tiện cho việc trình bày, trừ khi có chú thích đặc biệt, phần dưới đây đều lấy ví dụ tìm giá trị lớn nhất của hàm đơn đỉnh.

### Quá trình

Ý tưởng cơ bản của tìm kiếm tam phân tương tự tìm kiếm nhị phân, nhưng mỗi bước cần lấy tùy ý hai điểm $\textit{lmid} < \textit{rmid}$ (hai chấm xanh trong hình dưới) bên trong đoạn hiện tại $[l,r]$ (giữa hai chấm cam trong hình dưới). Như hình minh họa bên dưới, nếu $f(\textit{lmid})<f(\textit{rmid})$, thì trong $[l,\textit{lmid})$ (phần màu đỏ trong hình dưới) hàm chắc chắn đồng biến, điểm cực đại (chấm xanh lá trong hình dưới) chắc chắn không nằm trong khoảng này, có thể loại bỏ khoảng này; tuy nhiên, không thể loại trừ khả năng điểm cực đại nằm ở bên phải $\textit{rmid}$, nên không thể loại bỏ thêm khoảng nào nữa. Ngược lại cũng tương tự.

![](images/ternary.svg)

Tính đúng đắn của tìm kiếm tam phân không phụ thuộc vào cách chọn cụ thể của $\textit{lmid}$ và $\textit{rmid}$, chỉ cần đảm bảo chúng là hai điểm khác nhau trong đoạn, thông thường có thể chọn hai điểm chia ba. Tuy nhiên, cách chọn chúng sẽ ảnh hưởng đến hiệu quả của tìm kiếm tam phân. Mỗi thao tác đều loại bỏ một trong hai khoảng ở hai bên, vì vậy cũng có thể chọn hai điểm chia nằm gần điểm giữa để tăng kích thước khoảng có thể loại bỏ. Nếu lấy $\textit{mid}\pm\delta$ với $\delta>0$ đủ nhỏ, lúc này việc so sánh giá trị hàm tương đương với xét dấu của đạo hàm xấp xỉ $\dfrac{f(\textit{mid}+\delta)-f(\textit{mid}-\delta)}{2\delta}$. Do các hàm gặp trong lập trình thi đấu thường có tính trơn tốt, nên dựa vào đó có thể phán đoán sơ bộ điểm cực trị nằm ở phía nào của $\textit{mid}$, từ đó đạt được hiệu quả gần bằng phương pháp nhị phân.

### Cài đặt

Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm}\operatorname{TernarySearch}(f,l,r):\\
\textbf{Input. } \text{Hàm đơn đỉnh } f(x) \text{ và miền xác định } [l,r].  \\
\textbf{Output. } \text{Điểm cực đại }x^*\text{, với sai số tối đa }\varepsilon\text{, và giá trị } f(x^*). \\
\textbf{Method. } \\
\begin{array}{ll}
1 & \textbf{while } r - l > \varepsilon\\
2 & \qquad \textit{mid}\gets (l+r)/2\\
3 & \qquad \textit{lmid}\gets \textit{mid} - \varepsilon / 3 \\
4 & \qquad \textit{rmid}\gets \textit{mid} + \varepsilon / 3 \\
5 & \qquad \textbf{if } f(\textit{lmid}) < f(\textit{rmid}) \\
6 & \qquad \qquad l\gets \textit{lmid} \\
7 & \qquad \textbf{else } \\
8 & \qquad \qquad r\gets \textit{rmid} \\
9 & x^* \gets (l+r)/2 \\
10& \textbf{return } x^*,~ f(x^*)
\end{array}
\end{array}
$$

???+ tip "Cách chọn điểm chia"
    Trong code, điểm chia được chọn là $\textit{mid} \pm \varepsilon / 3$ để đảm bảo điểm chia luôn nằm giữa $l$ và $r$ hiện tại, từ đó tránh rơi vào vòng lặp vô hạn.

???+ info "Trường hợp số nguyên"
    Nếu miền xác định của hàm $f(x)$ là số nguyên, thì cả phương pháp tam phân ở trên và phương pháp tỷ lệ vàng ở phần sau đều nên dừng lại khi $r-l$ rất nhỏ. Đối với trường hợp $r-l$ rất nhỏ, cần tìm điểm cực đại bằng phương pháp duyệt trâu.

### Tối ưu: Phương pháp tỷ lệ vàng

Nếu chi phí của một lần gọi $f(x)$ rất cao, cần giảm hơn nữa số lần gọi $f(x)$, có thể cải thiện hằng số của tìm kiếm tam phân thông qua phương pháp tỷ lệ vàng (golden-section search). Đây cũng là một nội dung quan trọng trong phương pháp tối ưu hóa do Hoa La Canh đề xuất.

Trong tìm kiếm tam phân, mỗi vòng lặp cần hai lần gọi hàm, và sau một vòng lặp độ dài đoạn tối đa giảm xuống còn $1/2$ ban đầu. Điều này có nghĩa là, để đạt được độ chính xác $\varepsilon$, cần ít nhất

$$
2\log_2\dfrac{r-l}{\varepsilon}
$$

lần gọi hàm. Đây là kết quả tốt nhất mà tìm kiếm tam phân có thể đạt được. Nếu chọn các điểm chia khác, chẳng hạn hai điểm chia ba, thì số lần gọi hàm sẽ tăng thêm nữa, vì sau mỗi vòng lặp đoạn thu hẹp chậm hơn.

Ý tưởng cải tiến của phương pháp tỷ lệ vàng là tái sử dụng các điểm chia đã tính trước đó. Như vậy, ngoại trừ vòng lặp đầu tiên cần hai lần gọi hàm, các vòng lặp còn lại chỉ cần một lần gọi hàm. Đặt tỷ lệ vàng là

$$
\phi = \dfrac{\sqrt{5}-1}{2} \approx 0.618.
$$

Ở mỗi vòng lặp, hai điểm chia được chọn là hai điểm tỷ lệ vàng bên trái và bên phải:

$$
m^l = \phi l +(1-\phi)r,~m^r = (1-\phi)l+\phi r.
$$

Điểm tỷ lệ vàng chia đoạn thẳng có cấu trúc tự đồng dạng (self-similar). Tức là, $m^l$ là điểm tỷ lệ vàng bên trái của đoạn $[l,r]$, đồng thời cũng là điểm tỷ lệ vàng bên phải của đoạn $[l,m^r]$. Lợi ích của việc chọn điểm chia như vậy là trong các điểm chia được chọn ở vòng lặp thứ $k>1$, luôn có một điểm đã được tính rồi và có thể tái sử dụng trực tiếp kết quả tính toán.

![](./images/golden-section-search.svg)

Sau khi chọn điểm chia như vậy, để đạt được độ chính xác $\varepsilon$, chỉ cần

$$
1 + \log_{\phi^{-1}}\dfrac{r-l}{\varepsilon} \approx 1 + 1.44\log_2\dfrac{r-l}{\varepsilon}
$$

lần gọi hàm. Về mặt tiệm cận, số lần gọi hàm ít hơn.

Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm}\operatorname{GoldenSectionSearch}(f,l,r):\\
\textbf{Input. } \text{Hàm đơn đỉnh } f(x) \text{ và miền xác định } [l,r].  \\
\textbf{Output. } \text{Điểm cực đại }x^*\text{, với sai số tối đa }\varepsilon\text{, và giá trị } f(x^*). \\
\textbf{Method. } \\
\begin{array}{ll}
1 & \textit{lmid} \gets \phi l + (1-\phi)r \\
2 & \textit{rmid} \gets (1-\phi)l + \phi r \\
3 & \textit{lval} \gets f(\textit{lmid}) \\
4 & \textit{rval} \gets f(\textit{rmid}) \\
5 & \textbf{while } r - l > \varepsilon \\
6 & \qquad \textbf{if } \textit{lval} > \textit{rval} \\
7 & \qquad \qquad r \gets \textit{rmid} \\
8 & \qquad \qquad \textit{rmid} \gets \textit{lmid} \\
9 & \qquad \qquad \textit{rval} \gets \textit{lval} \\
10& \qquad \qquad \textit{lmid} \gets \phi l + (1-\phi)r \\
11& \qquad \qquad \textit{lval} \gets f(\textit{lmid}) \\
12& \qquad \textbf{else} \\
13& \qquad \qquad l \gets \textit{lmid} \\
14& \qquad \qquad \textit{lmid} \gets \textit{rmid} \\
15& \qquad \qquad \textit{lval} \gets \textit{rval} \\
16& \qquad \qquad \textit{rmid} \gets (1-\phi)l + \phi r \\
17& \qquad \qquad \textit{rval} \gets f(\textit{rmid}) \\
18& x^* \gets (l+r)/2 \\
19& \textbf{return }x^*,~f(x^*)
\end{array}
\end{array}
$$

### Bài tập ví dụ

???+ note "[Luogu P3382 - Tìm kiếm tam phân](https://www.luogu.com.cn/problem/P3382)"
    Cho một hàm bậc $N$ và phạm vi $[l, r]$, tìm giá trị $x$ duy nhất sao cho hàm đồng biến trên $[l, x]$ và nghịch biến trên $[x, r]$.

??? note "Hướng giải quyết"
    Bài toán yêu cầu tìm giá trị của biến số khi hàm bậc $N$ đạt giá trị lớn nhất trên $[l, r]$, hiển nhiên có thể dùng tìm kiếm tam phân. Cài đặt dưới đây sử dụng hai điểm chia ba, và cập nhật đầu mút của đoạn tới điểm chia thực tế được so sánh; khi độ dài đoạn đủ nhỏ thì in ra điểm giữa của đoạn.

??? note "Code tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/basic/code/binary/binary_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/basic/code/binary/binary_1.py"
        ```

### Bài tập luyện tập

-   [UVa 1476 - Error Curves](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=447&page=show_problem&problem=4222)
-   [UVa 10385 - Duathlon](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=15&page=show_problem&problem=1326)
-   [UOJ 162 -【Tập huấn Thanh Hoa 2015】Kiểm tra bóng đèn](https://uoj.ac/problem/162)
-   [Luogu P7579 -「RdOI R2」Cân nặng (weigh)](https://www.luogu.com.cn/problem/P7579)

## Quy hoạch phân số

Xem: [Quy hoạch phân số](../misc/frac-programming.md)

Quy hoạch phân số thường được mô tả như bài toán sau: mỗi vật phẩm có hai thuộc tính $c_i$, $d_i$, yêu cầu chọn ra một số vật phẩm theo một cách nào đó sao cho $\dfrac{\sum{c_i}}{\sum{d_i}}$ lớn nhất hoặc nhỏ nhất.

Các ví dụ kinh điển gồm có chu trình tỷ lệ tối ưu, cây khung tỷ lệ tối ưu, v.v.

Quy hoạch phân số có thể được giải quyết bằng phương pháp nhị phân.

## Tài liệu tham khảo và chú thích

-   [Ternary search - Wikipedia](https://en.wikipedia.org/wiki/Ternary_search)
-   [Golden-section search - Wikipedia](https://en.wikipedia.org/wiki/Golden-section_search)
-   [Ternary search - CP Algorithms](https://cp-algorithms.com/num_methods/ternary_search.html)
