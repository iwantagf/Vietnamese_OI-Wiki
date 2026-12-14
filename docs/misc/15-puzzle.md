## Giới thiệu

**15 - Puzzle** (tiếng Anh: 15-puzzle, còn được gọi là Gem Puzzle, Boss Puzzle, Game of 15, Mystic Square, N-puzzle, v.v.) là một trò chơi dạng trượt ô (tiếng Anh: sliding puzzle). Bàn trượt có kích thước $4\times 4$ ô vuông, trong đó 15 vị trí đặt các ô được đánh số bị xáo trộn, vị trí còn lại là ô trống. Các ô nằm cùng hàng hoặc cùng cột với ô trống có thể trượt theo chiều ngang hoặc chiều dọc. Mục tiêu của trò chơi là sắp xếp các ô theo đúng thứ tự số.

15 - Puzzle thường được gọi với tên khác là **n - Puzzle**, trong đó số $n$ chỉ tổng số ô vuông trên bàn. Các biến thể có kích thước khác nhau của 15 - Puzzle cũng sử dụng cách gọi tương tự, chẳng hạn $8$-Puzzle chỉ $8$ ô vuông đặt trên bàn $3\times3$. Tuy nhiên, $15$-Puzzle đôi khi cũng có thể được gọi là $16$-Puzzle, trong đó số 16 chỉ sức chứa của bàn. Bài toán mở rộng của nó đôi khi cũng bao gồm bàn trượt kích thước $n \times m$.

15 - Puzzle là bài toán kinh điển liên quan đến việc mô hình hóa bằng [thuật toán heuristic](../search/heuristic.md). Các dạng hàm heuristic phổ biến cho bài toán này là [Khoảng cách Manhattan](../geometry/distance.md#khoảng-cách-manhattan) và số lượng ô đặt sai vị trí; cả hai đều là hàm heuristic chấp nhận được (tiếng Anh: admissible heuristic), tức là chúng không bao giờ đánh giá quá cao số bước di chuyển còn lại, điều này đảm bảo tính tối ưu cho một số thuật toán tìm kiếm (chẳng hạn như [thuật toán A \*](../search/astar.md)).

???+ note "Chú thích"
    **Trò chơi trượt ô** là một thể loại trò chơi trí tuệ trong đó người chơi trượt các ô trên mặt phẳng để tạo thành một cách sắp xếp nhất định. Các trò chơi trượt ô phổ biến bao gồm xếp hình số, Hoa Dung Đạo (Klotski) và Rush Hour. Trong đó, 15 - Puzzle là trò chơi trượt ô lâu đời nhất, do Noyes Chapman phát minh, và trở nên thịnh hành vào những năm 1880. Không giống như các trò chơi giải đố dạng tour khác, trò chơi trượt ô cấm bất kỳ ô nào rời khỏi mặt bàn; đặc điểm này phân biệt nó với các trò chơi giải đố dạng sắp xếp lại.

## Định nghĩa

Cho một bàn vuông kích thước $4 \times 4$, trong đó $15$ ô được sắp xếp tùy ý. Chúng ta cần sắp xếp chúng theo thứ tự số như hình dưới đây. Quy tắc di chuyển là mỗi lần chỉ được phép hoán đổi vị trí của ô trống với một ô kề cạnh với nó. Các bài toán thường gặp là tìm số bước ít nhất để giải quyết bài toán này, đếm số ô đặt sai vị trí, hoặc xác định xem có thể đạt được cách sắp xếp có thứ tự cuối cùng hay không.

![](./images/15puzzle-1.svg)

## Chứng minh tính giải được

Johnson & Story (1879) đã chứng minh rằng nếu cả $m$ và $n$ đều ít nhất bằng $2$, thì điều ngược lại cũng đúng đối với bàn kích thước $m\times n$: bằng cách chứng minh quy nạp theo $m$ và $n$ bắt đầu từ $m=n=2$, mọi hoán vị chẵn đều có thể giải được. Archer (1999) đã đưa ra một chứng minh khác dựa trên việc định nghĩa các lớp tương đương thông qua Đường đi Hamilton.

## Thuật toán

Tìm một lời giải cho trò chơi trượt ô số tương đối dễ dàng, nhưng việc tìm **lời giải tối ưu** là một bài toán **NP-khó**. Lời giải tối ưu của 15-Puzzle có tối đa 80 bước; trong khi lời giải tối ưu của 8-Puzzle có tối đa 31 bước.

N-Puzzle hỗ trợ các thuật toán tìm kiếm trên đồ thị phổ biến như Tìm kiếm theo chiều rộng (BFS) và Tìm kiếm theo chiều sâu (DFS), tương tự chúng ta cũng có thể dùng thuật toán [tìm kiếm A \*](../search/astar.md) để tìm lời giải tối ưu. Hàm heuristic $h(n)$ có thể là

-   Số lượng ô đặt sai vị trí.
-   Tổng khoảng cách Euclid từ tất cả các ô đặt sai vị trí đến vị trí đích tương ứng của chúng.
-   Tổng khoảng cách Manhattan từ tất cả các ô đặt sai vị trí đến vị trí đích tương ứng của chúng.

### Lý thuyết nhóm

Vì các tổ hợp của trò chơi trượt ô 15 mảnh có thể được sinh ra từ các "chu trình độ dài 3" (tiếng Anh: 3-cycles), nên có thể chứng minh rằng trò chơi trượt ô 15 mảnh có thể được biểu diễn bằng nhóm thay phiên $A_{15}$. Trên thực tế, bất kỳ trò chơi trượt ô số nào sử dụng $2\times k-1$ ô vuông có diện tích bằng nhau đều có thể được biểu diễn bằng nhóm thay phiên $A_{2k-1}$.

## Bài tập

-   [N Puzzle](https://www.hackerrank.com/challenges/n-puzzle)
-   [A. Amity Assessment](https://codeforces.com/problemset/problem/645/A)
-   [Sliding Puzzle](https://leetcode.com/problems/sliding-puzzle/)
-   [POJ 1077 - Eight](http://poj.org/problem?id=1077)

## Tài liệu tham khảo và đọc thêm

1.  [15 puzzle - Wikipedia](https://en.wikipedia.org/wiki/15_puzzle)
2.  jrdnjacobson,[How to Solve the 15 Puzzle - instructables](https://www.instructables.com/How-To-Solve-The-15-Puzzle/)
3.  Korf, R. E. (2000),["Recent Progress in the Design and Analysis of Admissible Heuristic Functions"](https://www.researchgate.net/publication/2604757_Recent_Progress_in_the_Design_and_Analysis_of_Admissible_Heuristic_Functions), in Choueiry, B. Y.; Walsh, T. (eds.), Abstraction, Reformulation, and Approximation (PDF), SARA 2000. Lecture Notes in Computer Science, vol. 1864, Springer, Berlin, Heidelberg, pp. 45–55, doi:10.1007/3-540-44914-0\_3, ISBN 978-3-540-67839-7, retrieved 2010-04-26
4.  [Welcome to N-Puzzle - web demo](https://tristanpenman.com/demos/n-puzzle/)
