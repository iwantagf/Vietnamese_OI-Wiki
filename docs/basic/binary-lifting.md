author: Ir1d, ShadowsEpic, Fomalhauthmj, siger-young, MingqiHuang, Xeonacid, hsfzLZH1, orzAtalod, NachtgeistW

Trang này sẽ giới thiệu ngắn gọn về phương pháp Binary Lifting.

## Định nghĩa

Binary Lifting, đúng như tên gọi, có nghĩa là «tăng trưởng theo cấp số nhân». Khi thực hiện truy hồi, nếu không gian trạng thái quá lớn khiến phép truy hồi tuyến tính thông thường không đáp ứng được yêu cầu về độ phức tạp thời gian và không gian, chúng ta có thể dùng cách tăng trưởng theo bội số: chỉ tính trước các giá trị tại những vị trí có chỉ số là lũy thừa nguyên của $k$ trong không gian trạng thái làm đại diện. Khi cần giá trị tại các vị trí khác, dựa vào tính chất «mọi số nguyên đều có thể biểu diễn thành tổng của một số lũy thừa của $k$», ta sử dụng các giá trị đại diện đã tính trước đó để ghép thành giá trị mong muốn. Do đó, việc sử dụng thuật toán Binary Lifting cũng đòi hỏi không gian trạng thái của bài toán phải có tính chất phân hoạch được theo các lũy thừa của $k$. Thông thường, $k$ được chọn bằng $2$.[^ref1]

Phương pháp này được ứng dụng trong rất nhiều thuật toán, trong đó phổ biến nhất là bài toán RMQ và tìm [LCA (Tổ tiên chung gần nhất)](../graph/lca.md).

## Ứng dụng

### Bài toán RMQ

Xem thêm: [Chuyên đề RMQ](../topic/rmq.md).

RMQ là viết tắt của Range Maximum/Minimum Query, tức bài toán truy vấn giá trị lớn nhất (nhỏ nhất) trên đoạn. Phương pháp áp dụng tư tưởng Binary Lifting để giải bài toán RMQ là [Sparse Table](../ds/sparse-table.md).

### Binary Lifting trên cây tìm LCA { #nâng-nhị-phân-trên-cây-tìm-lca }

Xem thêm: [Tổ tiên chung gần nhất (LCA)](../graph/lca.md).

## Bài tập ví dụ

### Bài 1

???+ note "Bài tập ví dụ"
    Làm thế nào để dùng ít quả cân nhất mà vẫn cân được mọi trọng lượng trong đoạn $[0,31]$? (Chỉ được đặt quả cân lên một đĩa cân)

??? note "Ý tưởng giải"
    Đáp án là sử dụng năm quả cân 1, 2, 4, 8, 16; ta có thể cân được mọi trọng lượng trong đoạn $[0,31]$. Tương tự, nếu muốn cân mọi trọng lượng trong đoạn $[0,127]$, có thể dùng bảy quả cân 1, 2, 4, 8, 16, 32, 64. Mỗi lần chọn lũy thừa nguyên không âm của 2 làm trọng lượng quả cân thì chỉ cần rất ít quả cân đã có thể cân được bất kỳ trọng lượng nào mong muốn.
    
    Ví dụ, nếu muốn cân mọi trọng lượng trong đoạn $[0,1023]$, ta chỉ cần 10 quả cân; muốn cân mọi trọng lượng trong đoạn $[0,1048575]$, chỉ cần 20 quả cân. Khi trọng lượng mục tiêu tăng gấp đôi, số quả cân chỉ cần tăng thêm 1. Đây được gọi là tốc độ tăng trưởng «cấp logarit», vì số lượng quả cân cần thiết tỷ lệ thuận với logarit của phạm vi trọng lượng mục tiêu.

### Bài 2

???+ note "Bài tập ví dụ"
    Cho một vòng tròn độ dài $n$ và một hằng số $k$. Mỗi lần sẽ nhảy từ điểm thứ $i$ đến điểm thứ $(i+k)\bmod n+1$, tổng cộng nhảy $m$ lần. Mỗi điểm đều có một trọng số, ký hiệu là $a_i$. Hãy tính tổng trọng số của các điểm xuất phát trong $m$ lần nhảy, lấy phần dư khi chia cho $10^9+7$.
    
    Giới hạn dữ liệu: $1\leq n\leq 10^6$, $1\leq m\leq 10^{18}$, $1\leq k\leq n$, $0\le a_i\le 10^9$.

??? note "Ý tưởng giải"
    Ở đây rõ ràng không thể mô phỏng trực tiếp $m$ lần nhảy. Vì $m$ tối đa có thể lên tới mức $10^{18}$, nếu mô phỏng trực tiếp thì thời gian sẽ không thể đáp ứng được.
    
    Do đó cần tiền xử lý, tổng hợp thông tin từ trước để khi truy vấn có thể tính ra kết quả nhanh hơn. Nếu lưu kết quả tương ứng với mọi số bước nhảy có thể có, thì cả thời gian lẫn không gian đều không thể chịu nổi.
    
    Vậy nên tiền xử lý như thế nào? Hãy nhìn lại bài ví dụ đầu tiên. Bạn đã có ý tưởng chưa?
    
    Quay lại bài toán này. Ta cần tiền xử lý một số thông tin, sau đó dùng thông tin đã tiền xử lý để tổng hợp đáp án nhanh nhất có thể. Đồng thời lượng thông tin tiền xử lý cũng không được quá nhiều. Vì vậy ta có thể tiền xử lý thông tin theo đơn vị là các lũy thừa nguyên không âm của 2; như thế khi tiền xử lý chỉ cần xử lý ít thông tin, mà khi tổng hợp cũng không tốn nhiều công sức.
    
    Trong bài này, tức là ta tiền xử lý kết quả sau khi nhảy 1, 2, 4, 8, ... bước bắt đầu từ mỗi điểm (điểm đích và tổng trọng số điểm). Sau đó, nếu muốn nhảy 13 bước, chỉ cần nhảy 1+4+8 bước là được. Nói cách khác, đầu tiên nhảy 1 bước từ điểm xuất phát, rồi từ điểm đích vừa nhảy tới nhảy tiếp 4 bước, rồi nhảy tiếp 8 bước, đồng thời cộng dồn tổng trọng số điểm đã tiền xử lý thì sẽ biết được tổng trọng số điểm khi nhảy 13 bước.
    
    Với mỗi điểm, tiền xử lý thông tin khi nhảy $2^i$ bước: dùng `go[i][x]` để biểu diễn điểm đích sau khi điểm thứ $x$ nhảy $2^i$ bước, và `sum[i][x]` để biểu diễn tổng trọng số thu được khi điểm thứ $x$ nhảy $2^i$ bước. Khi tiền xử lý, mở hai vòng lặp lồng nhau; việc nhảy $2^i$ bước có thể coi là nhảy $2^{i-1}$ bước trước, rồi nhảy tiếp $2^{i-1}$ bước nữa, vì $2^{i-1}+2^{i-1}=2^i$. Tức là ta có `sum[i][x] = sum[i-1][x]+sum[i-1][go[i-1][x]]`, và `go[i][x] = go[i-1][go[i-1][x]]`.
    
    Cũng cần chú ý một số chi tiết cài đặt. Để đảm bảo khi thống kê không bị trùng lặp hay bỏ sót, ta thường tiền xử lý tổng trọng số điểm theo nửa khoảng «đóng bên trái, mở bên phải». Tức là khi nhảy 1 bước, chỉ ghi nhận trọng số của điểm xuất phát đó; khi nhảy 2 bước, chỉ ghi nhận trọng số của điểm đó và điểm kế tiếp nó. Tương đương với việc luôn không tính trọng số của điểm đích vào `sum`. Như vậy khi tiền xử lý, chỉ cần cộng trực tiếp tổng trọng số của hai phần lại với nhau mà không phải lo điểm đích của đoạn thứ nhất và điểm xuất phát của đoạn thứ hai bị tính trùng.
    
    Trong bài này $m\leq 10^{18}$, tuy nhìn có vẻ đáng sợ, nhưng thực tế chỉ cần tiền xử lý từ tầng $0$ đến tầng $59$ là có thể giải quyết dễ dàng, nhanh hơn rất nhiều so với duyệt vét cạn. Nói theo thuật ngữ chuyên môn, [độ phức tạp thời gian](./complexity.md) của cách làm này là tiền xử lý $\Theta(n\log m)$, và mỗi lần truy vấn là $\Theta(\log m)$.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/basic/code/binary-lifting/binary-lifting_1.cpp"
    ```

## Tài liệu tham khảo và chú thích

[^ref1]: Trích dẫn từ mục 0x06. Nâng nhị phân trong cuốn «Hướng dẫn nâng cao cho các kỳ thi lập trình thuật toán» của Lý Dục Đông.
