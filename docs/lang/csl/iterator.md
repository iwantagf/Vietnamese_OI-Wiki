Trong STL, iterator (trình lặp) là đối tượng dùng để truy cập và kiểm tra các phần tử trong container của STL. Cách hoạt động của nó tương tự như con trỏ, nhưng nó đóng gói một số kiểm tra tính hợp lệ và cung cấp định dạng truy cập thống nhất. Các khái niệm tương tự cũng tồn tại trong nhiều ngôn ngữ bậc cao khác, như hàm `__iter__` của Python hay `IEnumerator` của C#.

## Sử dụng cơ bản

Iterator nghe có vẻ khá trừu tượng, thực chất bản thân iterator có thể được xem như một con trỏ dữ liệu. Iterator chủ yếu hỗ trợ hai toán tử: tăng (`++`) và giải tham chiếu (toán tử một ngôi `*`), trong đó toán tử tăng dùng để di chuyển iterator, còn giải tham chiếu có thể lấy hoặc sửa đổi phần tử mà nó trỏ tới.

Kiểu của iterator trỏ tới phần tử trong một [STL container](./container.md) `container` thường là `container::iterator`.

Iterator có thể duyệt qua container, ví dụ, hai vòng lặp `for` dưới đây có tác dụng giống nhau:

```cpp
vector<int> data(10);

for (int i = 0; i < data.size(); i++)
  cout << data[i] << endl;  // Sử dụng chỉ số để truy cập phần tử

for (vector<int>::iterator iter = data.begin(); iter != data.end(); iter++)
  cout << *iter << endl;  // Sử dụng iterator để truy cập phần tử
// Sau C++11 có thể dùng auto iter = data.begin() để rút gọn đoạn code trên
```

???+ tip "Sử dụng `auto` trong thi đấu"
    Phần lớn thí sinh đều thích dùng `auto` để thay thế cho việc khai báo iterator rườm rà. Theo [Thông báo bổ sung về giới hạn sử dụng ngôn ngữ lập trình trong chuỗi hoạt động NOI](https://www.noi.cn/xw/2021-09-01/735729.shtml) được công bố vào tháng 9 năm 2021, các kỳ thi thuộc chuỗi NOI (bao gồm CSP J/S) khi chấm bài sẽ sử dụng **C++14**, phiên bản này đã hỗ trợ từ khóa `auto`.

## Phân loại

Trong định nghĩa của STL, iterator được chia thành các loại sau dựa theo các thao tác mà chúng hỗ trợ:

-   InputIterator (Iterator đầu vào): Chỉ yêu cầu hỗ trợ sao chép, tăng và truy cập bằng giải tham chiếu.
-   OutputIterator (Iterator đầu ra): Chỉ yêu cầu hỗ trợ sao chép, tăng và gán qua giải tham chiếu.
-   ForwardIterator (Iterator tiến): Trên nền tảng của InputIterator, hỗ trợ duyệt nhiều lần và truy cập bằng giải tham chiếu, đồng thời đảm bảo kết quả của các lần truy cập là nhất quán.
-   BidirectionalIterator (Iterator hai chiều): Trên nền tảng của ForwardIterator, hỗ trợ giảm (tức là truy cập ngược).
-   RandomAccessIterator (Iterator truy cập ngẫu nhiên): Trên nền tảng của BidirectionalIterator, hỗ trợ các phép toán cộng trừ và so sánh (tức là truy cập ngẫu nhiên).
-   ContiguousIterator (Iterator liên tục): Trên nền tảng của RandomAccessIterator, yêu cầu đối với iterator có thể giải tham chiếu `a + n` thì `*(a + n)` tương đương với `*(std::addressof(*a) + n)` (tức là lưu trữ liên tiếp, trong đó `a` là iterator liên tục, `n` là giá trị kiểu nguyên).

    ContiguousIterator được chính thức giới thiệu trong C++17.

???+ tip "Tại sao InputIterator được gọi là iterator đầu vào?"
    "Đầu vào" ở đây có nghĩa là "có thể lấy đầu vào từ iterator", còn "đầu ra" có nghĩa là "có thể xuất đầu ra ra iterator".
    
    Chủ thể thực hiện việc "đầu vào" và "đầu ra" là các phần khác của chương trình, chứ không phải bản thân iterator.

Các phân loại này của iterator không loại trừ lẫn nhau. Thực tế, ngoại trừ OutputIterator, các iterator đứng sau trong danh sách đều bao gồm các iterator đứng trước. Ví dụ, ở những nơi yêu cầu dùng ForwardIterator, ta cũng có thể dùng BidirectionalIterator. Bắt đầu từ ForwardIterator, nếu các iterator này còn cài đặt thêm chức năng của OutputIterator (tức là cho phép thao tác ghi), thì chúng được gọi là mutable iterator (iterator có thể thay đổi). Từ đó, có thể suy ra các loại như "MutableRandomAccessIterator" (Iterator truy cập ngẫu nhiên có thể thay đổi).

Các [STL container](./container.md) khác nhau hỗ trợ các loại iterator khác nhau, cần lưu ý khi sử dụng.

Con trỏ mảng đáp ứng mọi yêu cầu của ContiguousIterator (hoặc RandomAccessIterator đối với các phiên bản C++14 trở về trước), nên có thể được sử dụng như một ContiguousIterator.

## Các hàm liên quan

Rất nhiều [hàm STL](./algorithm.md) sử dụng iterator làm tham số.

Có thể dùng `std::advance(it, n)` để di chuyển iterator `it` về phía sau `n` bước; nếu `n` là số âm thì tương ứng di chuyển về phía trước, lúc này iterator phải thỏa mãn là BidirectionalIterator, nếu không hành vi sẽ không xác định (undefined behavior).

Từ C++11 trở đi, có thể dùng `std::next(it)` để lấy phần tử kế tiếp của ForwardIterator `it` (lúc này iterator `it` không đổi), và `std::next(it, n)` để lấy phần tử kế tiếp thứ `n` của ForwardIterator `it`.

Từ C++11 trở đi, có thể dùng `std::prev(it)` để lấy phần tử liền trước của BidirectionalIterator `it` (lúc này iterator `it` không đổi), và `std::prev(it, n)` để lấy phần tử liền trước thứ `n` của BidirectionalIterator `it`.

[STL container](./container.md) thường hỗ trợ truy cập bắt đầu từ một đầu hoặc cả hai đầu, cũng như hỗ trợ [từ khóa const](../const.md). Ví dụ, hàm `begin()` của container có thể lấy iterator trỏ tới phần tử đầu tiên của container, hàm `rbegin()` lấy reverse iterator (iterator ngược) trỏ tới phần tử cuối cùng của container, hàm `cbegin()` lấy const iterator trỏ tới phần tử đầu tiên của container, hàm `end()` lấy iterator trỏ tới phần đuôi của container ("phần đuôi" không phải là phần tử cuối cùng, có thể xem như phần tử kế tiếp của phần tử cuối cùng; phần tử liền trước của "phần đuôi" là phần tử cuối cùng trong container, bản thân nó không trỏ tới bất kỳ phần tử nào).

Có thể xem thêm cách sử dụng tại [Iterator library - cppreference.com](https://en.cppreference.com/w/cpp/iterator).
