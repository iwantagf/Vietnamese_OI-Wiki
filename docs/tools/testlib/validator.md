Kiến thức tiên quyết: [Chung](./general.md)

Trang này sẽ giới thiệu ngắn gọn khái niệm và cách sử dụng của validator.

## Tổng quan

Validator (tiếng Việt: trình kiểm tra dữ liệu đầu vào) được dùng để kiểm tra tính hợp lệ của dữ liệu đã tạo. Khi đã tạo xong bộ test cho một bài toán nhưng lo ngại dữ liệu không hợp lệ (không thỏa mãn các ràng buộc của đề bài: tràn số, đồ thị không liên thông, không phải là cây...), người ra đề thường nhờ đến validator để kiểm tra.[^ref1]

Vì Codeforces hỗ trợ tính năng hack, mọi bài toán trên Codeforces đều bắt buộc phải có validator. UOJ cũng vậy. [Polygon](../polygon.md) đã tích hợp sẵn hỗ trợ cho validator.

## Cách sử dụng

Chỉ cần nhập `./val` trực tiếp trên dòng lệnh. Dữ liệu được nhập qua stdin. Nếu muốn nhập từ tệp, có thể dùng `./val < a.in`.

Nếu dữ liệu không có vấn đề gì, chương trình sẽ không xuất ra gì cả và trả về 0; ngược lại, nó sẽ xuất thông báo lỗi và trả về một giá trị khác 0.

## Lưu ý

-   Khi viết validator, không được đưa ra bất kỳ giả định nào về dữ liệu được validate, vì nó có thể chứa bất kỳ nội dung gì. Do đó, người ra đề cần kiểm tra mọi trường hợp không hợp lệ (sử dụng Testlib sẽ đơn giản hóa quy trình này rất nhiều).
    -   Ví dụ, khi nhập một cây có $n$ đỉnh, công việc chính là kiểm tra xem $n$ có nằm trong phạm vi cho phép không và dữ liệu đầu vào có phải là một cây hay không. Tuy nhiên, tuyệt đối không được bỏ qua việc kiểm tra phạm vi đỉnh đầu và đỉnh cuối của các cạnh nhập vào sau khi đã kiểm tra phạm vi của $n$, nếu không có thể dẫn đến lỗi RE ở validator.
    -   Ngay cả khi không gây RE cũng không nên bỏ qua việc kiểm tra này, vì điều đó sẽ khiến thông báo lỗi của bạn không chính xác. Như ví dụ trên, nếu không kiểm tra, thông báo lỗi có thể là "không phải là một cây", trong khi thông báo lỗi đúng phải là "đỉnh đầu/cuối của cạnh không nằm trong $[1,n]$".
-   Không được đưa ra bất kỳ giả định nào về cách đọc dữ liệu của thí sinh. Do đó, phải đảm bảo dữ liệu vượt qua được quá trình validate hoàn toàn tuân thủ đúng định dạng đầu vào.
    -   Ví dụ, thí sinh có thể đọc số theo từng ký tự và chỉ đọc đúng một dấu cách giữa các số. Vì vậy, khi viết validator, phải đọc tường minh từng ký tự khoảng trắng trong dữ liệu (như dấu cách và xuống dòng).
-   Đừng quên `inf.readEof()` khi kết thúc.
-   Nếu bài toán mở tính năng hack (hoặc nói cách khác, thông báo lỗi của validator sẽ hiển thị cho người khác xem), hãy làm cho thông báo lỗi thân thiện nhất có thể.
    -   Sử dụng "bí danh của mục" (item alias) khi đọc biến.
    -   Khi biểu thức dùng để kiểm tra không dễ hiểu lắm, hãy dùng `ensuref` thay vì `ensure`.

## Ví dụ

Dưới đây là validator của bài [CF Gym 100541A - Stock Market](https://codeforces.com/gym/100541/problem/A):

```cpp
#include "testlib.h"

int main(int argc, char* argv[]) {
  registerValidation(argc, argv);
  int testCount = inf.readInt(1, 10, "testCount");
  inf.readEoln();

  for (int i = 0; i < testCount; i++) {
    int n = inf.readInt(1, 100, "n");
    inf.readSpace();
    inf.readInt(1, 1000000, "w");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
      inf.readInt(1, 1000, "p_i");
      if (i < n - 1) inf.readSpace();
    }
    inf.readEoln();
  }

  inf.readEof();
}
```

## Liên kết ngoài

-   [Thêm các ví dụ về Validator](https://github.com/MikeMirzayanov/testlib/tree/master/validators)
-   [Kho lưu trữ GitHub của `testlib.h`: MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib)

## Tài liệu tham khảo và chú thích

[^ref1]: [Validators with testlib.h - Codeforces](https://codeforces.com/blog/entry/18426)
