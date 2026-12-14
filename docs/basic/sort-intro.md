Trang này sẽ giới thiệu ngắn gọn về thuật toán sắp xếp.

## Định nghĩa

**Thuật toán sắp xếp** (Sorting algorithm) là một thuật toán dùng để sắp xếp một tập dữ liệu nhất định theo một thứ tự nào đó. Các thuật toán sắp xếp rất đa dạng và tính chất của chúng phần lớn cũng khác nhau.

## Tính chất

### Tính ổn định

Tính ổn định đề cập đến việc thứ tự tương đối của các phần tử bằng nhau có bị thay đổi sau khi sắp xếp hay không.

Một thuật toán có tính ổn định sẽ giữ nguyên thứ tự tương đối của các bản ghi có giá trị khóa bằng nhau; tức là nếu một thuật toán sắp xếp là ổn định, khi có hai bản ghi $R$ và $S$ có giá trị khóa bằng nhau và trong danh sách ban đầu $R$ xuất hiện trước $S$, thì trong danh sách đã sắp xếp $R$ cũng sẽ đứng trước $S$.

Sắp xếp theo cơ số (Radix Sort), sắp xếp đếm (Counting Sort), sắp xếp chèn (Insertion Sort), sắp xếp nổi bọt (Bubble Sort), sắp xếp trộn (Merge Sort) là các thuật toán sắp xếp ổn định.

Sắp xếp chọn (Selection Sort), sắp xếp vun đống (Heap Sort), sắp xếp nhanh (Quick Sort), sắp xếp Shell (Shell Sort) không phải là thuật toán sắp xếp ổn định.

### Độ phức tạp thời gian

Trang chính: [Độ phức tạp](./complexity.md)

Độ phức tạp thời gian dùng để đo lường mối quan hệ giữa thời gian chạy của một thuật toán và kích thước đầu vào, thường được ký hiệu bằng $O$.

Phương pháp đơn giản để tính độ phức tạp thường là đếm số lần thực hiện các «thao tác đơn giản», đôi khi cũng có thể đếm trực tiếp số tầng vòng lặp để ước lượng xấp xỉ.

Độ phức tạp thời gian được chia thành độ phức tạp tốt nhất, độ phức tạp trung bình và độ phức tạp tệ nhất. Trong các kỳ thi OI, thông thường cần xem xét độ phức tạp thời gian tệ nhất, vì nó đại diện cho cận dưới về hiệu năng của thuật toán, đảm bảo khi chấm bài sẽ không xuất hiện kết quả tệ hơn nữa.

Đối với mọi thuật toán sắp xếp dựa trên so sánh cho $n$ phần tử phân biệt, trong trường hợp tệ nhất cần $\Omega(n\log n)$ phép so sánh.

Tất nhiên cũng có những thuật toán không phải $O(n\log n)$. Ví dụ, độ phức tạp thời gian của [Sắp xếp đếm](./counting-sort.md) là $O(n+w)$, trong đó $w$ đại diện cho kích thước miền giá trị của dữ liệu đầu vào.

Dưới đây là bảng so sánh một số thuật toán sắp xếp.

![So sánh một số thuật toán sắp xếp](images/sort-intro-1.apng)

### Độ phức tạp không gian

Tương tự như độ phức tạp thời gian, độ phức tạp không gian dùng để mô tả quy mô tiêu thụ bộ nhớ của thuật toán. Nhìn chung, độ phức tạp không gian càng nhỏ thì thuật toán càng tốt.

## Liên kết ngoài

-   [Thuật toán sắp xếp - Wikipedia tiếng Trung](https://zh.wikipedia.org/wiki/%E6%8E%92%E5%BA%8F%E7%AE%97%E6%B3%95)
