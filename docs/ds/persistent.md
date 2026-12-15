author: morris821028

## Giới thiệu

Một cấu trúc dữ liệu persistent lưu lại các phiên bản sau mỗi lần cập nhật. Ta có thể truy vấn phiên bản cũ mà dữ liệu của phiên bản đó vẫn giữ nguyên.

## Phân loại tính persistent { #phân-loại-tính-bền-bỉ }

### Partially Persistent { #bền-bỉ-một-phần-partially-persistent }

Tất cả các phiên bản đều có thể truy cập, nhưng chỉ phiên bản mới nhất mới có thể chỉnh sửa.

### Fully Persistent { #bền-bỉ-hoàn-toàn-fully-persistent }

Tất cả các phiên bản đều vừa có thể truy cập vừa có thể chỉnh sửa.

Nếu hỗ trợ gộp hai phiên bản lịch sử lại với nhau, thì còn được gọi là Confluently Persistent.

## Ứng dụng thực tế

### Hình học tính toán

Trong hình học tính toán có nhiều thuật toán ngoại tuyến (offline), chẳng hạn như thuật toán đường quét (Sweep Line) chỉ cần quét một lượt là trả lời được toàn bộ truy vấn, cho độ phức tạp thời gian rất tốt. Tuy nhiên, trong trường hợp bắt buộc trực tuyến (online), nếu mỗi lần đều quét lại một lượt thì độ phức tạp thời gian của thao tác truy vấn sẽ tăng từ thời gian logarit lên tuyến tính. Để giải quyết tình huống này, kỹ thuật persistent mang đến một hướng tiếp cận khác: ta coi trục thời gian của đường quét làm cơ sở biến đổi và lưu các phiên bản của những cấu trúc liên quan; chỉ cần ta có thể di chuyển truy vấn qua lại trên trục thời gian này trong thời gian logarit, chắc chắn có thể giải quyết động các bài toán trước đó.

### Xử lý string { #xử-lý-chuỗi }

Để đạt được thao tác gộp cực kỳ hiệu quả, ngăn chặn sự suy giảm hiệu năng đi kèm khi sinh ra lượng lớn string trùng lặp, giúp các thao tác ở mọi mặt đều thấp hơn nhiều so với tuyến tính. Chẳng hạn như C++ rope chính là một cấu trúc dữ liệu persistent. Không chỉ riêng thao tác string, nếu kiểu dữ liệu xử lý có nhiều trường hợp trùng lặp, khái niệm persistent đều có thể phát huy tác dụng.

### Quay lui phiên bản

Thực chất đây chính là tính năng redo/undo trong phần lớn các phần mềm ứng dụng. Nếu cơ sở dữ liệu hoặc các thay đổi thao tác đi kèm với cấu trúc phức tạp nhằm đạt hiệu năng cao (không giống như hash hay set mà thao tác đảo ngược chỉ mất thời gian hằng số hoặc logarit), thì để khôi phục nhanh kết quả thay đổi, cấu trúc persistent giúp giảm chi phí cho redo/undo.

Bản thân cơ sở dữ liệu có thể quay lui trong thời gian hằng số, chỉ cần ghi lại phần thay đổi là được. Còn đối với tính toán ở tầng ứng dụng, phần lớn cách cài đặt đều xóa bỏ bộ nhớ đệm (cache) và tính toán lại một cấu trúc mới; đôi khi kích thước thay đổi cần quay lui là m, nhưng để tính lại cấu trúc lại tiêu tốn n+m, nếu chênh lệch giữa n và m rất lớn thì trải nghiệm khi quay lui liên tục sẽ rất tệ.

### Lập trình hàm

Lập trình hàm (Functional programming) đòi hỏi các cấu trúc dữ liệu đặc biệt để phù hợp với đặc tính của ngôn ngữ, trong đó tính chất bất biến càng quan trọng hơn nhằm thuận lợi cho môi trường song song và gỡ lỗi. Chẳng hạn như trong lập trình hướng đối tượng, từ Java 8 trở đi đã đưa vào lớp stream, hỗ trợ viết theo cú pháp lập trình hàm, có thể cung cấp các tính năng đặc biệt như đánh giá lười (lazy evaluation), miền giá trị vô hạn, v.v.

## Tham khảo

-   <https://en.wikipedia.org/wiki/Persistent_data_structure>
-   Khóa học MIT <https://ocw.mit.edu/courses/electrical-engineering-and-computer-science/6-854j-advanced-algorithms-fall-2005/lecture-notes/persistent.pdf>
