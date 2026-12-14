Các kỹ thuật tối ưu không gian tuy ít gặp trong lập trình thi đấu nhưng vẫn rất đáng để tìm hiểu.

## Entropy thông tin

Entropy thông tin mô tả cận dưới của dung lượng lưu trữ dữ liệu; nếu không gian khả dụng thực tế thấp hơn cận dưới này thì chắc chắn sẽ bị mất thông tin.

???+ note "Định nghĩa"
    Với biến ngẫu nhiên $X$, entropy thông tin được định nghĩa là
    
    $$
    H(X)=-\sum_{x}P(X=x)\log_2 P(X=x).
    $$

Cơ số của logarit trong định nghĩa là $2$ vì mỗi bit thông tin lưu trữ trong máy tính chỉ có $2$ giá trị: $0$ và $1$.

Ví dụ, giả sử $X$ tuân theo phân phối đều trên $\{1,2,\dots,n\}$, khi đó entropy thông tin của nó là

$$
H(X)=-\sum_{i=1}^n\frac{1}{n}\log_2\frac{1}{n}=\log_2 n,
$$

Do đó, ta cần ít nhất $\log_2 n$ bit để lưu trữ một số nguyên từ $1$ đến $n$.

### Bài tập ví dụ

???+ note "[\[WC2022\] Đoán từ (猜词)](https://www.luogu.com.cn/problem/P8079)"
    Bài toán tương tác: bạn cần đoán một từ gồm 5 chữ cái trong số lần giới hạn. Mỗi lần đoán phải là một từ có trong từ điển. Nếu đoán đúng, trò chơi kết thúc; sau mỗi lần đoán sai, trình chấm tương tác sẽ trả về những chữ cái nào đã đúng vị trí, và những chữ cái nào có xuất hiện trong từ cần đoán nhưng sai vị trí.
    
    ??? note "Lời giải"
        Xem thêm [Giải câu đố Wordle bằng lý thuyết thông tin - 3Blue1Brown](https://www.bilibili.com/video/BV1zZ4y1k7Jw).
        
        Xét việc tính entropy thông tin: hiển nhiên mỗi lần đoán, việc chọn từ có entropy thông tin cao sẽ giúp số lần đoán kỳ vọng nhỏ nhất có thể.
        
        Vì đề bài cho trước chữ cái đầu tiên của đáp án trước khi đoán, ta có thể tiền xử lý lần đoán tối ưu cho từng chữ cái đầu.
        
        Ngoài ra, nếu số lượng từ còn lại rất ít, ta có thể cân nhắc ưu tiên in ra các từ có khả năng là đáp án để giảm số lần đoán.

## Các kỹ thuật thường gặp

### Tránh lưu trữ dữ liệu không cần thiết

Ví dụ:

-   Trong [Cây phân đoạn bền bỉ (Persistent Segment Tree)](../ds/persistent-seg.md), vì mỗi lần cập nhật chỉ tạo ra $O(\log n)$ nút mới, ta không cần lưu trữ toàn bộ cây phân đoạn của mọi phiên bản mà chỉ cần lưu lại các nút mới.
-   Xét việc [Lưu trữ đồ thị](../graph/save.md): đối với đồ thị thưa, nếu dùng ma trận kề sẽ phải lưu rất nhiều giá trị $0$ vô ích, nên thông thường người ta dùng danh sách kề để lưu đồ thị thưa.
-   Mỗi phần tử của mảng `bool` đều chiếm một byte bộ nhớ; khi cần thiết có thể thay thế bằng `std::vector<bool>` hoặc [bitset](../lang/csl/bitset.md), trong đó mỗi phần tử chỉ chiếm một bit.
-   Trong [Quy hoạch động cái túi (Knapsack DP)](../dp/knapsack/basic.md), đối với bài toán cái túi 0-1, mỗi lần tính giá trị DP chỉ dùng đến dữ liệu của lần tính trước đó, nên có thể dùng mảng trượt (rolling array) để tối ưu không gian, chỉ cần lưu giá trị DP hiện tại.

### Tận dụng tính chất của dữ liệu

Xét cấu trúc [DSU](../ds/dsu.md) hỗ trợ nén đường đi (path compression) và gộp theo kích thước (union by size): cách làm truyền thống cần hai mảng để lần lượt lưu chỉ số nút cha và kích thước cây con.

Nhận thấy rằng:

1.  Sau khi áp dụng nén đường đi, đối với một cây trong DSU, ta chỉ cần lưu kích thước cây con tương ứng với nút gốc.
2.  Cha của nút gốc chắc chắn là chính nó.

Ta có thể tận dụng tính chất của số nguyên có dấu: dùng số âm để biểu diễn nút gốc và số dương để biểu diễn nút không phải gốc, nhờ đó chỉ cần một mảng duy nhất là có thể cài đặt DSU hỗ trợ nén đường đi và gộp theo kích thước.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/misc/code/space-optimization/space-optimization_1.cpp"
    ```

## Bài tập

-   [QOJ 6669 Mapa](https://qoj.ac/problem/6669)
-   [\[SDOI/SXOI2022\] Không nơi lưu trữ (无处存储)](https://www.luogu.com.cn/problem/P8353)

## Tài liệu tham khảo và đọc thêm

1.  Trần Tri Hiên (陈知轩). *Bàn sơ lược về vấn đề tối ưu không gian trong lập trình thi đấu* (浅谈信息学竞赛中的空间优化问题). Luận văn Đội tuyển Quốc gia Trung Quốc 2022.
2.  [Information theory - Wikipedia](https://en.wikipedia.org/wiki/Information_theory)
3.  [Bàn sơ lược về lý thuyết thông tin - Chuyên mục Luogu](https://www.luogu.com.cn/article/i65ca8i5)
