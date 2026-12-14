## Tổng quan

Kể từ chuẩn C++11, bốn loại container liên kết không thứ tự được cài đặt dựa trên [Hash](../../ds/hash.md) đã chính thức được đưa vào Thư viện Chuẩn (STL) của C++, bao gồm: `unordered_set`, `unordered_multiset`, `unordered_map`, `unordered_multimap`.

??? note "Cách sử dụng khi trình biên dịch không hỗ trợ C++11"
    Trước C++11, các container liên kết không thứ tự thuộc phần mở rộng TR1 của C++. Do đó, nếu trình biên dịch không hỗ trợ C++11, khi sử dụng cần thêm tiền tố `tr1/` vào tên tệp tiêu đề (header) và sử dụng không gian tên `std::tr1`. Ví dụ: `#include <unordered_map>` cần đổi thành `#include <tr1/unordered_map>`; `std::unordered_map` cần đổi thành `std::tr1::unordered_map` (nếu có dùng `using namespace std;` thì là `tr1::unordered_map`).

Chúng có nhiều điểm tương đồng với các container liên kết tương ứng về chức năng, hàm thành viên, v.v., nhưng điểm khác biệt lớn nhất nằm ở chỗ các container liên kết thông thường thường được cài đặt bằng cây đỏ-đen (Red-Black Tree), các phần tử bên trong được sắp xếp theo một thứ tự nhất định; trong khi các container liên kết không thứ tự này lưu trữ phần tử bằng phương pháp Hash, các phần tử bên trong không được sắp xếp theo bất kỳ thứ tự cụ thể nào, vì vậy khi truy cập các phần tử trong container liên kết không thứ tự, thứ tự truy cập cũng không có bất kỳ sự đảm bảo nào.

Đặc điểm lưu trữ bằng Hash giúp các container liên kết không thứ tự **trong trường hợp trung bình** có thể hoàn thành hầu hết các thao tác (bao gồm tìm kiếm, chèn, xóa) trong độ phức tạp thời gian hằng số, ưu việt hơn so với độ phức tạp thời gian logarit theo kích thước container của các container liên kết thông thường.

??? warning "Warning"
    Trong trường hợp xấu nhất, độ phức tạp thời gian của các thao tác chèn, xóa, tìm kiếm, v.v. trên container liên kết không thứ tự sẽ **tuyến tính theo kích thước container**! Tình huống này thường xảy ra khi xuất hiện lượng lớn xung đột Hash bên trong container.
    
    Đồng thời, do các thao tác trên container liên kết không thứ tự thường có hằng số ẩn khá lớn, hiệu năng của chúng đôi khi không tốt hơn quá nhiều so với container liên kết thông thường.
    
    Vì vậy, cần thận trọng khi sử dụng container liên kết không thứ tự, tránh lạm dụng (chẳng hạn như lười rời rạc hóa (nén số) mà dùng trực tiếp `unordered_map<int, int>` như một mảng thông thường có không gian vô hạn).

Do container liên kết không thứ tự và container liên kết tương ứng có rất nhiều điểm chung về mục đích sử dụng và thao tác, ở đây sẽ không giới thiệu lại các thao tác của container liên kết không thứ tự nữa; bạn đọc có thể tham khảo nội dung này tại [Container liên kết](./associative-container.md).

## Tạo xung đột Hash

Như đã đề cập ở trên, trong trường hợp xấu nhất, độ phức tạp thời gian của một số thao tác trên container liên kết không thứ tự sẽ tuyến tính theo kích thước container.

Khi hàm Hash đã xác định, có thể tạo ra bộ dữ liệu khiến container phát sinh lượng lớn xung đột Hash, dẫn đến độ phức tạp chạm ngưỡng cận trên.

Trong cài đặt của thư viện chuẩn, giá trị băm của mỗi phần tử thu được bằng cách lấy phần dư (modulo) của giá trị đó với một số nguyên tố; cụ thể hơn là các số nguyên tố trong [danh sách này](https://github.com/gcc-mirror/gcc/blob/releases/gcc-8.1.0/libstdc%2B%2B-v3/src/shared/hashtable-aux.cc) (với trình biên dịch g++ 6 trở về trước, số nguyên tố này thường là $126271$; với trình biên dịch g++ 7 trở về sau, số nguyên tố này thường là $107897$).

Do đó, chỉ cần chèn các bội số của những modulo này vào container là có thể tạo ra lượng lớn xung đột Hash.

## Tùy chỉnh hàm Hash

Sử dụng hàm Hash tùy chỉnh có thể tránh hiệu quả lượng lớn xung đột Hash do dữ liệu được cố tình tạo ra.

Để sử dụng hàm Hash tùy chỉnh, cần định nghĩa một `struct` và nạp chồng (overload) toán tử `()` trong `struct` đó, như sau:

```cpp
struct my_hash {
  size_t operator()(int x) const { return x; }
};
```

Tất nhiên, để đảm bảo hàm Hash không bị bẻ khóa nhanh chóng (chẳng hạn như việc hack các bài nộp sử dụng container liên kết không thứ tự trên Codeforces), bạn có thể thử thêm một số hàm ngẫu nhiên hóa (như thời gian) vào trong hàm Hash để tăng độ khó khi bẻ khóa.

Ví dụ, trong [bài blog này](https://codeforces.com/blog/entry/62393) có đưa ra hàm Hash sau:

```cpp
struct my_hash {
  static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
    x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
    return x ^ (x >> 31);
  }

  size_t operator()(uint64_t x) const {
    static const uint64_t FIXED_RANDOM =
        chrono::steady_clock::now().time_since_epoch().count();
    return splitmix64(x + FIXED_RANDOM);
  }

  // Hàm Hash dành cho kiểu khóa chính std::pair<int, int>
  size_t operator()(pair<uint64_t, uint64_t> x) const {
    static const uint64_t FIXED_RANDOM =
        chrono::steady_clock::now().time_since_epoch().count();
    return splitmix64(x.first + FIXED_RANDOM) ^
           (splitmix64(x.second + FIXED_RANDOM) >> 1);
  }
};
```

Sau khi viết xong hàm Hash tùy chỉnh, bạn có thể truyền hàm Hash tùy chỉnh đó vào container bằng cách khai báo `unordered_map<int, int, my_hash> my_map;` hoặc `unordered_map<pair<int, int>, int, my_hash> my_pair_map;`.
