author: Ir1d, HeRaNO, NachtgeistW, i-Yirannn, bear-good, ranwen, CoelacanthusHex, billchenchina, Tiger3018, Xeonacid, Cryflmind

## Arbiter

**Arbiter** là công cụ chấm bài do Đại học Hàng không và Du hành Vũ trụ Bắc Kinh (Beihang University) phát triển cho NOI Linux, hiện được sử dụng để chấm điểm trong các kỳ thi lập trình thuộc hệ thống NOI. Theo bài giảng *Hệ thống chấm bài thế hệ mới* (《下一代测评系统》) của Lữ Khải Phong (吕凯风) tại Trại Đông năm 2016, Arbiter được đội ngũ (GAIT) thuộc Đại học Hàng không và Du hành Vũ trụ Bắc Kinh hoàn thiện dưới sự dẫn dắt của thầy Doãn Bảo Lâm (尹宝林).

Sau khi NOI Linux được cập nhật lên phiên bản 2.0, Arbiter cũng được biên dịch lại bằng Qt 5.12.8 và phát hành dưới tên Arbiter 2.0. Vì các môi trường chấm bài về sau đều sử dụng NOI Linux 2.0, nên phiên bản Arbiter được giới thiệu dưới đây là Arbiter 2.0 đi kèm sẵn trong NOI Linux 2.0.

Phần mềm chấm bài này chỉ có thể tìm thấy trên NOI Linux. Vị trí tệp thực thi là `/usr/local/arbiter/local/arbiter_local`.

### Cách sử dụng

#### Cấu hình chương trình

Cấu hình thư mục mã nguồn thí sinh và danh sách thí sinh. Thư mục thí sinh được tạo theo định dạng NOIP:

```text
players/
| -- day1
|    | -- <contestant_1's ID>
|    |     | -- <problem_1>
|    |     |   `-- <problem_1>.c/cpp/pas
|    |     | -- <problem_2>
|    |     |   `-- <problem_2>.c/cpp/pas
|    |     | ...
|    |     | -- <problem_x>
|    |        `-- <problem_x>.c/cpp/pas
|    | -- <contestant_2's ID>
|    |     | -- <problem_1>
|    |     ...
|    ...
| -- day2
|    | -- <contestant_1's ID>
|    |     | -- <problem_1>
|    |     |   `-- <problem_1>.c/cpp/pas
|    |     | -- <problem_2>
|    |     |   `-- <problem_2>.c/cpp/pas
|    |     | ...
|    |     | -- <problem_x>
|    |        `-- <problem_x>.c/cpp/pas
|    | -- <contestant_2's ID>
|    |     | -- <problem_1>
|    |     ...
|    ...
...
```

Trong đó, `<x>` trong `day<x>` là số thứ tự buổi thi, `<contestant_x's ID>` là mã thí sinh, có dạng `<tỉnh>-<mã số>`, ví dụ `HL-001`, `JL-125`, v.v.; `<problem_x>` là tên bài toán. Khi tự kiểm tra (self-test), bạn có thể sử dụng tổ hợp chữ cái, dấu gạch ngang (`-`) và chữ số làm mã thí sinh.

Định dạng danh sách thí sinh như sau:

```text
<contestant_1's ID>,<contestant_1's name>
<contestant_2's ID>,<contestant_2's name>
...
```

Trong đó, `<contestant_x's name>` biểu thị họ tên thí sinh. Lưu tệp này dưới dạng tệp văn bản thuần hoặc tệp csv, có thể sử dụng bảng mã `UTF-8`.

Danh sách thí sinh cũng có thể được thêm thủ công sau khi khởi động Arbiter.

Tiếp theo là cấu hình dữ liệu kiểm thử (test data). Định dạng đặt tên của mỗi bộ test như sau:

```text
<problem_x><y>.in <problem_x><y>.ans
```

Trong đó, `<y>` là số thứ tự bộ test, đánh số bắt đầu từ 1. Phần mở rộng mặc định của dữ liệu đáp án là `.ans`, còn phần mở rộng đầu ra của thí sinh là `.out`, không được nhầm lẫn.

Nếu cần đổi định dạng `.out` đã tạo trước đó sang định dạng `.ans`, trên NOI Linux 2.0 có thể dùng lệnh `rename` để đổi hàng loạt, còn trên Windows có thể dùng lệnh `ren` để đổi hàng loạt. Chúng tôi sẽ giới thiệu cách dùng các lệnh này ở phần sau.

Không cần đặt dữ liệu kiểm thử của từng bài vào các thư mục riêng của từng bài, chỉ cần đặt chung lại với nhau là được.

Sau đó bắt đầu cấu hình thư mục chấm bài.

Ở góc dưới bên trái chọn "Show Applications" (Hiển thị ứng dụng) - "All" (Tất cả) - "Arbiter\_local" để khởi động Arbiter.

![Arbiter\_Home](./images/arbiter_home.png)

Nhấp vào OPEN để mở kỳ thi đã tạo trước đó, sau đó cần chọn tệp `setup.cfg` nằm trong thư mục kỳ thi tương ứng; nhấp vào NEW để tạo mới một kỳ thi, rồi thiết lập tên và thư mục kỳ thi. Lưu ý, cần tạo một thư mục mới **trong thư mục chính (home directory)** của người dùng rồi chọn thư mục đó làm thư mục kỳ thi; nếu tạo thư mục kỳ thi trên Desktop thì sẽ không thể chấm bài được. Nguyên nhân của lỗi này rất có thể là do đường dẫn thư mục kỳ thi không được chứa ký tự tiếng Trung.

![add\_problem](./images/arbiter_addproblem.png)

Ở phần tổng quan đề thi bên trái, nhấp chuột phải -> "Add Contest" (Thêm buổi thi), sau đó nhấp chuột phải vào thẻ buổi thi -> "Add Task" (Thêm bài toán) để tạo bài mới.

Nhấp vào mũi tên hướng xuống bên trái buổi thi để hiển thị toàn bộ, nhấp vào thẻ bài toán, đổi tên bài toán thành tên tiếng Anh của bài, đồng thời chỉnh sửa giới hạn thời gian, giới hạn bộ nhớ và phương thức so sánh. Rất không khuyến khích dùng phương thức so sánh "全文完全直接比较" (so sánh trực tiếp toàn văn bản từng ký tự), vì nó rất không thân thiện với dữ liệu được tạo trên Windows. Có thể tùy chọn trình so sánh (checker) phù hợp với bài toán, nhưng lưu ý bắt buộc phải chọn một trình so sánh, nếu không kết quả chấm sẽ là `No Score.`.

![problem\_list](./images/arbiter_problem.png)

Nhấp vào "File" (Tệp) -> "Save" (Lưu). Thao tác này không thể bỏ qua, nếu không chương trình sẽ không tạo tệp cấu hình bài toán. Lưu ý rằng mỗi lần chỉnh sửa cấu hình bài toán đều phải lưu lại.

Lúc này, khi mở thư mục kỳ thi, bạn sẽ thấy có các thành phần sau:

```text
<name>/
| -- data
| -- evaldata
| -- filter
| -- final
| -- players
| -- result
| -- tmp
`-- day1.info
`-- player.info
`-- setup.cfg
`-- task1_1.info
`-- task1_2.info
`-- team.info
```

Thư mục `filter` chứa một số trình so sánh; thư mục `result` lưu kết quả chấm của thí sinh; thư mục `tmp` là thư mục bộ nhớ đệm khi chấm bài. Trong đó `day<x>.info` là tệp cấu hình buổi thi với `<x>` là số thứ tự buổi thi; tệp `task<x>_<y>.info` là tệp cấu hình bài toán với `<x>` là số thứ tự buổi thi và `<y>` là số thứ tự bài toán.

Đặt thư mục mã nguồn thí sinh đã tạo vào trong thư mục `players/`, lưu ý ở lớp ngoài cùng phải tạo các thư mục `day<x>` tương ứng theo ngày thi. Đặt toàn bộ dữ liệu kiểm thử (không đặt trong thư mục con) vào trong `evaldata`. Nếu có sử dụng trình chấm tùy chỉnh (custom checker), cần đặt trình chấm tùy chỉnh vào trong `filter`.

#### Chấm bài chính thức

Mở thẻ "试题评测" (Chấm bài) sẽ thấy giao diện như sau:

![Pretest](./images/arbiter_pretest.png)

Nếu đã tạo sẵn danh sách thí sinh, chọn trực tiếp "导入名单" (Nhập danh sách) ở bên phải để nhập. Nếu số lượng thí sinh ít, có thể chọn "添加选手" (Thêm thí sinh) ở bên phải để thêm.

Giao diện sau khi nhập như hình dưới.

![Test](./images/arbiter_test.png)

Mã thí sinh trong ví dụ là `HL-001`, chương trình sẽ tự động nhận diện cột "所属" (Đơn vị / Tỉnh). Nếu không phải mã theo quy chuẩn NOIP thì sẽ không nhận diện được.

Chuyển từ chấm buổi 0 sang chấm buổi 1 (hoặc buổi khác). Sau đó chọn "Chọn tất cả" ở bên phải (hoặc chọn các thí sinh chỉ định), tiếp theo chọn "Chấm thí sinh đã chọn" ở phía dưới, chọn các bài toán cần chấm (hoặc toàn bộ các bài), cuối cùng chờ quá trình chấm kết thúc là được.

Thông tin chi tiết từng test cần xem trong thư mục `result`, bên trong sẽ có thư mục kết quả của từng thí sinh, tệp kết quả có phần mở rộng là `.result`, chỉ cần mở xem bằng trình soạn thảo văn bản thuần. Nếu xuất hiện lỗi `No score file.`, có thể kiểm tra xem trong lúc chấm có tạo ra tệp `/tmp/_eval.score` hay không.

### Viết trình chấm tùy chỉnh (Custom Checker)

Bằng cách dịch ngược các trình chấm khác, có thể biết lệnh chạy trình chấm tùy chỉnh là `<problem>_e <in> <out> <ans>`. Ba tham số sau lần lượt đại diện cho tệp đầu vào, tệp đầu ra của thí sinh và tệp đáp án. Kết quả chấm cuối cùng cần được ghi vào tệp `/tmp/_eval.score`, dòng đầu tiên là thông tin chấm bài, dòng thứ hai là điểm số, với 10 điểm là điểm tối đa.

Sau khi biên dịch, tên của trình chấm tùy chỉnh bắt buộc phải là `<problem>_e`, trong đó `<problem>` là tên bài toán. Khi cấu hình bài toán, chọn trình chấm tùy chỉnh rồi chọn trình chấm cần dùng là được.

Trong phần quản lý bài toán tại mục cấu hình bài, đổi phương thức nộp bài từ mã nguồn sang tệp đáp án, sau đó chọn trình chấm tùy chỉnh là có thể chấm các bài dạng chỉ nộp kết quả (output-only).

### Lưu ý

Những nội dung đã được xác nhận cần chú ý:

-   Cần chú ý lưu kỳ thi kịp thời, nếu không có thể bị văng ứng dụng (crash) khi thao tác. Để đảm bảo không bị văng, có thể lưu kỳ thi nhiều lần, hoặc lưu ngay mỗi khi thực hiện một thay đổi.
-   Khi chưa thực hiện chấm bài thì không được nhấp vào mục thống kê điểm ở phía trên, nếu không sẽ khiến Arbiter bị văng ngay lập tức.
-   Do giới hạn stack khi chạy trên Linux, nếu muốn mở không giới hạn stack, cần nhập `ulimit -s unlimited` trong terminal trước rồi mới chạy `arbiter_local` để mở trình chấm, nếu không có thể gặp lỗi `Exceeding memory limit`.
-   Đối với chấm bài chính thức, khi chuẩn bị đề thi cần để tất cả các bài có cùng giới hạn bộ nhớ. Khi chấm, thay `unlimited` trong lệnh thành số kilobyte (KiB) của giới hạn bộ nhớ bài toán, ví dụ: nếu giới hạn bộ nhớ là 512 MiB thì câu lệnh là `ulimit -s $((512 * 1024))`. Nguyên nhân chính gây ra vấn đề này là khi khởi động trực tiếp Arbiter, tiến trình cha của nó là GNOME, nên tiến trình con kế thừa giới hạn dung lượng stack của tiến trình cha.
-   Thư mục làm việc của phần mềm không nên chứa dấu cách; nếu chứa dấu cách, rất dễ dẫn đến việc khi tạo kỳ thi, tất cả các trình chấm mặc định đều không thể sao chép vào thư mục `filter` (tức thư mục `filter` bị trống). Lúc này khi chấm sẽ xảy ra tình trạng toàn bộ bị 0 điểm, đồng thời trong tệp `result` được tạo ra sẽ thấy thông báo `Compile Failed.`.
-   Khi xem mã nguồn mà hiện thông báo "未找到答案文件" (Không tìm thấy tệp đáp án) nghĩa là không tìm thấy mã nguồn của thí sinh.

Những nội dung còn nghi vấn:

-   Rất dễ bị treo máy, ví dụ khi đang chấm số lượng lớn mà di chuyển chuột có thể dẫn đến treo.
-   Thỉnh thoảng bị văng ứng dụng bất chợt (một phần nguyên nhân là do chưa lưu kỳ thi kịp thời).
-   Sau khi thay đổi phương thức so sánh có xác suất bị lỗi không lưu được thay đổi, tức phương thức so sánh sau khi sửa không được áp dụng.
-   Khi cấu hình cần chú ý vấn đề quyền truy cập (permission), nhưng nếu dùng cùng một người dùng để tạo kỳ thi, sao chép dữ liệu và chấm bài thì sẽ không gặp vấn đề về quyền.

### Lỗ hổng

Do thiếu bảo trì trong thời gian dài, hệ thống tồn tại một số lỗ hổng, chẳng hạn như có thể sử dụng `#pragma G++ optimize("O2")` và `__attribute__((__optimize__("-O2")))`, v.v. Có thể sử dụng [gcc-plugins-for-oi](https://github.com/xdu-icpc/gcc-plugins-for-oi) để phát hiện các lệnh này ngay trong giai đoạn biên dịch.

### Đánh giá

Arbiter 1.0.2 sau khi phát triển xong hầu như không có cập nhật thực chất nào, dẫn đến trải nghiệm chấm bài rất kém và giao diện (UI) lạc hậu so với thẩm mỹ hiện đại. Trong NOI Linux 1.4.1, nó cùng với GUIDE đi kèm sẵn trong NOI Linux trở thành đối tượng bị thí sinh và huấn luyện viên phàn nàn gay gắt. Trong NOI Linux 2.0, ngoài việc gỡ bỏ mã nguồn của các trình so sánh và biên dịch lại toàn bộ phần mềm bằng Qt 5, hầu như không có thay đổi lớn nào, và một số vấn đề về độ ổn định vẫn chưa được giải quyết.

??? note "Phụ lục: Cách sử dụng lệnh ren và rename"
    Trong hệ điều hành Windows có tích hợp sẵn một lệnh dùng để đổi tên tệp: `ren`.
    
    Cú pháp lệnh như sau:
    
    ```shell
    ren [<drive>:][<path>]<filename1> <filename2>
    ```
    
    Nếu cần đổi tên toàn bộ tệp trong thư mục làm việc hiện tại, ví dụ đổi tất cả các tệp `.out` thành `.ans`, có thể thực hiện lệnh sau:
    
    ```shell
    ren *.out *.ans
    ```
    
    Nếu thực hiện việc đổi tên tương tự trong môi trường NOI Linux 2.0, có vẻ công cụ dễ dùng nhất hiện nay là lệnh `rename`, nhưng đây không phải lệnh tích hợp sẵn trong môi trường NOI Linux 2.0 nên cần cài đặt trước:
    
    ```shell
    sudo apt install rename
    ```
    
    Lưu ý: Nếu sau khi chạy xuất hiện thông báo `E: Unable to locate package package_name`, bạn cần chạy lệnh này trước: `sudo apt-get update`
    
    Sau khi cài đặt hoàn tất, bạn có thể sử dụng lệnh `rename` bình thường. Cách dùng lệnh `rename` tương tự như thay thế văn bản trực tiếp; cú pháp lệnh trong môi trường NOI Linux 2.0 như sau:
    
    ```shell
    rename 's/<văn bản trước khi sửa>/<văn bản sau khi sửa>/' <filename>
    ```
    
    Trong đó `<filename>` có thể sử dụng ký tự đại diện `*`, hoặc cũng có thể chỉ định một loại tệp cụ thể (ví dụ `*.out`).
    
    Xin lưu ý ở cuối bên trong dấu nháy đơn còn có một dấu `/`, nếu viết thiếu một dấu `/`, lệnh `rename` sẽ báo lỗi: `Substitution replacement not terminated at (user-supplied code)`.
    
    Lúc này, nếu cần đổi tên toàn bộ tệp trong thư mục làm việc hiện tại, ví dụ đổi tất cả các tệp `.out` thành `.ans`, có thể viết như sau:
    
    ```shell
    rename 's/\.out/\.ans/' *
    ```
    
    Trong đó `\.` biểu thị việc escape ký tự `.`.
    
    (Lưu ý nhỏ: Nếu viết thiếu `\.`, giả sử trong thư mục có tệp `outtest.out`, sau khi chạy lệnh này tệp đó sẽ bị đổi thành `anstest.out`)
    
    Tương tự, nếu bạn cần đổi hàng loạt tất cả các tệp có tên `atmost<x>.ans` (trong đó `<x>` là số thứ tự test) thành `test<x>.ans`, bạn có thể viết như sau:
    
    ```shell
    rename 's/atmost/test/' *.ans
    ```
