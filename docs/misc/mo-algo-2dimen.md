Mo's Algorithm 2 chiều, đúng như tên gọi, là thuật toán mà mỗi trạng thái có bốn hướng có thể mở rộng.

Mỗi lần di chuyển con trỏ trong Mo's Algorithm 2 chiều cần thao tác với một hàng hoặc một cột các phần tử; cách cài đặt cụ thể tương tự như Mo's Algorithm 1 chiều thông thường nên không nhắc lại ở đây. Phần này sẽ tập trung vào việc chọn kích thước khối.

## Chọn kích thước khối

Ký hiệu số lượng truy vấn là $q$, tọa độ góc trên bên trái của ma trận hiện tại là $(x_1,\ y_1)$, tọa độ góc dưới bên phải là $(x_2,\ y_2)$, và chọn kích thước khối là $B$.

Khi đó con trỏ $x_1$ di chuyển $\Theta(q\cdot B)$ lần, còn con trỏ $y_2$ di chuyển $\Theta(n^4\cdot B^{-3})$ lần.

Do đó chỉ cần cho $q\cdot B=n^4\cdot B^{-3}$, tức là $B=n\cdot q^{-\frac 14}$.

Lưu ý rằng kết quả tính $B$ theo cách này **có thể bằng $0$**, **cần chú ý xử lý trường hợp đặc biệt**.

Cuối cùng, độ phức tạp thời gian của phần tính toán là $\Theta(n^2\cdot q^{\frac 34})$, cộng thêm quá trình sắp xếp các truy vấn, tổng độ phức tạp thời gian là $\Theta(n^2\cdot q^{\frac 34}+q\log q)$.

## Bài tập ví dụ 1

???+ note "[BZOJ 2639 Tính toán hình chữ nhật](https://hydro.ac/p/bzoj-P2639)"
    Cho một ma trận kích thước $n\times m$, mỗi phần tử của ma trận là một số nguyên. Sau đó có $q$ truy vấn, mỗi truy vấn hỏi trọng số của một ma trận con. Trọng số của ma trận được định nghĩa như sau: với một số nguyên $x$, nếu nó xuất hiện $p$ lần trong ma trận đó thì nó đóng góp $p^2$ vào trọng số của ma trận.
    
    Giới hạn dữ liệu: $1\leq n,\ m\leq 200$, $0\leq q\leq 10^5$, $|$ giá trị phần tử ma trận $| \leq 2\times 10^9$.

??? note "Ý tưởng giải"
    Trước tiên cần rời rạc hóa, sau đó khi thực hiện Mo's Algorithm 2 chiều chỉ cần dùng một mảng để ghi lại số lần xuất hiện hiện tại của mỗi giá trị là được.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/mo-algo-2dimen/mo-algo-2dimen_1.cpp"
    ```

## Bài tập ví dụ 2

???+ note "[Luogu P1527 \[Đội tuyển quốc gia\] Phép nhân ma trận](https://www.luogu.com.cn/problem/P1527)"
    Cho một ma trận kích thước $n\times n$ và $q$ truy vấn, mỗi truy vấn hỏi phần tử nhỏ thứ $k$ trong một hình chữ nhật con.
    
    Giới hạn dữ liệu: $1\leq n\leq 500$, $1\leq q\leq 6\times 10^4$, $0\leq a_{i,j}\leq 10^9$.

Trước hết, giống như bài trước, cần rời rạc hóa toàn bộ ma trận. Tuy nhiên cần lưu ý rằng, ở bài này ngoài việc chia khối trên dữ liệu, còn cần chia khối trên miền giá trị của các số thì mới có thể tìm ra đáp án.

Ở đây cũng cần dùng tối ưu hóa sắp xếp chẵn lẻ (odd-even sorting), xem chi tiết tại [Thuật toán Mo's Algorithm thông thường](../misc/mo-algo.md#tối-ưu-hóa-mos-algorithm-thông-thường).

Trong bài này, giới hạn thời gian không quá rộng rãi, cần chú ý tối ưu hằng số thời gian trong code. Giá trị kích thước khối tính được nhìn chung khá nhỏ: khi $n,\ q$ đều đạt giá trị lớn nhất thì kích thước khối vào khoảng $11$, có thể đặt trực tiếp thành hằng số để tiết kiệm thời gian chạy.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/mo-algo-2dimen/mo-algo-2dimen_2.cpp"
    ```
