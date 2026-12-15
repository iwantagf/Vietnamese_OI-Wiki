Trang này sẽ giới thiệu một số công cụ OJ.

## cf-tool

cf-tool là một công cụ giao diện dòng lệnh đa nền tảng (hỗ trợ Windows, Linux, macOS) dành cho Codeforces, hỗ trợ nhiều thao tác thường dùng.

Mã nguồn được lưu trữ tại [xalanq/cf-tool](https://github.com/xalanq/cf-tool).

![Ảnh chụp màn hình sử dụng cf-tool 1](./images/oj-tool-1.jpg)

![Ảnh chụp màn hình sử dụng cf-tool 2](./images/oj-tool-2.jpg)

### Đặc điểm

-   Hỗ trợ tất cả các ngôn ngữ lập trình trên Codeforces.
-   Hỗ trợ Contests và Gym.
-   Nộp bài.
-   Cập nhật trạng thái sau khi nộp bài theo thời gian thực.
-   Tải các test mẫu của bài toán.
-   Biên dịch và chạy thử với các test mẫu trên máy cục bộ.
-   Tải toàn bộ mã nguồn của một người dùng nào đó.
-   Tạo mã nguồn từ template chỉ định (bao gồm dấu thời gian, tác giả và các thông tin khác).
-   Liệt kê thông tin tổng quan của tất cả các bài trong một kỳ thi.
-   Mở trang đề bài, bảng xếp hạng, trang nộp bài, v.v. bằng trình duyệt web mặc định.
-   Giao diện dòng lệnh phong phú, nhiều màu sắc.

### Tải xuống

Truy cập [cf-tool/releases](https://github.com/xalanq/cf-tool/releases) để tải phiên bản mới nhất.

Các bản cập nhật sau này có thể tải trực tiếp bằng lệnh `upgrade`.

### Cách sử dụng

Sau khi đặt tệp thực thi `cf` (hoặc `cf.exe`) đã tải về vào vị trí thích hợp (xem mục 2 trong phần Câu hỏi thường gặp), hãy mở dòng lệnh và dùng lệnh `cf config` để cấu hình tên người dùng, mật khẩu và template mã nguồn.

### Ví dụ sử dụng

Dưới đây là mô phỏng đơn giản quy trình tham gia một kỳ thi.

`cf race 1136`

Bắt đầu thi kỳ thi 1136 thôi! Trong đó 1136 có thể lấy từ liên kết kỳ thi, ví dụ liên kết kỳ thi trong ví dụ này là <https://codeforces.com/contest/1136>.

Nếu kỳ thi chưa bắt đầu, lệnh này sẽ đếm ngược. Sau khi kỳ thi đã bắt đầu hoặc đếm ngược kết thúc, công cụ sẽ tự động mở trang của tất cả các bài trong kỳ thi bằng trình duyệt mặc định và tải các test mẫu về máy.

`cd 1136/a`

Di chuyển vào thư mục của bài A, lúc này thư mục đó sẽ chứa các test mẫu của bài.

`cf gen`

Tạo một tệp mã nguồn bằng template mặc định, ở đây giả sử là `a.cpp`.

`vim a.cpp`

Viết code bằng Vim (cũng có thể dùng trình soạn thảo hoặc IDE khác).

`cf test`

Biên dịch và kiểm thử với các test mẫu.

`cf submit`

Nộp bài.

`cf list`

Xem thông tin của từng bài trong kỳ thi hiện tại.

`cf stand`

Mở bảng xếp hạng bằng trình duyệt để xem thứ hạng.

### Câu hỏi thường gặp

1.  Tôi nhấp đúp vào chương trình này nhưng không thấy có tác dụng gì

    cf-tool là công cụ giao diện dòng lệnh, bạn nên chạy công cụ này trong terminal.

2.  Tôi không thể sử dụng lệnh `cf`

    Bạn nên đặt chương trình `cf` vào một đường dẫn đã được thêm vào biến môi trường hệ thống PATH (ví dụ như `/usr/bin/` trên Linux).

    Nếu chưa rõ, hãy tìm kiếm trực tiếp cụm từ «thêm đường dẫn vào PATH».

3.  Làm thế nào để thêm một bộ dữ liệu kiểm thử mới

    Tạo thêm hai tệp dữ liệu kiểm thử mới là `inK.txt` và `ansK.txt` (K là string gồm các chữ số 0\~9).

4.  Làm thế nào để bật tính năng tự động hoàn thành lệnh bằng phím Tab trong terminal

    Chỉ cần sử dụng công cụ [Infinidat/infi.docopt\_completion](https://github.com/Infinidat/infi.docopt_completion).

    Lưu ý: Nếu có phiên bản mới được phát hành (đặc biệt là khi có thêm lệnh mới), bạn nên chạy lại `docopt-completion cf`.

## Codeforces Visualizer

Trang web chính thức: [Codeforces Visualizer](https://cfviz.netlify.app)

Mã nguồn được lưu trữ tại [sjsakib/cfviz](https://github.com/sjsakib/cfviz/).

Trang web này có ba tính năng:

-   Trực quan hóa nhiều thông tin khác nhau của một người dùng bằng các biểu đồ bắt mắt (ví dụ: phân bố độ khó của các bài đã giải).
-   So sánh hai người dùng.
-   Tính toán dự đoán Rating cho một kỳ thi.

## Competitive Companion

Công cụ này là một tiện ích mở rộng trình duyệt, dùng để phân tích dữ liệu test mẫu từ trang web. Nó hỗ trợ phân tích hầu hết các nền tảng OJ phổ biến (như Codeforces, AtCoder). Sau khi sử dụng tiện ích này, bạn không cần phải sao chép thủ công dữ liệu test mẫu nữa.

Mã nguồn được lưu trữ tại [jmerle/competitive-companion](https://github.com/jmerle/competitive-companion).

Cách sử dụng:

-   Cài đặt tiện ích mở rộng trên trình duyệt Chrome hoặc Firefox. Công cụ này sẽ gửi dữ liệu test mẫu đã phân tích ở định dạng JSON đến cổng được chỉ định.
-   Cài đặt bất kỳ công cụ nào trên máy cục bộ có thể lắng nghe và đọc dữ liệu từ cổng đó, bạn có thể tham khảo [ví dụ chính thức](https://github.com/jmerle/competitive-companion-example).

Hình ảnh minh họa:

![Minh họa sử dụng Competitive Companion](images/oj-tool-3.apng)

Minh họa được thực hiện bằng [bytetools](https://github.com/zqxyz73/bytetools) của bạn [zqxyz73](https://github.com/zqxyz73).

## ac-predictor

ac-predictor là một tiện ích giúp biết trước sự thay đổi rating của kỳ thi trước khi rating trên AtCoder được cập nhật.

Công cụ này là một script của Tampermonkey, vì vậy trước tiên bạn cần cài đặt [tampermonkey](https://www.tampermonkey.net/).

Sau khi hoàn tất, hãy truy cập [greasyfork](https://greasyfork.org/zh-CN/scripts/369954-ac-predictor) và nhấn cài đặt.

Sau khi cài đặt xong, giao diện bảng xếp hạng của kỳ thi sẽ hiển thị dự đoán thay đổi rating của từng người dùng.

Công cụ này có một phiên bản được dịch sang tiếng Trung bởi [GoodCoder666](https://github.com/GoodCoder666), nhấn vào [đây](https://greasyfork.org/zh-CN/scripts/458528-ac-predictor-cn) để cài đặt.
