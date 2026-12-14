author: Ir1d, Planet6174, abc1763613206, StudyingFather, cjsoft, Marcythm, luoguyuntianming, ChungZH, Xeonacid, YZircon, i-Yirannn, H-J-Granger, NachtgeistW, YuzhenQin, Andycode3759, HHH2309, shigengxin123456, Re-Ori, hcx1204, HeliumOI

## Giới thiệu chung về kỳ thi

**Kỳ thi Olympic Tin học** (tiếng Anh: Olympiad in Informatics, viết tắt: OI) là một kỳ thi học thuật được tổ chức rộng rãi dành cho học sinh trung học, có tính chất tương tự như các kỳ thi Vật lý, Toán học, v.v. Nội dung của OI kiểm tra năng lực vận dụng kiến thức về thuật toán, cấu trúc dữ liệu và toán học của thí sinh để giải quyết các vấn đề thực tế thông qua việc viết chương trình máy tính.

Các kỳ thi OI rất đa dạng, chỉ riêng tại Trung Quốc đã bao gồm:

-   Giải Olympic Tin học Thanh thiếu niên Toàn quốc (NOIP)
-   Kỳ thi Olympic Tin học Thanh thiếu niên Toàn quốc (NOI)
-   Trại đông Kỳ thi Olympic Tin học Thanh thiếu niên Toàn quốc (WC)
-   Kỳ thi tuyển chọn đội tuyển Trung Quốc tham dự Olympic Tin học Quốc tế (CTSC)

Các kỳ thi OI mang tầm quốc tế bao gồm:

-   Olympic Tin học Quốc tế (IOI)
-   Olympic Tin học Hoa Kỳ (USACO)
-   Olympic Tin học Nhật Bản (JOI)
-   Olympic Tin học Châu Á - Thái Bình Dương (APIO)

    ……

Đối với phần lớn thí sinh, mùa giải mới hằng năm bắt đầu từ vòng 1 của CSP-J/S vào tháng 9.

Tại Trung Quốc, ngôn ngữ duy nhất được phép sử dụng trong các kỳ thi OI là C++ (trước đây từng hỗ trợ ngôn ngữ C và Pascal, nhưng hiện nay đều đã ngừng hỗ trợ). Trong đó, các kỳ thi khác nhau có quy định riêng về phiên bản C++. Đề thi thường xoay quanh nội dung về thuật toán hoặc cấu trúc dữ liệu, với hình thức bài thi bao gồm bài truyền thống (dạng bài phổ biến nhất, quy định đọc dữ liệu đầu vào và xuất kết quả ra tệp) và bài phi truyền thống (bài nộp đáp án, bài tương tác, bài điền khuyết mã nguồn, v.v.).

## Giới thiệu các thể thức thi

### Thể thức OI

Thí sinh chỉ có một lần nộp bài duy nhất. Trong thời gian thi không thể xem kết quả chấm bài, điểm số sẽ được công bố sau khi kỳ thi kết thúc. Mỗi bài có nhiều test case (điểm kiểm tra), thí sinh nhận được số điểm tương ứng dựa trên số lượng test case vượt qua; mỗi test case cũng có thể có điểm thành phần (partial score), ngay cả khi chỉ vượt qua một phần dữ liệu vẫn có thể ghi điểm.

???+ note "Công cụ tự chấm bài selfEval"
    Hiện nay, trong một số kỳ thi thuộc hệ thống NOI, công cụ tự chấm bài selfEval được cung cấp sẵn. selfEval được tích hợp bên trong phiên bản NOI Linux tùy chỉnh cho kỳ thi toàn quốc. Kể từ khi chính thức được công bố và đưa vào sử dụng tại NOI2023, selfEval đã lần lượt được áp dụng cho các kỳ thi NOI toàn quốc, APIO (khu vực Trung Quốc) và Trại đông NOI sau đó. Thí sinh có thể sử dụng selfEval để chạy thử chương trình của mình trên một bộ dữ liệu kiểm thử (gọi là dữ liệu tiền kiểm thử - pretest) và nhận kết quả phản hồi. Số lần tự kiểm thử của thí sinh trong mỗi buổi thi bị giới hạn theo quy định (tối đa 50 lần ở NOI2024 và tối đa 30 lần ở NOI2025), đồng thời dữ liệu tiền kiểm thử cũng bị ẩn đối với thí sinh. Do dữ liệu tiền kiểm thử khác với dữ liệu chấm chính thức, kết quả tự kiểm thử chỉ dùng để gỡ lỗi (debug) và không thể xem là thành tích chấm thi chính thức. Khi thí sinh chạy tiền kiểm thử nhiều lần trên cùng một bài, bộ dữ liệu tiền kiểm thử được sử dụng là giống nhau.

Vòng 2 CSP-J/S, NOIP, kỳ thi tuyển chọn cấp tỉnh (Tỉnh tuyển) và NOI đều áp dụng thể thức OI.

### Thể thức IOI

Thí sinh có nhiều lần nộp bài trong suốt thời gian thi. Hệ thống chấm bài theo thời gian thực và trả về kết quả ngay lập tức; nếu kết quả nộp sai, sẽ không bị phạt gì. Mỗi bài có nhiều test case, điểm số được tính dựa trên số lượng test case vượt qua ở mỗi bài.

APIO và IOI đều áp dụng thể thức IOI. Hiện nay, các kỳ thi trong nước cũng đang dần tiệm cận với thể thức IOI.

### Thể thức Codeforces (CF)

[Codeforces](https://codeforces.com) là một hệ thống chấm bài trực tuyến (OJ) thường xuyên tổ chức các kỳ thi định kỳ.

Đặc điểm của các kỳ thi này là trong suốt quá trình thi chỉ chấm trên một phần dữ liệu (Pretests), và sau khi kết thúc kỳ thi mới trả về kết quả chấm đầy đủ trên toàn bộ các test case (System Tests). Trong khi thi có thể nộp bài nhiều lần và cho phép Hack mã nguồn của người khác (Hack ở đây có nghĩa là gửi một bộ dữ liệu kiểm thử khiến mã nguồn của người khác không thể đưa ra đáp án đúng). Nếu muốn Hack, thí sinh bắt buộc phải khóa mã nguồn của mình cho bài đó (nói cách khác, không thể nộp lại bài đó trong thời gian thi). Khi Hack, không được phép sao chép chương trình của thí sinh khác về máy cục bộ để chạy thử, mã nguồn sẽ được chuyển đổi thành hình ảnh.

Codeforces đồng thời cung cấp một thể thức khác gọi là ICPC mở rộng (Extended ICPC hoặc ICPC+). Trong thể thức này, toàn bộ dữ liệu sẽ được chấm ngay trong quá trình thi, nhưng sau khi kết thúc kỳ thi sẽ có 12 giờ Hack mở rộng toàn mạng. Khi Hack, thí sinh được phép sao chép chương trình của người khác về máy cục bộ để kiểm thử.

## Các kỳ thi chính

### CSP-J/S

**CSP-J/S** (tiếng Anh: Certified Software Professional Junior/Senior) là kỳ thi chứng nhận năng lực phần mềm không chuyên do CCF mở ra sau khi NOIP bị hủy bỏ vào năm 2019; trước năm 2025 dành cho mọi lứa tuổi, [sau đó đổi thành từ đủ 12 tuổi trở lên](https://www.noi.cn/xw/2025-02-13/837984.shtml).

CSP-J/S được chia thành hai bảng: bảng Sơ cấp (Junior, viết tắt là CSP-J) và bảng Nâng cao (Senior, viết tắt là CSP-S). Lịch trình thi gồm hai vòng: vòng 1 (thường vào tháng 9 hằng năm) và vòng 2 (thường vào tháng 10 hằng năm). Vòng 1 là thi viết trên giấy, kiểm tra kiến thức lý thuyết và thao tác máy tính phổ thông cùng kiến thức thuật toán và toán học cơ bản; vòng 2 là thi thực hành trên máy tính, cả hai bảng Sơ cấp và Nâng cao đều có 4 bài, trong đó thời gian làm bài của bảng Sơ cấp là 3.5 giờ, bảng Nâng cao là 4 giờ (ngoại trừ CSP-S 2019 áp dụng thể thức cũ của NOIP bảng Nâng cao, thi trong hai ngày, mỗi ngày 3 bài trong 3.5 giờ). Vòng 1 mở đăng ký cho toàn bộ học sinh từ đủ 12 tuổi trở lên ngoài xã hội; sau khi sàng lọc theo thứ hạng nhất định, những thí sinh đạt thành tích xuất sắc sẽ có cơ hội tham dự vòng 2.

Việc đăng ký tham gia vòng 1/vòng 2, cũng như khiếu nại đề thi sau vòng 2 đều cần nộp lệ phí cho CCF.

Cả hai vòng thi đều xét cấp chứng nhận theo thứ hạng cấp tỉnh, chia thành các giải Nhất, Nhì, Ba.

### NOIP

**NOIP** (tiếng Anh: National Olympiad in Informatics in Provinces, tiếng Trung: 全国青少年信息学奥林匹克联赛 - Giải Olympic Tin học Thanh thiếu niên Toàn quốc) là kỳ thi Tin học do nước Cộng hòa Nhân dân Trung Hoa tổ chức, dành cho học sinh trung học Trung Quốc (bao gồm Hồng Kông và Ma Cao).

Thể thức cũ từ năm 2018 trở về trước: NOIP chia theo đối tượng dự thi thành bảng Phổ cập và bảng Nâng cao, năm 2018 thí điểm bảng Sơ cấp tại Thượng Hải; chia theo giai đoạn thành hai vòng: Sơ khảo và Chung khảo. Vòng Sơ khảo kiểm tra một số kiến thức cơ bản về máy tính và nền tảng thuật toán, vòng Chung khảo là thi thực hành trên máy tính. Thời gian tổ chức thường vào cuối tuần thứ hai của tháng 11: sáng thứ Bảy thi bảng Nâng cao buổi 1 từ 8:30-12:00 (3.5 giờ, gồm 3 bài), buổi chiều 14:30-18:00 thi bảng Phổ cập (3.5 giờ, gồm 4 bài), sáng Chủ nhật thi bảng Nâng cao buổi 2 từ 8:30-12:00 (3.5 giờ, gồm 3 bài). Toàn quốc sử dụng chung một bộ đề thi, nhưng quy tắc xét giải được CCF (Hiệp hội Máy tính Trung Quốc) quy định thống nhất dựa trên tình hình từng tỉnh và công bố sau kỳ thi trên [trang web chính thức của NOI](http://www.noi.cn). Điểm chuẩn giải Nhất của các tỉnh có sự khác biệt nhẹ.

Ngày 16 tháng 8 năm 2019, NOIP [bị CCF tạm dừng](http://www.noi.cn/xw/2019-08-16/715365.shtml), đến ngày 21 tháng 1 năm 2020 [được tuyên bố khôi phục](http://www.noi.cn/xw/2020-01-21/715520.shtml). Thể thức NOIP từ năm 2020 có nhiều thay đổi so với trước đây, cụ thể như sau:

-   Hủy bỏ vòng Sơ khảo, thay thế bằng vòng 1 của CSP-J/S;
-   Hủy bỏ bảng Phổ cập, thay thế bằng CSP-J; từ đó về sau NOIP chỉ còn một bảng duy nhất, hướng tới các thí sinh có trình độ bảng Nâng cao;
-   Lịch thi rút gọn từ hai ngày với tổng cộng 6 bài (mỗi ngày 3.5 giờ) như trước đây xuống còn một ngày với 4 bài, tổng thời gian 4.5 giờ.
-   Thí sinh cần đạt được thứ hạng nhất định ở vòng 2 CSP-S mới có tư cách tham dự NOIP, chỉ tiêu cụ thể tùy thuộc vào từng tỉnh. Chỉ tiêu dự thi NOIP cấp tỉnh có liên quan đến số lượng thí sinh dự thi và thành tích của tỉnh đó trong mùa giải năm trước.

Đăng ký tham gia NOIP và khiếu nại đề thi không cần nộp thêm lệ phí.

NOIP xếp hạng và xét giải theo đơn vị cấp tỉnh. Tính đến năm 2019, thí sinh đạt giải Nhất cấp tỉnh bảng Nâng cao tại phần lớn các trường đại học có thể nhận được tư cách xét tuyển tự chủ (tuyển thẳng/ưu tiên).

> Tháng 1 năm 2020, Bộ Giáo dục nước Cộng hòa Nhân dân Trung Hoa ban hành [Ý kiến về việc triển khai công tác thí điểm cải cách tuyển sinh các ngành khoa học cơ bản tại một số trường đại học](http://www.moe.gov.cn/srcsite/A15/moe_776/s3258/202001/t20200115_415589.html). Văn bản nêu rõ, từ năm 2020 trở đi sẽ ngừng tổ chức công tác tuyển sinh tự chủ tại các trường đại học, đồng thời triển khai thí điểm cải cách tuyển sinh các ngành khoa học cơ bản (Kế hoạch Cường Cơ) tại một số trường đại học trọng điểm xây dựng hàng đầu.

### Kỳ thi tuyển chọn đội tuyển tỉnh

**Kỳ thi tuyển chọn đội tuyển tỉnh** (viết tắt: Tỉnh tuyển - 省选) dùng để tuyển chọn đội tuyển đại diện của mỗi tỉnh tham dự kỳ thi toàn quốc, thường được tổ chức từ tháng 1 đến tháng 4 hằng năm. Về lịch trình, kỳ thi thường chia làm hai ngày, mỗi ngày 3 bài trong 4.5 giờ.

Đề thi Tỉnh tuyển do từng tỉnh tự quyết định; xu hướng hiện nay là nhiều tỉnh lựa chọn liên kết ra đề chung.

Chỉ tiêu của mỗi đội tuyển tỉnh có công thức tính phức tạp, thường liên quan đến thành tích trước đó và số lượng thí sinh tham dự. Thông thường, điểm số NOIP sẽ chiếm một tỷ lệ nhất định trong chỉ số xét chọn của Tỉnh tuyển. Theo quy định, thí sinh THCS chỉ có thể được chọn làm thí sinh loại E, không được tham gia tuyển chọn loại A, B. Nhóm thí sinh loại A có 5 người ([ít nhất 1 nữ](https://www.noi.cn/xw/2024-08-26/829152.shtml)), các thí sinh khác lần lượt vào đội B dựa trên chỉ tiêu được giao và điểm số đạt được. Số suất tham dự NOI của một trường học không vượt quá một phần ba tổng số suất loại A và B của tỉnh đó (làm tròn), trong đó thí sinh nữ có điểm cao nhất và lọt vào đội A không tính vào tỷ lệ này (gọi tắt là giới hạn 1/3 hoặc loại 1/3, xem chi tiết tại [Thông báo chính thức của CCF](https://www.noi.cn/xw/2022-12-14/781364.shtml)).

Từ năm 2020, kỳ thi tuyển chọn đội tuyển tỉnh NOI do CCF thống nhất ra đề và chấm bài; các tỉnh có đủ năng lực ra đề có thể tự ra đề nhưng phương thức tuyển chọn phải được CCF phê duyệt. Từ năm 2024, kỳ thi tuyển chọn đội tuyển tỉnh NOI khôi phục quyền tự chủ ra đề của các tỉnh; các tỉnh có nhu cầu có thể tổ chức thi liên tỉnh hoặc sử dụng đề thi của tỉnh khác, nhưng phương án cụ thể cần được CCF phê duyệt.

### NOI

**NOI** (tiếng Anh: National Olympiad in Informatics, tiếng Trung: 全国信息学奥林匹克竞赛 - Kỳ thi Olympic Tin học Toàn quốc) là giải đấu có trình độ cao nhất dành cho các đội tuyển cấp tỉnh trong nước, bao gồm cả Hồng Kông và Ma Cao.

NOI thường được tổ chức vào tháng 7, thí sinh được chia thành hai nhóm: thí sinh chính thức và thí sinh trại hè. Thí sinh chính thức lại chia thành 3 loại: loại A, B là thí sinh chính thức của đội tuyển tỉnh, loại C là thí sinh diện khách mời. Loại A, B tương ứng với thí sinh loại A, B của đội tuyển tỉnh (trong đó loại A được cộng thêm 5 điểm khi tính tổng điểm); loại C trên danh nghĩa là suất thưởng dành cho các trường học có đóng góp xuất sắc cho CCF. Thí sinh trại hè chia thành loại D, E, lần lượt tương ứng với thí sinh THPT và THCS tham gia với tư cách không chính thức. Nếu thí sinh trại hè đạt điểm vượt mức chuẩn, họ chỉ nhận được giấy chứng nhận thành tích chứ không có huy chương (giá trị quy đổi ở cùng mức điểm cũng thấp hơn một chút). 50 thí sinh chính thức đứng đầu sẽ lập thành Đội tập huấn Quốc gia, giành được tư cách tuyển thẳng vào đại học.

Trên các nền tảng quốc tế, để phân biệt với các kỳ thi khác cũng có tên gọi là NOI, kỳ thi này đôi khi được gọi là CNOI.

### CTT

**CTT** (tiếng Anh: China Team Training, tiếng Trung: 国际信息学奥林匹克国家集训队培训 - Tập huấn Đội tuyển Tập huấn Quốc gia Olympic Tin học Quốc tế) là hoạt động tập huấn và tuyển chọn được tổ chức vào mùa đông hằng năm dành cho các thí sinh Đội tập huấn Quốc gia IOI, gồm 3-4 bài kiểm tra. Ngoài Đội tập huấn Quốc gia, một số thí sinh đạt thành tích xuất sắc trong kỳ thi NOI năm đó cũng có thể tham gia CTT dưới danh nghĩa "Tập huấn tinh hoa" (精英集训).

CTT cùng với bài tập thường kỳ và các quy trình khác hợp thành giai đoạn đầu tiên của quá trình tuyển chọn đội tuyển quốc gia. Từ năm 2021, 30 thí sinh đứng đầu giai đoạn một sẽ trở thành Đội dự tuyển Quốc gia, bước vào giai đoạn tuyển chọn thứ hai (WC).

### WC

**WC** (tiếng Anh: Winter Camp, tiếng Trung: 全国青少年信息学奥林匹克竞赛冬令营 - Trại đông Kỳ thi Olympic Tin học Thanh thiếu niên Toàn quốc) là hoạt động diễn ra vào mùa đông hằng năm tại địa điểm đăng cai NOI của năm đó. Mặc dù hoạt động này chủ yếu phục vụ việc tập huấn Đội tập huấn và tuyển chọn đội tuyển quốc gia, nhưng những thí sinh đạt thành tích tốt ở NOIP năm trước và vòng 2 CSP-S cũng có thể tham gia với tư cách trại viên không chính thức.

Nội dung của WC bao gồm nhiều ngày tập huấn và thi kiểm tra; điểm kiểm tra sẽ được tổng hợp cùng thành tích các giai đoạn trước để tính xếp hạng tổng hợp của thí sinh Đội tập huấn. Trước năm 2020, chỉ có một buổi thi kiểm tra và đề thi của Đội tập huấn giống với trại viên không chính thức; 15 thí sinh đứng đầu bảng tổng sắp của Đội tập huấn sẽ trở thành Đội dự tuyển Quốc gia để tham gia giai đoạn tuyển chọn cuối cùng (CTS, v.v.). Kể từ năm 2021, do chức năng tuyển chọn đội tuyển quốc gia của CTS được sáp nhập vào WC, Đội dự tuyển Quốc gia thi hai buổi, trong khi trại viên không chính thức vẫn thi một buổi và đề thi của trại viên không chính thức có một phần trùng với đề thi của Đội dự tuyển. 6 thí sinh đứng đầu bảng xếp hạng tổng hợp trong Đội dự tuyển sẽ bước vào vòng phỏng vấn cuối cùng, qua đó chọn ra 4 thí sinh chính thức và 2 thí sinh dự bị tham dự kỳ thi IOI năm đó.

### APIO

**APIO** (tiếng Anh: Asia-Pacific Informatics Olympiad, tiếng Trung: 亚太地区信息学奥林匹克竞赛 - Kỳ thi Olympic Tin học Châu Á - Thái Bình Dương) là kỳ thi học thuật môn Tin học dành cho học sinh trung học đang theo học tại khu vực Châu Á - Thái Bình Dương. Hằng năm vào đầu tháng 5, CCF tổ chức kỳ thi song song (mirror contest) cho khu vực Trung Quốc. Trước và sau ngày thi sẽ có các hoạt động tập huấn.

Thí sinh tham dự APIO được chia thành loại A và loại B; 6 thí sinh đứng đầu (tính cả đồng hạng) trong nhóm loại A được tham gia xét giải thưởng quốc tế của APIO, còn thí sinh loại B chỉ được tham gia xét giải thưởng trong khu vực Trung Quốc.

### CTS

**CTS** (tên cũ: CTSC, tiếng Anh: China Team Selection Competition, tiếng Trung: 国际信息学奥林匹克竞赛中国队选拔赛 - Kỳ thi Tuyển chọn Đội tuyển Trung Quốc dự Olympic Tin học Quốc tế) được dùng để chọn ra đội tuyển quốc gia (6 người) từ Đội dự tuyển Quốc gia (15 người) chuẩn bị tham dự kỳ thi IOI vào mùa hè năm đó, gồm 4 thí sinh chính thức và 2 thí sinh dự bị. Tương tự như WC, các thí sinh đạt thành tích tốt ở NOIP năm trước cũng có thể tham gia (nhưng không tham gia xét tuyển).

Cả APIO và CTS đều đăng ký theo đơn vị cấp tỉnh, thông thường danh sách người tham dự APIO và CTS được xác định theo thứ hạng điểm NOIP (thời gian diễn ra hai kỳ thi này thường rất sát nhau).

Năm 2020, CTS bị hủy bỏ do dịch bệnh, Đội tập huấn Quốc gia năm đó được chọn thông qua NOI; từ năm 2021, quy trình tuyển chọn của CTS được thay thế bằng WC.

### IOI

**IOI** (tiếng Anh: International Olympiad in Informatics, tiếng Trung: 国际信息学奥林匹克竞赛 - Kỳ thi Olympic Tin học Quốc tế) là kỳ thi học thuật Tin học thường niên dành cho học sinh trung học trên toàn thế giới. Mỗi quốc gia có 4 thí sinh tham dự, kỳ thi thường được phát sóng trực tiếp. Trong thể thức IOI, mỗi bài thi có các Subtask (nhiệm vụ con), mỗi subtask tương ứng với một mức điểm nhất định.

### Trại hè / Trại đông chuyên đề

#### Đại học Bắc Kinh (PKU)

-   Trại trải nghiệm mùa đông Tin học Đại học Bắc Kinh (PKUWC): tổ chức vào khoảng thời gian trước hoặc sau Trại đông WC.
-   Trại trải nghiệm Tin học Đại học Bắc Kinh (PKUSC): thường tổ chức tại trường vào tháng 6. Do thi tại phòng máy của trường, môi trường phòng máy là Windows và hệ thống thi là OpenJudge.
-   Lớp học mùa hè cho học sinh trung học Đại học Bắc Kinh (Tin học): tổ chức vào kỳ nghỉ hè, dành cho học sinh khối tự nhiên lớp 11 (Cao nhị).

#### Đại học Thanh Hoa (THU)

-   Hoạt động giảng dạy và hội thảo mùa đông "Kết nối Đại học - Trung học" của Khoa Máy tính: tương đương với trại đông Tin học, đôi khi cũng được viết tắt bằng tiếng Anh là THUWC. Thường kéo dài tổng cộng hai ngày, buổi sáng thi đấu (ngày đầu là thi OI tiêu chuẩn, ngày thứ hai là thi "bài toán kỹ thuật" - engineering problem độc đáo của Thanh Hoa), buổi chiều tập huấn khóa học.

## Các kỳ thi OI ở các quốc gia và khu vực khác

### Hoa Kỳ: USACO

Trang web chính thức: <http://www.usaco.org/>

USACO có lẽ là kỳ thi OI nước ngoài quen thuộc nhất với thí sinh Trung Quốc (và có lẽ cũng là kỳ thi OI nước ngoài có nhiều lời giải tiếng Trung nhất).

Từ mùa đông đến đầu xuân hằng năm, USACO tổ chức một kỳ thi trực tuyến mỗi tháng. Mỗi kỳ thi kéo dài từ 3\~5 giờ.

Theo giới thiệu trên trang chủ, các kỳ thi của USACO được chia thành 4 cấp độ khó (trước năm học 2015\~2016 có 3 cấp độ):

-   Bảng Đồng (Bronze), phù hợp với người mới bắt đầu lập trình, đặc biệt là học sinh mới chỉ học các thuật toán cơ bản nhất (như: sắp xếp, tìm kiếm nhị phân);
-   Bảng Bạc (Silver), phù hợp với học sinh bắt đầu học các kỹ thuật thuật toán cơ bản (như: đệ quy, tìm kiếm, thuật toán tham lam) và cấu trúc dữ liệu cơ bản;
-   Bảng Vàng (Gold), học sinh sẽ gặp các thuật toán phức tạp hơn (như: đường đi ngắn nhất, quy hoạch động) và cấu trúc dữ liệu nâng cao hơn;
-   Bảng Bạch Kim (Platinum), phù hợp với những thí sinh có năng lực thiết kế thuật toán vững chắc, giúp họ thử thách bản thân với các bài toán phức tạp và mang tính mở cao hơn.

Hiện nay tại Trung Quốc, nền tảng OJ có bộ đề USACO đầy đủ nhất là Luogu (洛谷).

### Ba Lan: POI

Trang web chính thức: <https://oi.edu.pl/>

Địa chỉ nộp bài chính thức: <https://szkopul.edu.pl/p/default/problemset/>

POI là kỳ thi OI nước ngoài được rất nhiều thí sinh Tỉnh tuyển thường xuyên luyện tập nhất.

Theo mô tả trên [trang chủ POI](https://oi.edu.pl/l/42/), quy trình của POI như sau:

-   Vòng 1: 6 bài (từ kỳ thứ 31 trở về trước là 5 bài), thi trực tuyến;
-   Vòng 2: gồm 1 buổi thi thử (1 bài) và 2 buổi thi chính thức (mỗi buổi 2 bài);
-   Vòng 3: gồm 1 buổi thi thử (1 bài) và 2 buổi thi chính thức (mỗi buổi 3 bài).

Trong một số năm, Ba Lan từng tổ chức kỳ thi mang tên ONTAK, tên chính thức là Trại huấn luyện POI, tương đương với kỳ thi tập huấn Đội tập huấn Quốc gia (CTT) ở Trung Quốc.

Ngoài ra, tại Ba Lan còn tổ chức kỳ thi mở rộng mang tên PA, nghĩa đại ý là "Đại chiến Thuật toán", trang web chính thức tại: <https://potyczki.mimuw.edu.pl/>.

Hiện tại trong các OJ ở Trung Quốc, nơi có đề thi POI đầy đủ nhất là BZOJ.

### Croatia: COCI

Trang web chính thức (tiếng Anh): <http://www.hsin.hr/coci/>

Trang web chính thức (tiếng Croatia): <http://www.hsin.hr/honi/>

Đây là kỳ thi có biên độ độ khó rất rộng, khoảng từ mức Phổ cập - đến Tỉnh tuyển -.

Trước đây, tất cả các bài thi COCI đều cung cấp đầy đủ đề bài, bộ test, lời giải và code mẫu. Từ cuối năm 2017, COCI ngừng cập nhật lời giải và code mẫu. Đến mùa giải 2019-2020 thì bắt đầu cập nhật trở lại lời giải và code mẫu.

Luogu, BZOJ và LibreOJ đều có một số lượng nhỏ bài tập COCI.

### Nhật Bản: JOI

Trang web chính thức: <https://www.ioi-jp.org/>

Tất cả các bài thi của JOI (tiếng Nhật: 日本情報オリンピック, tiếng Trung: 日本信息学奥赛 - Olympic Tin học Nhật Bản) đều cung cấp đề bài, bộ test, lời giải và code mẫu. Vòng Chung kết và Trại huấn luyện mùa xuân của JOI trong hai năm gần đây có cung cấp đề bài tiếng Anh, nhưng không có lời giải tiếng Anh. Các kỳ JOI Open qua các năm đều cung cấp cả đề bài và lời giải bản tiếng Anh.

Quy trình của JOI:

-   Vòng Sơ loại (予選)
-   Vòng Chung kết (本選 / JOI Final)
-   Trại huấn luyện mùa xuân (春季トレーニング合宿 / JOI Spring Camp / JOISC)
-   Giải Mở rộng (通信教育 / JOI Open Contest)

Vòng Sơ loại có độ khó khá thấp; từ mùa giải 2019/2020, vòng Sơ loại được chia thành nhiều đợt. Độ khó của JOI Final dao động khoảng từ Nâng cao - đến Nâng cao +. Độ khó các bài của JOISC và JOI Open dao động từ Nâng cao đến NOI -.

Phần lớn các bài JOI có thể nộp trên [AtCoder](https://atcoder.jp/). Bạn có thể tìm thấy nhiều bài JOI hơn (đề tiếng Nhật) trên trang chủ JOI hoặc AtCoder.

Hiện tại, LibreOJ và BZOJ có các bài thi JOI Final, JOISC và JOI Open của những năm gần đây.

### Nga: ROI

Trang web chính thức: <http://neerc.ifmo.ru/school/archive/index.html>

Địa chỉ nộp bài trực tuyến: <https://contest.yandex.ru/roiarchive/> và Codeforces (một phần).

ROI (tiếng Nga: олимпиадная информатика, tiếng Trung: 俄罗斯信息学奥赛 - Olympic Tin học Nga) là kỳ thi Tin học của Nga.

Quy trình:

-   Vòng cấp Thành phố (Municipal Stage / Муниципальный этап)
-   Vòng cấp Bang/Tỉnh (Regional Stage / Региональный этап)
-   Vòng Chung kết (Final Stage / Заключительный этап)

Hiện tại LibreOJ có bản dịch các bài thi vòng Chung kết ROI của những năm gần đây.

Ngoài ra, các kỳ thi quy mô lớn khác dành cho học sinh trung học tại Nga còn có:

-   Olympic Tin học Trực tuyến (tiếng Nga: Интернет-олимпиады по информатике)
    -   Trang web chính thức: <http://neerc.ifmo.ru/school/io/index.html>
    -   Kỳ thi này do đội ngũ ra đề của ROI tổ chức.
-   Kỳ thi Tin học Đồng đội Học sinh Toàn quốc (tiếng Nga: Всероссийской командной олимпиады школьников)
    -   Trang web chính thức: <http://neerc.ifmo.ru/school/russia-team/index.html>
    -   Vòng loại của kỳ thi này là Moscow Team Olympiad có thể nộp bài trên Codeforces.
-   Innopolis Open
    -   Trang web chính thức: <https://olymp.innopolis.ru/en/ooui/information/>
-   Giải Lập trình Mở rộng dành cho Học sinh Trung học (Открытая олимпиада школьников по программированию)
    -   Trang web chính thức: <https://olympiads.ru/zaoch/>
    -   Trang web chính thức cho biết kỳ thi này có trình độ tương đương với ROI.

### Canada: CCC & CCO

CCC (tiếng Anh: Canadian Computing Competition) và CCO (tiếng Anh: Canadian Computing Olympiad), có thể tra cứu thông tin và đề thi qua các năm tại [trang web chính thức](https://cemc.math.uwaterloo.ca/contests/past_contests.html#ccc).

Trên DMOJ có thể nộp bài [CCC](https://dmoj.ca/problems/?category=4) và [CCO](https://dmoj.ca/problems/?category=24), trên OJ này cũng có lời giải của CCC.

CCC Junior/Senior có độ khó gần với bảng Phổ cập/Nâng cao của NOIP. Để giành huy chương Vàng CCO có lẽ cần trình độ tương đương huy chương Bạc NOI.

### Singapore: NOI SG

Trang web chính thức: <https://noisg.comp.nus.edu.sg/noi/>

Tên đầy đủ là Singapore National Olympiad in Informatics, trong ngữ cảnh nội bộ Singapore và khi không gây nhầm lẫn cũng được gọi tắt là NOI. Về thể thức, kỳ thi chia làm Online Qualification Contest (Vòng loại trực tuyến) và Final Contest (Chung kết toàn quốc). Vòng loại trực tuyến đăng ký theo đơn vị trường học, thí sinh dự thi tại trường của mình và nộp bài từ xa qua mạng. Kết quả vòng loại chỉ xếp hạng trong nội bộ trường; 5 thí sinh đứng đầu có điểm khác 0 sẽ đủ tư cách đại diện cho đội tuyển trường tham dự vòng Chung kết toàn quốc.

Hiện tại các OJ trong nước lưu trữ đề thi NOI SG còn rất hạn chế; có thể tìm thấy đề bài, bộ test và chương trình chuẩn chính thức qua các năm trên [tài khoản GitHub chính thức](https://github.com/noisg).

### Khu vực Đài Loan: Kỳ thi Olympic Tin học (資訊奧林匹亞競賽)

Khu vực Đài Loan dịch từ "informatics" trong OI thành "資訊" (Tư tấn) thay vì cách dịch phổ biến ở đại lục là "信息" (Thông tin).

Thí sinh ở khu vực Đài Loan nếu muốn tham dự IOI cần trải qua các vòng thi sau:

-   區域資訊學科能力競賽 (Kỳ thi Năng lực môn Tin học cấp Khu vực)
-   全國資訊學科能力競賽 (Kỳ thi Năng lực môn Tin học Toàn quốc)
-   資訊研習營（TOI） (Trại tập huấn Tin học - TOI)

### Các quốc gia khác

-   Úc: AIO: <https://orac.amt.edu.au/hub/aio/>

    -   Độ khó tương tự NOI.

-   Anh: British Informatics Olympiad: <https://www.olympiad.org.uk/>

    -   Độ khó khá thấp.

-   Cộng hòa Séc: Matematická olympiáda–kategorie P: <http://mo.mff.cuni.cz/p/archiv.html>

-   Romania: Olimpiada Nationala de Informatica: <http://olimpiada.info/>
    -   Đề bài, bộ test và lời giải có thể tìm trong các thẻ (tab) có chứa chữ `Subiecte`.

## Các kỳ thi OI quốc tế khác

### BalticOI

**BalticOI** hướng đến các quốc gia quanh vùng biển Baltic. Các nước tham dự BalticOI 2018 gồm Litva, Ba Lan, Estonia, Phần Lan, v.v. (tổng cộng 9 quốc gia). Đề thi có độ khó cao.

Ngoại trừ năm 2017, hằng năm BalticOI đều công khai đề bài, bộ test và lời giải. BalticOI không có một trang chủ cố định mà đơn vị đăng cai mỗi năm sẽ tạo một trang web mới. Địa chỉ trang web qua các năm có thể xem tại [bài viết này](https://loj.ac/article/416).

Hiện tại LibreOJ có các bài thi BalticOI của gần mười năm trở lại đây.

### BalkanOI

**BalkanOI** hướng đến các quốc gia quanh khu vực Balkan. Các nước tham dự BalkanOI 2018 gồm Romania, Hy Lạp, Bulgaria, Serbia, v.v. (tổng cộng 12 quốc gia). Đề thi có độ khó cao.

BalkanOI chỉ công khai đề bài, bộ test và lời giải vào một số năm nhất định, địa chỉ trang web chính thức xem tại [bài viết này](https://loj.ac/article/416).

### CEOI

Các quốc gia tham dự CEOI 2018 có một phần trùng lặp với hai kỳ thi trên, bao gồm Ba Lan, Romania, Georgia, Croatia, v.v. Đề thi có độ khó cao.

Hằng năm CEOI đều công khai đề bài, bộ test và lời giải, địa chỉ trang web chính thức xem tại [bài viết này](https://loj.ac/article/416).

### eJOI

**eJOI** có tên đầy đủ là European Junior Olympiad in Informatics. Các quốc gia tham dự bao gồm Nga, Armenia, Bulgaria, Ba Lan, v.v. Đề thi có độ khó tương đối cao.

Hằng năm eJOI đều công khai đề bài, bộ test và lời giải, địa chỉ trang web chính thức xem tại [bài viết này](https://loj.ac/article/416).

### ISIJ

**ISIJ** (tiếng Anh: International School in Informatics "Junior", tiếng Trung: 国际初中生信息学竞赛 - Kỳ thi Tin học Học sinh THCS Quốc tế) là hoạt động tập huấn và thi đấu Tin học dành cho học sinh THCS. Dự án này bao gồm giải đấu cúp mùa hè và các đợt tập huấn tiếp theo; [thông báo trên nền tảng thi đấu](https://contest.yandex.com/ISIJ/) cho thấy sau giải đấu năm 2024 còn sắp xếp các buổi tập huấn trực tuyến giai đoạn 2024—2025. [Tình hình giải đấu ISIJ 2023](https://www.ccf.org.cn/Media_list/noi/2023-07-10/794002.shtml) ghi nhận kỳ thi năm đó gồm thi khởi động, thi Toán học, thi kỹ năng lập trình (coding), thi Marathon và thi đồng đội, đồng thời chia thành các bảng có độ khó khác nhau.

Năm 2023, Hiệp hội Máy tính Trung Quốc (CCF) tiếp nhận đăng ký của học sinh THCS đáp ứng yêu cầu về độ tuổi và thành tích: nhà trường nộp hồ sơ cho đặc phái viên NOI của từng tỉnh, sau đó đặc phái viên tổng hợp, xác minh rồi báo cáo lên Văn phòng Kỳ thi NOI. [Đợt tuyển chọn năm đó](https://www.noi.cn/xw/2023-06-01/792053.shtml) lấy kết quả bài kiểm tra năng lực trải nghiệm Tỉnh tuyển dành cho học sinh THCS làm căn cứ chính để chọn ra 12 thí sinh đội tuyển quốc gia; đồng thời kết hợp chỉ tiêu cơ bản của các tỉnh, chỉ tiêu thưởng cho đơn vị đăng cai và yêu cầu nhóm tuổi nhỏ để chọn thêm 30 thí sinh đội tuyển khác. Điều kiện đăng ký cụ thể xem tại [Thông báo đăng ký năm 2023 của CCF](https://www.noi.cn/xw/2023-04-25/790883.shtml).

ISIJ 2023 có tổng cộng 252 thí sinh và 80 huấn luyện viên đến từ 13 quốc gia và khu vực tham dự, trong đó đoàn Trung Quốc có 42 thí sinh. Phương thức tuyển chọn, số lượng người và hình thức thi trực tuyến nêu trên đều là tình hình của năm 2023; các kỳ tổ chức khác nhau cần căn cứ theo thông báo của năm đó.

### NOI

???+ warning "Warning"
    Kỳ thi được giới thiệu ở đây không phải là "Kỳ thi Olympic Tin học Toàn quốc" (Trung Quốc).

**NOI** có tên đầy đủ là Nordic Olympiads in Informatics.

Trang web chính thức: <http://nordic.progolymp.se>

Đây là kỳ thi mới bắt đầu được tổ chức trong vài năm gần đây, hướng tới các quốc gia Bắc Âu.

## Tài liệu tham khảo

-   [Các kỳ thi và thể thức thi ICPC/CCPC](./icpc.md)
-   [「Nhóm dịch thuật」 Địa chỉ một số kỳ thi OI cấp châu lục](https://loj.ac/article/416)
