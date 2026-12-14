author: Lyccrius, AtomAlpaca

## Tổng quan

Đôi khi chúng ta gặp những bài toán thoạt nhìn rất phù hợp để xử lý bằng Mo's Algorithm, nhưng mỗi lần chuyển trạng thái lại không phải $O(1)$. Khi đó, việc sử dụng trực tiếp Mo's Algorithm dù có điều chỉnh kích thước khối vẫn sẽ dẫn đến độ phức tạp không đạt yêu cầu.

Lúc này, nếu đóng góp của mỗi lần chuyển trạng thái vào đáp án có thể tách thành hiệu, chúng ta có thể tách riêng các lần chuyển này ra và xử lý ngoại tuyến (offline), rồi dùng thuật toán khác để xử lý hàng loạt.

Ta ký hiệu $f(x, l, r)$ là đóng góp của $x$ đối với đoạn $[l, r]$.

Ví dụ, khi mở rộng đoạn hiện tại $[l, r]$ sang $[l, r + 1]$, ta cần tính $f(a_{r + 1}, l, r)$. Nếu có thể tách hiệu, ta viết thành $f(a_{r + 1}, 1, r) - f(a_{r + 1}, 1, l - 1)$, trong đó số hạng thứ nhất có thể tiền xử lý với mỗi $r$, còn số hạng thứ hai có thể lưu ngoại tuyến vào vị trí $l - 1$ tương ứng, rồi duyệt từ nhỏ đến lớn và xử lý bằng Đường quét (Sweep Line). Các hướng chuyển trạng thái khác cũng có thể xử lý tương tự.

Thuật toán kết hợp trên nền Mo's Algorithm (vốn đã là một thuật toán ngoại tuyến) bằng cách tiếp tục đưa các phép chuyển trạng thái ra xử lý ngoại tuyến một lần nữa được gọi là Mo's Algorithm ngoại tuyến bậc hai (Mo's Secondary Offline).

Chúng ta hãy cùng tìm hiểu qua các bài toán thực tế.

## Bài tập ví dụ

???+ note "[Luogu P5047 \[Ynoi2019 模拟赛\] Yuno loves sqrt technology II](https://www.luogu.com.cn/problem/P5047)"
    Cho một dãy $a$ độ dài $n$ và $m$ truy vấn, mỗi truy vấn yêu cầu tính số lượng nghịch thế trong một đoạn.
    
    Giới hạn dữ liệu: $1 \leq n,m \leq 10^5$, $0 \leq a_i \leq 10^9$.

Nếu dùng Mo's Algorithm trực tiếp thì mỗi lần chuyển trạng thái mất ít nhất $O(\log n)$. Thông tin cần thiết ở mỗi lần chuyển là «thứ hạng của một số trong một đoạn nào đó», mà thông tin này có thể tách hiệu theo đoạn, do đó ta nghĩ đến Mo's Algorithm ngoại tuyến bậc hai.

Khi mở rộng $[l, r]$ thành $[l, r + 1]$, ta cần tìm xem trong đoạn $[l, r]$ có bao nhiêu số lớn hơn $a_{r + 1}$.
Ta dùng $f(x, r)$ để biểu thị số lượng phần tử lớn hơn $a_x$ trong đoạn $[1, r]$, và $g(x, r)$ để biểu thị số lượng phần tử nhỏ hơn $a_x$ trong đoạn $[1, r]$. Khi đó lượng thay đổi của đáp án có thể viết thành $f(r + 1, r) - f(r + 1, l - 1)$.

Tương tự, lượng thay đổi khi thu hẹp $[l, r]$ về $[l, r - 1]$ có thể viết thành $-f(r, r - 1) + f(r, l - 1)$; khi mở rộng $[l, r]$ thành $[l - 1, r]$ có thể viết thành $g(l - 1, r) - g(l - 1, l - 2)$; khi thu hẹp $[l, r]$ về $[l + 1, r]$ có thể viết thành $- g(l, r) + g(l, l - 1)$.

Đối với các số hạng $f(x, x - 1)$ và $g(x, x - 1)$ trong các công thức trên, ta có thể tiền xử lý trong thời gian $O(n \log n)$ bằng Cây chỉ số nhị phân (Fenwick Tree / BIT); còn đối với các số hạng $f(x, p)$ và $g(x, p)$ còn lại, ta lưu ngoại tuyến $x$ vào vị trí $p$ để xử lý hàng loạt.

Ở đây có một mẹo tối ưu bộ nhớ: ta nhận thấy khi xử lý mỗi truy vấn, các $x$ được lưu ngoại tuyến tại $p$ tạo thành một đoạn liên tiếp, vì vậy ta không cần lưu từng bước di chuyển một mà chỉ cần lưu cả đoạn được điều chỉnh là đủ. Nhờ đó, độ phức tạp bộ nhớ giảm từ tổng số lần di chuyển $O(n\sqrt{m})$ xuống còn số lượng truy vấn $O(m)$.

Bây giờ ta xử lý bài toán thu được sau bước ngoại tuyến bậc hai: thêm phần tử vào một tập hợp và truy vấn thứ hạng của một số trong tập hợp đó. Tổng số lần di chuyển đầu mút của Mo's Algorithm là $O(n\sqrt{m})$, trong khi mảng chỉ có độ dài $O(n)$, vì vậy ta dùng chia khối trên miền giá trị với độ phức tạp chèn $O(\sqrt{n})$ và truy vấn $O(1)$ để giải quyết bài toán này.

Đến đây, ta đã giải quyết bài toán với độ phức tạp thời gian $O(n \sqrt{m} + n \sqrt{n})$ và độ phức tạp không gian $O(n + m)$.

Cuối cùng, cần lưu ý rằng những gì ta tính được là lượng thay đổi của đáp án ở mỗi bước chứ không phải bản thân đáp án, nên cần tính mảng cộng dồn (Prefix Sum) trên chúng mới thu được đáp án cuối cùng.

??? note "Mã nguồn minh họa"
    ```cpp
    --8<-- "docs/misc/code/mo-algo-secondary-offline/mo-algo-secondary-offline_1.cpp"
    ```

???+ note "[Luogu P5501 \[LnOI2019\] 来者不拒，去者不追](https://www.luogu.com.cn/problem/P5501)"
    Nhiều lần truy vấn tổng «giá trị Abbi» của tất cả các số trong đoạn $[l, r]$.
    
    Giá trị Abbi được định nghĩa như sau: nếu $a_i$ là số nhỏ thứ $k$ trong đoạn truy vấn $[l, r]$, thì «giá trị Abbi» của nó bằng $ka_i$.

Ta có thể đặt $f(x, r)$ là tổng các số lớn hơn $a_x$ trong đoạn $[1, r]$, và $g(x, r)$ là số lượng các số lớn hơn $a_x$ trong đoạn $[1, r]$. Khi đó, khi dịch chuyển đầu mút phải sang phải, đóng góp tạo ra là $f(r, r - 1) - f(r, l - 1) + a_r(r - l + 1 - (g(r, r - 1) - g(r, l - 1)))$. Các hướng khác có thể viết tương tự, không trình bày lại ở đây.

Trong công thức trên, $f(r, r - 1)$ và $g(r, r - 1)$ vẫn có thể tiền xử lý, các số hạng còn lại được lưu ngoại tuyến vào đầu mút kia và xử lý bằng Đường quét (Sweep Line). Bài toán cần xử lý vẫn là $O(n)$ lần chèn và $O(n\sqrt{m})$ lần truy vấn thứ hạng, nên cũng dùng chia khối trên miền giá trị để giải quyết.

??? note "Mã nguồn minh họa"
    ```cpp
    --8<-- "docs/misc/code/mo-algo-secondary-offline/mo-algo-secondary-offline_2.cpp"
    ```
