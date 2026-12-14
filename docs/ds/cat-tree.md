author: ChungZH, billchenchina, Chrogeek, Early0v0, ethan-enhe, HeRaNO, hsfzLZH1, iamtwz, Ir1d, konnyakuxzy, luoguojie, Marcythm, orzAtalod, StudyingFather, wy-luke, Xeonacid, CCXXXI, chenryang, chenzheAya, CJSoft, cjsoft, countercurrent-time, DawnMagnet, Enter-tainer, GavinZhengOI, Haohu Shen, Henry-ZHR, hjsjhn, hly1204, jaxvanyang, Jebearssica, kenlig, ksyx, megakite, Menci, moon-dim, NachtgeistW, onelittlechildawa, ouuan, shadowice1984, shawlleyw, shuzhouliu, SukkaW, Tiphereth-A, x2e6, Ycrpro, yifan0305, zeningc, hcx2012Git, karsl-program

## Giới thiệu

Như chúng ta đã biết, Cây phân đoạn (Segment Tree) có thể hỗ trợ truy vấn nhanh tổng hợp thông tin trên một đoạn, chẳng hạn như tổng đoạn con lớn nhất, tổng đoạn, tích liên tiếp các ma trận trên đoạn, v.v.

Tuy nhiên, có một vấn đề là các truy vấn đoạn trên Cây phân đoạn thông thường có thể vẫn hơi chậm trong mắt một số người ra đề khắt khe.

Việc dựng Cây phân đoạn cần $O(n)$ lần gộp, mỗi lần truy vấn đoạn cần $O(\log{n})$ lần gộp. Khi truy vấn tổng đoạn thì vẫn có thể chấp nhận được, nhưng với phép nhân ma trận trên đoạn, một lần gộp (tức là một phép nhân ma trận) có độ phức tạp lên tới $O(k^3)$; ngay cả khi chỉ thực hiện $O(\log{n})$ lần gộp, đôi khi thời gian chạy vẫn không thể chấp nhận được.

Cái gọi là «Cây Mèo» (Cat Tree) chính là một loại Cây phân đoạn tĩnh không hỗ trợ cập nhật mà chỉ hỗ trợ truy vấn đoạn nhanh. Phương pháp này chỉ thực sự có giá trị rõ rệt khi số lượng truy vấn lớn ($m=\Omega(n)$).

Việc xây dựng một Cây phân đoạn tĩnh như vậy cần $O(n\log{n})$ thao tác gộp, nhưng đổi lại mỗi lần truy vấn chỉ cần $O(1)$ thao tác gộp.

Khi xử lý các thông tin có chi phí gộp đắt đỏ như phép nhân ma trận, sử dụng Cat Tree có thể giảm độ phức tạp mỗi lần truy vấn từ $O(k^3 \log n)$ xuống $O(k^3)$.

Lưu ý rằng, đối với bài toán truy vấn cơ sở tuyến tính (linear basis) trên đoạn tĩnh, mặc dù Cat Tree có thể tối ưu độ phức tạp so với cơ sở tuyến tính trên đoạn cài đặt bằng Cây phân đoạn thông thường, nhưng vẫn có một cách làm tối ưu hơn về cả thời gian lẫn không gian: [Cơ sở tuyến tính tiền tố](../math/linear-algebra/basis.md#mở-rộng-cơ-sở-tuyến-tính-tiền-tố). Hơn nữa, Cây phân đoạn thông thường có thể xử lý bài toán cơ sở tuyến tính trên đoạn động, còn đối với truy vấn cơ sở tuyến tính trên đoạn tĩnh, Cat Tree không chỉ cài đặt phức tạp hơn, không phải lời giải tối ưu, mà về mặt chức năng cũng không có gì khác biệt.

## Nguyên lý

Khi truy vấn tổng hợp thông tin của đoạn $[l,r]$, ta tìm LCA của nút đại diện cho $[l,l]$ và nút đại diện cho $[r,r]$ trên Cây phân đoạn. Giả sử đoạn mà nút $p$ này đại diện là $[L,R]$, ta sẽ phát hiện ra một số tính chất rất thú vị:

1.  Đoạn $[L,R]$ chắc chắn chứa đoạn $[l,r]$. Điều này hiển nhiên vì nó vừa là tổ tiên của $l$ vừa là tổ tiên của $r$.

2.  Đoạn $[l,r]$ chắc chắn cắt qua trung điểm của $[L,R]$. Do $p$ là LCA của $l$ và $r$, điều này có nghĩa là con trái của $p$ là tổ tiên của $l$ chứ không phải của $r$, còn con phải của $p$ là tổ tiên của $r$ chứ không phải của $l$. Vì vậy, $l$ chắc chắn nằm trong đoạn $[L,\mathit{mid}]$ và $r$ chắc chắn nằm trong đoạn $(\mathit{mid},R]$.

Tận dụng hai tính chất này, độ phức tạp truy vấn có thể giảm xuống còn $O(1)$.

## Cài đặt

Cụ thể, khi dựng cây, đối với một nút trên Cây phân đoạn, giả sử đoạn mà nó đại diện là $(l,r]$.

Khác với Cây phân đoạn truyền thống chỉ lưu tổng của $(l,r]$ tại nút này, chúng ta lưu thêm ở nút này mảng tổng hậu tố (suffix sum) của $(l,\mathit{mid}]$ và mảng tổng tiền tố (prefix sum) của $(\mathit{mid},r]$.

Như vậy độ phức tạp dựng cây là $T(n)=2T(n/2)+O(n)=O(n\log{n})$, tương tự độ phức tạp không gian cũng tăng từ $O(n)$ ban đầu lên thành $O(n\log{n})$.

Dưới đây là phần truy vấn quan trọng nhất.

Nếu đoạn cần truy vấn là $[l,r]$, ta tìm LCA của nút đại diện cho $[l,l]$ và nút đại diện cho $[r,r]$, ký hiệu là $p$.

Theo hai tính chất vừa nêu, $l,r$ nằm bên trong đoạn mà $p$ chứa và chắc chắn cắt qua trung điểm của $p$.

Điều này có nghĩa là ta có thể sử dụng mảng tổng tiền tố và mảng tổng hậu tố bên trong $p$ để tách $[l,r]$ thành $[l,\mathit{mid}]+(\mathit{mid},r]$, qua đó ghép thành đoạn $[l,r]$.

Và quá trình này chỉ cần $O(1)$ thao tác gộp!

Nhưng hình như chúng ta đã bỏ sót điều gì đó?

Độ phức tạp tìm LCA dường như vẫn chưa phải là $O(1)$: tìm trực tiếp (brute force) mất $O(\log{n})$, dùng nâng nhị phân (Binary Lifting) mất $O(\log{\log{n}})$, còn chuyển sang Sparse Table thì chi phí lại quá lớn……

## Dựng cây dạng đống (Heap-style)

Cụ thể, chúng ta đệm thêm phần tử để độ dài dãy thành một lũy thừa nguyên của $2$, sau đó dựng Cây phân đoạn.

Lúc này ta nhận thấy chỉ số LCA của hai nút trên Cây phân đoạn chính là tiền tố chung dài nhất (LCP) trong biểu diễn nhị phân của chỉ số hai nút đó.

Suy nghĩ một chút sẽ thấy trong hệ nhị phân của $x$ và $y$, `lcp(x,y)=x>>digits[x^y]`. (Trong đó `digits[x]` biểu thị số chữ số của $x$ trong hệ nhị phân, tức là $\lfloor \log_2 x \rfloor+1$.)

Vì vậy ta chỉ cần tiền xử lý một mảng `digits` là có thể dễ dàng hoàn thành việc tìm LCA.

Như vậy là ta đã xây dựng xong một Cat Tree.

Do khi dựng cây cần tính mảng cộng dồn (tiền tố và hậu tố), nên đối với loại thông tin có độ phức tạp gộp là $O(k^3)$ như phép nhân ma trận, độ phức tạp dựng cây là $O(n\log n \cdot k^3)$. Trên cơ sở đó, Cat Tree giảm độ phức tạp mỗi lần truy vấn nhân ma trận trên đoạn tĩnh từ $O(k^3 \log n)$ xuống $O(k^3)$, qua đó khi số lần truy vấn lớn ($m=\Omega(n)$), tổng độ phức tạp xử lý $m$ truy vấn được tối ưu từ $O(n \cdot k^3 + m \cdot k^3 \log n)$ xuống $O(n\log n \cdot k^3 + m \cdot k^3)$.

### Tham khảo

-   [Blog của immortalCO](https://immortalco.blog.uoj.ac/blog/2102)
-   [\[Kle77\]](http://ieeexplore.ieee.org/document/1675628/) V. Klee, "Can the Measure of be Computed in Less than O (n log n) Steps?," Am. Math. Mon., vol. 84, no. 4, pp. 284–285, Apr. 1977.
-   [\[BeW80\]](https://www.tandfonline.com/doi/full/10.1080/00029890.1977.11994336) Bentley and Wood, "An Optimal Worst Case Algorithm for Reporting Intersections of Rectangles," IEEE Trans. Comput., vol. C–29, no. 7, pp. 571–577, Jul. 1980.
