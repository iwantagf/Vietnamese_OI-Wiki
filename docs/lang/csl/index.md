## Tiêu chuẩn C++

Trước tiên, hãy giới thiệu về các phiên bản của C++. Vì bản thân C++ chỉ là một ngôn ngữ, và các trình biên dịch khác nhau có cách cài đặt C++ không đồng nhất, nên cần có sự chuẩn hóa để ràng buộc cách cài đặt của trình biên dịch, giúp mã nguồn C++ hoạt động nhất quán trên các trình biên dịch khác nhau. Kể từ khi ra đời vào năm 1985, Tổ chức Tiêu chuẩn hóa Quốc tế (ISO) đã công bố tổng cộng 7 tiêu chuẩn C++ chính thức, lần lượt là C++98, C++03, C++11 (còn gọi là C++0x), C++14 (còn gọi là C++1y), C++17 (còn gọi là C++1z), C++20 (còn gọi là C++2a), C++23 (còn gọi là C++2b). Các bản dự thảo tiêu chuẩn C++ có trên trang web [open-std](http://www.open-std.org/jtc1/sc22/wg21/docs/papers/), và tiến độ xây dựng tiêu chuẩn mới nhất có thể xem tại [Current Status : Standard C++](https://isocpp.org/std/status). Ngoài ra còn có một số tiêu chuẩn bổ sung, chẳng hạn như C++ TR1.

Mỗi phiên bản của tiêu chuẩn C++ không chỉ quy định cú pháp và các tính năng ngôn ngữ của C++, mà còn quy định một bộ quy chuẩn cài đặt cho thư viện tích hợp sẵn của C++; thư viện này chính là Thư viện chuẩn C++ (C++ Standard Library). Thư viện chuẩn C++ bao gồm cài đặt của rất nhiều đoạn mã thường dùng như nhập xuất, cấu trúc dữ liệu cơ bản, quản lý bộ nhớ, hỗ trợ đa luồng, v.v. Nắm vững Thư viện chuẩn C++ là một bước cần thiết để viết mã C++ hiện đại hơn. Tài liệu chi tiết về Thư viện chuẩn C++ nằm trên trang web [cppreference](https://zh.cppreference.com/), trong đó giới thiệu cách dùng, hiệu năng, các lưu ý, v.v. của các kiểu dữ liệu và hàm trong thư viện chuẩn — hãy tận dụng tốt nguồn tài liệu này.

Các nền tảng OJ khác nhau hỗ trợ các phiên bản C++ khác nhau; ví dụ, [quy định thi đấu ICPC mới nhất](https://docs.icpc.global/worldfinals-programming-environment/) hỗ trợ tiêu chuẩn C++20. Theo nghị quyết của Ủy ban Khoa học NOI, kể từ ngày 1 tháng 9 năm 2021, [NOI Linux 2.0](https://www.noi.cn/gynoi/jsgz/2021-07-16/732450.shtml) được sử dụng làm môi trường tiêu chuẩn cho chuỗi kỳ thi NOI và các hoạt động như CSP-J/S. Trình biên dịch g++ 9.3.0 được chỉ định trong NOI Linux 2.0 có [tiêu chuẩn hỗ trợ mặc định](https://gcc.gnu.org/projects/cxx-status.html#cxx14) là C++14 và hỗ trợ tiêu chuẩn C++17, có thể đáp ứng nhu cầu của đại đa số thí sinh. Do đó, khi học C++, cần chú ý đến tiêu chuẩn mà kỳ thi hỗ trợ để tránh gặp lỗi biên dịch tại phòng thi.

## Thư viện mẫu chuẩn (STL)

STL là viết tắt của Thư viện mẫu chuẩn (Standard Template Library), là một phần của Thư viện chuẩn C++, bao gồm một số cấu trúc dữ liệu và thuật toán tổng quát được khuôn mẫu hóa (template). Nhờ đặc điểm khuôn mẫu hóa này, nó có thể tương thích với các kiểu dữ liệu tự định nghĩa, tránh phải tự viết lại nhiều thứ từ đầu. Cả hai kỳ thi NOI và ICPC đều hỗ trợ sử dụng thư viện STL; do đó, tận dụng hợp lý STL có thể tránh việc phải viết các thuật toán dư thừa, đồng thời khai thác triệt để các tối ưu hóa của trình biên dịch đối với thư viện mẫu để nâng cao hiệu suất. Để biết giới thiệu chi tiết về thư viện STL, vui lòng xem các trang tương ứng: [Container STL](./container.md) và [Thuật toán STL](./algorithm.md).

??? note "Tự chế lại bánh xe là gì"
    "Tự chế lại bánh xe" ([Reinventing\_the\_wheel](https://en.wikipedia.org/wiki/Reinventing_the_wheel)) dùng để chỉ việc phát minh lại những thuật toán đã có sẵn, hoặc viết lại những đoạn mã vốn đã được cài đặt và tối ưu sẵn. Việc này thường tốn thời gian và công sức, đồng thời hiệu quả cũng không bằng mã có sẵn. Tuy nhiên, nếu là để học tập hoặc luyện tập thì việc tự viết lại như vậy là cần thiết.

## Thư viện Boost

[Boost](https://www.boost.org/) là một thư viện công cụ C++ mã nguồn mở danh tiếng khác bên cạnh thư viện chuẩn, với mã nguồn có các đặc điểm như tính di động cao, chất lượng cao, hiệu năng cao và độ tin cậy cao. Số lượng mô-đun trong Boost rất lớn, chức năng toàn diện và có hỗ trợ đa nền tảng hoàn chỉnh, nên được xem là thư viện bán chuẩn (quasi-standard library) của C++. Nhiều tính năng trong tiêu chuẩn C++ cũng bắt nguồn từ Boost, chẳng hạn như con trỏ thông minh, lập trình tổng quát (metaprogramming), ngày và giờ, v.v. Mặc dù không thể sử dụng Boost trong OI, nhưng trong Boost có rất nhiều công cụ có sẵn có thể dùng để kiểm chứng thuật toán hoặc sinh test đối chiếu (stress test), ví dụ như Boost.Geometry có cài đặt cây R-tree, Boost.Graph có các thuật toán liên quan đến đồ thị, còn Boost.Intrusive cung cấp một bộ container xâm nhập (intrusive container) có cách dùng tương tự như container STL. Độc giả quan tâm có thể tự tìm kiếm tài liệu hướng dẫn trên mạng.

## Tài liệu tham khảo

1.  [C++ reference](https://en.cppreference.com/)
2.  [C++ Tài liệu tham khảo (tiếng Trung)](https://zh.cppreference.com/)
3.  [Wikipedia - C++](https://zh.wikipedia.org/wiki/C%2B%2B)
4.  [Trang web chính thức của Boost](https://www.boost.org/)
5.  [Trang web hướng dẫn Boost](https://theboostcpplibraries.com/)
