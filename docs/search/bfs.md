## Giới thiệu

BFS (Tìm kiếm theo chiều rộng) là một thuật toán cơ bản trong lý thuyết đồ thị, xem chi tiết tại trang [BFS (Lý thuyết đồ thị)](../graph/bfs.md). Trong **thuật toán tìm kiếm**, thuật toán này thường chỉ cách tìm kiếm sử dụng cấu trúc hàng đợi để mở rộng trạng thái theo từng lớp, có tư tưởng nhất quán với thuật toán BFS trong lý thuyết đồ thị, đặc biệt thích hợp để giải các bài toán dạng **đường đi ngắn nhất** hoặc **số bước ít nhất**.

## Giải thích

Tư tưởng cốt lõi của BFS là **mở rộng theo từng lớp**, bắt đầu từ điểm xuất phát và quét dần các vị trí có thể đi tới theo từng lớp. Độ dài đường đi khi lần đầu tiên gặp điểm đích chính là đường đi ngắn nhất. Cách làm này đảm bảo tính phân lớp và tính tối ưu của quá trình tìm kiếm.

Trong thực tế thực thi, BFS sẽ xuất phát từ điểm bắt đầu, trước tiên thăm tất cả các đỉnh có thể đi tới trực tiếp từ điểm bắt đầu; các đỉnh này tạo thành lớp đầu tiên của quá trình tìm kiếm. Tiếp theo, lấy các đỉnh vừa tới được làm điểm xuất phát mới, lần lượt thăm các đỉnh kề của chúng để tạo thành lớp thứ hai; cứ tiếp tục như vậy, không ngừng mở rộng ra bên ngoài cho đến khi tìm thấy đỉnh mục tiêu hoặc duyệt hết tất cả các đỉnh có thể tới được. Trong quá trình này, thuật toán sử dụng hàng đợi và mảng đánh dấu đã thăm để lần lượt đưa các đỉnh mới phát hiện ở mỗi lớp (những đỉnh chưa được ghi nhận trong mảng đánh dấu) vào hàng đợi, đảm bảo xử lý các đỉnh cùng một lớp theo đúng thứ tự thăm, qua đó tuân thủ nghiêm ngặt logic "mở rộng theo từng lớp".

BFS rất mạnh trong việc giải nhanh các bài toán **đường đi ngắn nhất** hoặc **số bước ít nhất**. Khi thuật toán lần đầu tiên gặp mục tiêu ở một lớp nào đó, độ dài đường đi (số bước) đã đi qua lúc này chắc chắn là ngắn nhất. Đó là vì cơ chế "mở rộng theo từng lớp" của thuật toán BFS đảm bảo thuật toán thăm mỗi đỉnh với số bước ít nhất: giống như xuất phát từ điểm đầu, liên tục tìm kiếm dọc theo con đường trực tiếp nhất cho đến khi tới đích, không xảy ra tình trạng đi vòng hay đi thừa bước. Trong những bài toán dạng này, BFS thường cũng có hiệu quả cao hơn DFS.

Tuy nhiên, so với DFS, BFS cũng có những nhược điểm. Thông thường, BFS cần nhiều bộ nhớ hơn, thiếu cơ chế quay lui tự nhiên, và việc cắt tỉa theo độ sâu tương đối không linh hoạt bằng DFS.

## Bài tập ví dụ

???+ example "Ví dụ [Luogu B3625 Tìm đường trong mê cung](https://www.luogu.com.cn/problem/B3625)"
    Trong một ma trận mê cung kích thước $n \times m$, `.` biểu thị vùng có thể đi qua, `#` biểu thị chướng ngại vật. Xuất phát từ điểm đầu $(1,1)$, mỗi lần có thể di chuyển theo bốn hướng lên, xuống, trái, phải; hỏi có thể đến được điểm đích $(n,m)$ hay không.

??? note "Lời giải"
    Khi cài đặt, dùng hàng đợi để lưu các tọa độ cần xử lý, kết hợp với mảng đánh dấu đã thăm để tránh tính toán lặp lại. Khi mở rộng từ một ô ra xung quanh, cần xét bốn hướng lên, xuống, trái, phải, lần lượt là $(x, y + 1)$, $(x, y - 1)$, $(x + 1, y)$, $(x - 1, y)$; trong mã nguồn có sử dụng mảng hướng. Chú ý tránh các vị trí có chướng ngại vật.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/search/code/bfs/bfs-1.cpp"
    ```

???+ example "Ví dụ [Luogu P1135 Thang máy kỳ lạ](https://www.luogu.com.cn/problem/P1135)"
    Có $n$ tầng lầu và một chiếc thang máy. Khi thang máy ở tầng thứ $i$, số tầng di chuyển lên hoặc xuống bằng một số cố định $k_i$. Nếu tầng đích không hợp lệ, tức là không nằm trong khoảng từ $1$ đến $n$, thì thao tác tương ứng không thể thực hiện. Hỏi: từ tầng $a$ đến tầng $b$ cần bấm thang máy ít nhất bao nhiêu lần? Nếu không thể đến được, hãy in ra $-1$.

??? note "Lời giải"
    Bài toán này yêu cầu tính đường đi ngắn nhất, đây chính là dạng bài mà BFS rất giỏi giải quyết. Khi cài đặt, cần đồng thời duy trì trong hàng đợi vị trí tầng cần xử lý và khoảng cách ngắn nhất từ điểm xuất phát $a$ đến tầng hiện tại, kết hợp với mảng đánh dấu đã thăm để tránh đưa cùng một phần tử vào nhiều lần. Khi mở rộng từ đỉnh $i$ ra ngoài, cần mở rộng tới $i + k_i$ và $i - k_i$, chú ý không được đi tới tầng không hợp lệ. Khi mở rộng tới một tầng hợp lệ chưa từng đi tới, cần đưa nó vào hàng đợi và ghi nhận khoảng cách ngắn nhất tới tầng đó bằng khoảng cách ngắn nhất tới tầng hiện tại cộng thêm một. Khi lần đầu tiên đến được đỉnh $b$, khoảng cách ngắn nhất được ghi nhận chính là đáp án cuối cùng.
    
    Trong mã nguồn, ta lưu trực tiếp mảng khoảng cách và dùng việc khoảng cách có bằng giá trị mặc định (tức là $-1$) hay không để kiểm tra xem đỉnh đã được thăm hay chưa.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/search/code/bfs/bfs-2.cpp"
    ```

## Bài tập luyện tập

-   [Luogu P1443 Hành trình của quân mã](https://www.luogu.com.cn/problem/P1443)
-   [Luogu P3956 \[NOIP 2017 Phổ cập\] Bàn cờ](https://www.luogu.com.cn/problem/P3956)
-   [Luogu P1126 Robot chuyển vật nặng](https://www.luogu.com.cn/problem/P1126)
