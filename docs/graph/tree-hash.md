Khi kiểm tra xem một số cây có đẳng cấu với nhau hay không, chúng ta thường chuyển các cây này thành giá trị Hash để lưu trữ nhằm giảm độ phức tạp.

Hash cây rất linh hoạt và có thể thiết kế theo nhiều cách khác nhau; tuy nhiên, nếu thiết kế tùy tiện thì rất dễ bị sai hoặc bị đánh sập (hack). Dưới đây xin giới thiệu một phương pháp dễ cài đặt và khó bị đánh sập.

## Phương pháp

Phương pháp này cần một hàm Hash cho đa tập hợp (multiset). Giá trị Hash của cây con gốc tại một nút chính là giá trị Hash của đa tập hợp gồm các giá trị Hash của những cây con gốc tại tất cả các nút con của nó, tức là:

$$
h_x = f(\{ h_i \mid i \in son(x) \})
$$

Trong đó $h_x$ biểu diễn giá trị Hash của cây con gốc $x$, còn $f$ là hàm Hash của đa tập hợp.

Lấy hàm Hash được sử dụng trong mã nguồn làm ví dụ:

$$
f(S) = \left( c + \sum_{x \in S} g(x) \right) \bmod m
$$

Trong đó $c$ là hằng số, thông thường chỉ cần dùng $1$. $m$ là modulo, thường dùng $2^{32}$ hoặc $2^{64}$ để tràn số tự nhiên, hoặc cũng có thể dùng một số nguyên tố lớn. $g$ là ánh xạ từ số nguyên sang số nguyên; trong mã nguồn sử dụng xor shift, ngoài ra cũng có thể chọn các hàm khác, nhưng không khuyến khích dùng đa thức. Để phòng trường hợp người ra đề cố tình tạo test đánh vào xor hash, có thể XOR thêm một hằng số ngẫu nhiên trước và sau khi ánh xạ.

Cách Hash này rất dễ viết. Nếu cần đổi gốc, ở lần DP thứ hai chỉ cần trừ đi giá trị Hash của cây con là được.

## Bài tập ví dụ

### [UOJ #763. Hash cây](https://uoj.ac/problem/763)

Đây là một bài mẫu cơ bản. Không cần nói nhiều, chỉ cần chạy một lần DFS với gốc là $1$.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-hash/tree-hash_1.cpp"
    ```

### [\[BJOI2015\] Đẳng cấu cây](https://www.luogu.com.cn/problem/P5043)

Đẳng cấu được nhắc đến trong bài này là của cây không gốc, trong khi phương pháp giới thiệu ở trên áp dụng cho cây có gốc. Do đó, hai cây không gốc đẳng cấu chỉ có cùng giá trị Hash khi chọn cùng một gốc tương ứng. Vì giới hạn dữ liệu khá nhỏ, ta có thể duyệt trâu để tính giá trị Hash khi chọn từng đỉnh làm gốc, sau đó sắp xếp rồi so sánh.

Nếu giới hạn dữ liệu lớn hơn, ta cũng có thể sử dụng DP đổi gốc, duyệt cây hai lần để tính giá trị Hash khi chọn mỗi đỉnh làm gốc. Ta còn có thể tận dụng hàm Hash đa tập hợp ở trên: lưu giá trị Hash khi chọn từng đỉnh làm gốc vào một đa tập hợp, rồi tính giá trị Hash của đa tập hợp đó để so sánh (Cách làm 1).

Ngoài ra, có thể tìm trọng tâm để tối ưu độ phức tạp. Một cây có tối đa hai trọng tâm, ta chỉ cần tính giá trị Hash khi chọn nó (hoặc cả hai) làm gốc. Tiếp theo, có thể so sánh riêng lẻ các giá trị Hash này (Cách làm 2), hoặc khi có một trọng tâm thì lấy giá trị Hash của nó làm giá trị Hash cho cả cây, còn khi có hai trọng tâm thì lấy giá trị nhỏ hơn (hoặc lớn hơn) trong hai giá trị đó.

??? note "Cách làm 1"
    ```cpp
    --8<-- "docs/graph/code/tree-hash/tree-hash_2.cpp"
    ```

??? note "Cách làm 2"
    ```cpp
    --8<-- "docs/graph/code/tree-hash/tree-hash_3.cpp"
    ```

### [HDU 6647 Bracket Sequences on Tree](https://acm.hdu.edu.cn/showproblem.php?pid=6647)

Đề bài yêu cầu đếm số lượng dãy ngoặc phân biệt có thể tạo ra khi duyệt một cây không gốc.

Trước tiên có thể nhận thấy rằng, hai cây có gốc không đẳng cấu chắc chắn không thể sinh ra cùng một dãy ngoặc. Ta xét trước số lượng dãy ngoặc phân biệt có thể tạo ra khi duyệt một cây có gốc: giả sử gốc của cây con đang xét là $u$, gọi $f(u)$ là số cách của cây con này. Khi bắt đầu duyệt xuống từ $u$, thứ tự chọn các nhánh con có thể tùy ý, tạo ra $|son(u)|!$ hoán vị; khi duyệt mỗi nút con $v$, trong cây con của $v$ có $f(v)$ cách, do đó ta có $f(u)=|son(u)|! \cdot \prod_{v \in son(u)} f(v)$. Tuy nhiên, các cây con đẳng cấu sẽ tạo ra sự trùng lặp, nên $f(u)$ cần chia cho tích giai thừa số lần xuất hiện của mỗi loại cây con phân biệt, tương tự như hoán vị của đa tập hợp.

Thông qua phép DP trên, ta có thể tính được số cách tại nút gốc. Sau đó dùng DP đổi gốc, truyền giá trị Hash và thông tin số cách từ nút cha sang nút con, ta có thể tính được giá trị Hash và số cách khi chọn mỗi nút làm gốc. Mỗi loại cây con khác nhau chỉ cần đếm một lần.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-hash/tree-hash_4.cpp"
    ```

## Tài liệu tham khảo

Phương pháp Hash trong bài được tham khảo và mở rộng từ bài viết [一种好写且卡不掉的树哈希](https://peehs-moorhsum.blog.uoj.ac/blog/7891).
