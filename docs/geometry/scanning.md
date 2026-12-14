## Giới thiệu

Đường quét (Sweep Line) thường được ứng dụng trên các hình học phẳng; đúng như tên gọi, nó giống như một đường thẳng quét qua quét lại trên toàn bộ mặt phẳng, và thường được dùng để giải quyết các bài toán về diện tích, chu vi hình học, cũng như đếm điểm 2D.

## Bài toán hợp diện tích hình chữ nhật 2D

Trên hệ tọa độ 2D, cho tọa độ góc dưới bên trái và góc trên bên phải của nhiều hình chữ nhật, hãy tính diện tích của hình tạo bởi hợp của tất cả các hình chữ nhật đó.

### Quá trình

Dựa vào hình vẽ, ta có thể thấy tổng diện tích hoàn toàn có thể tính trực tiếp bằng vét cạn, nhưng nếu dữ liệu lớn thì sao? Lúc này ta cần đến thuật toán **Đường quét (Sweep Line)**.

Giả sử ta có một đường thẳng, bắt đầu quét từ dưới lên trên:

![](./images/scanning.svg)

Như hình minh họa, ta chia toàn bộ hình thành các hình chữ nhật nhỏ với các màu khác nhau; chiều cao của mỗi hình chữ nhật nhỏ là khoảng cách mà đường thẳng đã quét qua, còn chiều rộng theo phương ngang của chúng thì luôn thay đổi.

Gắn nhãn 1 cho cạnh dưới và -1 cho cạnh trên của mỗi hình chữ nhật. Mỗi khi gặp một cạnh ngang, ta cộng thêm giá trị nhãn của cạnh đó vào trọng số của đoạn (hình chiếu của cạnh đó trên trục hoành).

???+ note "Ghi chú"
    Thao tác này tương tự như việc duyệt một dãy ngoặc: gặp ngoặc mở cộng 1, gặp ngoặc đóng trừ 1; "trọng số" tương ứng với độ sâu tại vị trí hiện tại, việc "trọng số" có lớn hơn 0 hay không tương ứng với việc hiện tại có đang nằm trong cặp ngoặc nào hay không, tức là đoạn này có được tính vào chiều rộng của hình chữ nhật nhỏ hay không.

Chiều rộng của các hình chữ nhật nhỏ (không nhất thiết chỉ có một hình) chính là tổng độ dài của các đoạn có trọng số lớn hơn 0 trên toàn bộ trục số.

### Cài đặt

Dùng Cây phân đoạn (Segment Tree) để duy trì chiều dài của hình chữ nhật, tức là các điểm có số lần bao phủ lớn hơn 0 trên toàn trục số. Các yêu cầu cần đáp ứng gồm:

-   Cộng 1 hoặc trừ 1 vào trọng số của một đoạn.
-   Thống kê "tổng độ dài các đoạn" có trọng số lớn hơn 0 trên toàn trục số.

Nếu bạn thử cài đặt trực tiếp bằng mẫu Cây phân đoạn thông thường, có thể sẽ gặp một chút trở ngại. Cụ thể, khi thực hiện cộng trên đoạn, ngay cả khi đoạn cần sửa đổi trùng khớp với đoạn mà nút đang quản lý, ta vẫn không thể biết được số lần bao phủ thay đổi như thế nào trong thời gian hằng số. Đó là vì ta không thể biết trực tiếp trong phạm vi quản lý có bao nhiêu độ dài chuyển từ 1 thành 0 (hoặc từ 0 thành 1).

Bài toán này chỉ cần chia để trị đơn giản là có thể cài đặt được: duy trì hai thông tin cho đoạn mà mỗi nút quản lý là "số lần đoạn bị bao phủ hoàn toàn `v[]`" (tương tự như lazy tag không cần đẩy xuống) và "độ dài đã được bao phủ `w[]`".

Cần sử dụng [Rời rạc hóa](../misc/discrete.md).

??? note "Mã tham khảo [Luogu P5490 【Mẫu】Đường quét & Hợp diện tích hình chữ nhật](https://www.luogu.com.cn/problem/P5490)"
    ```cpp
    --8<-- "docs/geometry/code/scanning/scanning_1.cpp"
    ```

??? note "Mã tham khảo [「POJ 1151」Atlantis](http://poj.org/problem?id=1151)"
    ```cpp
    --8<-- "docs/geometry/code/scanning/scanning_2.cpp"
    ```

### Luyện tập

-   [「POJ1177」Picture](http://poj.org/problem?id=1177)
-   [「POJ3832」Posters](http://poj.org/problem?id=3832)
-   [Luogu P1856 \[IOI1998\] \[USACO5.5\] Chu vi hình chữ nhật Picture](https://www.luogu.com.cn/problem/P1856)
    -   Đóng góp của các cạnh ngang chính là lượng thay đổi của độ dài bị bao phủ.
    -   Tính riêng một lần theo mỗi phương (ngang và dọc) có thể tránh được việc phải xét riêng các cạnh thẳng đứng.
    -   Khi sắp xếp các thao tác, chú ý xét trường hợp hai cạnh của hình chữ nhật trùng nhau.
    -   Giới hạn dữ liệu cho phép không cần dùng Cây phân đoạn, có thể mô phỏng trực tiếp trong thời gian bình phương.

## Phạm vi trực giao $B$ chiều

Phạm vi trực giao $B$ chiều (B-dimensional orthogonal range) chỉ tập hợp các điểm trong hệ tọa độ Descartes $B$ chiều có tọa độ ở chiều thứ $i$ nằm trong một đoạn số nguyên $[l_i, r_i]$.

Nói chung, phạm vi trực giao 1 chiều gọi tắt là đoạn (khoảng), phạm vi trực giao 2 chiều gọi tắt là hình chữ nhật, phạm vi trực giao 3 chiều gọi tắt là hình hộp chữ nhật (bài toán đếm điểm 2D mà ta thường nói chính là phạm vi trực giao 2 chiều).

Khi xử lý các bài toán 2 chiều tĩnh, ta có thể dùng đường quét để quét một chiều, và dùng cấu trúc dữ liệu để duy trì chiều còn lại.
Khi đường quét quét từ trái sang phải, nó sẽ tạo ra các thao tác cập nhật và truy vấn trên chiều được duy trì bởi cấu trúc dữ liệu.
Nếu thông tin truy vấn có tính chất khả hiệu (có thể tính bằng phép trừ hiệu), ta dùng trực tiếp phép hiệu; ngược lại, cần sử dụng chia để trị. Phép hiệu thường được duy trì bằng Cây chỉ số nhị phân (Fenwick Tree / BIT) và Cây phân đoạn, nhưng do Cây chỉ số nhị phân dễ viết và có hằng số nhỏ hơn nên đa số mọi người sẽ chọn dùng Cây chỉ số nhị phân để duy trì. Chia để trị thường là chia để trị CDQ (nhưng ở đây không đề cập đến chia để trị).

Cũng có thể hiểu theo góc độ dãy số thay vì mặt phẳng 2D để trực quan hơn: đường quét duyệt đầu mút phải $r = 1 \cdots n$, duy trì một cấu trúc dữ liệu hỗ trợ truy vấn sau: với $r$ hiện tại và $l$ cho trước, tìm đáp án từ $l$ đến $r$. Tức là đường quét quét qua đầu mút phải của truy vấn, cấu trúc dữ liệu duy trì đáp án cho mọi đầu mút trái; hay nói cách khác là duyệt một chiều, cấu trúc dữ liệu duy trì chiều còn lại.

Độ phức tạp thông thường là $O((n+m)\log n)$.

## Đếm điểm 2D

Cho một dãy số độ dài $n$ và $m$ truy vấn, mỗi truy vấn hỏi số lượng phần tử trong đoạn $[l, r]$ có giá trị nằm trong khoảng $[x, y]$.

Bài toán này được gọi là đếm điểm 2D (2D Point Counting). Nó tương đương với việc truy vấn số điểm nằm bên trong một hình chữ nhật trên mặt phẳng 2D. Ở đây ta sẽ trình bày phương pháp xử lý đơn giản nhất cho bài toán này: Đường quét + Cây chỉ số nhị phân (Fenwick Tree / BIT).

Rõ ràng đây là một bài toán 2 chiều tĩnh; thông qua đường quét, ta có thể chuyển bài toán 2 chiều tĩnh thành bài toán 1 chiều động. Để duy trì bài toán 1 chiều động, ta sử dụng cấu trúc dữ liệu để quản lý dãy số, ở đây có thể dùng Cây chỉ số nhị phân.

Trước tiên rời rạc hóa tất cả các truy vấn, dùng Cây chỉ số nhị phân để duy trì trọng số; với mỗi truy vấn có $l$ và $r$, khi duyệt đến $l-1$ ta thống kê số lượng các số hiện tại nằm trong đoạn $[x, y]$ là $a$, tiếp tục duyệt về sau, khi duyệt đến $r$ ta thống kê số lượng các số hiện tại nằm trong đoạn $[x, y]$ là $b$, khi đó $b - a$ chính là đáp án của truy vấn đó.

### Bài tập ví dụ

???+ note "[Luogu P2163 \[SHOI2007\] Nỗi phiền muộn của người làm vườn](https://www.luogu.com.cn/problem/P2163)"
    Trước tiên thực hiện rời rạc hóa. Giả sử hình chữ nhật có góc dưới bên trái là $(0, 0)$ và góc trên bên phải là $(x, y)$ chứa $ans_{x, y}$ điểm. Khi đó đáp án của truy vấn có thể biểu diễn bằng phép hiệu là $ans_{c, d} - ans_{a - 1, d} - ans_{c, b - 1} + ans_{a - 1, b - 1}$.
    
    ??? note "Mã nguồn"
        ```cpp
        --8<-- "docs/geometry/code/scanning/scanning_3.cpp"
        ```

???+ note "[Luogu P1908 Cặp nghịch thế](https://www.luogu.com.cn/problem/P1908)"
    Bài toán cặp nghịch thế cũng có thể giải bằng đường quét. Xét việc chuyển bài toán đếm số cặp nghịch thế thành: duyệt từng vị trí $i$ từ sau ra trước, tìm số lượng điểm trong đoạn $[i+1, n]$ có giá trị nằm trong khoảng $[0, a_i)$. Giới hạn dữ liệu của bài là $10^9$ nên hiển nhiên phải rời rạc hóa trước; ta có thể duyệt mảng từ sau ra trước, mỗi khi duyệt tới một số thì cập nhật Cây chỉ số nhị phân (hoặc Cây phân đoạn), rồi thống kê xem trong các số đã duyệt có bao nhiêu số nhỏ hơn giá trị hiện tại. Do duyệt từ sau ra trước, đó chính là số lượng cặp nghịch thế do số hiện tại tạo thành; ta có thể dùng Cây chỉ số nhị phân hoặc Cây phân đoạn để cập nhật điểm và truy vấn đoạn.
    
    ??? note "Mã nguồn"
        ```cpp
        --8<-- "docs/geometry/code/scanning/scanning_4.cpp"
        ```

???+ note "[Luogu P1972 \[SDOI2009\] Vòng cổ của HH](https://www.luogu.com.cn/problem/P1972)"
    Tóm tắt đề bài: Cho một dãy số, nhiều lần truy vấn xem trong đoạn $[l, r]$ có bao nhiêu giá trị khác nhau.
    
    Với dạng bài này, ta có thể suy ra tính chất trước, rồi dùng đường quét duyệt tất cả các đầu mút phải, dùng cấu trúc dữ liệu duy trì đáp án cho mỗi đầu mút trái; hoặc cũng có thể chuyển bài toán về dạng truy vấn thông tin hình chữ nhật trên mặt phẳng 2D.
    
    Trong bài này, ta gọi vị trí xuất hiện liền trước của $a_i$ trong dãy là $pre_i$; nếu $a_i$ chưa từng xuất hiện trước đó thì $pre_i = 0$. Theo đề bài, nếu một giá trị xuất hiện nhiều lần trong đoạn thì chỉ đóng góp một lần. Ta có thể coi vị trí tạo ra đóng góp của mỗi loại số là lần xuất hiện đầu tiên của nó trong đoạn; khi đó có thể thấy tổng đóng góp tạo ra chính là số lượng phần tử có $pre_x \le l - 1$, điều này dễ dàng chứng minh bằng phản chứng.
    
    Bây giờ bài toán trở thành: Cho một dãy $pre$, nhiều lần truy vấn xem trong đoạn $[l, r]$ có bao nhiêu phần tử thỏa mãn $pre_i \le l - 1$.
    
    Ta có thể xem $pre_i$ như các điểm trên mặt phẳng 2D: $i$ là hoành độ, $pre_i$ là tung độ; bài toán chuyển thành bài toán đếm điểm 2D: mỗi lần truy vấn xem trong hình chữ nhật có góc dưới bên trái $(l, 0)$ và góc trên bên phải $(r, l - 1)$ có bao nhiêu điểm.
    
    Truy vấn có tính chất khả hiệu: đáp án bằng số điểm trong hình chữ nhật có góc dưới bên trái $(0, 0)$, góc trên bên phải $(r, l - 1)$ trừ đi số điểm trong hình chữ nhật có góc dưới bên trái $(0, 0)$, góc trên bên phải $(l - 1, l - 1)$, rất thuận tiện để sử dụng đường quét.
    
    Độ phức tạp mỗi thao tác là $O(\log n)$, có tổng cộng $n$ thao tác thêm điểm và $2m$ thao tác truy vấn, tổng độ phức tạp thời gian là $O((n + m) \log n)$.
    
    ??? note "Mã nguồn"
        ```cpp
        --8<-- "docs/geometry/code/scanning/scanning_5.cpp"
        ```

### Luyện tập

-   [Luogu P8593「KDOI-02」Một quả bom được ném](https://www.luogu.com.cn/problem/P8593) Ứng dụng của cặp nghịch thế.
-   [AcWing 4709. Bộ ba](https://www.acwing.com/problem/content/4712/) Phiên bản yếu hơn của bài trên, cũng là ứng dụng của cặp nghịch thế.
-   [Luogu P8773 \[Lan Qiao Cup 2022 Tỉnh A\] Chọn số XOR](https://www.luogu.com.cn/problem/P8773) Phiên bản biến tấu của Vòng cổ HH.
-   [Luogu P8844 \[Chuanzhi Cup #4 Sơ loại\] Tiểu Ka và lá rụng](https://www.luogu.com.cn/problem/P8844) Chuyển bài toán trên cây thành bài toán trên dãy, sau đó giải bằng đếm điểm 2D.

Ý tưởng chính của đếm điểm 2D là dùng cấu trúc dữ liệu để duy trì một chiều và duyệt chiều còn lại.

## Tài liệu tham khảo

-   [cnblogs/Yang1208: Giảng giải về Đường quét, Cây phân đoạn cấp phát động](https://www.cnblogs.com/yangsongyi/p/8378629.html)
-   [csdn/riba2534: Lời giải POJ1151 Atlantis](https://blog.csdn.net/riba2534/article/details/76851233)
-   [csdn/刀刀狗 0102: Lời giải POJ1151 Atlantis](https://blog.csdn.net/winddreams/article/details/38495093)
-   [Bàn sơ lược về Đường quét](https://www.luogu.com.cn/article/f8q5bmnz)
