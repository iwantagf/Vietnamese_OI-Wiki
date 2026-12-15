Trước khi bắt đầu bài viết, toàn thể thành viên nhóm dự án **OI Wiki** rất hoan nghênh bạn đóng góp nội dung cho dự án. Chính nhờ có hàng trăm người như bạn mà mới có **OI Wiki** của ngày hôm nay!

Trang này sẽ liệt kê các quy chuẩn định dạng và phương châm biên tập được khuyến nghị sử dụng trong quá trình viết bài cho **OI Wiki**. Trước khi soạn thảo hoặc chỉnh sửa trang Wiki, vui lòng đọc kỹ các nội dung dưới đây để giúp bạn hoàn thành nội dung với chất lượng cao nhất.

Nếu bạn đã nóng lòng muốn bắt tay vào làm ngay, hãy đọc trước hai mục [Bản tóm tắt (TL;DR)](#bản-tóm-tắt-tldr) và [Minh họa bằng hình ảnh](#minh-họa-bằng-hình-ảnh).

??? abstract "Changelog"
    **Lưu ý**: Chỉ ghi nhận các thay đổi liên quan đến viết bài, rà soát, v.v., không ghi nhận các chỉnh sửa nhỏ về định dạng.
    
    | Thời gian  | Nội dung chính                                                                                                                   | Liên kết Issue/Pull Request liên quan                                                                        |
    | ---------- | -------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------ |
    | 2026-11-07 | Bổ sung yêu cầu định dạng cho mục Đọc thêm, làm rõ sự khác biệt với Tài liệu tham khảo và chú thích                              | [#7140](https://github.com/OI-wiki/OI-wiki/pull/7140)                                                        |
    | 2026-02-22 | Hoàn thiện các quy định liên quan đến sử dụng dấu ngoặc kép                                                                      | [#6793](https://github.com/OI-wiki/OI-wiki/pull/6793)                                                        |
    | 2026-01-07 | Yêu cầu sử dụng dấu chấm toàn giác thay cho dấu chấm câu tiếng Trung                                                             | [#6746](https://github.com/OI-wiki/OI-wiki/pull/6746)                                                        |
    | 2025-08-10 | Thêm yêu cầu định dạng cho chính sổ tay định dạng;<br>Mã nguồn: Bổ sung yêu cầu liên quan đến đoạn mã (snippet)                  | [#6412](https://github.com/OI-wiki/OI-wiki/pull/6412)                                                        |
    | 2025-08-10 | Thêm mục Changelog và TL;DR                                                                                                      | [#6409](https://github.com/OI-wiki/OI-wiki/pull/6409)                                                        |
    | 2024-10-08 | Mã nguồn: Hoàn thiện yêu cầu định dạng để phù hợp với kiểm thử đa nền tảng                                                       | [#5912](https://github.com/OI-wiki/OI-wiki/pull/5912), [#5924](https://github.com/OI-wiki/OI-wiki/pull/5924) |
    | 2024-03-26 | Khi trích dẫn liên kết bài tập OJ, sử dụng liên kết gốc thay vì liên kết gương (mirror)                                          | [#5482](https://github.com/OI-wiki/OI-wiki/pull/5482)                                                        |
    | 2023-10-09 | Plugin giao diện: Bổ sung yêu cầu định dạng cho thẻ tab[^note6]                                                                  | [#5152](https://github.com/OI-wiki/OI-wiki/pull/5152)                                                        |
    | 2023-07-23 | Đối với nội dung tải xuống và cài đặt công cụ, yêu cầu trích dẫn tài liệu chính thức                                             | [#5023](https://github.com/OI-wiki/OI-wiki/pull/5023)                                                        |
    | 2023-04-15 | Bổ sung quy chuẩn sử dụng dấu ngoặc kép                                                                                          | [#4792](https://github.com/OI-wiki/OI-wiki/pull/4792)                                                        |
    | 2023-03-28 | LaTeX: Bảng ký hiệu toán học                                                                                                     | [#4587](https://github.com/OI-wiki/OI-wiki/pull/4587)                                                        |
    | 2023-03-02 | Bổ sung quy chuẩn sử dụng dấu câu toàn giác/bán giác và dấu nối (dash/hyphen)                                                    | [#4726](https://github.com/OI-wiki/OI-wiki/pull/4726)                                                        |
    | 2022-12-13 | Plugin giao diện: Loại bỏ yêu cầu kiểu đổ bóng cho khung thu gọn lồng nhau                                                       | [#4500](https://github.com/OI-wiki/OI-wiki/pull/4500)                                                        |
    | 2022-08-09 | Khi dẫn liên kết nội bộ tới một mục cụ thể, sử dụng tiêu đề tiếng Trung                                                          | [#4057](https://github.com/OI-wiki/OI-wiki/pull/4057)                                                        |
    | 2022-06-12 | Hoàn thiện các yêu cầu liên quan đến thay đổi mục lục[^note4]                                                                    | [#4043](https://github.com/OI-wiki/OI-wiki/pull/4043)                                                        |
    | 2021-09-09 | Plugin giao diện: Bổ sung yêu cầu liên quan đến khung thu gọn                                                                    | [#3517](https://github.com/OI-wiki/OI-wiki/pull/3517)                                                        |
    | 2021-09-03 | LaTeX: `\Leftrightarrow` $\to$ `\iff`                                                                                            | [#3499](https://github.com/OI-wiki/OI-wiki/pull/3499)                                                        |
    | 2021-08-18 | Mã nguồn: Bổ sung yêu cầu định dạng cho mã nguồn bài tập ví dụ                                                                   | [#3447](https://github.com/OI-wiki/OI-wiki/pull/3447)                                                        |
    | 2021-08-12 | Hình ảnh: Ưu tiên sử dụng định dạng APNG cho ảnh động                                                                            | [#3422](https://github.com/OI-wiki/OI-wiki/pull/3422)                                                        |
    | 2021-06-29 | Hình ảnh: Khuyến nghị nộp kèm tệp nguồn                                                                                          | [#3255](https://github.com/OI-wiki/OI-wiki/pull/3255)                                                        |
    | 2021-05-29 | Mã nguồn: Bỏ yêu cầu không xuống dòng với dấu ngoặc nhọn, bổ sung yêu cầu về tính dễ đọc                                         | [#3197](https://github.com/OI-wiki/OI-wiki/pull/3197)                                                        |
    | 2021-03-15 | Bảo trì trang: Chuẩn hóa cách thức gộp Pull Request[^note5]                                                                      | [#3061](https://github.com/OI-wiki/OI-wiki/pull/3061)                                                        |
    | 2021-02-01 | LaTeX: `\lt` $\to$ `<`, `\gt` $\to$ `>`                                                                                          | [#2950](https://github.com/OI-wiki/OI-wiki/pull/2950)                                                        |
    | 2021-01-27 | Khuyến nghị lưu bản sao lưu liên kết ngoài trên [Internet Archive](https://web.archive.org/)                                     | [#2918](https://github.com/OI-wiki/OI-wiki/pull/2918)                                                        |
    | 2020-09-19 | Bảo trì trang: Yêu cầu viết tiêu đề Commit Message và Pull Request[^note4]                                                       | [#2744](https://github.com/OI-wiki/OI-wiki/pull/2744)                                                        |
    | 2020-10-18 | Hình ảnh: Ưu tiên sử dụng định dạng SVG                                                                                          | [#2215](https://github.com/OI-wiki/OI-wiki/pull/2215)                                                        |
    | 2020-08-05 | LaTeX: Bổ sung yêu cầu định dạng cho biến có nhiều chữ cái                                                                       | [#2502](https://github.com/OI-wiki/OI-wiki/pull/2502)                                                        |
    | 2020-07-28 | LaTeX: Môi trường `cases` không được vượt quá hai cột                                                                            | [#2466](https://github.com/OI-wiki/OI-wiki/pull/2466)                                                        |
    | 2020-07-24 | LaTeX: `{n \choose m}` $\to$ `\dbinom{n}{m}`                                                                                     | [#2442](https://github.com/OI-wiki/OI-wiki/pull/2442)                                                        |
    | 2020-07-20 | Markdown: Cấm sử dụng cú pháp gạch ngang chữ (strikethrough)                                                                     | [#2422](https://github.com/OI-wiki/OI-wiki/pull/2422)                                                        |
    | 2020-07-19 | Plugin giao diện: Yêu cầu giữ khoảng trắng thụt lề ở dòng trống trong khung thu gọn[^note3];<br>LaTeX: Bổ sung yêu cầu công thức | [#2412](https://github.com/OI-wiki/OI-wiki/pull/2412)                                                        |
    | 2020-07-11 | Phiên bản đầu tiên                                                                                                               | [#2350](https://github.com/OI-wiki/OI-wiki/pull/2350)                                                        |

## Bản tóm tắt (TL;DR)

Để thuận tiện cho người dùng lần đầu đọc tài liệu này, mục này liệt kê một số điểm trọng tâm trong sổ tay:

-   Lưu trữ tệp:

    -   Sử dụng tên tệp chữ thường, thay khoảng trắng bằng `-`. Xem chi tiết tại [SAVE-1](#SAVE-1).

    -   Không chèn ảnh từ liên kết ngoài. Xem chi tiết tại [SAVE-2](#SAVE-2).

    -   Hình ảnh ưu tiên tối đa định dạng SVG, chỉ sử dụng chuẩn SVG 1.1. Xem chi tiết tại [SAVE-3](#SAVE-3).

    -   Ảnh động nên dùng định dạng SVG hoặc APNG. Xem chi tiết tại [SAVE-4](#SAVE-4).

    -   Ảnh có tệp nguồn nên nộp kèm tệp nguồn. Xem chi tiết tại [SAVE-5](#SAVE-5).

    -   Khi chèn liên kết ngoài nên chèn kèm liên kết lưu trữ (snapshot). Xem chi tiết tại [SAVE-6](#SAVE-6).

    -   Không chèn liên kết nội bộ theo cách chèn liên kết ngoài. Xem chi tiết tại [SAVE-7](#SAVE-7).

-   Dấu câu:

    -   Sử dụng dấu câu chuẩn xác. Thêm **dấu chấm** ở cuối mỗi câu. Xem chi tiết từ [PUNC-1](#PUNC-1) đến [PUNC-7](#PUNC-7).

    -   Chú ý phân biệt các loại dấu nối (hyphen, en dash, em dash). Xem chi tiết tại [PUNC-8](#PUNC-8).

-   Cú pháp Markdown và cú pháp mở rộng của giao diện:

    -   Chỉ nên sử dụng tiêu đề cấp 2, cấp 3, cấp 4. Không dùng tiêu đề thay cho chữ in đậm. Không viết công thức LaTeX trong tiêu đề. Xem chi tiết tại [LINT-1](#LINT-1), [MDFM-1](#MDFM-1), [CONT-4](#CONT-4), [CONT-9](#CONT-9).

    -   Khi sử dụng cú pháp khung thu gọn[^note3] và thẻ tab[^note6], phải giữ mức thụt lề bên trong nhất quán, **kể cả đối với dòng trống**. **Không được bỏ sót** khoảng trắng thụt lề của dòng trống. Xem chi tiết tại [LINT-6](#LINT-6), [MDFM-6](#MDFM-6).

    -   Không sử dụng cú pháp gạch ngang chữ `~~foo~~`. Xem chi tiết tại [LINT-3](#LINT-3).

    -   Công thức dạng khối (block) nên viết là

        ```text
        $$
        a^{2}=b^{2}+c^{2}
        $$
        ```

        thay vì `$$a^{2}=b^{2}+c^{2}$$`. Xem chi tiết tại [LINT-5](#LINT-5).

    -   Sử dụng khung thu gọn thay cho trích dẫn khối (Blockquotes). Xem chi tiết tại [MDFM-5](#MDFM-5).

    -   Khối mã nguồn chỉ nên dùng cú pháp ` ``` ` và bắt buộc phải ghi rõ ngôn ngữ. Xem chi tiết tại [LINT-7](#LINT-7), [MDFM-3](#MDFM-3).

-   Tài liệu tham khảo và chú thích, Đọc thêm:

    -   Tài liệu tham khảo và chú thích dùng để liệt kê các tài liệu liên quan trực tiếp đến nội dung bài viết mà tác giả thực tế đã tham khảo khi viết bài, cũng như các giải thích bổ sung cho phần nội dung chính. Xem chi tiết tại [MDFM-4](#MDFM-4).

    -   Đọc thêm dùng để tác giả giới thiệu cho độc giả quan tâm những tài liệu thường không bắt buộc để hiểu nội dung chính, nhưng giúp hiểu sâu hơn hoặc mở rộng tầm nhìn; các tài liệu vừa mang tính tham khảo vừa mở rộng chỉ liệt kê trong mục "Tài liệu tham khảo và chú thích", không lặp lại. Xem chi tiết tại [MDFM-7](#MDFM-7), [CONT-7](#CONT-7).

-   Công thức LaTeX:
    -   Không được xung đột với [Bảng ký hiệu toán học](./symbol.md). Xem chi tiết tại [MATH-1.1](#MATH-1.1).

    -   Chú ý cách dùng phông chữ, xem chi tiết tại [MATH-1.2](#MATH-1.2), [MATH-1.15](#MATH-1.15), [MATH-2.6](#MATH-2.6), [MATH-2.7](#MATH-2.7).

    -   Không lạm dụng công thức LaTeX. Xem chi tiết tại [MATH-1.14](#MATH-1.14).

    -   Không sử dụng cách biểu diễn của ngôn ngữ lập trình bên trong công thức LaTeX (ví dụ: không dùng $a==b$, $a<<1$, $a\%b$). Không dùng dấu ngoặc vuông nối tiếp nhau ($a[i][j]$). Xem chi tiết tại [MATH-1.9](#MATH-1.9), [MATH-1.10](#MATH-1.10).

-   Mã nguồn:

    -   Ngắn gọn, dễ hiểu nhất có thể, tránh các thói quen xấu như ép dòng (code golf). Đảm bảo tối đa tính dễ đọc, làm nổi bật tư tưởng thuật toán. Xem chi tiết tại [CONT-10](#CONT-10).

    -   Không khuyến khích chèn trực tiếp mã nguồn vào trong tài liệu Markdown. Xem chi tiết tại [CODE-1.1](#CODE-1.1), [CODE-1.2](#CODE-1.2).

## Yêu cầu định dạng đối với tài liệu này

-   <span id="FREQ-1">FREQ-1</span>: Khi sửa đổi các mục của sổ tay định dạng cần đồng thời bổ sung Changelog. Nếu chỉ sửa lỗi định dạng nhỏ thì không cần bổ sung Changelog.
-   <span id="FREQ-2">FREQ-2</span>: Ngoại trừ mục [Bản tóm tắt (TL;DR)](#bản-tóm-tắt-tldr), các mục trong sổ tay định dạng đều cần có mã số không trùng lặp, khớp với biểu thức chính quy `(?<category>[A-Z]{4})-(?<id>[1-9][0-9]*(?:\.[1-9][0-9]*)*)`, trong đó `category` cần mang ý nghĩa trực quan. Văn bản giải thích không cần mã số.
-   <span id="FREQ-3">FREQ-3</span>: Các mục trong [Bản tóm tắt (TL;DR)](#bản-tóm-tắt-tldr) phải xuất phát từ nội dung các chương khác trong sổ tay định dạng, và ở cuối mục cần trích dẫn mã số mục tương ứng.
-   <span id="FREQ-4">FREQ-4</span>: Mã số của mục một khi đã xác định thì không nên thay đổi. Nếu thực sự cần thay đổi (như xóa, gộp mục), phải ghi chú bằng văn bản tương tự như "Đã bãi bỏ", "Chuyển sang XXXX-id".

## Yêu cầu đối với tài liệu đóng góp

Khi bạn dự định đóng góp nội dung cho một phần nào đó, bạn nên nắm rõ ba phần sau:

-   Định dạng lưu trữ tài liệu
-   Tính hợp lý của tài liệu
-   Yêu cầu định dạng của remark-lint và công thức $\rm{\LaTeX}$

### Định dạng trích dẫn và lưu trữ tài liệu

-   <span id="SAVE-1">SAVE-1</span>: **Tên tệp bắt buộc phải viết thường toàn bộ, phân cách bằng dấu `-`.** Ví dụ: `file-name.md`.

-   <span id="SAVE-2">SAVE-2</span>: Hãy đảm bảo tất cả ảnh **liên kết ngoài** được trích dẫn trong tài liệu đều đã được tải về lưu trong thư mục `images` tương ứng **trong kho lưu trữ này** (tránh kích hoạt cơ chế chống hotlink của một số trang web); khuyến nghị đặt tên theo dạng `Tên tài liệu MD + số thứ tự` (có thể tham khảo cách xử lý ảnh trong các tài liệu sẵn có). Ví dụ: tên tệp của bài viết này là `format`, thì ảnh đầu tiên được trích dẫn trong tài liệu sẽ đặt tên là `format1.png`.

-   <span id="SAVE-3">SAVE-3</span>: Khuyến khích sử dụng ảnh định dạng SVG[^ref4] để đạt độ sắc nét và khả năng thu phóng tốt hơn. Do mức độ tương thích chuẩn SVG của các thành phần trong **OI Wiki** khác nhau, hình ảnh của bạn nên tuân theo chuẩn [SVG 1.1](http://www.w3.org/TR/SVG11/).

-   <span id="SAVE-4">SAVE-4</span>: Đối với ảnh động, nếu không thể hoặc không biết cách tạo định dạng SVG, khuyến nghị sử dụng tệp định dạng APNG[^apng]. Người dùng Windows có thể dùng [ScreenToGif](https://www.screentogif.com) để quay, người dùng Linux có thể dùng [Peek](https://github.com/phw/peek) để quay (chú ý chỉnh trong phần cài đặt sang quay APNG). Các trường hợp khác khuyến nghị xuất thành tệp video như MP4 trước rồi chuyển sang APNG; nếu dùng `ffmpeg` có thể dùng lệnh `ffmpeg -i filename.mp4 -f apng filename.apng -plays 0` để chuyển đổi.[^intro-apng]

-   <span id="SAVE-5">SAVE-5</span>: Đối với hình ảnh có cả tệp nguồn và ảnh xuất ra (ví dụ tệp JPG và tệp PSD, hoặc ảnh SVG và mã nguồn TikZ TeX), khuyến nghị lưu tệp nguồn với cùng tên tệp với hình ảnh trong cùng một thư mục.

-   <span id="SAVE-6">SAVE-6</span>: Vui lòng đảm bảo tính ổn định của các liên kết trích dẫn trong tài liệu của bạn. **Không khuyến khích** trích dẫn tài nguyên từ các dịch vụ **tự dựng** (như bài tập trên OJ tự dựng). Khuyến nghị khi thêm liên kết ngoài hãy đồng thời lưu liên kết đó vào Internet Archive[^webarchive] để phòng trường hợp liên kết không thể thay thế bị hỏng.

-   <span id="SAVE-7">SAVE-7</span>: Với liên kết nội bộ trong trang web, vui lòng bỏ tên miền trang web và sử dụng đường dẫn tương đối trỏ tới tệp `.md` tương ứng. Ví dụ, trong trang này (`intro/format`) khi liên kết tới phần giới thiệu mục linh tinh (`misc`), nên dùng `[Giới thiệu mục linh tinh](../misc/index.md)`. Có thể thêm hash vào liên kết để trỏ tới một mục cụ thể, ví dụ [`[Quy chuẩn định dạng thông tin Pull Request](./htc.md#quy-chuẩn-định-dạng-thông-tin-pull-request)`](./htc.md#quy-chuẩn-định-dạng-thông-tin-pull-request); giá trị hash có thể lấy qua nút nằm bên phải mỗi tiêu đề hoặc từ liên kết trong mục lục bên phải trang web.

### Tính hợp lý của tài liệu

**Tính hợp lý** nghĩa là **nội dung** được viết ra phải có các đặc tính sau:

-   <span id="STRC-1">STRC-1</span>: Từ nông đến sâu, độ khó của nội dung nên có tính tiệm tiến.
-   <span id="STRC-2">STRC-2</span>: Tính logic.

    -   <span id="STRC-2.1">STRC-2.1</span>: Đối với nội dung thuộc loại thuật toán hoặc khái niệm toán học, nên cố gắng bao gồm các phần sau:

        1.  Nguyên lý: giải thích nguyên lý tương ứng của nội dung đó;
        2.  Ví dụ: đưa ra 1 \~ 2 ví dụ điển hình;
        3.  Bài tập: dưới tiêu đề này, **chỉ cần đưa ra tên bài tập và liên kết bài tập**. Đối với bài tập thuật toán, thứ tự ưu tiên của OJ cho liên kết bài tập là: OJ gốc (OJ nước ngoài yêu cầu truy cập thông suốt) > UOJ > LOJ > Luogu.

        Trang ví dụ: [IDA\*](../search/idastar.md)

    -   <span id="STRC-2.2">STRC-2.2</span>: Đối với nội dung thuộc loại công cụ, nên cố gắng bao gồm các phần sau:

        1.  Giới thiệu: làm rõ bối cảnh và công dụng của công cụ đó.
        2.  Cách cấu hình: trình bày chi tiết quá trình cấu hình môi trường và sử dụng; phương pháp tải xuống và cài đặt nên ưu tiên trích dẫn tài liệu chính thức.

        Trang ví dụ: [WSL (Windows 10)](../tools/wsl.md)

Trừ trường hợp nội dung hiện có chất lượng quá thấp, khuyến nghị đóng góp theo hướng **bổ sung** thay vì ghi đè trực tiếp. Nếu chưa chắc chắn, có thể tham khảo mục [Kênh trao đổi trong Giới thiệu dự án](./about.md#kênh-trao-đổi) để liên hệ với nhóm dự án **OI Wiki**.

### Yêu cầu định dạng cơ bản của tài liệu

#### Yêu cầu định dạng của Remark-lint

[remark-lint](https://github.com/remarkjs/remark-lint) có thể tự động thống nhất phong cách cho các tệp trong dự án. Tệp cấu hình hiện đang được **OI Wiki** kích hoạt được lưu tại [.remarkrc.js](https://github.com/OI-wiki/OI-wiki/blob/master/.remarkrc.js).

Trong quá trình cấu hình, nhóm dự án **OI Wiki** cũng gặp một số vấn đề mà `remark-lint` không xử lý tốt được, vì vậy vui lòng tuân thủ nghiêm ngặt các yêu cầu sau khi biên tập tài liệu:

-   <span id="LINT-1">LINT-1</span>: Không sử dụng tiêu đề cấp 1 như `<h1>` hoặc `# Tiêu đề`.

-   <span id="LINT-2">LINT-2</span>: Sau dấu `#` của tiêu đề phải có một dấu cách bán giác, ví dụ: `## Giới thiệu`.

-   <span id="LINT-3">LINT-3</span>: Do `remark-lint` không xử lý tốt cú pháp gạch ngang chữ (strikethrough), vui lòng không sử dụng cú pháp gạch ngang chữ (một lý do khác là nội dung bị gạch ngang đa phần mang tính "đùa cợt", không giúp ích nhiều cho người đọc hiểu bài, không phù hợp với [Yêu cầu về cách diễn đạt nội dung](#CONT-5) trong mục "Yêu cầu định dạng nội dung văn bản" bên dưới).

-   <span id="LINT-4">LINT-4</span>: Danh sách:
    -   <span id="LINT-4.1">LINT-4.1</span>: Trước danh sách phải có dòng trống để tách đoạn mới.
    -   <span id="LINT-4.2">LINT-4.2</span>: Khi dùng danh sách có thứ tự (như `1. Ví dụ`), sau dấu chấm phải có dấu cách.

-   <span id="LINT-5">LINT-5</span>: Công thức dạng khối (display math) phải có một dòng trống ở cả phía trước và phía sau, nếu không sẽ bị hiểu nhầm là công thức nội dòng (inline).

-   <span id="LINT-6">LINT-6</span>: Khi sử dụng cú pháp Details bắt đầu bằng `???` hoặc `!!!`, mỗi dòng văn bản nằm trong khung văn bản của cú pháp Details bắt buộc phải có ít nhất 4 dấu cách ở đầu dòng.

    **Kể cả dòng trống cũng phải giữ mức thụt lề nhất quán với các dòng khác. Vui lòng không sử dụng tính năng tự động cắt bỏ khoảng trắng cuối dòng (trim trailing whitespace) của trình soạn thảo.**

    ???+ success "Ví dụ"
        Trong đoạn mã dưới đây dùng `␣` để biểu thị dấu cách ` `.
        
        ```text
        ???+ warning
        ␣␣␣␣Hãy nhớ thêm 4 dấu cách trước văn bản. Các cú pháp khác vẫn giống cú pháp Markdown.
        ␣␣␣␣
        ␣␣␣␣Nếu không thêm 4 dấu cách, văn bản sẽ không nằm trong khung Details.
        ␣␣␣␣
        ␣␣␣␣Câu hỏi `???` này là gì sẽ được giải đáp ở [phần sau](#MDFM-5).
        ```
        
        ???+ warning "Cảnh báo"
            Hãy nhớ thêm 4 dấu cách trước văn bản. Các cú pháp khác vẫn giống cú pháp Markdown.
            
            Nếu không thêm 4 dấu cách, văn bản sẽ không nằm trong khung Details.
            
            Câu hỏi `???` này là gì sẽ được giải đáp ở [phần sau](#MDFM-5).

-   <span id="LINT-7">LINT-7</span>: Với khối văn bản thuần (plain text) có định dạng khối mã, vui lòng dùng ` ```text`. Việc dùng trực tiếp ` ``` ` mà không chỉ định ngôn ngữ bên trong có thể khiến nội dung bị thụt lề sai.

#### Sử dụng dấu câu

-   <span id="PUNC-1">PUNC-1</span>: Vui lòng thêm **dấu chấm** ở cuối mỗi câu.

<!-- scripts.linter.postprocess.fix_full_stop off -->

-   <span id="PUNC-2">PUNC-2</span>: Vui lòng sử dụng đúng dấu câu **toàn giác** và **bán giác**. Tiếng Hán dùng ký hiệu toàn giác, tiếng Anh dùng ký hiệu bán giác. Khi chèn tiếng Anh trong tiếng Trung, vui lòng tham khảo [Quy chuẩn biên tập khi chèn tiếng Anh trong xuất bản phẩm tiếng Trung](https://www.nppa.gov.cn/xxgk/fdzdgknr/hybz/202210/t20221004_445147.html). Đặc biệt, vui lòng dùng dấu chấm toàn giác 「．」 thay cho dấu chấm tròn tiếng Trung 「。」.

<!-- scripts.linter.postprocess.fix_full_stop on -->

<!-- scripts.linter.postprocess.fix_quotation off -->

-   <span id="PUNC-3">PUNC-3</span>: Do `“……”` và `‘……’` không phân biệt toàn giác/bán giác, vui lòng dùng `「……」` làm dấu ngoặc kép toàn giác, `"..."` làm dấu ngoặc kép bán giác, `『……』` làm dấu ngoặc đơn toàn giác, `'...'` làm dấu ngoặc đơn bán giác.

<!-- scripts.linter.postprocess.fix_quotation on -->

-   <span id="PUNC-4">PUNC-4</span>: Chú ý phân biệt việc sử dụng **dấu phẩy liệt kê (顿号)** và **dấu phẩy (逗号)**.
-   <span id="PUNC-5">PUNC-5</span>: Chú ý vị trí của **dấu ngoặc đơn**. Vị trí của ngoặc trong câu và ngoặc ngoài câu là khác nhau.
-   <span id="PUNC-6">PUNC-6</span>: Thường sử dụng **dấu chấm phẩy** để biểu thị mối quan hệ giữa các câu ghép trong môi trường danh sách.
-   <span id="PUNC-7">PUNC-7</span>: Đối với danh sách có thứ tự, khuyến nghị thêm **dấu chấm phẩy** sau mỗi mục và thêm **dấu chấm** sau mục cuối cùng của danh sách; đối với danh sách không có thứ tự, khuyến nghị thêm **dấu chấm** sau mỗi mục.
-   <span id="PUNC-8">PUNC-8</span>: Chú ý phân biệt các loại dấu nối khác nhau, như hyphen (thường dùng U+002D hyphen-minus (`-`), tức phím "dấu trừ" trên bàn phím), U+2013 en dash (`–`) và U+2014 em dash (`—`). (Trong tiếng Anh khi nối nhiều tên người phải dùng en dash, nhưng cực kỳ hay bị dùng nhầm thành hyphen. Các lỗi dùng nhầm khác khá hiếm, cơ bản chỉ cần nhớ điểm này là được.) Xem chi tiết tại [Dấu nối - Wikipedia](https://zh.wikipedia.org/wiki/%E8%BF%9E%E6%8E%A5%E5%8F%B7).

    ???+ success "Ví dụ"
        -   Các kỳ thi học sinh giỏi môn khoa học của học sinh trung học chủ yếu bao gồm Olympic Tin học, Olympic Tin học, Olympic Tin học, Olympic Tin học và Olympic Tin học (ai viết ví dụ này đề nghị bế đi).
        -   "Cậu ăn cơm chưa?" Lý Tứ hỏi Trương Tam.
        -   Tôi muốn nói với bạn rằng: "Tôi thực sự rất thích bạn."
        -   "Cẩu lợi quốc gia sinh tử dĩ, khởi nhân họa phúc tị xu chi!"
        -   Trương Hoa thi đỗ đại học; Lý Bình vào trường kỹ thuật; tôi làm công nhân: chúng tôi đều có tiền đồ tươi sáng.[^note1]
        -   Dưới đây là quy trình cơ bản của thuật toán này:
            1.  Khởi tạo khoảng cách tới các đỉnh bằng vô cùng, đánh dấu tất cả các đỉnh là chưa thăm, khởi tạo một hàng đợi;
            2.  Đưa đỉnh xuất phát vào hàng đợi, đánh dấu đỉnh xuất phát là đã thăm, cập nhật khoảng cách tới đỉnh xuất phát bằng $0$;
            3.  Lấy phần tử đầu hàng đợi ra, đánh dấu phần tử đó là chưa thăm;
            4.  Duyệt tất cả các cạnh nối với phần tử này, nếu tồn tại đường đi ngắn hơn tới đỉnh đó thì thực hiện thao tác nới lỏng (relax);
            5.  Nếu đỉnh này chưa được thăm, đưa đỉnh này vào hàng đợi và đánh dấu đỉnh này là đã thăm;
            6.  Quay lại bước 3 cho đến khi hàng đợi rỗng.
        -   Thuật toán KMP (Knuth–Morris–Pratt algorithm, KMP algorithm) được Knuth, Pratt và Morris cùng công bố vào năm 1977.[^note2]

#### Yêu cầu định dạng Markdown và cú pháp mở rộng của giao diện

-   <span id="MDFM-1">MDFM-1</span>: Khi muốn nhấn mạnh, vui lòng sử dụng `**SOMETHING**` và `「」` (hoặc dấu ngoặc kép), không dùng tiêu đề một cấp nào đó, vì dùng tiêu đề sẽ làm rối loạn cấu trúc phân cấp bài viết và/hoặc gây lỗi mục lục.

-   <span id="MDFM-2">MDFM-2</span>: Khi cần trích dẫn liên kết bài tập, nên ưu tiên sử dụng liên kết từ kho bài tập của OJ gốc thay vì liên kết gương (mirror).

-   <span id="MDFM-3">MDFM-3</span>: Vui lòng sử dụng đúng chức năng khối của Markdown. Chèn mã nội dòng dùng một cặp dấu huyền (backtick) bao quanh đoạn mã; mã dạng khối dùng một cặp ` ``` ` bao quanh khối mã (dấu huyền là ký tự dưới dấu ngã ở góc trên bên trái bàn phím), và sau ` ``` ` đầu tiên vui lòng ghi thêm tên ngôn ngữ (ví dụ: ` ```cpp`).

    ???+ success "Ví dụ"
        ````text
        ```cpp
        // #include<stdio.h>    // Cách viết không tốt
        #include <cstdio>  // Cách viết tốt
        ```
        ````
        
        ```cpp
        // #include<stdio.h>    // Cách viết không tốt
        #include <cstdio>  // Cách viết tốt
        ```

-   <span id="MDFM-4">MDFM-4</span>: "Tài liệu tham khảo và chú thích" dùng để liệt kê các tài liệu liên quan trực tiếp đến nội dung bài viết mà tác giả thực tế đã tham khảo khi viết bài, cũng như giải thích bổ sung cho phần nội dung chính. Có thể dùng chú thích cuối trang (footnote) hoặc danh sách để liệt kê tài liệu.

    Định dạng chú thích cuối trang như sau:

    ```markdown
    Nội dung văn bản.[^Tên chú thích]
    [^Tên chú thích]: Nội dung tài liệu tham khảo. Lưu ý: dấu hai chấm là dấu hai chấm tiếng Anh, theo sau bởi một dấu cách.
    ```

    Tên chú thích có thể dùng số hoặc chữ. Vị trí đặt tên chú thích tuân theo quy tắc đặt dấu ngoặc. Để đảm bảo thẩm mỹ, khuyến nghị tên chú thích trong cùng một trang tuân theo quy luật đặt tên thống nhất, ví dụ: `ref1`, `ref2`, `note1`...

    Định nghĩa của các chú thích cuối trang được đặt thống nhất dưới tiêu đề cấp 2 `## Tài liệu tham khảo và chú thích`.

    ???+ success "Ví dụ"
        ```markdown
        Khi `#include <cxxxx>` có thể thay thế `#include <xxxx.h>`, nên sử dụng dạng trước.[^ref1]
        
        Ngày 21 tháng 1 năm 2020, CCF tuyên bố khôi phục NOIP.[^ref2]
        
        ## Tài liệu tham khảo và chú thích
        
        [^ref1]: [cstdio stdio.h namespace](https://stackoverflow.com/questions/10460250/cstdio-stdio-h-namespace)
        
        [^ref2]: [Thông báo của CCF về việc khôi phục kỳ thi NOIP - Hiệp hội Máy tính Trung Quốc](https://www.ccf.org.cn/c/2020-01-21/694716.shtml)
        ```
        
        Khi `#include <cxxxx>` có thể thay thế `#include <xxxx.h>`, nên sử dụng dạng trước.[^ref1]
        
        Ngày 21 tháng 1 năm 2020, CCF tuyên bố khôi phục NOIP.[^ref2]

-   <span id="MDFM-5">MDFM-5</span>: Khuyến khích sử dụng định dạng mở rộng `???+note` của giao diện (tức [Collapsible Blocks](https://squidfunk.github.io/mkdocs-material/reference/admonitions/#collapsible-blocks)) để mô tả đề bài và mã tham khảo. Cũng có thể dùng định dạng này để trình bày các nội dung cần giới thiệu bổ sung khác.

    Mã ví dụ (trong mã dưới đây dùng `␣` để biểu thị dấu cách ` `):

    ```text
    ??? note "Tiêu đề"
    ␣␣␣␣Khung văn bản này sẽ mặc định được thu gọn.
    ␣␣␣␣
    ␣␣␣␣Khuyến nghị đặt **mã giải bài** vào trong khung văn bản thu gọn.

    ???+note "[Bài「A + B Problem」trên HDOJ](https://acm.hdu.edu.cn/showproblem.php?pid=1000)"
    ␣␣␣␣Tiêu đề cũng có thể dùng siêu liên kết Markdown. Siêu liên kết ở đây là bài「A + B Problem」trên HDOJ.
    ␣␣␣␣
    ␣␣␣␣Ngoài ra khuyến khích **gắn liên kết đề gốc** theo cách này.
    ␣␣␣␣
    ␣␣␣␣Chú ý vị trí của dấu ngoặc kép.
    ```

    Hiệu ứng:

    ??? note "Tiêu đề"
        Khung văn bản này sẽ mặc định được thu gọn.
        
        Khuyến nghị đặt **mã giải bài** vào trong khung văn bản thu gọn.

    ???+ note "[Bài「A + B Problem」trên HDOJ](https://acm.hdu.edu.cn/showproblem.php?pid=1000)"
        Tiêu đề cũng có thể dùng siêu liên kết Markdown. Siêu liên kết ở đây là bài「A + B Problem」trên HDOJ.
        
        Ngoài ra khuyến khích **gắn liên kết đề gốc** theo cách này.
        
        Chú ý vị trí của dấu ngoặc kép.

    Điểm khác biệt giữa hai định dạng là loại có dấu `+` sẽ mặc định mở sẵn, còn loại không có dấu `+` sẽ mặc định thu gọn.

    Tiêu đề của khung thu gọn, tức nội dung sau `note` trong `???+note`, cần được bao trong cặp dấu `"`. Nội dung bên trong hỗ trợ cú pháp Markdown. Xem chi tiết tại [Admonition - Changing the title](https://squidfunk.github.io/mkdocs-material/reference/admonitions/#changing-the-title). (Loại không có tính năng thu gọn là Admonitions thông thường, tham khảo [Admonitions - Material for MkDocs](https://squidfunk.github.io/mkdocs-material/reference/admonitions)).

-   <span id="MDFM-6">MDFM-6</span>: Khi cần thêm mã nguồn bằng nhiều ngôn ngữ khác nhau, khuyến khích dùng Content tabs để có thể chuyển đổi qua lại giữa các ngôn ngữ. Content tabs còn có các cách dùng khác, xem chi tiết tại [Content tabs](https://squidfunk.github.io/mkdocs-material/reference/content-tabs/#usage). Cách sử dụng và hiệu ứng như sau.

    ???+ success "Ví dụ"
        Lưu ý cần thêm 4 dấu cách trước văn bản (bên dưới biểu thị bằng `␣`). Các cú pháp khác vẫn giống cú pháp Markdown.
        
        ````text
        === "C"
        ␣␣␣␣```c
        ␣␣␣␣#include <stdio.h>
        ␣␣␣␣
        ␣␣␣␣int main(void) {
        ␣␣␣␣  printf("Hello world!\n");
        ␣␣␣␣  return 0;
        ␣␣␣␣}
        ␣␣␣␣```
        
        === "C++"
        ␣␣␣␣```cpp
        ␣␣␣␣#include <iostream>
        ␣␣␣␣
        ␣␣␣␣int main(void) {
        ␣␣␣␣  std::cout << "Hello world!" << std::endl;
        ␣␣␣␣  return 0;
        ␣␣␣␣}
        ␣␣␣␣```
        ````
        
        === "C"
            ```c
            #include <stdio.h>
            
            int main(void) {
              printf("Hello world!\n");
              return 0;
            }
            ```
        
        === "C++"
            ```cpp
            #include <iostream>
            
            int main(void) {
              std::cout << "Hello world!" << std::endl;
              return 0;
            }
            ```

Nếu còn thắc mắc về `mkdocs-material` (giao diện mà chúng ta sử dụng), bạn có thể tham khảo thêm [Hướng dẫn sử dụng MkDocs](https://github.com/ctf-wiki/ctf-wiki/wiki/Mkdocs-%E4%BD%BF%E7%94%A8%E8%AF%B4%E6%98%8E), nơi giới thiệu cách sử dụng các plugin của giao diện `mkdocs-material`.

-   <span id="MDFM-7">MDFM-7</span>: `## Đọc thêm` dùng để tác giả giới thiệu cho những độc giả quan tâm các tài liệu giúp hiểu sâu hơn hoặc mở rộng tầm nhìn, thường không bắt buộc để hiểu nội dung chính. Phần đọc thêm nên được liệt kê thành từng mục dưới tiêu đề cấp 2 độc lập `## Đọc thêm`, mỗi mục dùng tiêu đề tài liệu hoặc văn bản liên kết mô tả rõ nội dung và trỏ về tài liệu gốc. Phần đọc thêm không được trùng với tài liệu trong `## Tài liệu tham khảo và chú thích`; chỉ những tài liệu không được trích dẫn trong bài viết chính và thuần túy dùng để mở rộng tầm nhìn mới được đưa vào "Đọc thêm".

    ???+ success "Ví dụ"
        ```markdown
        Độ phức tạp thời gian tệ nhất khi không dùng hợp nhất theo kích thước/hạng (heuristic merge) mà chỉ dùng nén đường đi (path compression) là $O(m\log n)$, điều này đã được chứng minh trong bài báo của Tarjan[^tarjan].
        
        Nén đường đi trong một lần hợp nhất có thể gây ra rất nhiều thay đổi, đôi khi không phù hợp để sử dụng; ví dụ trong DSU bền bỉ (Persistent DSU), chia để trị trên Segment Tree + DSU, thông thường chỉ sử dụng hợp nhất theo kích thước/hạng. Về thảo luận liên quan đến tối ưu nén đường đi nhị phân, có thể đọc phần đọc thêm để tìm hiểu chi tiết.
        
        ## Đọc thêm
        
        -   [Có thực sự tồn tại tối ưu nén đường đi nhị phân trong DSU không?](https://www.zhihu.com/question/28410263/answer/40966441)
        
        ## Tài liệu tham khảo và chú thích
        
        [^tarjan]: Tarjan, R. E., & Van Leeuwen, J. (1984). Worst-case analysis of set union algorithms. Journal of the ACM (JACM), 31(2), 245-281.
        ```
        
        Độ phức tạp thời gian tệ nhất khi không dùng hợp nhất theo kích thước/hạng (heuristic merge) mà chỉ dùng nén đường đi (path compression) là $O(m\log n)$, điều này đã được chứng minh trong bài báo của Tarjan[^tarjan].
        
        Nén đường đi trong một lần hợp nhất có thể gây ra rất nhiều thay đổi, đôi khi không phù hợp để sử dụng; ví dụ trong Persistent DSU, chia để trị trên Segment Tree + DSU, thông thường chỉ sử dụng hợp nhất theo kích thước/hạng. Về thảo luận liên quan đến tối ưu nén đường đi nhị phân, có thể đọc phần đọc thêm để tìm hiểu chi tiết.

#### Yêu cầu định dạng nội dung văn bản

-   <span id="CONT-1">CONT-1</span>: Tất cả chữ **OI Wiki** đều phải được in đậm.

-   <span id="CONT-2">CONT-2</span>: Ở đầu trang nên có một đoạn văn bản ngắn gọn (như "Trang này sẽ giới thiệu...") để tóm tắt nội dung trang.

    ???+ success "Ví dụ"
        Trang này sẽ liệt kê các quy chuẩn định dạng và phương châm biên tập được khuyến nghị sử dụng trong quá trình viết bài cho **OI Wiki**.

-   <span id="CONT-3">CONT-3</span>: Đối với các trang liên quan đến "Kiến thức tiên quyết", vui lòng thêm một dòng **Kiến thức tiên quyết:...** ở đầu trang, đặt trước phần tóm tắt trang. Định dạng như sau:

    `Kiến thức tiên quyết: [Trang nội bộ 1](url1), [Trang nội bộ 2](url2) và [Trang nội bộ 3](url3)`

    ???+ success "Ví dụ"
        Kiến thức tiên quyết: [Độ phức tạp thời gian](../basic/complexity.md)
        
        Trang này sẽ giới thiệu kiến thức cơ bản về lý thuyết tính toán.

-   <span id="CONT-4">CONT-4</span>: Vui lòng chú ý cấu trúc tài liệu. Cấu trúc tài liệu phải mạch lạc, phân tầng rõ ràng. Đừng để xảy ra chuyện như "tiêu đề cấp 5" nữa, một bài viết bình thường không cần đến tầng cấu trúc phức tạp như vậy.

-   <span id="CONT-5">CONT-5</span>: Vui lòng chú ý cách diễn đạt nội dung. Là một trang bách khoa, ngôn ngữ mà **OI Wiki** sử dụng phải mang tính văn viết và khách quan. Những nội dung mang tính "đùa cợt" không giúp ích nhiều cho việc đọc hiểu của độc giả không nên xuất hiện trong **OI Wiki**.

-   <span id="CONT-6">CONT-6</span>: Cố gắng cung cấp tiêu đề đầy đủ hoặc gợi ý dễ nhận biết cho các liên kết, tránh dùng URL trần và các mô tả mơ hồ như "cái này", "trang này". Mỗi siêu liên kết đều nên được mô tả rõ ràng để độc giả biết liên kết đó sẽ dẫn tới đâu.

    Khuyến nghị dùng tiêu đề của bài viết gốc hoặc tiêu đề tab.

    ???+ failure "Cách viết không khuyến khích"
        ```markdown
        Vui lòng tham khảo [trang này](https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/syncing-a-fork)
        
        Vui lòng tham khảo <https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/syncing-a-fork>
        ```
        
        Vui lòng tham khảo [trang này](https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/syncing-a-fork)
        
        Vui lòng tham khảo <https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/syncing-a-fork>

    ???+ success "Cách viết khuyến khích"
        ```markdown
        Vui lòng tham khảo trang hướng dẫn chính thức của GitHub [Syncing a fork - GitHub Docs](https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/syncing-a-fork)
        ```
        
        Vui lòng tham khảo trang hướng dẫn chính thức của GitHub [Syncing a fork - GitHub Docs](https://docs.github.com/en/github/collaborating-with-issues-and-pull-requests/syncing-a-fork)

-   <span id="CONT-7">CONT-7</span>: Do giới hạn của định dạng Markdown, hai tiêu đề cấp 2 `## Tài liệu tham khảo và chú thích` và `## Đọc thêm` bắt buộc phải đặt ở cuối bài và mỗi mục chỉ xuất hiện tối đa một lần. Nếu cả hai cùng tồn tại, `## Tài liệu tham khảo và chú thích` bắt buộc phải đặt ngay sau `## Đọc thêm`.

-   <span id="CONT-8">CONT-8</span>: Tất cả các số dùng làm số thứ tự khuyến nghị viết bằng chữ. Ví dụ:
    -   Số hạng thứ nhất của dãy số.
    -   Dòng thứ nhất của tệp đầu vào.

-   <span id="CONT-9">CONT-9</span>: Cố gắng tránh sử dụng công thức MathJax trong tiêu đề, bất kể tiêu đề cấp mấy. Dùng công thức trong tiêu đề có thể khiến mục lục hiển thị sai.[^ref3]

-   <span id="CONT-10">CONT-10</span>: Vui lòng chú ý tính dễ đọc của mã nguồn.

    -   <span id="CONT-10.1.1">CONT-10.1.1</span>: Mã nguồn cần có logic rõ ràng, ngắn gọn dễ hiểu nhất có thể. Không ép dòng quá mức, không đưa vào quá nhiều mã không liên quan. Cố gắng tránh những nội dung không liên quan đến tư tưởng thuật toán.
    -   <span id="CONT-10.1.2">CONT-10.1.2</span>: Khuyến khích thêm chú thích phù hợp trong mã tham khảo để độc giả dễ hiểu.

    Đối với các ngôn ngữ nhóm C/C++:

    -   <span id="CONT-10.2.1">CONT-10.2.1</span>: Hạn chế tối đa các chỉ thị tiền biên dịch và định nghĩa macro gây ảnh hưởng đến việc đọc hiểu.

    -   <span id="CONT-10.2.2">CONT-10.2.2</span>: Không dùng `0` thay cho `false`/`NULL`/`nullptr`, không dùng `1` thay cho `true`.

    -   <span id="CONT-10.2.3">CONT-10.2.3</span>: Khi khai báo [bí danh kiểu (type alias)](https://en.cppreference.com/w/cpp/language/type_alias), không khuyến khích dùng `typedef`, khuyến khích dùng `using`.

    -   <span id="CONT-10.2.4">CONT-10.2.4</span>: Không khuyến khích dùng macro để định nghĩa hằng số, khuyến khích dùng trực tiếp các từ khóa `constexpr`/`const` để định nghĩa hằng số.

    -   <span id="CONT-10.2.5">CONT-10.2.5</span>: Không khuyến khích dùng từ khóa `inline` cho hàm, xem chi tiết tại [Tối ưu biên dịch](../lang/optimizations.md#inline---nội-tuyến).

    -   <span id="CONT-10.2.6">CONT-10.2.6</span>: Hạn chế tối đa các kỹ thuật lập trình meta template phức tạp như type traits, chuyên biệt hóa từng phần (partial specialization). Nếu thực sự cần dùng, phải thêm chú thích giải thích ý nghĩa.

        ???+ failure "Cách viết không khuyến khích"
            ```cpp
            --8<-- "docs/intro/code/format/format_1.cpp:not-recommended"
            ```
            
            Đoạn mã này đưa ra một cài đặt phức tạp để tìm [ước chung lớn nhất](../math/number-theory/gcd.md), trong đó:
            
            -   Hàm `gcd` thứ nhất nhận hai số nguyên không dấu `x`, `y`, trả về ước chung lớn nhất của `x`, `y`, phạm vi kiểu trả về đảm bảo chứa được đồng thời cả `x` và `y`.
            -   Hàm `gcd` thứ hai nhận hai số nguyên `x`, `y`, trong đó có ít nhất một số là số nguyên có dấu, trả về ước chung lớn nhất của `x`, `y`.
            -   Hàm `gcd` thứ ba nhận nhiều hơn hai số nguyên, trả về ước chung lớn nhất của các số nguyên đó.
            -   Hàm `gcd` thứ tư nhận một container, trả về ước chung lớn nhất của tất cả các số trong container.
            
            Đối với **OI Wiki**, chúng ta chỉ quan tâm đến tư tưởng của thuật toán ước chung lớn nhất; đoạn mã này bao hàm quá nhiều chi tiết kỹ thuật phức tạp và không liên quan, cần tránh sử dụng.

        ???+ success "Cách viết khuyến khích"
            ```cpp
            --8<-- "docs/intro/code/format/format_1.cpp:recommended"
            ```
            
            Những vấn đề như "thêm kiểm tra kiểu", "xử lý đầu vào số âm", "cho phép hàm hỗ trợ nhiều tham số" thuộc về khía cạnh kỹ thuật phần mềm nhiều hơn; trọng tâm của chúng ta luôn phải là tư tưởng thuật toán.

#### Yêu cầu định dạng công thức LaTeX

LaTeX là lựa chọn hàng đầu để dàn trang công thức, chúng ta cần sử dụng nó một cách chính xác. Do đó chúng tôi có những yêu cầu nghiêm ngặt đối với việc sử dụng LaTeX. Nếu bạn muốn làm quen nhanh, có thể đọc bảng ở cuối mục này.

-   <span id="MATH-1.1">MATH-1.1</span>: Ký hiệu bạn sử dụng không được xung đột với các ký hiệu quy định trong [Bảng ký hiệu toán học](./symbol.md).

-   <span id="MATH-1.2">MATH-1.2</span>: Dùng kiểu chữ Roman cho chữ số, hằng số, toán tử và hàm. Dùng kiểu chữ Italic cho biến và chỉ số. LaTeX đã định nghĩa sẵn một số hằng số, hàm, toán tử phổ biến mà ta có thể gọi trực tiếp, bao gồm nhưng không giới hạn ở:

    ```latex
    \log, \ln, \lg, \sin, \cos, \tan, \sec, \csc, \cot, \gcd, \min, \max, \exp, \inf, \mod, \bmod, \pmod
    ```

    Vì vậy khi nhập hằng số, tên hàm, toán tử, hãy kiểm tra trước xem có nên dùng kiểu Roman hay phông chữ khác không. Cách viết ký hiệu LaTeX có thể tham khảo trang [Supported Functions của KaTeX](https://katex.org/docs/supported.html) (không phải tất cả), hoặc tìm kiếm thêm.

    Do LaTeX viết chữ cái Hy Lạp thường ở kiểu Roman khá bất tiện, nên hằng số, toán tử và hàm là chữ cái Hy Lạp thường có thể dùng kiểu Italic, ví dụ $\pi$ và $\delta$ trong $\delta x$.

    Nếu gặp **tên hàm** cần dùng kiểu Roman nhưng chưa được định nghĩa sẵn, ta có thể dùng `$\operatorname{something}$` để tạo, ví dụ dùng `$\operatorname{lcm}$` để tạo ký hiệu bội chung nhỏ nhất (hàm) đứng thẳng. Tương tự, tạo **hằng số** kiểu Roman dùng `$\mathrm{}$`; tạo ký hiệu in đậm kiểu Roman dùng `$\mathbf{}$`; tạo ký hiệu in đậm kiểu Italic dùng `$\boldsymbol{}$` (như vector $\boldsymbol{a}$). Đối với biến có nhiều chữ cái, nên dùng `$\textit{}$`. Các nội dung phi toán học khác, bao gồm chữ tiếng Anh, ký hiệu đặc biệt, đều dùng `$\text{}$`. Chữ viết thông thường thì khuyến nghị không đặt trong công thức LaTeX.

-   <span id="MATH-1.3">MATH-1.3</span>: Nếu biểu thức cần ngắt dòng (thường gặp ở công thức dạng khối khá dài), cần tuân thủ các quy tắc ngắt dòng sau:

    -   <span id="MATH-1.3.1">MATH-1.3.1</span>: Đặt dấu ngắt dòng trước dấu $=$, $+$, $-$, $\pm$, $\mp$; nếu cần thiết cũng có thể đặt trước $\times$, $\cdot$, $/$, ví dụ:

        $$
        \begin{aligned}
            \mathrm{e}^x &= \sum\limits_{n=0}^{\infty} \frac{x^n}{n!} \\
            &= \phantom{+} 1 + x + \frac{x^2}{2} \\
            & \phantom{=} + \frac{x^3}{6} + \frac{x^4}{24} + \dots \\
        \end{aligned}
        $$

    -   <span id="MATH-1.3.2">MATH-1.3.2</span>: Cùng một toán tử không được xuất hiện đồng thời cả trước và sau dấu ngắt dòng.

    -   <span id="MATH-1.3.3">MATH-1.3.3</span>: Dấu ngắt dòng hạn chế tối đa xuất hiện bên trong biểu thức nằm trong ngoặc.

-   <span id="MATH-1.4">MATH-1.4</span>: Khi dùng phân số nội dòng, vui lòng dùng `$\dfrac{}{}$`. Ví dụ `$\dfrac{1}{2}$`, hiển thị $\dfrac{1}{2}$, thay vì `$\frac{1}{2}$`, hiển thị $\frac{1}{2}$.

-   <span id="MATH-1.5">MATH-1.5</span>: Số tổ hợp vui lòng dùng `\dbinom{n}{m}`, hiển thị $\dbinom{n}{m}$, thay vì `{n \choose m}` (trong LaTeX cách viết này không còn được khuyến nghị); tương tự quy ước về phân số ở trên, không dùng `\binom{n}{m}`, hiển thị $\binom{n}{m}$.

-   <span id="MATH-1.6">MATH-1.6</span>: Hạn chế tối đa việc sử dụng toán tử lớn (như $\sum$, $\prod$, $\int$, v.v.) ở dạng nội dòng.

-   <span id="MATH-1.7">MATH-1.7</span>: Trong trường hợp không gây hiểu nhầm, vui lòng dùng `$\times$` thay cho dấu hoa thị; tích có hướng dùng `$\times$`, tích vô hướng dùng `$\cdot$`. Ví dụ $a\times b$, $a\cdot b$, thay vì $a\ast b$.

-   <span id="MATH-1.8">MATH-1.8</span>: Vui lòng dùng `$\cdots$` (nằm giữa đường cơ sở và đường đỉnh), `$\ldots$` (nằm ở đường cơ sở), `$\vdots$` (dấu ba chấm dọc) thay cho `$...$`. Ví dụ $a_1,a_2,\cdots a_n$, thay vì $a_1,a_2,... a_n$.

-   <span id="MATH-1.9">MATH-1.9</span>: Lưu ý không dùng bất kỳ cách biểu diễn nào của ngôn ngữ lập trình ngoài vùng mã nguồn, mà phải dùng công thức LaTeX. Ví dụ, dùng `$=$` thay vì `$==$` (như $a=b$ thay vì $a==b$), dùng `` `a<<1` `` hoặc `$a\times 2$` thay vì `$a<<1$`, dùng `$a\bmod b$` thay cho `$a\%b$` (như $a\bmod b$ thay vì $a\%b$), v.v.

-   <span id="MATH-1.10">MATH-1.10</span>: Trong công thức không dùng dấu ngoặc vuông nối tiếp nhau (tức cách biểu diễn mảng nhiều chiều của C++) mà nên dùng chỉ số dưới. Tức $a_{i,j,k}$ thay vì $a[i][j][k]$. Trường hợp chỉ số dưới trong công thức khá phức tạp, khuyến nghị chuyển sang hàm nhiều biến ($f(i,j,k)$) hoặc định dạng mã nội dòng. Với hàm một biến đơn giản dùng `$f_i$`, `$f(i)$` hay `$f[i]$` đều được.

-   <span id="MATH-1.11">MATH-1.11</span>: Để thống nhất và thuận tiện khi viết, ký hiệu $O$ lớn khi phân tích độ phức tạp vui lòng dùng trực tiếp `$O()$` thay vì `$\mathcal O()$`.

-   <span id="MATH-1.12">MATH-1.12</span>: Khi biểu thị quan hệ tương đương, vui lòng dùng `$\iff$`, hiển thị $\iff$, thay vì `$\Leftrightarrow$`, hiển thị $\Leftrightarrow$.

-   <span id="MATH-1.13">MATH-1.13</span>: Môi trường hàm phân nhánh `cases` **chỉ được có hai cột** (tức một dấu phân cách `&`).

-   <span id="MATH-1.14">MATH-1.14</span>: Vui lòng không lạm dụng công thức LaTeX. Điều này không chỉ khiến trang tải chậm (vì hiệu năng của MathJax vốn nổi tiếng là thấp) mà còn làm rối loạn bố cục trang. Chúng ta thường dùng phông công thức LaTeX để biểu thị tên biến. Khuyến nghị của chúng tôi là nếu không cần thiết, hãy giảm tối đa việc trộn lẫn **quá nhiều** công thức với văn bản thường; nếu không cần thiết thì đừng dùng công thức, ví dụ:

    ```LaTeX
    Chúng ta sẽ học luồng chi phí cực tiểu $SPFA$ trong $Network-flow$, cần dùng thuật toán $Edmonds–Karp$ để tăng luồng.
    ```

    là một ví dụ điển hình của việc **lạm dụng phông công thức**. (Để dùng chữ nghiêng trong trang, vui lòng dùng `*văn bản*`.)

-   <span id="MATH-1.15">MATH-1.15</span>: Vui lòng sử dụng đúng ký hiệu LaTeX tương ứng, đặc biệt là các ký hiệu đặc biệt như chữ cái Hy Lạp trong công thức. Ví dụ: hàm Euler dùng `$\varphi$`, đường kính hình tròn dùng `$\Phi$`, tỷ lệ vàng dùng `$\phi$`. Những ký hiệu này tuy đều là chữ cái Hy Lạp Phi nhưng có ý nghĩa khác nhau trong các ngữ cảnh khác nhau. Tuyệt đối **không dùng tính năng chèn ký tự đặc biệt của bộ gõ** để chèn các ký hiệu như vậy.

    Ngoài ra, vì lý do lịch sử của LaTeX, ký hiệu tập rỗng phải là `$\varnothing$` thay vì `$\emptyset$`; các ký hiệu khác cần viết theo [Bảng ký hiệu toán học](./symbol.md).

Chúng ta có thể dùng một bảng để tổng kết lại các nội dung trên. Lưu ý bảng này không liệt kê cách dùng của mọi ký hiệu mà chỉ đưa ra các lỗi thường gặp. Các trường hợp tương tự có thể suy ra tương ứng.

| Cách dùng không đúng quy định                 | Hiệu ứng hiển thị  | Cách dùng đúng quy định                  | Hiệu ứng hiển thị                      |
| --------------------------------------------- | ------------------ | ---------------------------------------- | -------------------------------------- |
| `$log, ln, lg$`                               | $log, ln, lg$      | `$\log$, $\ln$, $\lg$`                   | $\log$, $\ln$, $\lg$                   |
| `$sin, cos, tan$`                             | $sin, cos, tan$    | `$\sin$, $\cos$, $\tan$`                 | $\sin$, $\cos$, $\tan$                 |
| `$gcd, lcm$`                                  | $gcd, lcm$         | `$\gcd$, $\operatorname{lcm}$`           | $\gcd$, $\operatorname{lcm}$           |
| `$e$, $\text{e}$, e` (cơ số logarit tự nhiên) | $e$, $\text{e}$, e | `$\mathrm{e}$`                           | $\mathrm{e}$                           |
| `$i$, $\text{i}$, i` (đơn vị ảo)              | $i$, $\text{i}$, i | `$\mathrm{i}$`                           | $\mathrm{i}$                           |
| `$ 小于 a 的质数 $`                           | $小于 a 的质数$    | `Số nguyên tố nhỏ hơn $a$`               | Số nguyên tố nhỏ hơn $a$               |
| `$...$`                                       | $...$              | `$\cdots$, $\ldots$, $\vdots$, $\ddots$` | $\cdots$, $\ldots$, $\vdots$, $\ddots$ |
| `$a*b$` (nhân hai số)                         | $a*b$              | `$a\times b$, $a\cdot b$`                | $a\times b$, $a\cdot b$                |
| `$SPFA$` (tên tiếng Anh)                      | $SPFA$             | `SPFA`                                   | SPFA                                   |
| `$a==b$`                                      | $a==b$             | `$a=b$`                                  | $a=b$                                  |
| `$f[i][j][k]$`                                | $f[i][j][k]$       | `$f_{i,j,k}$, $f(i,j,k)$`                | $f_{i,j,k}$, $f(i,j,k)$                |
| `$R,N^*$` (tập hợp)                           | $R,N^*$            | `$\mathbf{R}$, $\mathbf{N}^*$`           | $\mathbf{R}$, $\mathbf{N}^*$           |
| `$\emptyset$`                                 | $\emptyset$        | `$\varnothing$`                          | $\varnothing$                          |
| `$size$`                                      | $size$             | `$\textit{size}$`                        | $\textit{size}$                        |

#### Yêu cầu định dạng bổ sung cho công thức toán học

Lưu ý rằng mặc dù cú pháp nhập công thức ở trên rất giống với hệ thống dàn trang LaTeX thực thụ, nhưng **MathJax và LaTeX là hai thứ hoàn toàn khác nhau**; MathJax chỉ sử dụng một phần cú pháp rất giống với LaTeX mà thôi. Thực tế, giữa hai hệ thống có không ít khác biệt về chi tiết, và những khác biệt này thường khiến công thức viết ra không dùng chung được giữa hai bên.

Vì **OI Wiki** sử dụng engine dàn trang LaTeX để phát triển công cụ xuất PDF, nên cần thiết phải nhấn mạnh tính tương thích của công thức giữa MathJax và LaTeX. **Mọi người khi viết công thức toán học trong Wiki vui lòng chú ý các điểm sau.**

Các quy tắc này đã nhượng bộ tối đa cho MathJax. Công cụ xuất PDF đã tương thích với một phần cách viết vốn chỉ xuất bình thường được trong MathJax.

-   <span id="MATH-2.1">MATH-2.1</span>: Vui lòng dùng `\begin{aligned} ... \end{aligned}` để biểu diễn các công thức căn lề nhiều dòng.

-   <span id="MATH-2.2">MATH-2.2</span>: Nếu các công thức căn lề nhiều dòng này cần **đánh số**, vui lòng dùng môi trường `align` hoặc `equation`.

-   <span id="MATH-2.3">MATH-2.3</span>: Không sử dụng môi trường `split`, `eqnarray`.

-   <span id="MATH-2.4">MATH-2.4</span>: Không dùng `\lt`, `\gt` để biểu thị dấu lớn hơn và dấu nhỏ hơn, vui lòng dùng trực tiếp `<`, `>`.

-   <span id="MATH-2.5">MATH-2.5</span>: Không dùng trực tiếp `\\` để xuống dòng (công thức cần xuống dòng phải đặt trong `aligned` hoặc môi trường nhiều dòng khác).

-   <span id="MATH-2.6">MATH-2.6</span>: Nếu muốn xuất ký hiệu LaTeX $\rm{\LaTeX}$, vui lòng dùng `$\rm{\LaTeX}$`, không dùng `mathrm` (`\LaTeX` trong hệ thống dàn trang TeX là lệnh không dùng được trong chế độ toán học, còn `\mathrm` lại không dùng được ở chế độ thường; ngoài ra, lệnh `\text` tuy xuất bình thường trên TeX, nhưng trong MathJax tham số của lệnh `\text` sẽ bị xuất nguyên văn thay vì thoát lệnh).

-   <span id="MATH-2.7">MATH-2.7</span>: Chữ viết thông thường trong công thức toán học **bắt buộc phải đặt trong lệnh `\text{}`**, còn biến, chữ số, toán tử, tên hàm bắt buộc phải đặt ngoài lệnh `\text{}`. **Vui lòng không lồng công thức toán học vào trong lệnh `\text{}`**.

-   <span id="MATH-2.8">MATH-2.8</span>: Khi dùng môi trường `array`, chú ý **số cột thực tế phải khớp với số lượng ký hiệu căn lề**. Ví dụ trong công thức dưới đây, dữ liệu thực tế có 3 cột (`&` là dấu phân cách cột), do đó cần 3 ký hiệu căn lề (`l`/`r`/`c` lần lượt biểu thị căn trái, phải, giữa).

    ```latex
    $$
    \begin{array}{lll}
    F_1=\{\frac{0}{1},&&\frac{1}{1}\}\\
    F_2=\{\frac{0}{1},&\frac{1}{2},&\frac{1}{1}\}\\
    \end{array}
    $$
    ```

#### Định dạng mã giả (Pseudocode)

Định dạng cụ thể của mã giả không có yêu cầu khắt khe, vui lòng tham khảo sách *Introduction to Algorithms* (CLRS) hoặc các bài báo khoa học. Chú ý không viết thành Python.

<span id="PCOD-1">PCOD-1</span>: Trong Wiki sử dụng LaTeX để viết mã giả, toàn bộ đặt trong môi trường `array`, thụt lề dùng `$\qquad$`, mô tả văn bản dùng `$\text$`, từ khóa dùng `$\textbf$`, biến nhiều chữ cái dùng `$\textit$`, phép gán dùng `$\gets$`.

Ví dụ tham khảo:

$$
\begin{array}{l}
\textbf{Input. } \text{The edges of the graph } e , \text{ where each element in } e \text{ is } (u, v, w) \\
\text{ denoting that there is an edge between } u \text{ and } v \text{ weighted } w . \\
\textbf{Output. } \text{The edges of the MST of the input graph}. \\
\textbf{Method. } \\
\begin{array}{ll} 
1 &  \textit{result} \gets \varnothing \\
2 &  \text{sort } e \text{ into nondecreasing order by weight } w \\ 
3 &  \textbf{for} \text{ each } (u, v, w) \text{ in the sorted } e \\ 
4 &  \qquad \textbf{if } u \text{ and } v \text{ are not connected in the union-find set } \\
5 &  \qquad\qquad \text{connect } u \text{ and } v \text{ in the union-find set} \\
6 &  \qquad\qquad \textit{result} \gets \textit{result}\;\bigcup\ \{(u, v, w)\} \\
7 &  \textbf{return } \textit{result}
\end{array}
\end{array}
$$

```latex
$$
\begin{array}{l}
\textbf{Input. } \text{The edges of the graph } e , \text{ where each element in } e \text{ is } (u, v, w) \\
\text{ denoting that there is an edge between } u \text{ and } v \text{ weighted } w . \\
\textbf{Output. } \text{The edges of the MST of the input graph}. \\
\textbf{Method. } \\
\begin{array}{ll} 
1 &  \textit{result} \gets \varnothing \\
2 &  \text{sort } e \text{ into nondecreasing order by weight } w \\ 
3 &  \textbf{for} \text{ each } (u, v, w) \text{ in the sorted } e \\ 
4 &  \qquad \textbf{if } u \text{ and } v \text{ are not connected in the union-find set } \\
5 &  \qquad\qquad \text{connect } u \text{ and } v \text{ in the union-find set} \\
6 &  \qquad\qquad \textit{result} \gets \textit{result}\;\bigcup\ \{(u, v, w)\} \\
7 &  \textbf{return } \textit{result}
\end{array}
\end{array}
$$
```

#### Yêu cầu định dạng của khối mã nguồn

Khối mã nguồn hiện được chia thành hai loại: đoạn mã (snippet) và bài tập ví dụ.

Về đoạn mã:

-   <span id="CODE-1.1">CODE-1.1</span>: Nếu đoạn mã đủ ngắn và không cần thiết phải kiểm thử, có thể sửa trực tiếp trong tài liệu Markdown.
-   <span id="CODE-1.2">CODE-1.2</span>: Do mã nhúng trực tiếp trong tài liệu Markdown khó thực hiện kiểm thử tự động, khuyến khích dùng định dạng mã bài tập ví dụ để chèn đoạn mã. Có thể chọn [phương án biên dịch nhiều tệp](https://github.com/OI-wiki/OI-wiki/pull/5729) hoặc cú pháp [Snippet Sections](https://facelessuser.github.io/pymdown-extensions/extensions/snippets/#snippet-sections):

    Ví dụ phương án biên dịch nhiều tệp: [Sắp xếp nổi bọt](https://github.com/OI-wiki/OI-wiki/blob/c35defebff6cea072d6cfeb359642f6fd84e66c7/docs/basic/bubble-sort.md?plain=1#L48). Nội dung chính trích dẫn [bubble-sort\_1.cpp](https://github.com/OI-wiki/OI-wiki/blob/c35defebff6cea072d6cfeb359642f6fd84e66c7/docs/basic/code/bubble-sort/bubble-sort_1.cpp), mã kiểm thử đặt trong [bubble-sort\_1.aux1.cpp](https://github.com/OI-wiki/OI-wiki/blob/c35defebff6cea072d6cfeb359642f6fd84e66c7/docs/basic/code/bubble-sort/bubble-sort_1.aux1.cpp).

    Ví dụ Snippet Sections: [Mảng cộng dồn](https://github.com/OI-wiki/OI-wiki/blob/c7cf6d6de13b44757f1d0528e952349beb921f8a/docs/basic/prefix-sum.md?plain=1#L37). Trong nội dung chính không cần trích dẫn phần kiểm thử trong [prefix-sum\_1.cpp](https://github.com/OI-wiki/OI-wiki/blob/c7cf6d6de13b44757f1d0528e952349beb921f8a/docs/basic/code/prefix-sum/prefix-sum_1.cpp), nên chọn chèn đoạn mã chính.

    **Lưu ý**: Không sử dụng cú pháp [Snippet Lines](https://facelessuser.github.io/pymdown-extensions/extensions/snippets/#snippet-lines).

    Để tăng khả năng tái sử dụng mã nguồn, bạn cũng có thể tách mã thành tệp tiêu đề (header) và `#include` ở các mã kiểm thử khác nhau khi chạy test. Nếu trong nội dung chính cần hiển thị mã kiểm thử đầy đủ làm cài đặt tham khảo cho bài tập ví dụ, thì trong nội dung chính nên dùng cú pháp Snippet Sections để ghép thành mã một tệp giúp độc giả dễ đọc. Ví dụ: [Cây đỏ đen](https://github.com/OI-wiki/OI-wiki/blob/3b721e22ea60d59a2687a9b10555263de7bdc2f0/docs/ds/rbtree.md?plain=1#L218-L231).

Về mã bài tập ví dụ:

-   <span id="CODE-2.1">CODE-2.1</span>: Dạng biểu diễn của mã bài tập ví dụ là `--8<-- "path"`, mã đều được lưu tại `path`. Đường dẫn thường có dạng `docs/<chủ đề>/code/<nội dung>/<nội dung>_<số thứ tự>.cpp`.

-   <span id="CODE-2.2">CODE-2.2</span>: Khi sửa mã bài tập ví dụ, hãy đảm bảo mã của bạn là chính xác. Các mã bài tập ví dụ đều có một bộ dữ liệu kiểm thử, lưu tại `/docs/<chủ đề>/examples/<nội dung>/<nội dung>_<số thứ tự>.in/ans`.

Nếu bạn cần thêm bài tập ví dụ:

-   Hãy thêm mã bài tập ví dụ của bạn vào `docs/<chủ đề>/code/<nội dung>` và đánh số thứ tự. Thông thường trong thư mục `<nội dung>` đó đã có sẵn một hoặc nhiều mã. Ví dụ: nếu cần sửa mã của `dag.md`, đường dẫn là `docs/dp/code/dag`, trong đó `dp` là chủ đề, còn `dag` là nội dung.

-   Nếu cần thêm một mã bài tập ví dụ vào sau tất cả các bài tập ví dụ hiện có, hãy đánh số tiếp nối theo số hiện tại. Ví dụ đã có `code/prefix-sum/prefix-sum_3.cpp`, nếu muốn thêm tiếp một bài tập ví dụ sau bài cuối cùng, hãy đặt tên mã của bạn là `prefix-sum_4.cpp` và thêm vào `docs/basic/code/prefix-sum`.

-   Nếu cần thêm một mã bài tập ví dụ vào giữa bài viết, hãy chèn vào và đổi lại các số thứ tự cũ. Ví dụ đã có `prefix-sum_2.cpp` và `prefix-sum_3.cpp`, nếu bạn cần thêm một bài vào giữa bài thứ hai và bài thứ ba, hãy đặt tên mã của bạn là `prefix-sum_3.cpp` và đổi tên `prefix-sum_3.cpp` cũ thành `prefix-sum_4.cpp`, đồng thời **cập nhật đồng bộ số thứ tự trong tài liệu Markdown và thư mục chứa dữ liệu kiểm thử**.

-   **Đừng quên, bạn còn phải thêm một bộ dữ liệu kiểm thử cho mã của mình để đảm bảo mã này chạy thành công.** Bạn cần thêm một bộ dữ liệu kiểm thử vào thư mục `docs/<chủ đề>/examples/<nội dung>`, lưu dữ liệu đầu vào là `<nội dung>_<số thứ tự>.in` và đáp án chuẩn là `<nội dung>_<số thứ tự>.ans`.

-   Cuối cùng, có thể đưa mã vào tài liệu. Hãy dùng định dạng thêm khối mã trực tiếp trong tài liệu và viết bên trong khối mã đúng định dạng `--8<-- "<đường dẫn mã của bạn>"`.

**OI Wiki** sẽ thực hiện kiểm thử đa nền tảng đối với mã bài tập ví dụ; để đảm bảo mã của bạn vượt qua kiểm thử suôn sẻ, vui lòng tuân thủ các quy tắc sau:

-   <span id="CODE-3.1">CODE-3.1</span>: Mã của bạn cần hỗ trợ biên dịch và chạy đồng thời dưới các chuẩn C++14, C++17, C++20.
-   <span id="CODE-3.2">CODE-3.2</span>: Không sử dụng các tệp tiêu đề không chuẩn như `<bits/stdc++.h>`, `<bits/extc++.h>`.
-   <span id="CODE-3.3">CODE-3.3</span>: Tệp đáp án chuẩn không được có khoảng trắng dư thừa.
-   <span id="CODE-3.4">CODE-3.4</span>: Không sử dụng [ký hiệu thay thế (alternative tokens)](https://en.cppreference.com/w/cpp/language/operator_alternative#Alternative_tokens).
-   <span id="CODE-3.5">CODE-3.5</span>: Khi dùng [khởi tạo tổng hợp (aggregate initialization)](https://en.cppreference.com/w/cpp/language/aggregate_initialization), không được viết `object{args}` thành `(object){args}`.
-   <span id="CODE-3.6">CODE-3.6</span>: Khi [nạp chồng toán tử](https://en.cppreference.com/w/cpp/language/operators) cần chú ý định dạng; ví dụ khi nạp chồng toán tử so sánh, nếu viết dạng hàm thành viên thì không được bỏ qua từ khóa `const`.
-   <span id="CODE-3.7">CODE-3.7</span>: Không sử dụng các định nghĩa macro tương tự `#define int long long`.
-   <span id="CODE-3.8">CODE-3.8</span>: Nếu cần dùng [nhập/xuất có định dạng kiểu C](https://en.cppreference.com/w/cpp/io/c#Formatted_input.2Foutput), hãy đặc biệt lưu ý cách viết đặc tả định dạng: như `size_t` ứng với `%zu`, `ptrdiff_t` ứng với `%td`. Ví dụ khi in kích thước của một container STL, mã nên viết dạng `printf("%zu", container.size());`.
-   <span id="CODE-3.9">CODE-3.9</span>: Do thư viện `<chrono>` của `libstdc++` trong môi trường kiểm thử hiện tại đang có [BUG](https://github.com/actions/runner-images/issues/8659), vui lòng tránh sử dụng thư viện `<chrono>`.
-   <span id="CODE-3.10">CODE-3.10</span>: Do `long` và `unsigned long` có kích thước 32-bit ở một số môi trường kiểm thử nhưng lại là 64-bit ở các môi trường khác, để đảm bảo hành vi mã nhất quán trên mọi nền tảng, không khuyến khích dùng hai kiểu này. Khuyến khích dùng [các kiểu số nguyên độ rộng cố định](../lang/var.md#kiểu-số-nguyên-độ-rộng-cố-định).
-   <span id="CODE-3.11">CODE-3.11</span>: Không khuyến khích dùng các hàm không chuẩn như `__gcd`, `__int128`, loạt hàm `__builtin_`. Nếu cần sử dụng, phải đảm bảo mã của bạn vượt qua kiểm thử đa nền tảng, ví dụ [đoạn mã này](https://github.com/OI-wiki/OI-wiki/blob/4af83d6db6017f4c36db6d4a7583bbc3f6257484/docs/ds/code/tree-decompose/tree-decompose_1.cpp#L24-L47) cung cấp cài đặt đa nền tảng cho hàm thành viên `_Find_first()` đặc trưng của `libstdc++` trong [std::bitset](../lang/csl/bitset.md).

Ngoài ra, để nâng cao tính dễ đọc của mã nguồn, khuyến nghị tuân thủ [CONT-10](#CONT-10).

## Minh họa bằng hình ảnh

Có thể các yêu cầu trên hơi khó nắm bắt, tiếp theo chúng tôi đưa ra một số hình ảnh để phân tích cụ thể định dạng nào nên dùng và định dạng nào không nên dùng:

### Ví dụ 1

![](./images/format-1.png)

Đặt các công thức LaTeX phức tạp ở định dạng khối (display) giúp trang web có bố cục hài hòa, rõ ràng. Ngoài ra, đối với các thông tin mang tính đề mục (như tiêu đề), chúng tôi mong muốn phần lớn sử dụng ngôn ngữ chính của Wiki (trừ các danh từ riêng tiếng Anh).

### Ví dụ 2

![](./images/format-2.png)

Với các công thức LaTeX khá phức tạp, hãy chú ý căn thẳng hàng các dấu bằng, đồng thời có thể dẫn **liên kết** tới các trang khác của Wiki một cách hợp lý để hoàn thiện nội dung.

### Ví dụ 3

![](./images/format-3.png)

Thông thường, chúng tôi khuyến nghị liệt kê các tài liệu trích dẫn ở mục `## Tài liệu tham khảo và chú thích` ở cuối bài và gắn chú thích cuối trang ngay sau câu gốc, thay vì đưa thẳng liên kết. Đồng thời nhất định phải tránh dùng công thức LaTeX để biểu diễn mã nguồn; hai cặp ngoặc vuông trong hình trên là cách viết không chuẩn. Chúng tôi khuyến nghị dùng `dp(i,j)` hoặc `dp_{i,j}`.

### Ví dụ 4

![](./images/format-4.png)

Chú ý khi mô tả **phép nhân**, ta thường dùng `\times` hoặc `\cdot`; trong trường hợp đặc biệt (như tích chập) mới dùng `*` (cũng có thể viết `\ast`). Tiêu đề là cụm từ ngắn gọn, nhưng chúng tôi không mong muốn phần nội dung chính được ghép lại từ các cụm từ rời rạc. Cụm "Hai yếu tố" trong hình trên nên đổi thành "Nguyên lý của Quy hoạch động có hai yếu tố sau" để ngữ cảnh liền mạch. Điểm đáng học hỏi là việc sử dụng hợp lý danh sách **có thứ tự** giúp trình bày nội dung mạch lạc hơn. Xin nhắc lại, khi dùng danh sách, mỗi mục nếu là một câu thì cần thêm **dấu câu** ở cuối. Danh sách có thứ tự thường thêm dấu chấm phẩy, và thêm dấu chấm ở cuối mục cuối cùng; danh sách không có thứ tự thống nhất thêm dấu chấm.

### Ví dụ 5

![](./images/format-5.png)

Chèn **hình ảnh** hợp lý có thể tăng tính dễ đọc cho bài viết. Dùng **mã giả** để biểu diễn quá trình thuật toán giúp mô tả thuật toán một cách thuận tiện và súc tích, dễ hiểu hơn so với việc dán thẳng mã mẫu.

### Ví dụ 6

![](./images/format-6.png)

Vẫn là vấn đề tiêu đề dùng tiếng Anh, và không có dấu chấm sau khi đóng ngoặc. Ngoài ra, công thức dạng khối trong hình trên tuy không dùng ngoặc vuông nhưng do lồng chỉ số dưới quá nhiều tầng khiến phông chữ ở tầng dưới cùng rất nhỏ, toàn bộ công thức cũng không đẹp mắt. Khuyến nghị đổi `son_{now,i}` thành `son(now,i)`, hoặc thay `f_{now}` bằng `f(now)`. Chúng tôi mong muốn cố gắng giữ số tầng lồng chỉ số trên/dưới trong phạm vi hai tầng (khi cần lồng chỉ số trên nhiều lần khuyến nghị dùng mũi tên Knuth, như dùng $2 \uparrow (2 \uparrow (2 \uparrow (2 \uparrow \cdots)))$ thay cho $2^{2^{2^{2^{\cdots}}}}$).

### Ví dụ 7

![](./images/format-7.png)

Sử dụng cú pháp mở rộng của MkDocs để tách biệt đề bài ví dụ và phần mô tả thuật toán. Thu gọn mã nguồn giúp bài viết gọn gàng hơn. (Dù sao phần lớn người xem Wiki là để nắm tư tưởng; ngoài mã mẫu cần đọc ra, mã của các bài tập luyện tập đa số có thể thu gọn lại.) Khi mô tả thao tác hàm, dùng mã nội dòng và công thức LaTeX đều là lựa chọn tốt.

### Ví dụ 8

![](./images/format-8.png)

Liệt kê "Đọc thêm" và "Tài liệu tham khảo và chú thích" ở cuối bài giúp nội dung trang rõ ràng, chặt chẽ và đáng tin cậy hơn.

## Đọc thêm

-   [Wikipedia: Sổ tay định dạng/Dấu câu](https://zh.wikipedia.org/wiki/Wikipedia:%E6%A0%BC%E5%BC%8F%E6%89%8B%E5%86%8C/%E6%A0%87%E7%82%B9%E7%AC%A6%E5%8F%B7)
-   [Hướng dẫn trình bày văn bản tiếng Trung (Giản thể)](https://mazhuang.org/wiki/chinese-copywriting-guidelines/)
-   [Hướng dẫn phong cách văn bản tiếng Trung - PDFE GUIDELINE](https://pdfe.github.io/GUIDELINE/#/others/copywriter)
-   [Giới thiệu (không quá) ngắn gọn về LATEX2ε](https://github.com/CTeX-org/lshort-zh-cn/releases)

## Tài liệu tham khảo và chú thích

-   [Cách dùng dấu câu (GB/T 15834—2011)](http://www.moe.gov.cn/jyb_sjzl/ziliao/A19/201001/W020190128580990138234.pdf)
-   [Quy chuẩn biên tập khi chèn tiếng Anh trong xuất bản phẩm tiếng Trung](https://www.nppa.gov.cn/xxgk/fdzdgknr/hybz/202210/t20221004_445147.html)

[^note1]: (Dấu hai chấm) biểu thị tổng kết phần trên.

[^note2]: Giữa tên đầy đủ tiếng Anh của thuật ngữ khoa học kỹ thuật và dạng viết tắt nên dùng dấu phẩy tiếng Anh. Khi câu có chèn câu hoặc cụm từ tiếng Anh dùng để chú thích, bổ sung hoặc giải thích, câu hoặc cụm từ tiếng Anh đó được đặt trong dấu ngoặc đơn.

[^note3]: Khung thu gọn: xem [Collapsible Blocks](https://squidfunk.github.io/mkdocs-material/reference/admonitions/#collapsible-blocks); đôi khi chúng tôi cũng gọi cú pháp này là "cú pháp Details" vì về mặt chức năng nó tương đồng với phần tử [`<details>`](https://developer.mozilla.org/en-US/docs/Web/HTML/Reference/Elements/details) trong HTML.

[^note4]: Đã chuyển sang [Hướng dẫn tham gia](./htc.md).

[^note5]: Quy chuẩn này đã được ghi vào [Lưu ý trước khi chỉnh sửa](../edit-landing.md) và công bố thông báo, không ghi vào tài liệu này.

[^note6]: Thẻ tab: xem [Content tabs](https://squidfunk.github.io/mkdocs-material/reference/content-tabs).

[^ref1]: [cstdio stdio.h namespace](https://stackoverflow.com/questions/10460250/cstdio-stdio-h-namespace)

[^ref2]: [Thông báo của CCF về việc khôi phục kỳ thi NOIP - Hiệp hội Máy tính Trung Quốc](https://www.ccf.org.cn/c/2020-01-21/694716.shtml)

[^ref3]: [Tại sao công thức của tôi trong mục lục không hiển thị bình thường? Hình như bị nhân đôi](faq.md)

[^ref4]: [SVG|MDN](https://developer.mozilla.org/zh-CN/docs/Web/SVG)

[^webarchive]: [Save Page in Internet Archive](https://web.archive.org/save/)

[^apng]: [APNG](https://en.wikipedia.org/wiki/APNG)

[^intro-apng]: [OI-wiki/OI-wiki#3422](https://github.com/OI-wiki/OI-wiki/issues/3422)

[^tarjan]: Tarjan, R. E., & Van Leeuwen, J. (1984). Worst-case analysis of set union algorithms. Journal of the ACM (JACM), 31(2), 245-281.
