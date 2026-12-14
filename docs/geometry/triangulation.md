author: xehoth

Trong hình học, phép chia tam giác (triangulation) là việc phân chia một đối tượng phẳng thành các tam giác, và mở rộng ra là phân chia một đối tượng hình học nhiều chiều thành các đơn hình (simplex).
Với một tập điểm cho trước, có nhiều cách chia tam giác khác nhau, chẳng hạn:

![Ba phép chia tam giác](./images/triangulation-0.svg)

Bài viết này giới thiệu phép chia tam giác Delaunay 2 chiều (viết tắt là DT) cùng thuật toán chia để trị để xây dựng nó.

## Phép chia tam giác Delaunay

### Định nghĩa

Trong toán học và hình học tính toán, đối với tập hợp các điểm rời rạc $P$ trên mặt phẳng cho trước, phép chia tam giác Delaunay DT($P$) của nó thỏa mãn:

1.  Tính chất đường tròn rỗng: DT($P$) là **duy nhất** (không có 4 điểm bất kỳ nào cùng nằm trên một đường tròn), trong DT($P$), bên trong phạm vi đường tròn ngoại tiếp của **bất kỳ** tam giác nào đều không tồn tại điểm nào khác.
2.  Tối đa hóa góc nhỏ nhất: Trong số các phép chia tam giác có thể tạo thành từ tập điểm $P$, góc nhỏ nhất của các tam giác do DT($P$) tạo thành là lớn nhất. Theo nghĩa này, DT($P$) là phép chia tam giác **gần với dạng chuẩn tắc nhất**. Cụ thể là đối với đường chéo của một tứ giác lồi tạo bởi hai tam giác kề nhau, sau khi hoán đổi đường chéo đó, góc nhỏ nhất của hai tam giác không còn tăng lên nữa.

![Một phép chia tam giác Delaunay hiển thị các đường tròn ngoại tiếp](./images/triangulation-1.svg)

### Tính chất

1.  Gần nhất: Tạo thành tam giác từ ba điểm gần nhau nhất, và các đoạn thẳng (cạnh của tam giác) đều không cắt nhau.
2.  Tính duy nhất: Bất kể bắt đầu xây dựng từ vùng nào, kết quả cuối cùng thu được đều nhất quán (không có 4 điểm bất kỳ nào trong tập điểm cùng nằm trên một đường tròn).
3.  Tính tối ưu: Nếu đường chéo của tứ giác lồi tạo bởi hai tam giác kề nhau bất kỳ có thể hoán đổi cho nhau, thì góc nhỏ nhất trong sáu góc trong của hai tam giác sẽ không tăng thêm.
4.  Chuẩn tắc nhất: Nếu sắp xếp góc nhỏ nhất của từng tam giác trong phép chia tam giác theo thứ tự tăng dần, thì dãy thu được từ phép chia tam giác Delaunay có giá trị lớn nhất.
5.  Tính cục bộ: Việc thêm, xóa hoặc di chuyển một đỉnh nào đó chỉ ảnh hưởng đến các tam giác lân cận.
6.  Có lớp vỏ là đa giác lồi: Đường biên ngoài cùng của phép chia tam giác tạo thành một lớp vỏ hình đa giác lồi.

## Thuật toán chia để trị xây dựng DT

Có nhiều thuật toán để xây dựng DT, dưới đây giới thiệu thuật toán chia để trị có độ phức tạp thời gian $O(n \log n)$.

Bước đầu tiên của thuật toán chia để trị xây dựng DT là sắp xếp tập điểm cho trước theo tọa độ $x$ **tăng dần**, nếu $x$ bằng nhau thì sắp xếp theo tọa độ $y$ tăng dần, đồng thời loại bỏ các điểm trùng nhau. Hình dưới đây là tập điểm kích thước $10$ đã được sắp xếp.

![Tập điểm kích thước 10 đã được sắp xếp](./images/triangulation-2.svg)

Nếu số điểm ít hơn $2$, không cần nối cạnh. Ngược lại, liên tục chia đôi tập điểm đã sắp xếp từ chính giữa thành hai phần, cho đến khi kích thước các tập điểm con bằng $2$ hoặc $3$. Trong đó hai điểm nối thành một cạnh, ba điểm không thẳng hàng nối thành một tam giác, còn ba điểm thẳng hàng chỉ nối hai cặp điểm kề nhau sau khi sắp xếp.

![Chia để trị thành các tập điểm gồm 2 hoặc 3 điểm](./images/triangulation-3.svg)

Sau đó, khi quay lui trong quá trình chia để trị, lần lượt gộp phép chia của tập điểm con bên trái và bên phải. Các cạnh sau khi gộp được chia thành LL-edge (cạnh bên trong tập điểm con bên trái), RR-edge (cạnh bên trong tập điểm con bên phải) và LR-edge (cạnh nối tập điểm con bên trái và bên phải), được biểu diễn lần lượt bằng màu xám, đỏ và xanh dương trong hình dưới đây. Để duy trì tính chất DT, khi gộp **có thể** cần xóa một phần LL-edge và RR-edge, nhưng **sẽ không** thêm mới hai loại cạnh này.

![Ba loại cạnh sau khi gộp](./images/triangulation-4.svg)

Bước đầu tiên để gộp hai phép chia trái và phải là tìm tiếp tuyến chung dưới của hai bao lồi, và chèn base LR-edge tương ứng. Khi chia để trị, ta trả về các cạnh biên của bao lồi trái và phải, bắt đầu từ điểm ngoài cùng bên phải của bao lồi trái và điểm ngoài cùng bên trái của bao lồi phải, di chuyển dọc theo biên của bao lồi cho đến khi không có điểm nào nằm ở phía bên phải của đường thẳng có hướng đi từ đầu mút trái sang đầu mút phải.

![Gộp phép chia trái và phải](./images/triangulation-5.svg)

Tiếp theo, chúng ta cần xác định LR-edge tiếp theo nằm **ngay phía trên** base LR-edge. Ví dụ với tập điểm bên phải, đầu mút có thể có của LR-edge tiếp theo (đầu mút phải) là đầu mút còn lại của các RR-edge nối với đầu mút phải của base LR-edge (các điểm số $6, 7, 9$), còn đầu mút trái chính là điểm số $2$.

![LR-edge tiếp theo](./images/triangulation-6.svg)

Lấy đầu mút phải làm ví dụ, bắt đầu từ tia hướng tới đầu mút trái của base LR-edge, kiểm tra các RR-edge nối với đầu mút phải theo thứ tự xoay thuận chiều kim đồng hồ:

1.  Chỉ những đầu mút nằm hoàn toàn phía trên base LR-edge mới là điểm ứng cử viên hợp lệ, tức là điểm đó nằm ở phía bên trái của đường thẳng có hướng đi từ đầu mút trái sang đầu mút phải của base. Góc quay thuận chiều kim đồng hồ tương ứng phải nằm trong khoảng $(0^\circ,180^\circ)$.
2.  Giả sử điểm ứng cử viên hiện tại là $c$, điểm kề tiếp theo dọc theo cùng chiều đó là $d$. Nếu $d$ nằm hoàn toàn bên trong đường tròn ngoại tiếp của hai đầu mút base LR-edge và điểm $c$, thì xóa RR-edge dẫn tới $c$, và tiếp tục kiểm tra cạnh dẫn tới $d$.
3.  Ngược lại, giữ lại điểm ứng cử viên hiện tại và dừng việc kiểm tra ở phía này. Vì phía này đã là phép chia tam giác Delaunay nên chỉ cần so sánh các cạnh ứng cử viên kề nhau theo thứ tự xoay là đủ.

![Kiểm tra điểm ứng cử viên hợp lệ](./images/triangulation-7.svg)

Như hình trên, lần lượt kiểm tra các điểm số $6, 7, 9$. Đường tròn màu xanh lục ứng với điểm số $6$ chứa điểm kề tiếp theo là $7$, do đó xóa RR-edge dẫn tới $6$; đường tròn màu tím ứng với điểm số $7$ không chứa điểm kề tiếp theo là $9$, vì vậy giữ lại $7$ làm điểm ứng cử viên bên phải. Sau đó còn phải so sánh nó với điểm ứng cử viên bên trái mới có thể xác định được LR-edge tiếp theo.

Đối với tập điểm bên trái, bắt đầu từ tia hướng tới đầu mút phải của base LR-edge, thực hiện xử lý đối xứng theo thứ tự xoay ngược chiều kim đồng hồ.

![Kiểm tra điểm ứng cử viên hợp lệ bên trái](./images/triangulation-8.svg)

Khi cả hai phía trái và phải đều không còn điểm ứng cử viên hợp lệ, base LR-edge hiện tại chính là tiếp tuyến chung trên, quá trình gộp hoàn tất. Nếu chỉ có một phía có điểm ứng cử viên hợp lệ, ta nối nó với đầu mút còn lại của base LR-edge để thu được LR-edge mới.

Khi cả hai phía trái và phải đều có điểm ứng cử viên hợp lệ, nếu điểm ứng cử viên bên phải nằm hoàn toàn bên trong đường tròn ngoại tiếp xác định bởi điểm ứng cử viên bên trái và hai đầu mút của base, thì chọn điểm ứng cử viên bên phải; ngược lại chọn điểm ứng cử viên bên trái. Nối điểm ứng cử viên được chọn với đầu mút phía đối diện của base để thu được LR-edge mới. Khi bốn điểm cùng nằm trên một đường tròn thì chọn điểm nào cũng được.

![LR-edge tiếp theo](./images/triangulation-9.svg)

Sau khi LR-edge này được thêm vào, lấy nó làm base LR-edge rồi lặp lại các bước trên để tiếp tục thêm cạnh tiếp theo, cho đến khi việc gộp hoàn tất.

![Gộp](./images/triangulation-10.svg)

### Cài đặt

Nếu chỉ dùng danh sách kề không có thứ tự để lưu cạnh, và mỗi lần thêm LR-edge lại duyệt qua tất cả các cạnh kề của hai đầu mút, thì độ phức tạp thời gian sẽ là $O(n^2)$, vì một đầu mút có thể liên tiếp tạo thành nhiều LR-edge, khiến danh sách kề bị quét lặp đi lặp lại.

Phần cài đặt tham khảo sử dụng cấu trúc Quad-edge[^quad-edge] để duy trì thứ tự xoay của các cạnh. Mỗi cạnh vô hướng được lưu bằng bốn cạnh có hướng, trong đó hai cạnh biểu diễn hai chiều của đồ thị gốc, hai cạnh còn lại biểu diễn hai chiều của đồ thị đối ngẫu. Các bản ghi của cùng một nhóm được lưu liên tiếp nhau, vì vậy chỉ cần duy trì điểm gốc của mỗi cạnh có hướng và cạnh ngược chiều kim đồng hồ tiếp theo có cùng điểm gốc, là có thể thực hiện các thao tác sau trong thời gian $O(1)$:

| Thao tác        | Ý nghĩa                                                             |
| --------------- | ------------------------------------------------------------------- |
| `rev(e)`        | Cạnh ngược chiều                                                    |
| `onext(e)`      | Cạnh ngược chiều kim đồng hồ tiếp theo có cùng điểm gốc             |
| `oprev(e)`      | Cạnh ngược chiều kim đồng hồ liền trước có cùng điểm gốc            |
| `lnext(e)`      | Tiến thêm một cạnh dọc theo biên của mặt bên trái                   |
| `onext(rev(e))` | Lùi lại một cạnh dọc theo biên của mặt bên phải                     |

`splice(a, b)` đồng thời chỉnh sửa quan hệ xoay của cả đồ thị gốc và đồ thị đối ngẫu, dùng để ghép nối hoặc tách rời chu trình chứa hai cạnh. `connect(a, b)` nối điểm cuối của `a` và điểm đầu của `b` trong cùng một mặt. Khi xóa cạnh, tách hai chiều của nó khỏi các chu trình tương ứng. Các thao tác topo này chỉ cần sửa đổi một số lượng hằng số bản ghi; phần cài đặt tham khảo dùng mảng động để cấp phát và thu hồi cạnh, với thời gian khấu hao là $O(1)$.

Trong mã nguồn, chiều của `base` đi từ tập điểm bên phải sang tập điểm bên trái, do đó các điểm nằm «phía trên» base LR-edge trong hình minh họa nằm ở phía bên phải của cạnh có hướng `base`. Cạnh ứng cử viên bên trái là `onext(rev(base))`, cạnh ứng cử viên bên phải là `oprev(base)`, sau khi xóa cạnh ứng cử viên, chỉ cần tiếp tục tiến theo thứ tự xoay ở phía tương ứng.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/geometry/code/triangulation/triangulation_1.cpp:delaunay"
    ```

### Độ phức tạp

Giả sử một lần gộp liên quan đến $k$ điểm. Khi tìm tiếp tuyến chung dưới, mỗi bước di chuyển đều tiến dọc theo biên bao lồi của một phía, tổng cộng $O(k)$ lần. Khi chọn điểm ứng cử viên, mỗi lần tiếp tục kiểm tra lùi về sau đều đi kèm với việc xóa một LL-edge hoặc RR-edge, mà hai phép chia con chỉ có tổng cộng $O(k)$ cạnh. Vòng lặp chính của mỗi lần gộp ngoài các thao tác xóa này chỉ thực hiện hằng số phép kiểm tra và thêm một LR-edge; các LR-edge mới được thêm sẽ không bị xóa trong lần gộp này, số lượng cũng là $O(k)$. Do đó tổng thời gian của một lần gộp là $O(k)$.

Bước sắp xếp ban đầu tốn $O(n \log n)$, đệ quy thỏa mãn $T(n)=T(\lfloor n/2 \rfloor)+T(\lceil n/2 \rceil)+O(n)$, nên tổng độ phức tạp thời gian là $O(n \log n)$. Tại mọi thời điểm, số cạnh được giữ lại là $O(n)$, mã nguồn còn tái sử dụng vị trí lưu trữ của các cạnh bị xóa để tránh lưu toàn bộ lịch sử cạnh, do đó độ phức tạp không gian là $O(n)$.

## Biểu đồ Voronoi

Cho $n\ge 1$ điểm hạt giống đôi một không trùng nhau trên mặt phẳng, vùng Voronoi tương ứng với mỗi điểm hạt giống bao gồm tất cả các điểm có khoảng cách tới điểm đó không lớn hơn khoảng cách tới bất kỳ điểm hạt giống nào khác. Các vùng này là các miền lồi có thể không bị chặn, phần bên trong của chúng đôi một rời nhau và cùng phủ kín toàn bộ mặt phẳng; ranh giới chung của hai vùng kề nhau nằm trên đường trung trực của đoạn nối hai điểm hạt giống tương ứng.

Đối với tập điểm không hoàn toàn thẳng hàng và không có 4 điểm bất kỳ nào cùng nằm trên một đường tròn, biểu đồ Voronoi và phép chia tam giác Delaunay là đối ngẫu của nhau: mỗi mặt tam giác tương ứng với tâm đường tròn ngoại tiếp của nó, mỗi cạnh bên trong tương ứng với đoạn thẳng nối tâm đường tròn ngoại tiếp của hai tam giác ở hai bên, mỗi cạnh trên bao lồi tương ứng với tia xuất phát từ tâm đường tròn ngoại tiếp của tam giác chứa cạnh đó, vuông góc với cạnh và hướng ra phía ngoài bao lồi. Nếu tồn tại 4 điểm đồng viên, sau khi dựng cần gộp các tâm ngoại tiếp trùng nhau và loại bỏ các cạnh đối ngẫu có độ dài bằng không. Khi tất cả các điểm thẳng hàng, các cạnh Voronoi là các đường thẳng trung trực của các đoạn nối hai điểm kề nhau sau khi sắp xếp; khi chỉ có một điểm, vùng của nó là toàn bộ mặt phẳng.

![Quan hệ đối ngẫu giữa biểu đồ Voronoi và phép chia tam giác Delaunay](./images/triangulation-11.svg)

Trong hình trên, các điểm đặc $P_i$ là điểm hạt giống, các điểm rỗng $O_i$ là tâm đường tròn ngoại tiếp tam giác; nét liền màu xanh dương tạo thành biểu đồ Voronoi, nét đứt màu cam tạo thành phép chia tam giác Delaunay. Màu nền phân biệt từng vùng Voronoi, mũi tên biểu thị các cạnh không bị chặn; hình vẽ chỉ hiển thị phần nằm trong khung nhìn hữu hạn.

Sau khi dựng DT, tận dụng thứ tự xoay của các cạnh có sẵn để duyệt qua các mặt và cạnh, ta có thể hoàn thành phép chuyển đổi trên trong thời gian $O(n)$, do đó tổng độ phức tạp thời gian để dựng biểu đồ Voronoi là $O(n \log n)$.

## Bài tập

[Luogu P6362 平面欧几里得最小生成树](https://www.luogu.com.cn/problem/P6362) Ứng dụng kinh điển của phép chia tam giác

[SGU 383 Caravans](https://codeforces.com/problemsets/acmsguru/problem/99999/383) Phép chia tam giác + Nâng nhị phân (Binary Lifting)

[ContestHunter. 无尽的毁灭](http://noi-test.zzstep.com/contest/Beta%20Round%20%EF%BC%832%20%28%E6%96%B0%E7%96%86%E7%9C%81%E9%98%9F%E4%BA%92%E6%B5%8BWeek1-Day2%29/%E6%97%A0%E5%B0%BD%E7%9A%84%E6%AF%81%E7%81%AD) Chia tam giác tìm đồ thị đối ngẫu để dựng biểu đồ Voronoi

[Codeforces Gym 103485M. Constellation collection](https://codeforces.com/gym/103485/problem/M) Dựng đồ thị sau khi chia tam giác để thực hiện Floodfill

## Tài liệu tham khảo và đọc thêm

1.  [Wikipedia - Triangulation (geometry)](https://en.wikipedia.org/wiki/Triangulation_%28geometry%29)
2.  [Wikipedia - Delaunay triangulation](https://en.wikipedia.org/wiki/Delaunay_triangulation)
3.  [Samuel Peterson - Computing Constrained Delaunay Triangulations in 2-D (1997-98)](http://www.geom.uiuc.edu/~samuelp/del_project.html)

[^quad-edge]: Leonidas Guibas, Jorge Stolfi.[Primitives for the Manipulation of General Subdivisions and the Computation of Voronoi Diagrams](https://people.eecs.berkeley.edu/~jrs/meshpapers/GuibasStolfi.pdf). ACM Transactions on Graphics, 4(2), 1985, 74–123.
