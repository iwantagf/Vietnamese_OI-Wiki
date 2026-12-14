author: codewasp942

??? tip "Gợi ý"
    Bài viết này không liên quan nhiều đến các bài viết khác trong mục "Đại số tuyến tính". Tuy nhiên, tác giả cho rằng việc trình bày bản chất của đại số tuyến tính, truy nguyên nguồn gốc và mối liên hệ giữa các khái niệm, giúp người đọc có một cái nhìn sơ bộ nhưng có hệ thống về đại số tuyến tính là điều thực sự cần thiết.

Từ hàng nghìn năm trước, người xưa đã ứng dụng hệ phương trình tuyến tính để giải quyết vấn đề, và cho đến ngày nay, đại số tuyến tính vẫn được ứng dụng rộng rãi.

Đại số tuyến tính bắt nguồn từ sự quan sát của con người. Người ta nhận thấy rằng nhiều đối tượng đều sở hữu những tính chất tương tự nhau, chẳng hạn như:

-   Lực có thể phân tích và tổng hợp.

-   Với mọi $k,x_0$ bất kỳ, $k \sin (x-x_0)$ có thể phân tích thành $k_1\sin x + k_2\cos x$.

Những tính chất này liên quan đến **tỉ lệ (co giãn)**, **phân tích**, **chồng chất (cộng gộp)**, v.v. của đối tượng được mô tả. Đại số tuyến tính trừu tượng hóa những tính chất này ra khỏi các đối tượng cụ thể để nghiên cứu như một môn khoa học độc lập. Trong OI, kiến thức đại số tuyến tính có thể dùng trực tiếp để giải bài, cũng có thể dùng để tối ưu thuật toán, cấu trúc dữ liệu, v.v. Ví dụ:

-   Dùng Heavy-Light Decomposition (HLD) duy trì cơ sở tuyến tính để tìm tổng XOR lớn nhất trên đường đi

-   Sử dụng định lý Ma trận - Cây (Matrix-Tree Theorem) để chuyển bài toán đếm số cây khung của đồ thị thành bài toán tính định thức của ma trận

-   Dùng lũy thừa ma trận (nhân ma trận nhanh) để tối ưu công thức truy hồi
