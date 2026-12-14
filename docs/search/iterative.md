## Định nghĩa

Tìm kiếm sâu dần (Iterative Deepening) là một dạng tìm kiếm theo chiều sâu (DFS) **giới hạn độ sâu tìm kiếm ở mỗi lần chạy**.

## Giải thích

Bản chất của tìm kiếm sâu dần vẫn là tìm kiếm theo chiều sâu (DFS), chỉ khác ở chỗ trong quá trình tìm kiếm có mang theo một tham số độ sâu $d$; khi $d$ đạt đến độ sâu đã thiết lập thì trả về, thường được dùng để tìm nghiệm tối ưu. Nếu một lần tìm kiếm không tìm thấy nghiệm hợp lệ, ta tăng độ sâu đã thiết lập lên 1 và bắt đầu lại từ gốc.

Đã là để tìm nghiệm tối ưu, tại sao không dùng BFS? Ta biết rằng nền tảng của BFS là một hàng đợi (queue), mà độ phức tạp không gian của hàng đợi rất lớn; khi số lượng trạng thái nhiều hoặc kích thước của từng trạng thái lớn, BFS dùng hàng đợi sẽ bộc lộ nhược điểm. Thực chất, tìm kiếm sâu dần giống như việc cài đặt BFS bằng phương pháp DFS, độ phức tạp không gian của nó tương đối nhỏ.

Khi cây tìm kiếm có nhiều nhánh, mỗi khi tăng thêm một tầng, độ phức tạp tìm kiếm sẽ tăng bùng nổ theo cấp số nhân; lúc này, độ phức tạp của việc tìm kiếm lặp lại ở các tầng trước gần như có thể bỏ qua, do đó tìm kiếm sâu dần có thể xem gần đúng như BFS.

## Quá trình

Trước tiên thiết lập một độ sâu tương đối nhỏ làm biến toàn cục rồi thực hiện DFS. Mỗi lần đi vào một lời gọi DFS, tăng độ sâu hiện tại lên 1; khi thấy $d$ lớn hơn độ sâu đã thiết lập $\textit{limit}$ thì trả về. Nếu tìm thấy đáp án trong lúc tìm kiếm thì có thể quay lui ngay, đồng thời có thể ghi lại đường đi trong quá trình quay lui. Nếu không tìm thấy đáp án, quay trở lại điểm vào hàm, tăng độ sâu đã thiết lập và tiếp tục tìm kiếm.

???+ note "Cài đặt (Mã giả)"
    ```text
    IDDFS(u,d)
        if d>limit
            return
        else
            for each edge (u,v)
                IDDFS(v,d+1)
    return
    ```

## Lưu ý

Trong đa số các bài toán, tìm kiếm theo chiều rộng (BFS) vẫn khá thuận tiện và dễ kiểm tra trùng lặp. Khi nhận thấy tìm kiếm theo chiều rộng không đủ tốt về mặt không gian bộ nhớ và bài toán yêu cầu tìm nghiệm tối ưu, ta nên cân nhắc sử dụng tìm kiếm sâu dần.
