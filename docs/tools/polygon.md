author: ouuan, NachtgeistW

Trang này sẽ giới thiệu sơ lược về nền tảng ra đề cộng tác nhiều người Polygon.

## Giới thiệu

### Polygon là gì

Trang web: [Index Page - Polygon](https://polygon.codeforces.com)

Polygon là một nền tảng ra đề hỗ trợ cộng tác nhiều người với các tính năng rất hoàn thiện. Trang chủ mô tả: "Sứ mệnh của Polygon là cung cấp một nền tảng để tạo các bài toán lập trình thi đấu."

Khi ra đề trên Codeforces (CF) bắt buộc phải sử dụng Polygon. Khi ra đề ở những nơi khác, đặc biệt là khi nhiều người cùng hợp tác ra đề, sử dụng Polygon cũng là một lựa chọn rất tốt.

### Ưu điểm

-   Có hệ thống quản lý phiên bản, khi nhiều người hợp tác sẽ không bị rối loạn và cũng không cần gửi tệp qua lại cho nhau.

-   Hệ thống ra đề hoàn thiện, validator, generator, checker, solutions liên kết chặt chẽ với nhau, đầu ra được tự động sinh.

-   Có thể gắn nhãn cho các solution; lời giải sai mà AC hoặc lời giải chuẩn chưa AC đều sẽ có cảnh báo, giúp dễ dàng đánh rớt từng lời giải sai.

-   Có thể đối chiếu (stress test) một cách thuận tiện, dữ liệu sinh ra từ đối chiếu có thể thêm trực tiếp vào bộ test của bài toán.

-   Khi phát hiện vấn đề có thể tạo issue, tránh việc bị trôi tin nhắn mà mãi không được sửa.

-   Chuẩn bị cho việc ra đề trên CF sau này.

-   ...

## Danh sách bài toán

Trong danh sách bài toán sẽ hiển thị thông tin cơ bản của một bài, chẳng hạn như tình trạng viết đề bài, tình trạng viết lời giải, tình trạng sinh dữ liệu cũng như thiết lập của std, validator và checker.

Bạn có thể nhấp đúp vào cột "Name" trong danh sách bài toán để viết ghi chú (note), ví dụ như những việc cần nhắc nhở bản thân làm (need to add more tests/need to write tutorial), hoặc phân bố điểm (score distribution) dự kiến của bài này; bạn có thể điền tùy theo nhu cầu của mình, tất nhiên cũng có thể để trống.

Trong cột "Rev.", "x/y" có x là phiên bản hiện tại của bài toán, còn y là phiên bản của package. Nếu hai giá trị này khác nhau thì y sẽ hiển thị màu đỏ.

Trong "Edit session", "Start" nghĩa là tài khoản của bạn chưa từng xem bài toán này, còn "Continue (x) Discard" nghĩa là tài khoản của bạn đang ở phiên bản thứ x của bài toán này. Nhấn vào "Start" hoặc "Continue (x)" sẽ vào giao diện quản lý bài toán, còn nhấn "Discard" sẽ hủy bỏ mọi thay đổi của bạn **một cách không thể khôi phục** và quay về trạng thái chưa từng xem bài này.

Nếu trên tài khoản của bạn có một bài toán có thay đổi chưa được commit, cả hàng đó trong danh sách bài toán sẽ chuyển sang màu đỏ.

## Quản lý bài toán

Phần lớn các tính năng của Polygon đều không cần phải học, chỉ cần đọc hiểu tiếng Anh là cơ bản có thể dùng được.

???+ warning "Warning"
    Đề bài không thể sử dụng Markdown, chỉ có thể dùng TeX.

-   Invocation dùng để kiểm thử solution.

-   Stress dùng để đối chiếu (stress test).

-   Dữ liệu được tạo trong Tests bằng generator, còn generator được tải lên trong Files.

### General Info

Trong trang này bạn có thể thiết lập giới hạn thời gian, giới hạn bộ nhớ, loại bài toán, các thẻ (tag) của bài toán và kỳ thi mà bài toán thuộc về.

Ở phía dưới cùng của trang, "statement sketch" và "tutorial sketch" cho phép chỉnh sửa **bản nháp** của đề bài và lời giải; lưu ý rằng hai mục này sẽ không xuất hiện trong đề bài và lời giải chính thức.

### Statement

Trang này dùng để soạn đề bài và lời giải. Ngoài ra có thể nhấn nút "Review" để xem đề bài, validator và checker, thường dùng cho việc kiểm duyệt.

Cả đề bài và lời giải đều phải sử dụng cú pháp TeX, không thể sử dụng Markdown. Ví dụ, cần dùng `\textbf{text}` thay vì `**text**`. Tuy nhiên, thực tế Polygon chỉ hỗ trợ một tập con rất nhỏ của TeX, bạn có thể tự thử nghiệm cụ thể.

Có thể xem đề bài sau khi kết xuất qua liên kết "In HTML" ở trên cùng, và xem lời giải sau khi kết xuất qua "Tutorial in HTML".

Nếu cần thêm hình ảnh vào đề bài, trước tiên cần tải ảnh lên trong mục "Statement Resource Files" bên dưới, sau đó thêm `\includegraphics{filename.png}` vào trong đề bài.

### Files

"Source Files" dùng để lưu trữ các mã nguồn khác **ngoài solutions**, như validator, checker, generator, và nếu là bài tương tác dạng IO thì có thêm interactor.

Nếu các mã nguồn này cần include các tệp khác, ví dụ như [Tree-Generator](https://github.com/ouuan/Tree-Generator), thì cần đặt chúng trong "Resource Files".

Đối với bài tương tác dạng grader, xem thêm [hướng dẫn chính thức](https://codeforces.com/blog/entry/66916).

### Checker

testlib.h cung cấp sẵn một số checker tích hợp, trong ô chọn có mô tả ngắn gọn, hoặc bạn cũng có thể chọn rồi nhấn "View source" để xem mã nguồn.

Nếu cần tự viết checker, vui lòng tham khảo [hướng dẫn checker](./testlib/checker.md).

Mục "Checker tests" bên dưới cho phép nhấn "Add test" để thêm một số bộ đầu ra cùng kết quả chấm kỳ vọng tương ứng, sau đó nhấn "Run tests" để kiểm tra xem checker có trả về đúng kết quả chấm hay không.

### Interactor

Chỉ cần thiết đối với bài tương tác dạng IO, vui lòng tham khảo [hướng dẫn interactor](./testlib/interactor.md).

### Validator

validator dùng để kiểm tra tính hợp lệ của dữ liệu, để viết vui lòng tham khảo [hướng dẫn validator](./testlib/validator.md).

Mục "Validator tests" bên dưới tương tự như "Checker tests", cần cung cấp đầu vào và trạng thái hợp lệ kỳ vọng để kiểm thử validator.

### Tests

Trang này dùng để quản lý dữ liệu test.

Trên Polygon, cách làm được khuyến khích là sử dụng một vài [generator](./testlib/generator.md) **có tham số dòng lệnh** để sinh dữ liệu, thay vì viết hàng loạt generator hoặc mỗi lần sinh một bộ test lại sửa generator. Hơn nữa, bạn chỉ cần sinh đầu vào, còn đầu ra sẽ được tự động sinh.

"Testset" chính là một tập test; nếu ra đề cho CF thì cần thêm thủ công Testset tên là "pretests", và "pretests" phải là tập con của "tests".

"Add Test" dùng để thêm thủ công một bộ test, thường dùng để nhập tay các test ví dụ hoặc dữ liệu nhỏ. Mặc dù có thể tải dữ liệu lên bằng tệp, nhưng điều này **không được khuyến khích**; dữ liệu nên được nhập thủ công hoặc sinh bằng generator với một tham số nào đó.

Nếu đánh dấu vào "Use in statements", bộ test này sẽ trở thành test ví dụ và tự động được thêm vào đề bài. Nếu muốn nội dung hiển thị trong đề bài không phải là đầu vào/đầu ra thực tế của test ví dụ (thường dùng cho bài tương tác), bạn có thể nhấn vào "If you want to specify custom content of input or output data for statements click here", rồi nhập đầu vào và đầu ra bạn muốn hiển thị trong đề bài.

Phía dưới trang Tests là nơi nhập script sinh dữ liệu, chẳng hạn `generator-name [params] > test-index`. Bạn có thể dùng `generator-name [params] > $` để không cần phải tự chỉ định số thứ tự test.

Có thể tham khảo [hướng dẫn do Polygon cung cấp](https://polygon.codeforces.com/docs/freemarker-manual) để sử dụng Freemarker sinh script hàng loạt.

"Preview Tests" cho phép xem trước dữ liệu đã sinh.

### Stresses

Trang này dùng để đối chiếu (stress test).

Nhấn "Add Stress" để thêm một bộ đối chiếu; "Script pattern" là một script sinh dữ liệu, trong đó có thể dùng dạng như "\[10..100]" để biểu thị việc chọn ngẫu nhiên trong một khoảng.

Sau đó chạy đối chiếu, nếu phát hiện sai sót sẽ hiển thị "Crashed", và bạn có thể nhấn một nút để thêm bộ dữ liệu này vào Tests.

### Solution Files

Trang này dùng để lưu trữ mã nguồn lời giải, có thể là lời giải đúng (AC) hoặc lời giải sai. Việc tải các lời giải sai lên giúp dễ dàng đánh rớt chúng, đồng thời cũng nhắc nhở bản thân cần phải bẫy (hack/chặn) chúng.

### Invocations

Trang này dùng để chạy các solution.

Chọn mã nguồn và các test là có thể chạy, sau đó có thể nhấn vào trong danh sách ("View") để xem thông tin chi tiết.

Trạng thái chấm "FL" biểu thị việc chấm bị lỗi, thường là do dữ liệu chưa qua được bước validate hoặc validator/checker/interactor bị RE. "RJ" có hai trường hợp: một là đã xảy ra "FL", hai là mã nguồn này không vượt qua ngay từ test đầu tiên.

Nếu thời gian chạy nằm trong khoảng từ một nửa đến gấp đôi giới hạn thời gian, kết quả sẽ được đánh dấu màu vàng.

Nếu trong dữ liệu tồn tại biến chưa đạt đến giá trị nhỏ nhất hoặc lớn nhất, hệ thống sẽ nhắc nhở ở phía dưới cùng.

### Issues

Nơi dùng để tạo Issue.

### Packages

Package chứa toàn bộ thông tin của một bài toán; khi ra đề CF thì đây là căn cứ để CF chấm bài (ví dụ, nếu trong lúc thi cần sửa lỗi đề, phải cập nhật package thì mới có hiệu lực trên CF), còn trong các trường hợp khác có thể dùng để xuất bài.

"Verify" là kiểm tra xem mọi solution đều khớp với nhãn của chúng (AC, WA, TLE), đồng thời checker vượt qua các checker tests và validator vượt qua các validator tests.

### Manage access

Quản lý quyền truy cập bài toán.

### Thanh bên (Sidebar)

Mục đầu tiên sẽ hiển thị một số thông tin cơ bản; nếu có chỗ nào chưa đúng quy chuẩn (như tests chưa bao gồm pretests, có test trùng lặp) thì sẽ hiển thị màu vàng, di chuột lên sẽ thấy thông tin chi tiết.

"View changes" cho phép xem lịch sử các thay đổi. Cần lưu ý rằng "switch" không thể dùng để quay ngược về một phiên bản nào đó, mà chỉ có thể thực hiện các chỉnh sửa không gây xung đột trên nền phiên bản đó, điều này thực tế không có ý nghĩa gì, vì vậy switch gần như chỉ mang tính chỉ đọc.

"Update Working Copy" là lấy các cập nhật (của người khác).

"Commit Changes" là gửi (commit) các cập nhật của bạn.

Khi commit, nếu có chỗ nào không đúng quy chuẩn hoặc cần cảnh báo thì hệ thống sẽ liệt kê ra.

## Quản lý kỳ thi

Nếu muốn ra đề cho một kỳ thi, có thể tạo kỳ thi thông qua "New Contest" để quản lý các bài toán thuận tiện hơn.

Ở góc trên bên phải danh sách bài toán của trang quản lý kỳ thi, nút "Add problems?" dùng để thêm một bài toán đã có vào kỳ thi.

Nút "New problem" ở thanh bên dùng để tạo mới một bài toán và thêm vào kỳ thi.

"Manage problem access" ở phía trên dùng để xem quyền của từng bài toán, còn "Manage developers list" ở phía dưới dùng để quản lý những người có quyền đối với kỳ thi này. Khi tạo bài bằng "New problem" hoặc thêm một developer mới, quyền sẽ được tự động cấp; nhưng các bài được thêm vào qua "Add problems?" sẽ không tự cấp quyền cho các developer hiện có.

Thanh bên cũng cho phép xem trước toàn bộ đề bài, toàn bộ lời giải, toàn bộ validator & checker, tải xuống package của cả kỳ thi và đánh số lại các bài toán.

## Giải quyết xung đột

Khi nhiều người cùng hợp tác ra đề trên Polygon, nếu phiên bản bài toán đang chỉnh sửa khác với phiên bản trên máy chủ từ xa, và khi lấy phiên bản mới nhất hoặc gửi cập nhật lên mà các tệp đã sửa không thể tự động hợp nhất, sẽ xảy ra xung đột (Conflicted).

Sau khi xảy ra xung đột, Polygon sẽ cung cấp tùy chọn "Resolve conflicts" trong phần tùy chọn của bài toán bị xung đột, người dùng có thể giải quyết xung đột tệp tại đó.
