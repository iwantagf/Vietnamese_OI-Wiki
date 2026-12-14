## Giới thiệu

**Thuật toán Garsia–Wachs** (Garsia–Wachs Algorithm) là một thuật toán hiệu quả trong khoa học máy tính dùng để xây dựng **cây tìm kiếm nhị phân tối ưu** và **mã Huffman theo thứ tự chữ cái** trong **thời gian tuyến tính logarit**. Nó được đặt theo tên của Adriano Garsia và Michelle L. Wachs, những người đã công bố bài báo liên quan vào năm 1977.

## Mô tả bài toán

Cho một số nguyên $n$, với $n+1$ trọng số không âm $w_{0},w_{1},\dots ,w_{n}$, hãy xây dựng một cây nhị phân có gốc sao cho tất cả $n$ nút trong đều có đúng hai nút con, điều này có nghĩa là cây nhị phân này có $n+1$ nút lá. Ta ánh xạ một-một dãy đầu vào độ dài $n+1$ với thứ tự các nút lá của cây nhị phân, mục tiêu là tìm một cây trong tất cả các cấu trúc cây có thể có với $n$ nút trong sao cho tổng có trọng số của độ dài đường đi từ gốc đến mỗi nút lá là nhỏ nhất.

### Cây tìm kiếm nhị phân tối ưu

Bài toán này có thể được hiểu là bài toán xây dựng cây tìm kiếm nhị phân từ $n$ khóa có thứ tự, giả sử cây chỉ được dùng để tìm kiếm các giá trị không tồn tại trong cây. Trong trường hợp này, $n$ khóa sẽ chia không gian các giá trị tìm kiếm thành $n+1$ khoảng, và trọng số của mỗi khoảng có thể được xem như xác suất giá trị cần tìm rơi vào khoảng đó. Tổng có trọng số của độ dài đường đi ngoài quyết định thời gian tìm kiếm kỳ vọng.

### Mã Huffman theo thứ tự chữ cái

Bài toán này cũng có thể được dùng để xây dựng mã Huffman. Đây là một phương pháp mã hóa tường minh $n+1$ giá trị cho trước bằng cách sử dụng các chuỗi bit có độ dài thay đổi. Theo cách diễn giải này, mã của một giá trị được xác định bởi chuỗi các bước đi sang trái và sang phải từ cha xuống con trên đường đi từ gốc đến nút lá trong cây (ví dụ, sang trái là $0$, sang phải là $1$). Khác với mã Huffman tiêu chuẩn, mã Huffman được xây dựng theo cách này được sắp xếp theo thứ tự chữ cái, tức là thứ tự sắp xếp của các mã nhị phân này giống với thứ tự đầu vào của các giá trị. Nếu trọng số của một giá trị là tần suất xuất hiện của nó trong thông điệp cần mã hóa, thì đầu ra của thuật toán Garsia–Wachs chính là bộ mã Huffman theo thứ tự chữ cái giúp nén độ dài thông điệp xuống mức ngắn nhất.

## Quy trình

Thuật toán Garsia–Wachs thường bao gồm ba giai đoạn:

1.  Xây dựng một cây nhị phân có các giá trị nằm ở nút lá, lưu ý thứ tự có thể chưa đúng.
2.  Tính khoảng cách từ gốc đến mỗi nút lá trong cây.
3.  Xây dựng một cây nhị phân khác có cùng khoảng cách đến các nút lá nhưng đúng thứ tự.

![](./images/garsia-wachs.svg)

Như minh họa ở hình trên, bên trái là cây nhị phân được xây dựng ở giai đoạn đầu của thuật toán bằng cách tìm và gộp các bộ ba chưa có thứ tự trong dãy đầu vào, còn bên phải là cây nhị phân được sắp xếp đúng thứ tự do thuật toán xuất ra, trong đó độ sâu của các nút lá giống hệt cây còn lại.

Nếu dãy đầu vào được thêm hai giá trị lính canh (sentinel) $\infty$ (hoặc bất kỳ giá trị hữu hạn nào đủ lớn) ở đầu và cuối dãy, giai đoạn đầu của thuật toán sẽ dễ mô tả hơn. Vì vậy, khi sử dụng thuật toán Garsia–Wachs trong lời giải các bài thi lập trình, với một mảng $\mathit{num}$ có độ dài $n$, ta thường định nghĩa $\mathit{num}[0] = \mathit{num}[n+1] = \infty$.

Giai đoạn đầu duy trì một rừng gồm các cây một nút được tạo ban đầu cho mỗi trọng số đầu vào không phải lính canh (non-sentinel). Mỗi cây được gắn với một giá trị bằng tổng trọng số các nút lá của nó (ban đầu mỗi trọng số đầu vào không phải lính canh tạo thành một nút cây). Để duy trì dãy các giá trị này, hai đầu đều có một giá trị lính canh. Dãy ban đầu chính là các trọng số lá theo thứ tự đầu vào. Sau đó lặp lại các bước sau, mỗi bước sẽ làm giảm độ dài dãy đầu vào, cho đến khi chỉ còn một cây chứa tất cả các nút lá:

-   Tìm ba giá trị trọng số liên tiếp đầu tiên $x$, $y$, $z$ trong dãy sao cho $x \leq z$. Vì giá trị lính canh ở cuối dãy lớn hơn bất kỳ hai giá trị hữu hạn nào đứng trước nó, nên bộ ba như vậy luôn tồn tại.
-   Xóa $x$ và $y$ khỏi dãy, đồng thời tạo một nút cây mới làm nút cha của hai nút $x$ và $y$ với giá trị là $x+y$.
-   Chèn lại nút mới vào ngay bên phải giá trị lớn hơn hoặc bằng $x+y$ nằm trước vị trí ban đầu của $x$ và gần $x$ nhất. Vì có giá trị lính canh ở bên trái nên vị trí như vậy luôn tồn tại.

Để cài đặt giai đoạn này một cách hiệu quả, thuật toán có thể duy trì dãy giá trị hiện tại trên bất kỳ cấu trúc cây tìm kiếm nhị phân cân bằng nào. Cấu trúc như vậy cho phép ta xóa $x$ và $y$ cũng như chèn lại nút cha mới của chúng trong thời gian logarit. Ở mỗi bước, các trọng số nằm ở chỉ số chẵn trong mảng cho đến giá trị $y$ tạo thành một dãy giảm, và các trọng số nằm ở chỉ số lẻ tạo thành một dãy giảm khác. Do đó, vị trí chèn lại $x+y$ có thể được tìm thấy trong thời gian logarit bằng cách thực hiện hai lần tìm kiếm nhị phân trên hai dãy giảm này thông qua cây cân bằng. Bằng cách tìm kiếm tuần tự tuyến tính bắt đầu từ giá trị $z$ của bộ ba trước đó, ta có thể thực hiện việc tìm vị trí đầu tiên thỏa mãn $x \leq z$ trong tổng độ phức tạp thời gian tuyến tính.

Chứng minh cho giai đoạn thứ ba của thuật toán Garsia–Wachs — tức là tồn tại một cây khác có cùng khoảng cách và cây này mang lại lời giải tối ưu cho bài toán — là rất quan trọng. Tuy nhiên, vì có nhiều cách chứng minh và chúng đều quá phức tạp nên xin được lược bỏ tại đây. Với tiền đề giai đoạn thứ ba là đúng đắn, giai đoạn thứ hai và thứ ba có thể dễ dàng được cài đặt trong thời gian tuyến tính. Do đó, trên dãy đầu vào có độ dài $n$, tổng độ phức tạp thời gian của thuật toán Garsia–Wachs là $O(n\log n)$.

## Ứng dụng

Gói [garsia-wachs package](https://hackage.haskell.org/package/garsia-wachs) của ngôn ngữ lập trình hàm Haskell đã cài đặt thuật toán Garsia–Wachs theo phong cách lập trình hàm. Nó chủ yếu được dùng để xây dựng bảng tìm kiếm tối ưu, hoặc cân bằng cấu trúc dữ liệu [rope](https://hackage.haskell.org/package/rope) với độ phức tạp tối ưu.

???+ note "Chú thích"
    **rope** là một công cụ trong ngôn ngữ Haskell dùng để thao tác với [Finger Tree](../ds/finger-tree.md) cho chuỗi byte (bytestring) có kèm chú thích tùy chọn.

## Bài tập ví dụ

???+ note "[POJ 1738 An old Stone Game](http://poj.org/problem?id=1738)"
    Có một trò chơi xếp đá cổ xưa. Khi bắt đầu trò chơi, người chơi xếp $n$ ($1 \leq n \leq 50000$) đống đá thành một hàng. Mục tiêu là gộp tất cả các đống đá thành một đống duy nhất, với quy tắc như sau: ở mỗi bước của trò chơi, người chơi có thể gộp hai đống đá liền kề nhau thành một đống mới. Điểm số nhận được là tổng số đá của đống mới. Hãy tính giá trị nhỏ nhất của tổng điểm.

??? note "Hướng dẫn giải"
    Bài toán gộp đá rất kinh điển, thông thường ta có thể giải bằng Quy hoạch động (DP) khoảng, nhưng khi kích thước dữ liệu lớn, chẳng hạn như $n$ ($1 \leq n \leq 50000$) trong bài này, sử dụng thuật toán Garsia–Wachs sẽ hiệu quả hơn: bước thứ nhất, khởi tạo một mảng $\mathit{num}[n]$ kích thước $n$, trong đó $\mathit{num}[0] = \mathit{num}[n+1] = \infty$. Bước thứ hai, mỗi lần tìm chỉ số $i$ nhỏ nhất sao cho $\mathit{num}[i-1] \leq \mathit{num}[i+1]$, và gộp $\mathit{num}[i-1], \mathit{num}[i]$ thành $\mathit{temp}$; tìm chỉ số $j$ lớn nhất đứng trước đó sao cho $\mathit{num}[j] > \mathit{temp}$, rồi chuyển $\mathit{temp}$ ra ngay sau $j$. Lặp lại bước này cho đến khi số đống còn lại là $1$.
    Về yêu cầu mỗi lần chỉ được gộp hai đống đá liền kề, vì $\mathit{num}[j]\geq \mathit{num}[i-1] + \mathit{num}[i]$, ta có thể coi từ $\mathit{num}[j+1]$ đến $\mathit{num}[i-2]$ như một khối tổng thể $\mathit{num}[mid]$, do đó chắc chắn sẽ gộp $\mathit{sum}$ trước. Vì vậy không hề vi phạm yêu cầu của đề bài.

???+ note "[ATCODER N-Slimes](https://atcoder.jp/contests/dp/tasks/dp_n)"
    Có $N$ con slime xếp thành một hàng. Ban đầu con slime thứ $i$ từ trái sang có kích thước là $a_{i}$. Taro muốn kết hợp tất cả các con slime thành một con slime lớn hơn. Cậu sẽ lặp đi lặp lại thao tác sau cho đến khi chỉ còn một con slime:
    Chọn hai con slime liền kề nhau và kết hợp chúng thành một con slime mới. Kích thước của con slime mới là $x+y$, trong đó $x$ và $y$ là kích thước của hai con slime trước khi kết hợp. Bước này tiêu tốn chi phí là $x+y$. Khi kết hợp slime, quan hệ vị trí của các con slime không thay đổi. Hãy tìm tổng chi phí nhỏ nhất có thể.

## Tài liệu tham khảo và đọc thêm

1.  [Garsia–Wachs algorithm - Wikipedia](https://en.wikipedia.org/wiki/Garsia%E2%80%93Wachs_algorithm)
2.  [Data.Algorithm.GarsiaWachs - Hackage Haskell](https://hackage.haskell.org/package/garsia-wachs-1.2/docs/Data-Algorithm-GarsiaWachs.html)
3.  [garsia-wachs: A Functional Implementation of the Garsia-Wachs Algorithm](https://hackage.haskell.org/package/garsia-wachs)
4.  [Sentinel value - Wikipedia](https://en.wikipedia.org/wiki/Sentinel_value)
5.  [A new proof of the Garsia-Wachs algorithm](https://www.sciencedirect.com/science/article/abs/pii/0196677488900090)
