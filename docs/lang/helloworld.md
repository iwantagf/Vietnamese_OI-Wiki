disqus:

## Cấu hình môi trường

Muốn làm tốt việc gì, trước tiên phải mài sắc công cụ.

### Môi trường phát triển tích hợp (IDE)

IDE khá dễ sử dụng, thông thường người mới bắt đầu sẽ chọn IDE để viết code. Trong các kỳ thi, phổ biến nhất là [Dev-C++](../tools/editor/devcpp.md) (nếu môi trường thi sử dụng hệ điều hành Windows thì thường cũng sẽ cung cấp sẵn IDE này).

### Trình biên dịch

#### Windows

Khuyến nghị sử dụng trình biên dịch GNU. Bạn cần truy cập [MinGW Distro](https://nuwen.net/mingw.html) để tải về và cài đặt MinGW. Ngoài ra, trên Windows bạn cũng có thể chọn [trình biên dịch Microsoft Visual C++](https://docs.microsoft.com/en-us/cpp/build/projects-and-build-systems-cpp), cần vào [trang Visual Studio](https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2019) để tải về và cài đặt.

#### macOS

Chạy lệnh sau trong Terminal:

```bash
xcode-select --install
```

#### Linux

Dùng `g++ -v` để kiểm tra xem đã cài đặt `g++` hay chưa.

Có thể cài đặt bằng lệnh sau:

```bash
sudo apt update && sudo apt install g++
```

#### Biên dịch code bằng dòng lệnh

Sau khi đã thành thạo, cũng có nhiều người sử dụng dòng lệnh linh hoạt hơn để biên dịch code; khi đó không cần phụ thuộc vào IDE nữa mà chỉ cần viết code bằng trình soạn thảo văn bản quen thuộc của mình.

```bash
g++ test.cpp -o test -lm
```

`g++` là trình biên dịch của ngôn ngữ C++ (trình biên dịch của ngôn ngữ C là `gcc`), `-o` dùng để chỉ định tên tệp thực thi đầu ra, tùy chọn biên dịch `-lm` dùng để liên kết thư viện toán học `libm`, giúp cho mã nguồn sử dụng `math.h` có thể biên dịch và chạy bình thường.

Lưu ý: Chương trình C++ không cần `-lm` vẫn có thể biên dịch và chạy bình thường. Trong tùy chọn biên dịch C++ của các đề thi NOI/NOIP qua các năm đều có kèm `-lm`, nên ở đây cũng thêm vào cùng.

## Chương trình đầu tiên

Hãy bắt đầu hành trình làm quen với C++ từ chương trình ví dụ này nhé\~

Lưu ý: Trước khi viết code, hãy chú ý chuyển sang bộ gõ tiếng Anh.

Ngôn ngữ C++

```cpp
#include <iostream>  // Khai báo tệp tiêu đề

int main() {  // Định nghĩa hàm main
  std::cout
      << "Hello, world!";  // Sử dụng cout trong không gian tên chuẩn (std)
  return 0;  // Trả về 0, kết thúc hàm main. Trình biên dịch thường sẽ tự động
             // thêm dòng này nên có thể lược bỏ
}
```

Ngôn ngữ C

```c
#include <stdio.h>  // Khai báo tệp tiêu đề

int main() {                // Định nghĩa hàm main
  printf("Hello, world!");  // In ra Hello, world!
  return 0;                 // Trả về 0, kết thúc hàm main
}
```

Chú ý: Ngôn ngữ C ở đây chỉ mang tính tham khảo. C++ về cơ bản tương thích với ngôn ngữ C và còn sở hữu nhiều tính năng mới, giúp thí sinh đạt hiệu quả cao hơn rất nhiều trong phòng thi. Chi tiết xem tại [Sự khác biệt giữa C++ và các ngôn ngữ phổ biến khác](./cpp-other-langs.md)
