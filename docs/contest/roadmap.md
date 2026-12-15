???+ note "Lưu ý"
    Bài viết này đang trong quá trình biên tập và thảo luận, rất hoan nghênh bạn đóng góp thêm lộ trình học tập nâng cao hơn hoặc nêu ý kiến trong phần bình luận!

Bài viết này sẽ giới thiệu lộ trình học tập cho lập trình thi đấu thuật toán.

Lộ trình này vừa là kim chỉ nam giúp người mới bắt đầu học kiến thức lập trình thi đấu, vừa là một danh sách ôn tập.

## 1 Ngôn ngữ C++ cơ bản

Hãy bắt đầu từ cú pháp C++, từng bước một.

### 1.1 Hello, World!

Hãy bắt đầu hành trình lập trình thi đấu của bạn với một câu `Hello, World!`!

Đồng thời, hãy tìm hiểu cấu trúc tổng quan của một chương trình nguồn C++ trông như thế nào.

-   [Hello, World!](../lang/helloworld.md)
-   [Cú pháp C++ cơ bản](../lang/basic.md)

### 1.2 Biến và phép toán

Mục đích ban đầu khi máy tính ra đời chính là để tính toán. Vì vậy, trước tiên chúng ta hãy học cách thực hiện một số tác vụ tính toán đơn giản.

-   [Biến](../lang/var.md)
-   [Phép toán](../lang/op.md)

### 1.3 Điều khiển luồng

#### 1.3.1 Cấu trúc rẽ nhánh

Đôi khi ta cần chọn thực thi các câu lệnh khác nhau tùy theo các điều kiện khác nhau, lúc này cần dùng đến câu lệnh rẽ nhánh.

-   [Rẽ nhánh](../lang/branch.md)

Các câu lệnh rẽ nhánh bao gồm những loại sau:

-   Câu lệnh if
-   Câu lệnh if-else
-   Câu lệnh if-else if-else
-   Câu lệnh switch

#### 1.3.2 Cấu trúc lặp

Để thực hiện lặp đi lặp lại một số câu lệnh nhiều lần, ta cần sử dụng câu lệnh vòng lặp.

-   [Vòng lặp](../lang/loop.md)

Các câu lệnh vòng lặp bao gồm những loại sau:

-   Câu lệnh for
-   Câu lệnh while
-   Câu lệnh do-while

### 1.4 Mảng và Struct

Mảng được dùng để lưu trữ lượng lớn dữ liệu cùng kiểu. Còn Struct (kiểu cấu trúc) có thể gộp nhiều biến lại với nhau.

-   [Mảng](../lang/array.md)
-   [Struct](../lang/struct.md)

### 1.5 Hàm và Đệ quy

Sử dụng hàm để chương trình trở nên mô-đun hóa, giảm chi phí cài đặt.

Đệ quy là một rào cản đối với người mới bắt đầu; việc «tự gọi chính mình» nghe có vẻ không dễ hiểu lắm, nhưng nếu suy xét kỹ bản chất, bạn sẽ thấy «tự gọi chính mình» và «tự gọi hàm khác» không có sự khác biệt về bản chất.

-   [Hàm](../lang/func.md)
-   [Đệ quy & Chia để trị](../basic/divide-and-conquer.md)

## 2 CSP-J Cấp độ Sơ cấp

### 2.1 Duyệt và Mô phỏng

Từ bây giờ, bạn đã biết cách dùng ngôn ngữ C++ để hoàn thành một số tác vụ đơn giản, nhưng thế vẫn chưa đủ.

Để giải đúng một số bài toán đơn giản, bạn cần học cách hiện thực hóa logic trong đầu thành mã nguồn thông qua duyệt (vét cạn) hoặc mô phỏng. Cách này trông có vẻ không hiệu quả lắm, nhưng đôi khi lại rất hữu ích.

-   [Duyệt / Vét cạn](../basic/enumerate.md)
-   [Mô phỏng](../basic/simulate.md)

### 2.2 Đệ quy và Chia để trị

Đệ quy là phương pháp mà trong định nghĩa hàm liên tục gọi lại chính nó; còn chia để trị là thao tác liên tục phân tách một bài toán thành nhiều bài toán con, giải quyết rồi gộp kết quả lại.

-   [Đệ quy & Chia để trị](../basic/divide-and-conquer.md)

### 2.3 String { #23-xâu-ký-tự }

Khi làm các bài tập tin học, một kiểu dữ liệu rất thường gặp là string; bạn cần học một số hàm STL dùng để thao tác với string. Tất nhiên, mô phỏng cũng là một phương pháp tốt để giải quyết các bài toán về string.

-   [String cơ bản](../string/basic.md)
-   [Các hàm STL](../string/lib-func.md)

### 2.4 Sắp xếp

Khi bạn có một tập dữ liệu, làm thế nào để biến chúng từ không có thứ tự thành có thứ tự cũng là một vấn đề rất quan trọng. Khi chưa có ý tưởng, hãy thử sắp xếp lại mảng xem sao. Đây cũng là nền tảng cho rất nhiều thuật toán tiếp theo.

Các phương pháp sắp xếp hơi nhiều một chút, nhưng sau khi hiểu rõ thì việc ghi nhớ chúng không hề khó.

-   [Giới thiệu về sắp xếp](../basic/sort-intro.md)
-   [Sắp xếp chọn (Selection Sort)](../basic/selection-sort.md)
-   [Sắp xếp nổi bọt (Bubble Sort)](../basic/bubble-sort.md)
-   [Sắp xếp chèn (Insertion Sort)](../basic/insertion-sort.md)
-   [Sắp xếp đếm (Counting Sort)](../basic/counting-sort.md)
-   [Sắp xếp theo cơ số (Radix Sort)](../basic/radix-sort.md)
-   [Sắp xếp nhanh (Quick Sort)](../basic/quick-sort.md)
-   [Sắp xếp trộn (Merge Sort)](../basic/merge-sort.md)
-   [Heap Sort](../basic/heap-sort.md)
-   [Sắp xếp theo thùng (Bucket Sort)](../basic/bucket-sort.md)
-   [STL liên quan đến sắp xếp](../basic/stl-sort.md)

Trong đề cương NOI cấp độ sơ cấp chỉ yêu cầu học ba thuật toán sắp xếp là sắp xếp chọn, sắp xếp nổi bọt và sắp xếp chèn, nhưng các thuật toán còn lại độ khó cũng không lớn và có thể xuất hiện trong vòng sơ loại, nên được liệt kê chung tại đây.

### 2.5 Tìm kiếm nhị phân và Binary Lifting { #25-tìm-kiếm-nhị-phân-và-nâng-nhị-phân }

Tìm kiếm nhị phân về bản chất là vận dụng tư tưởng chia để trị, liên tục thu hẹp phạm vi tìm kiếm cho đến khi tìm thấy đáp án. Tuy nhiên cần lưu ý rằng phương thức tìm kiếm này bắt buộc phải áp dụng trên cấu trúc dữ liệu có thứ tự.

-   [Tìm kiếm nhị phân](../basic/binary.md)

Còn Binary Lifting thì khác: nó liên tục nhân đôi để chuyển đổi việc xử lý trong phạm vi tuyến tính thành cấp độ logarit, tối ưu hóa đáng kể độ phức tạp thời gian. (Kiến thức này cần một chút nền tảng toán học, tạm thời bỏ qua cũng không sao.)

-   [Binary Lifting](../basic/binary-lifting.md)

### 2.6 Tìm kiếm

Ở bảng sơ cấp, các bài toán tìm kiếm thường xuất hiện trong dạng bài mê cung, thông thường sẽ có dữ liệu dạng bản đồ; ngoài ra, tìm kiếm cũng rất thường được dùng để duyệt và xây dựng các nghiệm hợp lệ một cách hiệu quả, hoặc dùng để ăn điểm từng phần (lấy điểm test nhỏ).

#### 2.6.1 Tìm kiếm theo chiều sâu (DFS)

Tìm kiếm theo chiều sâu chỉ thuật toán tận dụng hàm đệ quy để dễ dàng cài đặt việc duyệt vét cạn; nó có một số điểm tương đồng với thuật toán DFS trong lý thuyết đồ thị, nhưng không hoàn toàn giống nhau.

-   [DFS (Tìm kiếm)](../search/dfs.md)

#### 2.6.2 Tìm kiếm theo chiều rộng (BFS)

Thiết kế mỗi trạng thái thành một đỉnh trong đồ thị, từ đó có thể triển khai tìm kiếm quét toàn diện.

-   [BFS (Tìm kiếm)](../search/bfs.md)

#### 2.6.3 Tối ưu hóa tìm kiếm

Nhiều bài toán có thể giải bằng DFS, nhưng độ phức tạp của thuật toán này hiển nhiên là không thể qua được giới hạn thời gian. Vì vậy, cần một số tối ưu hóa để giúp nó chạy nhanh hơn. Những tối ưu hóa giúp giảm bớt các nhánh thử chắc chắn không thành công như vậy được gọi là «cắt tỉa» (pruning). Các tối ưu hóa liên quan đến BFS thì linh hoạt hơn, nhưng tư tưởng cơ bản cũng giống như ở đây.

-   [Tối ưu hóa cắt tỉa DFS](../search/opt.md)

### 2.7 Nhập môn Cấu trúc dữ liệu

#### 2.7.1 Cấu trúc dữ liệu tuyến tính

Mảng, danh sách liên kết, hàng đợi, ngăn xếp đều là cấu trúc tuyến tính. Khéo léo sử dụng các cấu trúc này có thể làm được rất nhiều việc tiện lợi.

-   [Ngăn xếp (Stack)](../ds/stack.md)
-   [Hàng đợi (Queue)](../ds/queue.md)
-   [Danh sách liên kết (Linked List)](../ds/linked-list.md)

#### 2.7.2 Cấu trúc dữ liệu phức tạp

-   [Cây và Cây nhị phân](../graph/tree-basic.md)
-   [Khái niệm về Đồ thị](../graph/concept.md)
-   [Lưu trữ Đồ thị](../graph/save.md)

### 2.8 Nhập môn Quy hoạch động

Quy hoạch động (Dynamic Programming, DP) là một phương pháp giải quyết bài toán phức tạp bằng cách phân tách bài toán gốc thành các bài toán con tương đối đơn giản.

Do quy hoạch động không phải là một thuật toán cụ thể nào đó, mà là một phương pháp giải quyết các bài toán đặc thù, nên nó sẽ xuất hiện trong rất nhiều loại cấu trúc dữ liệu khác nhau, và các dạng bài tập liên quan cũng đa dạng, phức tạp hơn.

-   [Giới thiệu về Quy hoạch động](../dp/index.md)

#### 2.8.1 Bài toán Knapsack { #281-bài-toán-cái-túi-knapsack }

Tức là cho một túi có sức chứa giới hạn, chọn bỏ vào một số vật phẩm có khối lượng và giá trị, tìm cách xếp sao cho tổng giá trị đạt lớn nhất. Đây là rào cản đầu tiên cản bước rất nhiều OIer; bắt đầu từ đây, thuật toán trở nên hơi khó hiểu.

-   [DP Knapsack](../dp/knapsack/basic.md)

#### 2.8.2 Quy hoạch động tuyến tính

Trong quy hoạch động, một trong những phần khó nhất là thiết kế trạng thái, cần dùng đến các kỹ năng liên quan đến xây dựng (construction). Khi bạn đã viết ra được trạng thái và công thức truy hồi (phương trình chuyển trạng thái), việc hoàn thành một bài toán quy hoạch động sẽ không còn khó nữa.

-   [Xây dựng (Construction)](../basic/construction.md)
-   [Quy hoạch động cơ bản](../dp/basic.md)

Tìm kiếm có nhớ (Memoization) là một cách cài đặt tìm kiếm ghi lại thông tin của các trạng thái đã duyệt qua, nhằm tránh duyệt lặp lại cùng một trạng thái. Một số bài toán cũng có thể sử dụng tìm kiếm có nhớ để giảm độ khó về mặt tư duy.

Vì tìm kiếm có nhớ đảm bảo mỗi trạng thái chỉ được thăm đúng một lần, nó cũng là một cách cài đặt quy hoạch động phổ biến.

-   [Tìm kiếm có nhớ (Memoization)](../dp/memo.md)

#### 2.8.3 Quy hoạch động phức tạp

Quy hoạch động trên khoảng (Interval DP) là phần mở rộng của quy hoạch động tuyến tính; khi phân chia bài toán theo từng giai đoạn, nó có mối liên hệ rất lớn với thứ tự xuất hiện của các phần tử trong giai đoạn và việc được gộp từ những phần tử nào của giai đoạn trước đó.

-   [DP trên khoảng](../dp/interval.md)

### 2.9 Toán học

#### 2.9.1 Thuật toán số lớn (Độ chính xác cao)

Nếu ngay cả `long long` (hoặc `int64`) vẫn không đủ thì phải làm sao? Dùng thuật toán số lớn. Về bản chất chính là mô phỏng bốn phép tính số học cơ bản.

-   [Tính toán số lớn](../math/bignum.md)

#### 2.9.2 Chuyển đổi hệ cơ số

Trong máy tính, ngoài hệ nhị phân, các hệ cơ số thường dùng khác còn có hệ bát phân và hệ thập lục phân. Đôi khi biết vận dụng đúng hệ cơ số cũng giúp ích rất nhiều cho việc giải bài.

-   [Hệ đếm cơ số](../math/numeral-sys/base.md)

#### 2.9.3 Thao tác bit

Thao tác bit là các phép toán được thực hiện dựa trên biểu diễn nhị phân của số nguyên. Do bên trong máy tính dữ liệu được lưu trữ dưới dạng nhị phân, thao tác bit chạy cực kỳ nhanh.

Các thao tác bit cơ bản có tổng cộng 6 loại, lần lượt là AND theo bit, OR theo bit, XOR theo bit, NOT (đảo bit), dịch trái và dịch phải.

-   [Thao tác bit](../math/bit.md)

#### 2.9.4 Số học

-   [Số học cơ bản](../math/number-theory/basic.md)
-   [Số nguyên tố](../math/number-theory/prime.md)
-   [Sàng nguyên tố](../math/number-theory/sieve.md)
-   [Ước chung lớn nhất (GCD)](../math/number-theory/gcd.md)
-   [Hàm phi Euler](../math/number-theory/euler-totient.md)
-   [Phân tích thừa số nguyên tố](../math/number-theory/pollard-rho.md)

#### 2.9.5 Đếm tổ hợp

-   [Chỉnh hợp & Tổ hợp](../math/combinatorics/combination.md)
-   [Nguyên lý Dirichlet (Nguyên lý chuồng bồ câu)](../math/combinatorics/drawer-principle.md)
-   [Nguyên lý bù trừ](../math/combinatorics/inclusion-exclusion-principle.md)

***

Đến đây, bạn đã học xong toàn bộ các thuật toán trong phạm vi bảng sơ cấp, nhưng để nắm vững chúng, bạn cần tiếp tục luyện tập thật nhiều bài tập để củng cố những kiến thức đã học.
