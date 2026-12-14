Chương này sẽ giới thiệu tư tưởng, các thuật toán phổ biến và tối ưu hóa của thuật toán ngoại tuyến (Offline Algorithm).

Thuật toán ngoại tuyến được thiết kế dựa trên giả định "**đã biết toàn bộ dữ liệu trước khi giải**", phù hợp với các bài toán có nhiều truy vấn. Ngược lại là [thuật toán trực tuyến](https://en.wikipedia.org/wiki/Online_algorithm) (Online Algorithm).

Ví dụ, [sắp xếp chọn](../basic/selection-sort.md) phải biết phần tử nhỏ nhất toàn cục của mảng mới có thể thực hiện được, nên là thuật toán ngoại tuyến; trong khi [sắp xếp chèn](../basic/insertion-sort.md) có thể nhận dữ liệu động và sắp xếp mà không cần biết toàn bộ dữ liệu trước khi thực thi, nên là thuật toán trực tuyến.

Đối với cùng một bài toán, về mặt độ khó thiết kế và các khía cạnh khác, thuật toán ngoại tuyến thường ưu việt hơn thuật toán trực tuyến. Để ngăn thí sinh sử dụng thuật toán ngoại tuyến, đôi khi đề bài sẽ "bắt buộc trực tuyến" (forced online), phổ biến nhất là cần đáp án của truy vấn trước mới có thể tính được tham số của truy vấn tiếp theo ([bài tương tác](../contest/problems.md#bài-toán-tương-tác) và [bài truyền thông](../contest/problems.md#bài-toán-truyền-thông) cũng thuộc loại này).

Các hướng tiếp cận phổ biến của thuật toán ngoại tuyến bao gồm giải đồng loạt các truy vấn (như [Chia để trị CDQ](./cdq-divide.md)), suy ra đáp án của các truy vấn tương tự từ đáp án của một truy vấn (như [Tìm kiếm nhị phân song song](./parallel-binsearch.md) và [Mo's Algorithm](./mo-algo-intro.md)), v.v.

Vì thuật toán ngoại tuyến là một tư tưởng chứ không phải một thuật toán cụ thể nào, nên nó thường được kết hợp cùng nhiều loại cấu trúc dữ liệu hoặc thuật toán khác nhau, và các dạng bài tập liên quan cũng đa dạng, phức tạp hơn nhiều.
