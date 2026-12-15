## Giới thiệu

Đồ thị hai phía (hay còn gọi là đồ thị lưỡng phân) là một loại đồ thị có cấu trúc đặc biệt. Tập đỉnh của nó có thể được phân hoạch thành hai tập con rời nhau sao cho mỗi cạnh trong đồ thị đều nối một cặp đỉnh giữa hai tập này, mà không nối hai đỉnh nằm trong cùng một tập.

Nhờ cấu trúc đơn giản này, đồ thị hai phía không chỉ thể hiện nhiều tính chất đẹp đẽ mà còn được ứng dụng rộng rãi trong các bài toán mô hình hóa thực tế, chẳng hạn như phân công công việc, hệ thống gợi ý, thị trường ghép cặp, v.v. Nhiều bài toán tối ưu hóa vốn khó trên đồ thị tổng quát có thể được giải quyết một cách hiệu quả và chính xác trên đồ thị hai phía.

## Định nghĩa

Nếu tập đỉnh $V$ của đồ thị $G=(V,E)$ có thể chia thành hai tập con rời nhau $X$ và $Y$ sao cho hai đầu mút của mỗi cạnh $e\in E$ lần lượt thuộc về $X$ và $Y$, thì đồ thị $G$ được gọi là một **đồ thị hai phía** (bipartite graph). Hai tập $X$ và $Y$ thường được gọi là hai **phần** (part) của nó, hoặc gọi tương ứng là phần bên trái và phần bên phải của đồ thị hai phía. Khi hai phần $X$ và $Y$ của đồ thị hai phía đã biết, ta cũng có thể biểu diễn đồ thị hai phía $G$ bằng bộ ba $(X, Y, E)$.

Một đồ thị hai phía điển hình được minh họa như hình dưới đây.

![](./images/bi-graph-1.svg)

Cây, chu trình độ dài chẵn, đồ thị lưới, v.v. đều là những ví dụ phổ biến của đồ thị hai phía.

## Đặc trưng

Đồ thị hai phía cũng có thể được định nghĩa tương đương thông qua các tính chất sau:

-   Đồ thị $G$ có thể tô bằng 2 màu. Nghĩa là, có thể dùng tối đa hai màu để tô cho tất cả các đỉnh của đồ thị sao cho hai đỉnh kề nhau có màu khác nhau.
-   Trong đồ thị $G$ không tồn tại chu trình có độ dài lẻ.

Tính chất thứ nhất tương đương với định nghĩa của đồ thị hai phía: chỉ cần tô mỗi phần của đồ thị hai phía bằng một màu.

Tính chất thứ hai phức tạp hơn một chút. Ta thử tô màu đồ thị $G$ bằng hai màu. Việc tô màu các thành phần liên thông khác nhau không ảnh hưởng lẫn nhau, nên chỉ cần xét từng thành phần một. Chọn tùy ý một đỉnh $s$ trong thành phần liên thông, thực hiện DFS và ghi lại khoảng cách (tức độ sâu) của mỗi đỉnh $v$ trong thành phần liên thông đến $s$ trên cây khung DFS. Bắt đầu từ $s$, quy nạp trên cây khung DFS ta thấy: nếu tồn tại một cách tô màu hợp lệ, thì chắc chắn các đỉnh phải được tô thành hai màu dựa theo tính chẵn lẻ của khoảng cách từ mỗi đỉnh $v$ đến đỉnh xuất phát $s$.

![](./images/bi-graph-2.svg)

Tiếp theo, xét các cạnh không nằm trên cây khung. Nếu hai đầu mút của mọi cạnh ngoài cây khung đều có màu khác nhau, thì phương án tô màu hiện tại là hợp lệ; ngược lại, không tồn tại phương án hợp lệ nào. Hơn nữa, hai đỉnh có màu khác nhau khi và chỉ khi khoảng cách từ chúng đến gốc $s$ một chẵn một lẻ, điều này lại tương đương với việc thêm cạnh ngoài cây khung đó sẽ tạo thành một chu trình chẵn chứ không phải chu trình lẻ. Do đó, chỉ cần không có chu trình lẻ, các cạnh ngoài cây khung này chắc chắn nối hai đỉnh khác màu, suy ra toàn bộ đồ thị có thể tô bằng hai màu, và đồ thị chắc chắn là đồ thị hai phía.

## Kiểm tra

Để kiểm tra một đồ thị có phải là đồ thị hai phía hay không, ta chỉ cần sử dụng đặc trưng tương đương nêu trên và thử tô màu đồ thị. Để làm điều này, có thể dùng [DFS](./dfs.md) hoặc [BFS](./bfs.md) để duyệt đồ thị. Nếu phát hiện chu trình lẻ, tức là xuất hiện trường hợp không thể tô màu, thì đồ thị không phải là đồ thị hai phía; ngược lại, nó là đồ thị hai phía.

Quy trình cụ thể như sau:

-   Duyệt qua các đỉnh; nếu gặp một đỉnh chưa được tô màu, điều đó cho thấy đã phát hiện một thành phần liên thông mới.
-   Chọn tùy ý một màu để tô cho đỉnh đó, rồi lấy nó làm đỉnh xuất phát để chạy [DFS](./dfs.md) hoặc [BFS](./bfs.md), thử tô màu cho thành phần liên thông này.
-   Khi duyệt các đỉnh kề, nếu gặp đỉnh đã được tô màu, kiểm tra xem màu của nó có giống với đỉnh hiện tại hay không. Nếu giống, đồ thị không phải là đồ thị hai phía, trả về kết quả ngay; ngược lại, tiếp tục duyệt.
-   Nếu gặp đỉnh chưa được tô màu, hãy tô cho nó màu ngược lại với đỉnh hiện tại.

Mã nguồn tham khảo như sau:

???+ example "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/graph/code/bi-graph/check-bipartite.cpp:core"
    ```

Độ phức tạp thời gian là $O(|V|+|E|)$.

## Ứng dụng

Do cấu trúc đơn giản, nhiều bài toán tối ưu trên đồ thị có thể được giải quyết hiệu quả trên đồ thị hai phía. Xem chi tiết tại các bài viết chính liên quan.

-   Clique cực đại (tầm thường)
-   Tô màu đỉnh tối thiểu (tầm thường)
-   [Tô màu cạnh tối thiểu](./color.md#chứng-minh-kiến-thiết-cho-định-lý-vizing-trên-đồ-thị-hai-phía)
-   [Cặp ghép cực đại](./graph-matching/bigraph-match.md)
-   [Phủ cạnh cực tiểu](./graph-matching/graph-match.md#phủ-cạnh-có-trọng-số-nhỏ-nhất)
-   [Phủ đỉnh cực tiểu](./graph-matching/bigraph-match.md#tập-phủ-đỉnh-cực-tiểu-trên-đồ-thị-hai-phía)
-   [Tập độc lập cực đại](./graph-matching/bigraph-match.md#tập-độc-lập-cực-đại-trên-đồ-thị-hai-phía)
-   [Cặp ghép trọng số cực đại](./graph-matching/bigraph-weight-match.md)
-   [Trò chơi trên đồ thị hai phía](../math/game-theory/impartial-game.md#trò-chơi-trên-đồ-thị-hai-phía)
