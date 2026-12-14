author: ouuan, Ir1d, Marcythm, Xeonacid

## Cách chia khối trên cây

Có thể tham khảo [Mo's Algorithm trên cây thực thụ](../misc/mo-algo-on-tree.md).

Cũng có thể tham khảo [Blog của ouuan / Giải thích chi tiết Mo's Algorithm, Mo's Algorithm có chỉnh sửa, Mo's Algorithm trên cây / Mo's Algorithm trên cây](https://ouuan.github.io/莫队、带修莫队、树上莫队详解/#树上莫队).

Mo's Algorithm trên cây cũng có thể tham khảo hai bài viết trên.

## Ứng dụng của chia khối trên cây

Ngoài việc áp dụng cho Mo's Algorithm, chia khối trên cây còn có thể được vận dụng linh hoạt vào một số bài toán trên cây. Tuy nhiên, những bài toán có thể giải bằng chia khối trên cây thường có cách làm tối ưu hơn, nên các bài tập liên quan khá ít.

Nhân tiện nhắc thêm, cách làm chia khối trên cây cho bài «Cây em gái của gty» có thể bị đánh trượt bởi đồ thị hình sao (star graph).

### [BZOJ4763 Tuyết Huy](https://hydro.ac/p/bzoj-P4763)

Đầu tiên tiến hành chia khối trên cây, sau đó với điểm then chốt (key node) của mỗi khối, tiền xử lý bitset các màu trên đường đi từ nó đến mỗi điểm then chốt tổ tiên của nó, cũng như tổ tiên là điểm then chốt gần nhất của mỗi điểm then chốt. Độ phức tạp là $O(n\sqrt n+\frac{nc}{32})$, trong đó $n\sqrt n$ là độ phức tạp của việc nhảy vét cạn lên trên từ mỗi điểm then chốt, còn $\frac{nc}{32}$ là độ phức tạp lưu trữ $O(n)$ `bitset`.

Khi trả lời truy vấn, đầu tiên từ các đầu mút của đường đi nhảy vét cạn đến điểm then chốt của khối chứa nó, rồi từ điểm then chốt của khối đó nhảy lên từng khối một cho đến khối chứa $lca$, sau đó nhảy vét cạn tiếp đến $lca$. Các `bitset` giữa các điểm then chốt đã được tiền xử lý, phần còn lại được tính trong quá trình nhảy vét cạn. Độ phức tạp mỗi truy vấn là $O(\sqrt n+\frac c{32})$, trong đó $\sqrt n$ là độ phức tạp của việc nhảy vét cạn trong khối và nhảy lên giữa các khối, còn $O(\frac c{32})$ là độ phức tạp hợp nhất kết quả tiền xử lý với kết quả nhảy vét cạn. Đếm số lượng màu có thể dùng `count()` của `bitset`, tìm $\operatorname{mex}$ có thể dùng `_Find_first()` của `bitset`.

Vì vậy, tổng độ phức tạp là $O((n+m)(\sqrt n+\frac c{32}))$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/tree-decompose/tree-decompose_1.cpp"
    ```

### [BZOJ4812 Yuno đánh bài Poker](https://hydro.ac/p/bzoj-P4812)

Bài này về cơ bản giống hệt bài trước, điểm khác biệt duy nhất là cách tính đáp án sau khi có được `bitset`.

~~Do BZOJ tính tổng thời gian chạy của tất cả các test, khó bị chặn, nên có thể dùng `_Find_next()` để qua ải.~~

Lời giải chuẩn là tính gộp mỗi $16$ bit một lần, tiền xử lý trước cho $2^{16}$ trường hợp có thể xảy ra về số lượng bit $1$ liên tiếp ở bậc cao, số lượng bit $1$ liên tiếp ở bậc thấp và đóng góp ở phần giữa. Chỉ có điều làm vậy phải tự cài đặt `bitset` bằng tay, vì `bitset` của thư viện chuẩn không thể lấy ra $16$ bit bất kỳ……

Code có thể tham khảo [bài viết blog này](https://www.cnblogs.com/FallDream/p/bzoj4763.html).
