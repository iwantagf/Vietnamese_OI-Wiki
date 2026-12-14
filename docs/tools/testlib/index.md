author: Xeonacid, sshwy

Nếu bạn đang sử dụng C++ để ra đề cho một bài toán lập trình thi đấu, Testlib là một công cụ hỗ trợ tuyệt vời khi viết các chương trình liên quan (generator, validator, checker, interactor). Đây là công cụ không thể thiếu đối với những người ra đề ở Nga và nhiều quốc gia khác, cũng được sử dụng trong rất nhiều kỳ thi: ROI, ICPC Regional, tất cả các round Codeforces...

Thư viện Testlib chỉ có duy nhất một tệp `testlib.h`, khi sử dụng chỉ cần thêm `#include "testlib.h"` vào đầu chương trình bạn viết là được.

Các công dụng cụ thể của Testlib:

-   Viết [Generator](./generator.md), tức trình sinh dữ liệu.
-   Viết [Validator](./validator.md), tức trình kiểm tra dữ liệu, đánh giá xem dữ liệu sinh ra có đáp ứng yêu cầu của đề bài hay không, chẳng hạn như giới hạn dữ liệu, định dạng, v.v.
-   Viết [Interactor](./interactor.md), tức trình tương tác, dùng cho các bài toán tương tác.
-   Viết [Checker](./checker.md), tức [Special Judge](../special-judge.md).

Testlib tương thích hoàn toàn với nền tảng ra đề [Polygon](https://polygon.codeforces.com/) do Codeforces phát triển.

`testlib.h` được chuyển thể từ `testlib.pas` vào năm 2005 và vẫn luôn được cập nhật. Testlib tương thích với đại đa số các trình biên dịch như VC++ và GCC g++, đồng thời tương thích với C++11.

**Bài viết này chủ yếu được dịch từ [Testlib - Codeforces](https://codeforces.com/testlib). Kho lưu trữ GitHub của `testlib.h` là [MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib).**
