author: wjy-yy, Ir1d, Xeonacid

## Định nghĩa

### Nửa mặt phẳng

Một đường thẳng và một phía của đường thẳng đó. Nửa mặt phẳng là một tập hợp điểm, tức là tập hợp điểm được tạo thành bởi một đường thẳng và một phía của nó. Khi bao gồm cả đường thẳng, nó được gọi là nửa mặt phẳng đóng; khi không bao gồm đường thẳng, nó được gọi là nửa mặt phẳng mở.

Phương trình giải tích tổng quát là $Ax+By+C\ge 0$.

Trong hình học tính toán, nửa mặt phẳng được biểu diễn bằng vector; trong toàn bộ bài toán, ta thống nhất lấy phía bên trái hoặc phía bên phải của vector làm nửa mặt phẳng.

![Nửa mặt phẳng](./images/hpi1.svg)

### Giao nửa mặt phẳng

Giao nửa mặt phẳng là phần giao của nhiều nửa mặt phẳng. Vì nửa mặt phẳng là một tập hợp điểm, nên giao của các tập hợp điểm vẫn là một tập hợp điểm, tạo thành một miền trên hệ trục tọa độ Descartes.

Điều này rất giống bài toán quy hoạch tuyến tính thông thường, và giao nửa mặt phẳng thu được chính là miền nghiệm khả thi trong quy hoạch tuyến tính. Thông thường giao nửa mặt phẳng là hữu hạn, và thường hay hỏi các bài toán như tính diện tích.

Nó có thể được hiểu là phần giao phía bên phải của mỗi vector trong tập vector, hoặc là nghiệm của hệ bất phương trình dưới đây.

$$
\begin{cases}
A_1x+B_1y+C_1\ge 0\\
A_2x+B_2y+C_2\ge 0\\
\cdots
\end{cases}
$$

### Nhân của đa giác

Nếu đoạn thẳng nối một điểm trong tập hợp điểm với một điểm bất kỳ trên đa giác không có giao điểm nào khác với đa giác, thì tập hợp điểm đó được gọi là nhân (kernel) của đa giác.

Xem mỗi cạnh của đa giác như các vector nối đuôi nhau, khi đó giao nửa mặt phẳng của các vector này theo hướng vào phía trong đa giác chính là nhân của đa giác.

## Thuật toán - Thuật toán S&I

### Sắp xếp theo góc cực

Ngôn ngữ C có hàm thư viện `atan2(double y,double x)`, trả về $\theta\in (-\pi,\pi]$, $\theta =\arctan \frac{y}{x}$.

Truyền trực tiếp vector làm đối số để gọi hàm này, lấy giá trị trả về làm khóa sắp xếp, ta thu được tập cạnh (vector) mới.

Khi sắp xếp, nếu gặp các vector cộng tuyến (và cùng hướng), ta chọn vector nằm gần miền nghiệm khả thi hơn. Chẳng hạn hai vector có cùng góc cực, và ta cần nửa mặt phẳng bên trái của vector, thì ta chỉ cần giữ lại vector ở phía bên trái. Cách kiểm tra là lấy điểm đầu hoặc điểm cuối của một vector so sánh với vector còn lại, xem nó nằm bên trái hay bên phải.

### Duy trì hàng đợi đơn điệu

Vì giao nửa mặt phẳng là một đa giác lồi, ta cần duy trì một bao lồi. Do các cạnh thêm vào sau chỉ có thể ảnh hưởng đến các cạnh được thêm vào đầu tiên hoặc cuối cùng (lúc này bao lồi liên thông), nên chỉ cần xóa phần tử ở đầu hàng đợi và cuối hàng đợi, vì vậy ta cần dùng hàng đợi đơn điệu.

Ta duyệt qua các vector đã sắp xếp, đồng thời duy trì một mảng giao điểm khác. Khi số phần tử trong hàng đợi đơn điệu đạt 2, giữa chúng sẽ phát sinh giao điểm.

Đối với vector hiện tại, nếu giao điểm trước đó nằm ở **phía khác** của nửa mặt phẳng do vector này biểu diễn, thì cạnh trước đó không còn ý nghĩa nữa.

![Hàng đợi đơn điệu](./images/hpi2.svg)

Như hình trên, giả sử lấy nửa mặt phẳng bên trái của vector. Sau khi sắp xếp theo góc cực, thứ tự duyệt sẽ là $\vec a\to\vec b\to\vec c$. Khi $\vec a$ và $\vec b$ vào hàng đợi, trong mảng giao điểm sẽ sinh ra một điểm $D$ (mảng giao điểm lưu giao điểm của vector có cùng chỉ số trong hàng đợi với vector đứng trước nó).

Tiếp theo khi duyệt đến $\vec c$, ta thấy $D$ nằm bên phải $\vec c$. Mà vì **góc cực của vector sinh ra** $D$ **chắc chắn nhỏ hơn** $\vec c$, nên vector sinh ra $D$ (tức $\vec b$) sẽ không còn ảnh hưởng đến giao nửa mặt phẳng nữa.

Còn một khả năng khác: khi gần kết thúc, vector mới thêm vào sẽ gây ảnh hưởng từ đầu hàng đợi.

![Ảnh hưởng đầu hàng đợi](./images/hpi7.svg)

Vẫn giả sử lấy nửa mặt phẳng bên trái của vector. Sau khi thêm vector $\vec f$, giao điểm đầu tiên $G$ nằm bên phải $\vec f$; đảo ngược tiêu chuẩn phán đoán ở trên, ta biết lúc này cần xóa vector $\vec a$, tức là vector ở **đầu hàng đợi**.

Cuối cùng dùng vector ở đầu hàng đợi để loại bỏ các vector thừa ở cuối hàng đợi. Vì vector ở đầu hàng đợi bị ràng buộc bởi các vector phía sau, còn vector ở cuối hàng đợi thì không. Lúc này chúng đã khép thành một vòng, do đó vector ở đầu hàng đợi có thể ràng buộc vector ở cuối hàng đợi.

### Thu được giao nửa mặt phẳng

Nếu giao nửa mặt phẳng là một đa giác lồi $n$ cạnh, cuối cùng trong mảng giao điểm ta sẽ thu được $n$ điểm. Ta nối chúng lại theo thứ tự đầu nối đuôi, sẽ được một đa giác $n$ cạnh có hướng thống nhất (thuận hoặc ngược chiều kim đồng hồ).

Lúc này có thể dùng phép chia tam giác để tính diện tích. (Tính diện tích là dạng bài cơ bản nhất)

Đôi khi sẽ xuất hiện trường hợp giao nửa mặt phẳng không tồn tại hoặc có diện tích bằng 0, cần chú ý xét các trường hợp biên.

### Lưu ý

Khi xuất hiện một vector có thể đẩy toàn bộ các điểm trong hàng đợi ra ngoài (tức tất cả các điểm trong hàng đợi đều nằm bên phải vector đó), thì ta **bắt buộc** phải xử lý cuối hàng đợi trước, rồi mới xử lý đầu hàng đợi. Do đó trong vòng lặp, ta duyệt phần `--r;` trước, rồi mới duyệt phần `++l;`, như vậy mới không bị sai. Nguyên nhân như sau.

![](./images/hpi4.svg)

Thông thường, khi ta thêm một cạnh (vector $\vec w$) vào sau hàng đợi (thứ tự trong hàng đợi là $\left\{\vec{u},\vec{v}\right\}$), sẽ sinh ra giao điểm $N$, thu hẹp phạm vi phía sau $\vec{v}$.

![](./images/hpi5.svg)

Tuy nhiên không phải thao tác nào cũng bình thường như vậy, nên có thể xảy ra trường hợp điểm $M$ bị «đẩy ra ngoài».

![](./images/hpi6.svg)

Nếu lúc này xuất hiện vector $\vec a$ sao cho $M$ nằm bên phải $\vec a$, thì $M$ phải bị loại khỏi hàng đợi. Lúc này nếu duyệt từ đầu hàng đợi `++l`, rõ ràng là đang mở rộng phạm vi. Thực tế điểm $M$ được tạo thành bởi cả $\vec u$ và $\vec v$, nên cần xét xem cái ảnh hưởng đến tiến trình hiện tại là $\vec u$ hay $\vec v$. Sau khi sắp xếp theo góc cực, các vector được xếp ngược chiều kim đồng hồ, nên ảnh hưởng của $\vec v$ lớn hơn.

Như hình trên, nếu xác định $M$ nằm bên phải $\vec a$, thì lúc này ảnh hưởng của $\vec v$ chắc chắn không đóng góp gì cho đáp án giao nửa mặt phẳng.

Nguyên nhân loại bỏ đầu hàng đợi là **ràng buộc của vector hiện tại mạnh hơn vector đầu hàng đợi**, điều kiện tiên quyết của điều này là trong hàng đợi phải có nhiều hơn hai đoạn thẳng (vector), nếu không sẽ xảy ra tình huống như trên.

Vì vậy nhất định phải loại bỏ cuối hàng đợi trước rồi mới loại bỏ đầu hàng đợi.

???+ note "Mã nguồn - Phần so sánh"
    ```cpp
    friend bool operator<(seg x, seg y) {
      db t1 = atan2((x.b - x.a).y, (x.b - x.a).x);
      db t2 = atan2((y.b - y.a).y, (y.b - y.a).x);  // Tính góc cực
      if (fabs(t1 - t2) > eps)  // Nếu góc cực không bằng nhau
        return t1 < t2;
      return (y.a - x.a) * (y.b - x.a) >
             eps;  // Kiểm tra vector x nằm phía nào của y, đưa vector nằm bên trái
                   // nhất lên trước
    }
    ```

???+ note "Mã nguồn - Phần tăng dần"
    ```cpp
    // pnt its(seg a,seg b) biểu diễn việc tìm giao điểm của hai đoạn thẳng a, b
    // s[] là các vector sau khi sắp xếp theo góc cực
    // q[] là hàng đợi vector
    // t[i] là giao điểm của q[i-1] và q[i]
    // 【Phong cách code】Phạm vi của hàng đợi là (l,r]
    // Đang tìm nửa mặt phẳng bên trái của vector
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
      if (s[i] != s[i - 1]) {
        // Chú ý phải kiểm tra cuối hàng đợi trước
        while (r - l > 1 && (s[i].b - t[r]) * (s[i].a - t[r]) >
                                eps)  // Nếu giao điểm trước nằm bên phải vector thì
                                      // đẩy cuối hàng đợi ra
          --r;
        while (r - l > 1 && (s[i].b - t[l + 2]) * (s[i].a - t[l + 2]) >
                                eps)  // Nếu giao điểm đầu tiên nằm bên phải vector
                                      // thì đẩy đầu hàng đợi ra
          ++l;
        q[++r] = s[i];
        if (r - l > 1) t[r] = its(q[r], q[r - 1]);  // Tìm giao điểm mới
      }
    while (r - l > 1 && (q[l + 1].b - t[r]) * (q[l + 1].a - t[r]) >
                            eps)  // Chú ý xóa các phần tử thừa
      --r;
    t[r + 1] = its(q[l + 1], q[r]);  // Tìm lại giao điểm mới
    ++r;
    // Ở đây không thể viết ++r bên trong t[], cần chú ý một chút……
    ```

## Bài tập

[POJ 2451 Uyuw's Concert](http://poj.org/problem?id=2451) Chú ý trường hợp biên

[POJ 1279 Art Gallery](http://poj.org/problem?id=1279) Tìm nhân của đa giác

[「CQOI2006」Đa giác lồi](https://www.luogu.com.cn/problem/P4196)
