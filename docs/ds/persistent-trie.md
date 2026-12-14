## Giới thiệu

Trie bền bỉ (Persistent Trie) có cách cài đặt tương tự như cây phân đoạn bền bỉ (Persistent Segment Tree), tức là mỗi lần chỉ sửa đổi các nút mới thêm hoặc có giá trị thay đổi, đồng thời giữ lại các nút không thay đổi, nối cạnh dựa trên phiên bản trước đó, sao cho cuối cùng khi duyệt từ gốc của cây Trie ở mỗi phiên bản đều có thể tách ra một cây Trie hoàn chỉnh và chứa đầy đủ thông tin.

Trong phần lớn các bài toán Trie bền bỉ, Trie đều xuất hiện dưới dạng [01-Trie](../string/trie.md#duy-trì-cực-trị-xor).

??? note "Bài tập ví dụ [Tổng XOR lớn nhất](https://www.luogu.com.cn/problem/P4735)"
    Duy trì các thao tác sau trên một mảng $a$ có độ dài $n$:
    
    1.  Thêm một số $x$ vào cuối mảng, độ dài $n$ của mảng tăng thêm $1$.
    2.  Cho đoạn truy vấn $[l,r]$ và một giá trị $k$, tìm giá trị lớn nhất của $k \oplus \bigoplus^{n}_{i=p} a_i$ khi $l\le p\le r$.

## Quá trình

Việc tìm giá trị này có thể hơi phức tạp, sử dụng phương pháp xử lý phép XOR liên tiếp thường dùng, đặt $s_x=\bigoplus_{i=1}^x a_i$, khi đó biểu thức ban đầu tương đương với $s_{p-1}\oplus s_n\oplus k$. Nhận thấy $s_n \oplus k$ không đổi trong quá trình truy vấn, truy vấn của bài toán trở thành tìm giá trị lớn nhất khi XOR với hằng số ($s_n\oplus k$) trong đoạn $[l-1,r-1]$.

Tiếp tục theo hướng suy nghĩ tương tự cây phân đoạn bền bỉ, xét mỗi lần truy vấn đều truy vấn toàn bộ đoạn. Chúng ta chỉ cần dựng một cây Trie cho đoạn này, thêm từng số trong đoạn vào cây Trie đó; khi truy vấn, cố gắng nhảy về phía nhánh khác với bit hiện tại.

Để truy vấn trên đoạn, chỉ cần vận dụng tư tưởng mảng cộng dồn và mảng hiệu, lấy hai cây Trie tiền tố (tức là hai phiên bản lịch sử khi thêm các số theo thứ tự) trừ cho nhau là thu được cây Trie của đoạn đó. Đồng thời áp dụng tư tưởng cấp phát nút động, không thêm các nút chưa được tính toán để giảm mức tiêu thụ bộ nhớ.

```cpp
--8<-- "docs/ds/code/persistent-trie/persistent-trie_1.cpp"
```
