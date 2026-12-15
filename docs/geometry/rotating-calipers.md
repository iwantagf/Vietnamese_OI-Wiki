Trang này chủ yếu giới thiệu về Kẹp xoay (Rotating Calipers).

## Giới thiệu

Thuật toán Kẹp xoay (Rotating Calipers, còn gọi là «Thước kẹp xoay»), dựa trên nền tảng của thuật toán tìm bao lồi, bằng cách duyệt qua từng cạnh trên bao lồi đồng thời duy trì các điểm cần thiết khác, có thể giải quyết trong thời gian tuyến tính các bài toán liên quan đến tính chất của bao lồi như tìm đường kính bao lồi, hình chữ nhật nhỏ nhất bao phủ tập điểm, v.v.

???+ note "Tên tiếng Trung của thuật toán"
    Tên tiếng Trung phổ biến của thuật toán này là「旋转卡壳」(Xoay kẹp vỏ / Kẹp xoay). Có thể hiểu là: ứng với cạnh đang duyệt, từ mỗi điểm được duy trì ta có thể vẽ một đường thẳng song song hoặc vuông góc với cạnh đó; để đảm bảo tính tối ưu cho cạnh đang xét, nhiệm vụ của chúng ta là làm sao để các đường thẳng này kẹp chặt lấy bao lồi vừa khít. Vì các cạnh thường được duyệt theo thứ tự xoay về một hướng nhất định, nên toàn bộ quá trình chính là vừa「xoay」cạnh, vừa「kẹp」bao lồi.
    
    Nghĩa dịch sát từ tên tiếng Anh「rotating calipers」là「thước kẹp xoay」, trong đó「calipers」có nghĩa là「thước kẹp」. Bài báo đầu tiên đề xuất thuật ngữ này[^ref1] vốn mang ý nghĩa: dùng một chiếc「thước kẹp」có thể điều chỉnh linh hoạt để kẹp lấy bao lồi, sau đó「xoay」chiếc「thước kẹp」đó xung quanh bao lồi.

## Tìm đường kính bao lồi

???+ note "Bài tập ví dụ 1: [Luogu P1452 Beauty Contest G](https://www.luogu.com.cn/problem/P1452)"
    Cho $n$ điểm trên mặt phẳng, hãy tìm khoảng cách lớn nhất giữa tất cả các cặp điểm. ($2\leq n \leq 50000,|x|,|y| \leq 10^4$)

### Quy trình

Trước tiên, sử dụng một thuật toán tìm bao lồi bất kỳ để tìm bao lồi của tất cả các điểm đã cho; cặp điểm có khoảng cách xa nhất chắc chắn nằm trên bao lồi. Dựa vào hình dạng của bao lồi, khi duyệt ngược chiều kim đồng hồ các cạnh trên bao lồi và tìm điểm xa nhất ứng với mỗi cạnh, theo sự xoay chuyển của cạnh thì điểm xa nhất tương ứng cũng di chuyển ngược chiều kim đồng hồ và không bao giờ quay ngược lại. Do đó, khi duyệt các cạnh trên bao lồi theo chiều ngược kim đồng hồ, ta có thể duy trì điểm xa nhất hiện tại, liên tục tính toán và cập nhật đáp án.

Mảng thu được sau khi tìm bao lồi tự nhiên đã được sắp xếp theo thứ tự xoay ngược chiều kim đồng hồ, tuy nhiên cần nhớ bổ sung thêm đỉnh số 1 ở góc dưới bên trái vào cuối mảng trước đó, như vậy khi duyệt lần lượt từng cạnh $(i,i+1)$ mới có thể xét hết toàn bộ các cạnh.

![](images/rotating-calipers-1.svg)

Trong quá trình duyệt, với mỗi cạnh, ta kiểm tra xem khoảng cách từ $j+1$ đến cạnh $(i,i+1)$ có lớn hơn từ $j$ hay không; nếu có thì tăng $j$ lên một, ngược lại chứng tỏ $j$ là điểm tối ưu của cạnh này. Khi so sánh khoảng cách từ điểm đến cạnh, có thể dùng tích có hướng để tính diện tích hai tam giác (như trong hình, diện tích hai tam giác màu vàng và xanh dương có chung đáy) rồi so sánh trực tiếp.

### Cài đặt

???+ note "Mã nguồn cốt lõi"
    === "C++"
        ```cpp
        int sta[N], top;  // Lưu chỉ số các đỉnh trên bao lồi vào ngăn xếp, đỉnh đầu
                          // tiên và đỉnh cuối cùng giống nhau
        
        ll pf(ll x) { return x * x; }
        
        ll dis(int p, int q) { return pf(a[p].x - a[q].x) + pf(a[p].y - a[q].y); }
        
        ll sqr(int p, int q, int y) { return abs((a[q] - a[p]) * (a[y] - a[q])); }
        
        ll mx;
        
        void get_longest() {  // Tìm đường kính bao lồi
          int j = 3;
          if (top < 4) {
            mx = dis(sta[1], sta[2]);
            return;
          }
          for (int i = 1; i < top; ++i) {
            while (sqr(sta[i], sta[i + 1], sta[j]) <=
                   sqr(sta[i], sta[i + 1], sta[j % top + 1]))
              j = j % top + 1;
            mx = max(mx, max(dis(sta[i + 1], sta[j]), dis(sta[i], sta[j])));
          }
        }
        ```
    
    === "Python"
        ```python
        sta = [0] * N
        top = 0  # Lưu chỉ số các đỉnh trên bao lồi vào ngăn xếp, đỉnh đầu tiên và đỉnh cuối cùng giống nhau
        
        
        def pf(x):
            return x * x
        
        
        def dis(p, q):
            return pf(a[p].x - a[q].x) + pf(a[p].y - a[q].y)
        
        
        def sqr(p, q, y):
            return abs((a[q] - a[p]) * (a[y] - a[q]))
        
        
        def get_longest():  # Tìm đường kính bao lồi
            j = 3
            if top < 4:
                mx = dis(sta[1], sta[2])
                return
            for i in range(1, top):
                while sqr(sta[i], sta[i + 1], sta[j]) <= sqr(
                    sta[i], sta[i + 1], sta[j % top + 1]
                ):
                    j = j % top + 1
                mx = max(mx, max(dis(sta[i + 1], sta[j]), dis(sta[i], sta[j])))
        ```

## Tìm hình chữ nhật nhỏ nhất bao phủ

[Luogu P3187 最小矩形覆盖 (Hình chữ nhật nhỏ nhất bao phủ)](https://www.luogu.com.cn/problem/P3187)

Cho tọa độ của một số điểm, hãy tìm hình chữ nhật có diện tích nhỏ nhất sao cho bao phủ được tất cả các điểm. ($3\leq n \leq 50000$)

### Quy trình

Với bài toán trước làm bước đệm, ý tưởng trực quan cho bài toán này vẫn là sử dụng phương pháp kẹp xoay, nhưng lần này đại lượng cần tìm là diện tích; nếu chỉ duy trì một điểm tối ưu như bài trước thì chỉ tìm được một cặp đường thẳng song song có khoảng cách nhỏ nhất, ta còn cần xác định hai biên trái và phải của hình chữ nhật. Vì vậy lần này chúng ta cần duy trì ba điểm: một điểm nằm đối diện với đường thẳng đang duyệt và hai điểm ở hai phía bên cạnh. Điểm tối ưu ở phía đối diện vẫn được so sánh bằng cách dùng tích có hướng để tính diện tích, lúc này so sánh diện tích chính là so sánh độ dài một cạnh của hình chữ nhật. Các điểm tối ưu ở hai bên cạnh thì được so sánh bằng tích vô hướng, vì so sánh tích vô hướng chính là so sánh độ dài hình chiếu, tổng độ dài hình chiếu bên trái và bên phải biểu thị độ dài cạnh còn lại của hình chữ nhật. Tính tối ưu của hai độ dài cạnh này độc lập với nhau, do đó khi tìm được vị trí của ba điểm tối ưu, ta có thể xác định được diện tích nhỏ nhất của hình chữ nhật bao phủ tất cả các điểm khi lấy đường thẳng chứa cạnh hiện tại làm một cạnh của hình chữ nhật.

![](images/rotating-calipers-2.svg)

Cuối cùng khi tính toán đáp án, nếu đề bài không yêu cầu tìm cả bốn đỉnh, có thể khéo léo dùng tích có hướng và tích vô hướng để tính trực tiếp diện tích hình chữ nhật. Gọi hai lần diện tích phần màu tím là $S$, diện tích cuối cùng chính là

$$
S\times (|\overrightarrow{AD}\cdot \overrightarrow{AB}|+|\overrightarrow{BC}\cdot \overrightarrow{BA}|-|\overrightarrow{AB}\cdot \overrightarrow{BA}|)/|\overrightarrow{AB}\cdot \overrightarrow{BA}|
$$

### Cài đặt

Lược bỏ phần tìm bao lồi cần thiết, dưới đây là mã nguồn cốt lõi của bài toán này:

???+ note "Mã nguồn cốt lõi"
    === "C++"
        ```cpp
        void get_biggest() {
          int j = 3, l = 2, r = 2;
          double t1, t2, t3, ans = 2e10;
          for (int i = 1; i < top; ++i) {
            while (sqr(sta[i], sta[i + 1], sta[j]) <=
                   sqr(sta[i], sta[i + 1], sta[j % top + 1]))
              j = j % top + 1;
            while (dot(sta[i + 1], sta[r % top + 1], sta[i]) >=
                   dot(sta[i + 1], sta[r], sta[i]))
              r = r % top + 1;
            if (i == 1) l = r;
            while (dot(sta[i + 1], sta[l % top + 1], sta[i]) <=
                   dot(sta[i + 1], sta[l], sta[i]))
              l = l % top + 1;
            t1 = sqr(sta[i], sta[i + 1], sta[j]);
            t2 = dot(sta[i + 1], sta[r], sta[i]) + dot(sta[i + 1], sta[l], sta[i]);
            t3 = dot(sta[i + 1], sta[i + 1], sta[i]);
            ans = min(ans, t1 * t2 / t3);
          }
        }
        ```
    
    === "Python"
        ```python
        def get_biggest():
            j = 3
            l = 2
            r = 2
            ans = 2e10
            for i in range(1, top):
                while sqr(sta[i], sta[i + 1], sta[j]) <= sqr(
                    sta[i], sta[i + 1], sta[j % top + 1]
                ):
                    j = j % top + 1
                while dot(sta[i + 1], sta[r % top + 1], sta[i]) >= dot(
                    sta[i + 1], sta[r], sta[i]
                ):
                    r = r % top + 1
                if i == 1:
                    l = r
                while dot(sta[i + 1], sta[l % top + 1], sta[i]) <= dot(
                    sta[i + 1], sta[l], sta[i]
                ):
                    l = l % top + 1
                t1 = sqr(sta[i], sta[i + 1], sta[j])
                t2 = dot(sta[i + 1], sta[r], sta[i]) + dot(sta[i + 1], sta[l], sta[i])
                t3 = dot(sta[i + 1], sta[i + 1], sta[i])
                ans = min(ans, t1 * t2 / t3)
        ```

## Luyện tập

-   [POJ 3608. Bridge Across Islands](http://poj.org/problem?id=3608)
-   [2011 ACM-ICPC World Finals, Problem K. Trash Removal](https://codeforces.com/gym/101175)
-   [ICPC WF Moscow Invitational Contest - Online Mirror, Problem F. Framing Pictures](https://codeforces.com/contest/1578/problem/F)

## Tài liệu tham khảo và chú thích

[^ref1]: Toussaint, Godfried T. (1983). "Solving geometric problems with the rotating calipers". Proc. MELECON '83, Athens. CiteSeerX 10.1.1.155.5671

-   <https://en.wikipedia.org/wiki/Rotating_calipers>

-   <http://www-cgrl.cs.mcgill.ca/~godfried/research/calipers.html>

-   Shamos, Michael (1978). "Computational Geometry" (PDF). Yale University. pp. 76–81.
