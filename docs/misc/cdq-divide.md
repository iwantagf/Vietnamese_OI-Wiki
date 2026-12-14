Trang này giới thiệu về chia để trị CDQ.

## Giới thiệu

Chia để trị CDQ là một tư tưởng chứ không phải là một thuật toán cụ thể, tương tự như [Quy hoạch động (DP)](../dp/index.md). Hiện nay, tư tưởng này được mở rộng rất rộng rãi; tùy theo nguyên lý và cách cài đặt khác nhau, có thể chia đại khái thành ba loại:

-   Giải quyết các bài toán liên quan đến cặp điểm.
-   Tối ưu hóa và chuyển trạng thái cho Quy hoạch động (DP) 1D.
-   Thông qua chia để trị CDQ, chuyển một số bài toán động thành bài toán tĩnh.

Tư tưởng chia để trị CDQ được Trần Đan Kỳ (Chen Danqi), người giành huy chương vàng IOI2008, tổng hợp và đúc kết từ thời trung học, và phương pháp này cũng được đặt theo tên của cô.[^ref1]

## Giải quyết các bài toán liên quan đến cặp điểm

Đa số các bài toán dạng này tương tự như "Cho một dãy độ dài $n$, đếm số lượng cặp điểm $(i,j)$ thỏa mãn một số tính chất nhất định" hoặc "Cho một dãy độ dài $n$, tìm một cặp điểm $(i,j)$ sao cho giá trị của một hàm nào đó là lớn nhất".

Quy trình thuật toán chia để trị CDQ để giải quyết dạng bài toán này như sau:

1.  Tìm trung điểm $mid$ của dãy;

2.  Chia tất cả các cặp điểm $(i,j)$ thành 3 loại:

    1.  Các cặp điểm $1 \leq i \leq mid, 1 \leq j \leq mid$;
    2.  Các cặp điểm $1 \leq i \leq mid, mid+1 \leq j \leq n$;
    3.  Các cặp điểm $mid+1 \leq i \leq n, mid+1 \leq j \leq n$.

3.  Tách dãy $(1,n)$ thành hai dãy $(1,mid)$ và $(mid+1,n)$. Khi đó, các cặp điểm loại thứ nhất và loại thứ ba đều nằm trong hai dãy này;

4.  Xử lý đệ quy hai loại cặp điểm này;

5.  Tìm cách xử lý các cặp điểm loại thứ hai.

Có thể thấy tư tưởng của chia để trị CDQ là đệ quy phân chia các cặp điểm cho hai đoạn trái và phải.

Trong ứng dụng thực tế, ta thường sử dụng một hàm `solve(l,r)` để xử lý các cặp điểm $l \leq i \leq r, l \leq j \leq r$. Phần đệ quy trong quy trình thuật toán trên được thực hiện bằng `solve(l,mid)` và `solve(mid+1,r)`. Các cặp điểm loại thứ hai còn lại cần thiết kế thêm thuật toán riêng để giải quyết.

### Bài tập ví dụ

???+ example "[Thứ tự bộ ba (3D Partial Order)](https://www.luogu.com.cn/problem/P3810)"
    Cho một dãy, mỗi điểm có ba thuộc tính $a_i,b_i,c_i$. Hãy tìm: trong dãy này có bao nhiêu cặp điểm $(i,j)$ thỏa mãn $a_j \leq a_i$, $b_j \leq b_i$, $c_j \leq c_i$ và $j \ne i$.

??? note "Hướng dẫn giải"
    Thứ tự bộ ba là bài toán kinh điển của chia để trị CDQ.
    
    Đề bài yêu cầu đếm số lượng cặp điểm trong dãy, vậy hãy thử dùng chia để trị CDQ.
    
    Trước tiên, sắp xếp dãy theo $a$.
    
    Giả sử hiện tại ta đã viết xong `solve(l,r)`, và đã xử lý xong `solve(l,mid)` và `solve(mid+1,r)` thông qua đệ quy. Việc ta cần làm bây giờ là đếm trong số các cặp điểm $(i,j)$ thỏa mãn $l \leq i \leq mid$, $mid+1 \leq j \leq r$, có bao nhiêu cặp điểm còn thỏa mãn các điều kiện ràng buộc $a_{i} \leq a_{j}$, $b_{i} \leq b_{j}$, $c_{i} \leq c_{j}$.
    
    Suy nghĩ một chút sẽ thấy điều kiện $a_{i} \leq a_{j}$ không còn tác dụng gì nữa: vì $i$ không lớn hơn $mid$, còn $j$ lớn hơn $mid$, nên $i$ chắc chắn nhỏ hơn $j$; do đã sắp xếp dãy theo $a$, nên chắc chắn có $a_{i} \leq a_{j}$. Bây giờ chỉ còn lại hai điều kiện ràng buộc: $b_{i} \leq b_{j}$ và $c_{i} \leq c_{j}$. Dựa vào điều kiện này, ta có thể duyệt từng $j$ và tìm xem có bao nhiêu $i$ thỏa mãn điều kiện.
    
    Để thuận tiện cho việc duyệt, sắp xếp tất cả các điểm trong $(l,mid)$ và $(mid+1,r)$ theo giá trị $b$ từ nhỏ đến lớn. Sau đó lần lượt duyệt từng $j$, chèn tất cả các điểm $i$ có $b_{i} \leq b_{j}$ vào một cấu trúc dữ liệu nào đó (ở đây ta chọn [Cây chỉ số nhị phân (Fenwick Tree / BIT)](../ds/fenwick.md)). Lúc này, truy vấn số điểm trong cây chỉ số nhị phân có giá trị $c$ nhỏ hơn hoặc bằng $c_{j}$ sẽ thu được số lượng $i$ có thể ghép cặp hợp lệ với điểm $j$.
    
    Khi chèn một điểm có giá trị $c$ bằng $x$, ta cộng $1$ vào vị trí $x$ của cây chỉ số nhị phân; còn thao tác truy vấn xem trong cây chỉ số nhị phân có bao nhiêu điểm nhỏ hơn hoặc bằng $x$ thực chất chính là tính [Mảng cộng dồn (Prefix Sum)](../basic/prefix-sum.md). Chỉ cần ta thực hiện [rời rạc hóa](../misc/discrete.md) cho tất cả các giá trị $c$ từ trước, độ phức tạp của ta sẽ chính xác.
    
    Với mỗi $j$, ta đều cần chèn tất cả các điểm $i$ có $b_{i} \leq b_{j}$ vào cây chỉ số nhị phân. Vì tất cả $i$ và $j$ đều đã được sắp xếp theo giá trị $b$ từ trước, nên chỉ cần dùng kỹ thuật hai con trỏ để chèn điểm vào cây chỉ số nhị phân, số lần thao tác chèn vào cây chỉ số nhị phân có thể giảm từ $O(n^2)$ xuống còn $O(n)$.
    
    Thông qua quy trình thuật toán như vậy, ta đã xử lý xong thông tin về các cặp điểm loại thứ hai trong thời gian $O(n\log n)$. Lúc này, độ phức tạp thời gian của thuật toán là $T(n)=T(\lfloor \frac{n}{2} \rfloor)+T(\lceil \frac{n}{2} \rceil)+O(n\log n)=O(n\log^2n)$.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/cdq-divide/cdq-divide_1.cpp"
    ```

???+ example "[CQOI2011 Cặp nghịch thế động](https://www.luogu.com.cn/problem/P3157)"
    Với dãy $a$, số cặp nghịch thế của nó được định nghĩa là số phần tử trong tập hợp $\{(i,j)| i < j \wedge a_i > a_j \}$.
    
    Hiện tại cho một hoán vị từ $1\sim n$, lần lượt xóa $m$ phần tử theo một thứ tự nào đó. Nhiệm vụ của bạn là thống kê số cặp nghịch thế của toàn bộ dãy trước mỗi lần xóa một phần tử.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/cdq-divide/cdq-divide_2.cpp"
    ```

## Chia để trị CDQ tối ưu hóa chuyển trạng thái Quy hoạch động 1D/1D

Nội dung liên quan: [Tối ưu hóa DP bằng chia để trị CDQ](../dp/opt/dp-opt.md#tối-ưu-hóa-dp-bằng-cdq)

Quy hoạch động 1D/1D chỉ một lớp bài toán DP cụ thể, đặc trưng của dạng bài này là mảng DP có một chiều và bước chuyển trạng thái là $O(n)$. Nếu điều kiện thuận lợi, đôi khi có thể thông qua chia để trị CDQ để giảm độ phức tạp thời gian của chúng từ $O(n^2)$ xuống $O(n\log^2n)$.

Ví dụ, cho một dãy, mỗi phần tử có hai thuộc tính $a$, $b$. Ta muốn tính giá trị của một biểu thức DP có công thức chuyển trạng thái như sau:

$dp_{i}=1+ \max_{j=1}^{i-1}dp_{j}[a_{j} < a_{i}][b_{j} < b_{i}]$

Đây là phương trình DP của bài toán dãy con tăng dài nhất hai chiều, tức là chỉ những điểm $j$ thỏa mãn $j < i, a_{j} < a_{i}, b_{j} < b_{i}$ mới có thể cập nhật giá trị DP cho điểm $i$.

Chuyển trạng thái trực tiếp hiển nhiên mất $O(n^2)$. Dưới đây là phần giảng giải về cách sử dụng chia để trị CDQ để tối ưu hóa quá trình chuyển trạng thái.

Ta nhận thấy quan hệ chuyển trạng thái từ $dp_{j}$ sang $dp_{i}$ cũng là một dạng quan hệ giữa các cặp điểm, vì vậy ta xử lý nó theo cách tương tự như chia để trị CDQ xử lý quan hệ cặp điểm.

Quá trình chuyển trạng thái này tương đối theo khuôn mẫu. Giả sử đoạn đang xử lý hiện tại là $(l,r)$, quy trình thuật toán đại khái như sau:

1.  Nếu $l=r$, điều này có nghĩa là phần $\max$ của giá trị $dp_{r}$ đã được tính xong, chỉ cần gán trực tiếp $dp_{r} \gets dp_{r} + 1$ rồi trả về;
2.  Gọi đệ quy `solve(l,mid)`;
3.  Xử lý tất cả các quan hệ chuyển trạng thái với $l \leq j \leq mid$, $mid+1 \leq i \leq r$;
4.  Gọi đệ quy `solve(mid+1,r)`.

Cách làm ở bước thứ ba gần giống với chia để trị CDQ tìm thứ tự bộ ba. Khi xử lý các quan hệ chuyển trạng thái $l \leq j \leq mid$, $mid+1 \leq i \leq r$, ta sẽ thấy không cần phải quan tâm đến điều kiện ràng buộc $j < i$ nữa. Do đó, ta vẫn sắp xếp tất cả các điểm $i$ và điểm $j$ theo giá trị $a$, sau đó dùng hai con trỏ chèn các điểm $j$ vào cây chỉ số nhị phân, cuối cùng truy vấn giá trị lớn nhất trên tiền tố để cập nhật $dp_{i}$ là được.

### Chứng minh tính đúng đắn của quá trình chuyển trạng thái

Điểm khác biệt lớn nhất giữa cách viết CDQ này và cách viết CDQ xử lý quan hệ giữa các cặp điểm chính là phần xử lý các cặp điểm $l \leq j \leq mid$, $mid+1 \leq i \leq r$. Trong cách viết CDQ xử lý quan hệ giữa các cặp điểm, phần này đặt ở đâu cũng được. Tuy nhiên, khi dùng chia để trị CDQ để tối ưu hóa DP, quy trình này bắt buộc phải kẹp ở giữa `solve(l,mid)` và `solve(mid+1,r)`. Nguyên nhân là do việc chuyển trạng thái của DP có **thứ tự**, nó bắt buộc phải thỏa mãn hai điều kiện, nếu không sẽ sai:

1.  Tất cả các giá trị $dp_{j}$ dùng để tính $dp_{i}$ đều phải là đã tính toán hoàn tất, không thể tồn tại "bán thành phẩm";

2.  Tất cả các giá trị $dp_{j}$ dùng để tính $dp_{i}$ đều phải cập nhật được vào $dp_{i}$, không thể tồn tại giá trị $dp_{j}$ nào chưa cập nhật tới.

Hai điều kiện trên có thể rất dễ thỏa mãn trong thuật toán vét cạn $O(n^2)$, nhưng sau khi dùng chia để trị CDQ, thứ tự chuyển trạng thái hiển nhiên đã bị xáo trộn, vì vậy cần phải xem xét tính đúng đắn của việc chuyển trạng thái.

Cây đệ quy của chia để trị CDQ được minh họa như dưới đây.

![Cây đệ quy của chia để trị CDQ](./images/cdq-divide.svg)

Khi thực thi quy trình thuật toán vừa rồi, lấy điểm $8$ làm ví dụ, giá trị DP của nó được cập nhật hoàn tất trong 3 hàm là `solve(1,8)`, `solve(5,8)`, `solve(7,8)`, và các điểm dùng để cập nhật cho nó trong ba lần đó lần lượt nằm trong ba đoạn rời nhau là $(1,4)$, $(5,6)$, $(7,7)$; lại lấy điểm $5$ làm ví dụ, giá trị DP của nó được giải quyết trong hàm `solve(1,8)`, và đoạn cập nhật cho nó là $(1,4)$. Quan sát kỹ sẽ thấy giá trị DP của một điểm $i$ được cập nhật $\log$ lần, hơn nữa các đoạn cập nhật cho nó chính xác là $\log$ đoạn được tách ra của $(1,i-1)$ trên Cây phân đoạn (Segment Tree). Do đó, ta thực sự đảm bảo rằng mọi $j$ hợp lệ đều đã cập nhật cho điểm $i$, thỏa mãn điều kiện thứ 2.

Tiếp theo, phân tích luồng thực thi thuật toán của chúng ta:

1.  Hàm kết thúc đầu tiên là `solve(1,1)`. Lúc này ta thấy giá trị $dp_{1}$ đã được tính toán hoàn tất;
2.  Hàm đầu tiên thực thi quá trình chuyển trạng thái là `solve(1,2)`. Lúc này ta thấy giá trị $dp_{2}$ đã được chuyển trạng thái xong;
3.  Hàm kết thúc thứ hai là `solve(2,2)`. Lúc này ta thấy giá trị $dp_{2}$ đã được tính toán hoàn tất;
4.  Tiếp theo `solve(1,2)` kết thúc, các giá trị $dp$ trên đoạn $(1,2)$ đều đã được tính xong;
5.  Hàm tiếp theo thực thi quy trình chuyển trạng thái là `solve(1,4)`. Sau khi lần chuyển trạng thái này kết thúc, ta thấy giá trị $dp_{3}$ đã được chuyển trạng thái xong;
6.  Hàm kết thúc tiếp theo là `solve(3,3)`. Ta sẽ thấy giá trị dp của $dp_{3}$ đã được tính xong;
7.  Bước chuyển trạng thái thực thi tiếp theo là `solve(3,4)`. Lúc này $dp_{4}$ đã được chuyển trạng thái một lần bởi $(1,2)$ trong `solve(1,4)`, lần này lại được chuyển trạng thái bởi $(3,3)$, do đó giá trị của $dp_{4}$ cũng đã được chuyển trạng thái xong;
8.  `solve(4,4)` kết thúc, giá trị $dp_{4}$ được tính toán hoàn tất;
9.  `solve(3,4)` kết thúc, giá trị của $(3,4)$ được tính toán hoàn tất;
10. `solve(1,4)` kết thúc, giá trị của $(1,4)$ được tính toán hoàn tất.
11. ......

Thông qua việc mô phỏng luồng hàm, ta phát hiện ra một điều: mỗi khi `solve(l,r)` kết thúc, các giá trị DP của đoạn $(l,r)$ sẽ được tính toán xong toàn bộ. Vì mỗi lần ta thực thi hàm chuyển trạng thái, `solve(l,mid)` đã kết thúc rồi, nên mọi quá trình chuyển trạng thái mà ta thực thi đều hợp lệ, thỏa mãn điều kiện thứ 1.

Từ quá trình vừa rồi có thể thấy, nếu coi cây đệ quy của chia để trị CDQ như một Cây phân đoạn, thì chia để trị CDQ chính là **hàm duyệt trung thứ tự (in-order traversal)** của Cây phân đoạn này, điều này tương đương với việc xử lý tất cả các giá trị DP theo thứ tự, chỉ là tách rời thứ tự chuyển trạng thái ra, do đó thuật toán đúng.

### Bài tập ví dụ

???+ example "[SDOI2011 Đánh chặn tên lửa](https://www.luogu.com.cn/problem/P2487)"
    Để phòng thủ trước các cuộc tấn công bằng tên lửa của nước địch, một quốc gia đã phát triển một hệ thống đánh chặn tên lửa. Tuy nhiên, hệ thống đánh chặn tên lửa này có một nhược điểm: mặc dù quả đạn pháo đầu tiên của nó có thể đạt đến độ cao bất kỳ và có thể đánh chặn tên lửa có vận tốc bất kỳ, nhưng mỗi quả đạn pháo sau đó không thể cao hơn độ cao của quả trước, và vận tốc bay của tên lửa mà nó đánh chặn cũng không thể lớn hơn quả trước. Một ngày nọ, radar phát hiện tên lửa của quân địch bay tới. Vì hệ thống này vẫn đang trong giai đoạn thử nghiệm nên chỉ có một bộ hệ thống duy nhất, do đó có khả năng không thể đánh chặn hết tất cả các tên lửa.
    
    Trong trường hợp không thể đánh chặn hết tất cả các tên lửa, đương nhiên chúng ta phải chọn phương án giảm thiểu tổn thất cho quốc gia nhất, tức là phương án đánh chặn được nhiều tên lửa nhất. Tuy nhiên, có thể có nhiều phương án đánh chặn được nhiều tên lửa nhất; nếu có nhiều phương án tối ưu, chúng ta sẽ chọn ngẫu nhiên một phương án làm kế hoạch hành động đánh chặn tên lửa cuối cùng.
    
    Tình báo của ta đã thu thập được độ cao và vận tốc của tất cả các tên lửa quân địch, nhiệm vụ của bạn là tính xác suất mỗi quả tên lửa bị đánh chặn khi thực hiện quyết định nêu trên.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/cdq-divide/cdq-divide_3.cpp"
    ```

## Chuyển bài toán động thành bài toán tĩnh

Mục đích của việc sử dụng chia để trị CDQ trong hai trường hợp đầu là chia đôi dãy rồi xử lý đệ quy quan hệ giữa các cặp điểm để đạt được độ phức tạp tốt. Tuy nhiên trong phần này, thứ được chia đôi không phải là một dãy thông thường, mà là dãy thời gian.

Nó áp dụng cho một số bài toán cấu trúc dữ liệu "cần hỗ trợ thực hiện sửa đổi xxx rồi thực hiện truy vấn xxx". Dạng bài toán này có hai đặc điểm:

-   Nếu đưa các truy vấn vào [xử lý ngoại tuyến (Offline)](offline.md), tất cả các thao tác sẽ tự nhiên xếp thành một dãy theo thời gian.
-   Mỗi thao tác sửa đổi đều liên quan mật thiết đến các thao tác truy vấn sau đó. Và số lượng quan hệ "sửa đổi - truy vấn" như vậy có tổng cộng $O(n^2)$ cặp.

Ta có thể dùng chia để trị CDQ để xử lý quan hệ giữa sửa đổi và truy vấn trong dãy thao tác này.

Tương tự như chia để trị CDQ xử lý quan hệ cặp điểm, giả sử dãy đang chia để trị là $(l,r)$, trước tiên ta xử lý đệ quy các quan hệ sửa đổi - truy vấn trong $(l,mid)$ và $(mid+1,r)$, sau đó xử lý tất cả các quan hệ sửa đổi - truy vấn với $l \leq i \leq mid$, $mid+1 \leq j \leq r$, trong đó $i$ là một thao tác sửa đổi và $j$ là một thao tác truy vấn.

Lưu ý rằng, nếu các thao tác sửa đổi **độc lập** với nhau, ta không cần xử lý thứ tự thời gian giữa phần $l \leq i \leq mid, mid+1 \leq j \leq r$ với `solve(l,mid)` và `solve(mid+1,r)` (ví dụ như bài toán cộng trừ thông thường). Nhưng nếu các thao tác sửa đổi không độc lập với nhau (ví dụ như thao tác gán giá trị), hình dạng của dãy sau khi thực hiện sửa đổi này có thể phụ thuộc vào dãy trước đó. Lúc này, bước xử lý tất cả các quan hệ sửa đổi - truy vấn vượt qua $mid$ bắt buộc phải đặt giữa `solve(l,mid)` và `solve(mid+1,r)`. Lý do cũng giống như nguyên nhân chia để trị CDQ tối ưu hóa Quy hoạch động 1D/1D: thực hiện chia để trị theo thứ tự duyệt trung thứ tự mới có thể đảm bảo mỗi thao tác sửa đổi đều được thực thi nghiêm ngặt theo đúng trình tự thời gian.

### Bài tập ví dụ

???+ example "Cộng trên hình chữ nhật, tính tổng trên hình chữ nhật"
    Duy trì một mảng hai chiều, hỗ trợ cộng thêm một số vào bên trong một vùng hình chữ nhật, và mỗi lần truy vấn tổng của một vùng hình chữ nhật.

??? note "Hướng dẫn giải"
    Đối với phiên bản không có sửa đổi của bài toán này, tức là "Cho một mảng hai chiều, nhiều lần truy vấn tổng của một vùng hình chữ nhật", có một cách làm kinh điển là kết hợp Đường quét (Sweep Line) với Cây phân đoạn (Segment Tree). Cách làm cụ thể là trước tiên tách mỗi hình chữ nhật thành hai thao tác chèn và xóa, tiếp theo tách mỗi truy vấn thành dạng hiệu của các mảng cộng dồn hai chiều, cuối cùng xử lý ngoại tuyến. Tuy nhiên, bài toán gốc có kèm theo sửa đổi nên không thể sử dụng trực tiếp cách làm này.
    
    Thử sử dụng chia để trị CDQ cho bài toán này. Ta đưa toàn bộ các thao tác truy vấn và sửa đổi về xử lý ngoại tuyến. Các thao tác này tạo thành một dãy và có $O(N^2)$ cặp quan hệ sửa đổi - truy vấn. Vẫn sử dụng quy trình chung của chia để trị CDQ, chia tất cả các quan hệ thành ba loại, trong tầng chia để trị này chỉ xử lý các quan hệ sửa đổi - truy vấn vượt qua $mid$, các quan hệ sửa đổi - truy vấn còn lại giải quyết bằng đệ quy.
    
    Ta nhận thấy, tất cả các sửa đổi đều đã hoàn thành trước khi truy vấn diễn ra. Lúc này, bài toán gốc tương đương với "Trên mặt phẳng có một số hình chữ nhật tĩnh, liên tục truy vấn tổng của một vùng hình chữ nhật".
    
    Sử dụng một Đường quét (Sweep Line) để xử lý xong tất cả các quan hệ sửa đổi - truy vấn vượt qua $mid$ trong thời gian $O(n\log n)$, việc còn lại là đệ quy chia để trị các quan hệ sửa đổi - truy vấn ở hai bên trái và phải.
    
    Trong chia để trị CDQ được cài đặt như vậy, cùng một truy vấn được xử lý $O(\log n)$ lần. Tuy nhiên không sao cả, vì các sửa đổi đóng góp vào truy vấn này ở mỗi lần đều rời nhau. Độ phức tạp thời gian của toàn bộ quy trình là $T(n)=T(\lfloor \frac{n}{2} \rfloor)+T(\lceil \frac{n}{2} \rceil)+ O(n\log n)=O(n\log^2n)$.
    
    Quan sát quy trình thuật toán trên, ta thấy ban đầu ta chỉ có thể giải quyết bài toán cộng và tính tổng hình chữ nhật dạng tĩnh, nhưng chỉ cần sử dụng chia để trị CDQ một cách đơn giản, ta đã có thể giải quyết ngoại tuyến bài toán cộng và tính tổng hình chữ nhật dạng động. Tinh túy của việc chuyển bài toán động thành bài toán tĩnh nằm ở chỗ chia để trị CDQ mỗi lần chỉ xử lý quan hệ sửa đổi và truy vấn vượt qua một điểm nào đó, nhờ vậy ta chỉ cần xét bài toán đơn giản là "tất cả các truy vấn đều nằm sau các sửa đổi". Cũng chính vì điểm này mà chia để trị CDQ được gọi là "công cụ chuyển bài toán động thành bài toán tĩnh".

???+ example "[\[Ynoi2016\] Côn trùng trong gương](https://www.luogu.com.cn/problem/P4690)"
    Duy trì một dãy $a_i$ có độ dài $n$, có $m$ thao tác.
    
    1.  Sửa đổi giá trị trong đoạn $[l,r]$ thành $x$;
    2.  Truy vấn xem trong đoạn $[l,r]$ xuất hiện bao nhiêu số khác nhau, nghĩa là cùng một số xuất hiện nhiều lần chỉ tính là một.
    
    Tóm tắt đề bài trong một câu: Gán giá trị trên đoạn, đếm số màu khác nhau trên đoạn.

??? note "Hướng dẫn giải"
    Duy trì vị trí của điểm cùng màu đầu tiên bên trái mỗi vị trí, ký hiệu là $pre_{i}$; lúc này bài toán đếm số màu trên đoạn được chuyển thành bài toán đếm điểm hai chiều kinh điển.
    
    Coi một đoạn màu liên tiếp như một điểm, có thể chứng minh lượng thay đổi của $pre$ là $O(n+m)$, tức là một thao tác đơn lẻ chỉ gây ra $O(1)$ thay đổi giá trị $pre$, vậy ta có thể dùng chia để trị CDQ để giải quyết bài toán cộng điểm đơn, tính tổng hình chữ nhật động.
    
    Sự thay đổi cụ thể của mảng $pre$ có thể được xử lý bằng `std::set`. Kỹ thuật dùng set để duy trì các đoạn liên tiếp này cũng được gọi là [old driver tree](./odt.md).

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/cdq-divide/cdq-divide_4.cpp"
    ```

???+ example "[\[HNOI2010\] Xây dựng thành phố](https://www.luogu.com.cn/problem/P3206)"
    Nước PS là một quốc gia rộng lớn với rất nhiều thành phố. Quốc vương Louis đã phải vắt óc suy nghĩ cho việc xây dựng giao thông giữa các thành phố. Louis có thể xây dựng đường giữa một số thành phố nhất định, và việc xây dựng đường giữa các thành phố khác nhau đòi hỏi chi phí khác nhau.
    
    Louis muốn xây dựng ít đường nhất để làm cho tất cả các thành phố trong nước liên thông với nhau. Tuy nhiên, do một số yếu tố, chi phí cần thiết để xây dựng đường giữa các thành phố sẽ thay đổi theo thời gian. Louis sẽ liên tục nhận được tin tức về sự thay đổi chi phí xây dựng của một con đường nào đó. Ông muốn ngay sau khi nhận được mỗi tin tức, có thể biết ngay tổng chi phí nhỏ nhất để làm cho các thành phố liên thông. Louis quyết định nhờ bạn giúp đỡ để hoàn thành nhiệm vụ này.
    
    Tóm tắt đề bài trong một câu: Cho một đồ thị hỗ trợ sửa đổi động trọng số cạnh, yêu cầu sau mỗi lần sửa đổi trọng số cạnh, xuất ra tổng trọng số nhỏ nhất của Cây khung nhỏ nhất (MST) của đồ thị này.

??? note "Hướng dẫn giải"
    Thực tế, có một cách làm kết hợp chia để trị trên Cây phân đoạn với LCT có thể giải quyết bài toán này, nhưng hằng số thời gian của cách cài đặt này quá lớn, có thể cần các kỹ thuật tối ưu hằng số tinh vi mới vượt qua được bài này, do đó có thể cân nhắc dùng chia để trị CDQ để giải quyết.
    
    Khác với các bài toán mà chia để trị CDQ thông thường giải quyết, lúc này khi sử dụng chia để trị CDQ không có quan hệ sửa đổi và truy vấn để ta thực hiện chia để trị, vì không thể xét riêng lẻ xem "việc sửa đổi một cạnh đóng góp gì cho Cây khung nhỏ nhất của toàn bộ đồ thị". Tư tưởng chia để trị CDQ truyền thống dường như không dễ áp dụng.
    
    Từ bài tập ví dụ vừa rồi có thể thấy, chia để trị CDQ và Cây phân đoạn có mối liên hệ đặc biệt: chia để trị CDQ ngầm xây dựng một Cây phân đoạn (vì cây đệ quy của chia để trị CDQ chính là một Cây phân đoạn). CDQ thông thường là xét mối liên hệ giữa con trái và con phải của Cây phân đoạn. Còn bài toán này cần xét mối quan hệ giữa cha và con; nói cách khác, khi ta xử lý đoạn `solve(l,r)`, nếu có thể tìm cách làm cho quy mô của đồ thị trở thành một biến liên quan đến độ dài đoạn, thì có thể giải quyết được bài toán này.
    
    Vậy cụ thể thiết kế thuật toán như thế nào?
    
    Giả sử ta đang xây dựng tập cạnh cho Cây khung nhỏ nhất của đoạn $(l,r)$, và ta đã biết tập cạnh Cây khung nhỏ nhất của nút cha nó. Ta sẽ gán cho các cạnh có sự thay đổi trong đoạn $(l,r)$ trọng số lần lượt là $+ \infty$ và $-\infty$, rồi chạy Kruskal một lần cho mỗi trường hợp để tìm ra những cạnh nằm trong Cây khung nhỏ nhất.
    
    Đối với một cạnh:
    
    -   Nếu tất cả các trọng số cạnh bị sửa đổi trong Cây khung nhỏ nhất đều được gán thành $+\infty$, mà cạnh đó không xuất hiện trong cây, thì chứng tỏ nó không thể nào xuất hiện trong Cây khung nhỏ nhất của các truy vấn trong $(l,r)$. Vì vậy ta chỉ thêm các cạnh của Cây khung nhỏ nhất này vào tập cạnh của $(l,r)$.
    -   Nếu tất cả các trọng số cạnh bị sửa đổi trong Cây khung nhỏ nhất đều được gán thành $-\infty$, mà cạnh đó xuất hiện trong cây, thì chứng tỏ nó chắc chắn sẽ xuất hiện trong Cây khung nhỏ nhất của đoạn $(l,r)$. Như vậy ta có thể dùng DSU (Disjoint Set Union) để gộp các đỉnh tương ứng của những cạnh này lại, đồng thời cộng trọng số của các cạnh này vào đáp án.
    
    Như vậy ta đã xây dựng xong tập cạnh cho đoạn $(l,r)$. Cây khung nhỏ nhất tìm được từ các cạnh này tương đương với Cây khung nhỏ nhất tìm trực tiếp trên đồ thị gốc.
    
    Vậy tại sao độ phức tạp của chúng ta lại đúng?
    
    Trước hết, các cạnh đã qua sửa đổi chắc chắn sẽ được thêm vào tập cạnh của chúng ta, số lượng các cạnh này ở mức $O(len)$.
    
    Tiếp theo ta cần chứng minh trong tập cạnh sẽ không có quá nhiều cạnh chưa bị sửa đổi. Ta chỉ thêm các cạnh thuộc Cây khung nhỏ nhất khi mọi trọng số cạnh bị sửa đổi lấy $+\infty$, do đó số cạnh ta thêm vào sẽ không vượt quá số đỉnh của đồ thị hiện tại.
    
    Bây giờ ta chỉ cần chứng minh số đỉnh của đồ thị ở mỗi tầng đệ quy là ở mức $O(len)$, thì có thể chứng minh được số cạnh của đồ thị cũng ở mức $O(len)$.
    
    Việc chứng minh số đỉnh ở mức $O(len)$ trở nên vô cùng đơn giản. Các cạnh mà ta gộp lại mỗi lần đệ quy xuống dưới là các cạnh chưa bị sửa đổi xuất hiện trong cây khung $-\infty$; nghĩ ngược lại chính là ta đã cắt bỏ tất cả các cạnh bị sửa đổi xuất hiện trong cây khung $-\infty$. Hiển nhiên ta cắt bỏ tối đa $len$ cạnh, cả đồ thị bị tách thành tối đa $O(len)$ thành phần liên thông, như vậy số đỉnh của đồ thị mới sẽ ở mức $O(len)$. Do đó ta đã chứng minh được mỗi lần ta dùng đồ thị để chạy Kruskal thì đồ thị đều có kích thước ở mức $O(len)$, từ đó độ phức tạp thời gian ở mỗi tầng đều là $O(n\log n)$.
    
    Độ phức tạp thời gian là $T(n)=T(\lfloor \frac{n}{2} \rfloor)+T(\lceil \frac{n}{2} \rceil)+ O(n\log n)=O(n\log^2n)$.
    
    Việc cài đặt code có thể có một chút độ khó. Cần lưu ý là DSU không được sử dụng nén đường đi (path compression), nếu không sẽ không hỗ trợ thao tác hoàn tác (rollback). Khi gộp đỉnh cũng không cần thực sự thực hiện thao tác gộp đỉnh, mà thuật toán Kruskal ở mỗi tầng chỉ cần làm trực tiếp trên DSU của tầng trước đó là được.

??? note "Code mẫu"
    ```cpp
    --8<-- "docs/misc/code/cdq-divide/cdq-divide_5.cpp"
    ```

## Tài liệu tham khảo và chú thích

[^ref1]: [Từ bài toán 《Cash》 bàn về ứng dụng của một lớp thuật toán chia để trị](https://www.cs.princeton.edu/~danqic/papers/divide-and-conquer.pdf)
