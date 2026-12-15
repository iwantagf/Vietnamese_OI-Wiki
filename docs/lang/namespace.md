## Tổng quan

Cơ chế **không gian tên (namespace)** của C++ giúp giải quyết vấn đề xung đột tên trong các dự án phức tạp.

Ví dụ: toàn bộ nội dung của thư viện chuẩn C++ đều được định nghĩa trong không gian tên `std`. Nếu bạn định nghĩa một biến tên là `cin`, bạn có thể truy cập biến `cin` do mình định nghĩa thông qua `cin` và truy cập đối tượng `cin` của thư viện chuẩn thông qua `std::cin` mà không lo bị xung đột.

## Khai báo

Đoạn mã dưới đây khai báo một không gian tên có tên là `A`:

```cpp
namespace A {
int cnt;

void f(int x) { cnt = x; }
}  // namespace A
```

Sau khi khai báo, ở bên ngoài không gian tên này, ta có thể dùng `A::f(x)` để truy cập hàm `f` trong không gian tên `A`, hoặc dùng `A::cnt` để truy cập biến `cnt` trong không gian tên `A`.

Việc khai báo không gian tên có thể lồng nhau, do đó đoạn mã sau cũng hợp lệ:

```cpp
namespace A {
namespace B {
void f() { ... }
}  // namespace B

void f() {
  B::f();  // Thực tế truy cập A::B::f(), do hiện tại đang nằm trong không gian
           // tên A nên có thể lược bỏ A:: ở phía trước
}
}  // namespace A

void f()  // Hàm f định nghĩa ở không gian tên toàn cục, sẽ không xung đột
          // với cả A::f lẫn A::B::f
{
  A::f();
  A::B::f();
}
```

## Chỉ thị `using`

Sau khi khai báo không gian tên, nếu truy cập thành viên bên trong không gian tên từ bên ngoài, cần thêm `tên_không_gian_tên::` vào trước tên thành viên.

Sử dụng chỉ thị `using`, ta có thể truy cập trực tiếp thành viên trong không gian tên thông qua tên của nó.

Chỉ thị `using` có hai dạng sau:

1.  `using tên_không_gian_tên::tên_thành_viên;`: Chỉ thị này cho phép ta lược bỏ tên không gian tên trước một thành viên cụ thể và truy cập trực tiếp qua tên thành viên, tương đương với việc đưa thành viên này vào phạm vi (scope) hiện tại.
2.  `using namespace tên_không_gian_tên;`: Chỉ thị này cho phép truy cập trực tiếp **bất kỳ** thành viên nào trong không gian tên qua tên của nó, tương đương với việc đưa toàn bộ các thành viên của không gian tên này vào phạm vi hiện tại.

Do đó, nếu thực hiện `using namespace std;`, toàn bộ các tên trong `std` sẽ được đưa vào không gian tên toàn cục tại phạm vi hiện tại. Nhờ vậy, ta có thể dùng `cin` thay cho `std::cin` và `cout` thay cho `std::cout`.

??? warning "Chỉ thị `using` có thể gây ra xung đột tên!"
    Do `using namespace std;` đưa **tất cả các tên** trong `std` vào phạm vi hiện tại, nên nếu bạn khai báo biến hoặc hàm trùng tên với thành viên trong `std`, lỗi biên dịch có thể xảy ra do xung đột tên.
    
    Vì vậy, trong các dự án kỹ thuật phần mềm thực tế, không khuyến khích sử dụng chỉ thị `using namespace tên_không_gian_tên;`.

Với chỉ thị `using`, đoạn mã trong [Cơ bản về cú pháp C++](./basic.md#cin-và-cout) có thể viết theo hai cách tương đương sau:

```cpp
#include <iostream>

using std::cin;
using std::cout;
using std::endl;

int main() {
  int x, y;
  cin >> x >> y;
  cout << y << endl << x;
  return 0;
}
```

```cpp
#include <iostream>

using namespace std;

int main() {
  int x, y;
  cin >> x >> y;
  cout << y << endl << x;
  return 0;
}
```

## Không gian tên vô danh

Khi ta chỉ định nghĩa một không gian tên trong một phạm vi để tránh xung đột tên, việc định nghĩa và sử dụng nó có thể trở nên rất ngắn gọn. Ta có thể sử dụng không gian tên vô danh (unnamed namespace).

Không gian tên được định nghĩa dưới dạng `namespace { /* something ... */ } ` (lược bỏ tên của không gian tên) được gọi là không gian tên vô danh. Không gian tên vô danh trong một tệp được coi như có một tên duy nhất khác biệt với mọi không gian tên khác, nhưng nhiều không gian tên vô danh trong cùng một phạm vi lại được coi là cùng một không gian tên. Sau khi định nghĩa không gian tên vô danh, khi sử dụng các tên bên trong nó ở phạm vi bao ngoài, trình biên dịch vẫn có thể tìm thấy các tên này, giống như có một chỉ thị `using namespace` được thêm ngay sau phần định nghĩa không gian tên vô danh.

## Ứng dụng

### Tránh xung đột tên giữa các subtask

Đối với những bài toán có nhiều subtask, ta có thể định nghĩa một không gian tên cho mỗi subtask và khai báo các biến cùng hàm cần thiết bên trong đó. Nhờ vậy, ngay cả khi các subtask khác nhau sử dụng cùng tên gọi, các biến và hàm của từng subtask vẫn không ảnh hưởng lẫn nhau. Điều này giúp việc gỡ lỗi (debug) thuận tiện hơn ở một mức độ nhất định, đồng thời cải thiện tính dễ đọc của chương trình.

### Tránh xung đột với các tên từ thư viện chuẩn và môi trường

Đồng thời, việc sử dụng không gian tên cũng giúp tránh tình trạng một số tên thường dùng trong lập trình thi đấu bị xung đột với chuẩn, như trong ví dụ sau:

```cpp
#include <math.h>

#include <vector>

using namespace std;

namespace Sol {
int end;  // std::end được đưa vào bởi using namespace std;

int y1;  // y1 là hàm Bessel loại hai do POSIX định nghĩa

// Do đó thông thường, trên Linux sẽ bị xung đột còn trên Windows thì không

void solve() {
  // Trong Sol::solve(), việc sử dụng end và y1 do ta khai báo mà không cần định
  // danh (không dùng ::) sẽ không gây ra xung đột tên; nhưng nếu đoạn mã trên
  // nằm trong không gian tên toàn cục thì sẽ gây xung đột: trong đó end chỉ
  // xung đột với std::end khi tra cứu tên (tức lúc biên dịch đoạn mã sử dụng
  // nó), còn y1 sẽ xung đột ngay lúc khai báo; hơn nữa xung đột của y1 liên
  // quan đến môi trường nên thậm chí trên Windows sẽ không bị phát hiện, nhưng
  // lại gây lỗi biên dịch trên môi trường chấm bài Linux.
}
}  // namespace Sol

int main() { Sol::solve(); }
```

## Tham khảo

-   [Namespaces - cppreference.com](https://en.cppreference.com/w/cpp/language/namespace)
