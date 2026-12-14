Trang này sẽ giới thiệu ngắn gọn về các ứng dụng của sắp xếp.

## Hiểu đặc điểm của dữ liệu

Sắp xếp giúp hiểu rõ đặc điểm của dữ liệu, thuận tiện cho việc phân tích và trực quan hóa sau này. Ví dụ, nếu từ điển hay thực đơn không được sắp xếp theo một thứ tự nhất định, thời gian để mọi người tìm kiếm nội dung cần thiết sẽ tăng lên đáng kể.

Máy tính cần xử lý dữ liệu quy mô lớn; sau khi sắp xếp, ta có thể thiết kế quy trình xử lý tiếp theo của máy tính dựa trên đặc điểm và nhu cầu của dữ liệu.

## Giảm độ phức tạp thời gian

Sử dụng sắp xếp làm bước tiền xử lý có thể làm giảm độ phức tạp thời gian cần thiết để giải quyết bài toán, thường là sự đánh đổi không gian lấy thời gian. Nếu cần phân tích nhiều lần trên một danh sách đã được sắp xếp, việc chỉ tốn tài nguyên cho một lần sắp xếp là rất xứng đáng, bởi vì mỗi lần phân tích sau đó đều có thể tiết kiệm được rất nhiều thời gian.

???+ note "Ví dụ: Kiểm tra xem trong dãy số cho trước có phần tử nào bằng nhau không"
    Cho một dãy số, bạn cần kiểm tra xem trong đó có các phần tử nào bằng nhau hay không.
    
    Một cách làm ngây thơ là kiểm tra từng cặp số và xét xem cặp số đó có bằng nhau hay không. Độ phức tạp thời gian là $O(n^2)$.
    
    Ta có thể sắp xếp dãy số này trước, sau đó không khó để nhận ra: nếu có hai số bằng nhau, chúng chắc chắn sẽ nằm ở các vị trí liền kề nhau trong dãy số mới. Lúc này, ta chỉ cần duyệt qua dãy số mới một lượt trong $O(n)$.
    
    Tổng độ phức tạp thời gian chính là độ phức tạp của việc sắp xếp $O(n\log n)$.

## Làm bước tiền xử lý cho tìm kiếm

Sắp xếp là công việc tiền xử lý cần thiết cho [Tìm kiếm nhị phân](./binary.md). Khi sử dụng tìm kiếm nhị phân sau khi đã sắp xếp, ta có thể tìm kiếm phần tử chỉ định trong dãy với thời gian $O(\log n)$.
