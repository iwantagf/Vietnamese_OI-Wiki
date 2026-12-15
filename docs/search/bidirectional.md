author: FFjet, ChungZH, frank-xjh, hsfzLZH1, Xarfa, AndrewWayne, hcx1204

Trang này sẽ giới thiệu ngắn gọn hai thuật toán tìm kiếm hai chiều: "Tìm kiếm hai chiều đồng thời" và "Meet in the middle".

## Tìm kiếm hai chiều đồng thời

### Định nghĩa

Ý tưởng cơ bản của tìm kiếm hai chiều đồng thời là bắt đầu [BFS](./bfs.md) hoặc [DFS](./dfs.md) đồng thời từ điểm xuất phát và điểm đích trên đồ thị trạng thái.

Nếu phát hiện hai đầu tìm kiếm gặp nhau, có thể coi là đã thu được lời giải khả thi.

### Quy trình

Các bước của BFS hai chiều:

```text
Đưa nút bắt đầu và nút đích vào hàng đợi q
Đánh dấu nút bắt đầu là 1
Đánh dấu nút đích là 2
while (hàng đợi q không rỗng)
{
  Mở rộng s nút mới từ q.front()
  
  Nếu nút mới mở rộng đã được đánh dấu bằng số khác
    Thì biểu thị hai đầu tìm kiếm đã gặp nhau
    Thì kết thúc vòng lặp
  
  Nếu s nút mới được mở rộng từ nút bắt đầu
    Thì đánh dấu s nút này là 1 và đưa vào hàng đợi q
  
  Nếu s nút mới được mở rộng từ nút đích
    Thì đánh dấu s nút này là 2 và đưa vào hàng đợi q
}
```

### Bài tập ví dụ

???+ note "Bài tập ví dụ [Bài toán 8 chữ số](https://www.luogu.com.cn/problem/P1379)"
    Trên bàn cờ $3\times 3$, đặt tám quân cờ, trên mỗi quân cờ ghi một chữ số từ $1$ đến $8$. Trên bàn cờ có chừa một ô trống, ô trống được biểu diễn bằng $0$. Các quân cờ xung quanh ô trống có thể di chuyển vào ô trống. Bài toán cần giải là: cho một bố cục ban đầu (trạng thái ban đầu) và một bố cục mục tiêu (để bài toán đơn giản, đặt trạng thái mục tiêu là $123804765$), tìm một cách di chuyển với ít bước nhất để chuyển từ bố cục ban đầu sang bố cục mục tiêu.

??? note "Ý tưởng giải bài"
    Rất dễ nghĩ ra cách dùng BFS vét cạn. Bài này dùng BFS vét cạn cũng sẽ không bị quá thời gian (TLE). Tuy nhiên ở đây ta lấy nó làm bài tập ví dụ cho tìm kiếm hai chiều đồng thời. Có thể thực hiện luân phiên hai BFS, lần lượt tìm kiếm xuôi từ trạng thái xuất phát và tìm kiếm ngược từ trạng thái đích, giúp thu hẹp đáng kể cây tìm kiếm. Khi một trong hai BFS tìm ra trạng thái mà BFS kia đã tìm thấy, ta thu được đáp án.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/search/code/bidirectional/bidirectional_1.cpp"
    ```

## Meet in the middle

???+ warning "Warning"
    Phần này không giới thiệu về [**Tìm kiếm nhị phân**](../basic/binary.md) (một tên dịch khác của tìm kiếm nhị phân là "Tìm kiếm chia đôi").

### Giới thiệu

Thuật toán Meet in the middle không có tên dịch chính thức, các cách dịch phổ biến là "Tìm kiếm chia đôi", "Tìm kiếm hai chiều" hoặc "Gặp nhau ở giữa".

Thuật toán này phù hợp với trường hợp dữ liệu đầu vào nhỏ, nhưng chưa đủ nhỏ để có thể trực tiếp dùng tìm kiếm vét cạn.

### Quy trình

Ý tưởng chính của thuật toán Meet in the middle là chia toàn bộ quá trình tìm kiếm thành hai nửa, tìm kiếm riêng rẽ từng nửa, cuối cùng gộp kết quả của hai nửa lại.

### Tính chất

Độ phức tạp của tìm kiếm vét cạn thường là cấp số mũ, còn sau khi chuyển sang dùng thuật toán meet in the middle thì số mũ của độ phức tạp có thể giảm đi một nửa, tức là giảm độ phức tạp từ $O(a^b)$ xuống còn $O(a^{b/2})$.

### Bài tập ví dụ

???+ note "Bài tập ví dụ [「USACO09NOV」Đèn Lights](https://www.luogu.com.cn/problem/P2962)"
    Có $n$ chiếc đèn, mỗi chiếc đèn được nối với một số chiếc đèn khác, trên mỗi chiếc đèn đều có một công tắc; nếu nhấn công tắc trên một chiếc đèn, trạng thái bật/tắt của chiếc đèn này cùng tất cả các chiếc đèn nối với nó đều sẽ thay đổi. Ban đầu tất cả các đèn đều tắt, bạn cần bật sáng tất cả các đèn, tìm số lần nhấn công tắc ít nhất.
    
    $1\le n\le 35$.

??? note "Ý tưởng giải bài"
    Nếu bài này dùng DFS vét cạn để tìm trạng thái bật tắt đèn, độ phức tạp thời gian sẽ là $O(2^{n})$, hiển nhiên bị quá thời gian. Tuy nhiên, nếu dùng meet in the middle, độ phức tạp thời gian có thể được tối ưu xuống còn $O(n2^{n/2})$. Meet in the middle cho phép chúng ta tìm một nửa trạng thái trước, tức là tìm các trạng thái có thể đạt được khi chỉ sử dụng các công tắc có số hiệu từ $1$ đến $\mathrm{mid}$, sau đó tìm các trạng thái có thể đạt được khi chỉ sử dụng nửa công tắc còn lại. Nếu các đèn được bật ở nửa đầu và nửa sau bù trừ cho nhau, gộp hai phần này lại sẽ thu được một phương án bật sáng toàn bộ đèn. Khi cài đặt cụ thể, có thể lưu trạng thái của nửa đầu cùng số lần nhấn công tắc ít nhất để đạt được mỗi trạng thái vào trong `map`; khi tìm kiếm nửa sau, mỗi khi tìm ra một phương án, ta gộp nó với phương án bù trừ ở phần đầu để cập nhật đáp án.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/search/code/bidirectional/bidirectional_2.cpp"
    ```

## Liên kết ngoài

-   [What is meet in the middle algorithm w.r.t. competitive programming? - Quora](https://www.quora.com/What-is-meet-in-the-middle-algorithm-w.r.t.-competitive-programming)
-   [Meet in the Middle Algorithm - YouTube](https://www.youtube.com/watch?v=57SUNQL4JFA)
