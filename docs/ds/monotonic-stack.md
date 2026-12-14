## Giới thiệu

Ngăn xếp đơn điệu (Monotonic Stack) là gì? Đúng như tên gọi, ngăn xếp đơn điệu là cấu trúc ngăn xếp thỏa mãn tính đơn điệu. So với hàng đợi đơn điệu (Monotonic Queue), các phần tử của nó chỉ vào và ra từ một đầu.

Để thuận tiện cho việc mô tả, các ví dụ và mã giả dưới đây lấy việc duy trì một ngăn xếp đơn điệu tăng gồm các số nguyên làm ví dụ.

## Quá trình

### Chèn phần tử

Khi chèn một phần tử vào ngăn xếp đơn điệu, để duy trì tính đơn điệu của ngăn xếp, cần phải đẩy (pop) ra số lượng phần tử ít nhất sao cho sau khi chèn phần tử đó vào đỉnh ngăn xếp thì toàn bộ ngăn xếp vẫn thỏa mãn tính đơn điệu.

Ví dụ, các phần tử trong ngăn xếp từ trên xuống dưới là $\{0,11,45,81\}$.

![](images/monotonic-stack-before.svg)

Khi chèn phần tử $14$, để đảm bảo tính đơn điệu cần lần lượt đẩy ra các phần tử $0,11$, sau thao tác ngăn xếp trở thành $\{14,45,81\}$.

![](images/monotonic-stack-after.svg)

Mô tả bằng mã giả như sau:

???+ note "Cài đặt"
    ```text
    insert x
    while !sta.empty() && sta.top()<x
        sta.pop()
    sta.push(x)
    ```

### Sử dụng

Đương nhiên là đọc một phần tử từ đỉnh ngăn xếp, phần tử này thỏa mãn một đầu của tính đơn điệu.

Trong ví dụ trên, phần tử lấy ra chính là giá trị nhỏ nhất trong ngăn xếp.

## Ứng dụng

??? note "[POJ3250 Bad Hair Day](http://poj.org/problem?id=3250)"
    Có $N$ con bò xếp thành một hàng từ trái sang phải, mỗi con bò có chiều cao $h_i$. Đặt $c_i$ là số con bò nằm giữa con bò thứ $i$ từ trái sang và con bò «đầu tiên bên phải nó có chiều cao $≥h_i$», hãy tính $\sum_{i=1}^{N} c_i$.

Đây là ứng dụng cơ bản của ngăn xếp đơn điệu: ghi lại vị trí mỗi con bò bị đẩy ra, nếu chưa từng bị đẩy ra thì lấy đầu mút xa nhất, xử lý thêm một chút là có thể tính được kết quả bài toán yêu cầu.

Ngoài ra, ngăn xếp đơn điệu cũng có thể dùng để giải bài toán RMQ ngoại tuyến (offline).

Chúng ta có thể sắp xếp tất cả các truy vấn theo đầu mút phải, sau đó mỗi lần quét trên dãy từ trái sang phải đến đúng đầu mút phải của truy vấn hiện tại, đồng thời chèn các phần tử quét được vào ngăn xếp đơn điệu. Như vậy, mỗi khi trả lời truy vấn, các giá trị được lưu trong ngăn xếp đơn điệu đều là những điểm quyết định có vị trí $\le r$ có khả năng trở thành đáp án, và các phần tử này thỏa mãn tính chất đơn điệu. Lúc này, phần tử đầu tiên trên ngăn xếp đơn điệu có vị trí $\ge l$ chính là đáp án của truy vấn hiện tại; quá trình này có thể thực hiện bằng tìm kiếm nhị phân. Độ phức tạp thời gian của việc dùng ngăn xếp đơn điệu giải bài toán RMQ là $O(q\log q + q\log n)$, độ phức tạp không gian là $O(n)$.

## Bài tập

-   [Luogu P5788【Mẫu】Ngăn xếp đơn điệu](https://www.luogu.com.cn/problem/P5788)
-   [Luogu P1901 Trạm phát sóng](https://www.luogu.com.cn/problem/P1901)
