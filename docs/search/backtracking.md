Trang này sẽ giới thiệu ngắn gọn về khái niệm và ứng dụng của phương pháp quay lui (backtracking).

## Giới thiệu

Phương pháp quay lui là một kỹ thuật thường được sử dụng trong [Tìm kiếm theo chiều sâu (DFS)](./dfs.md) và [Tìm kiếm theo chiều rộng (BFS)](./bfs.md).

Bản chất của nó là: đi không thông thì quay lại.

## Quy trình

1.  Xây dựng cây không gian;

2.  Duyệt;

3.  Nếu gặp điều kiện biên, tức không tiếp tục tìm kiếm xuống dưới nữa mà chuyển sang tìm kiếm nhánh khác;

4.  Đạt đến điều kiện mục tiêu, xuất ra kết quả.

## Bài tập ví dụ

???+ example "[USACO 1.5.4 Checker Challenge](https://www.luogu.com.cn/problem/P1219)"
    Hiện có một bàn cờ nhảy $6 \times 6$ như sau, có sáu quân cờ được đặt lên bàn cờ sao cho trên mỗi hàng, mỗi cột, và mỗi đường chéo (bao gồm cả hai đường chéo chính) có tối đa một quân cờ.
    
    ```plain
    0   1   2   3   4   5   6
      -------------------------
    1 |   | O |   |   |   |   |
      -------------------------
    2 |   |   |   | O |   |   |
      -------------------------
    3 |   |   |   |   |   | O |
      -------------------------
    4 | O |   |   |   |   |   |
      -------------------------
    5 |   |   | O |   |   |   |
      -------------------------
    6 |   |   |   |   | O |   |
      -------------------------
    ```
    
    Cách bố trí ở trên có thể được mô tả bằng dãy $\{2,4,6,1,3,5\}$, số thứ $i$ biểu thị có một quân cờ ở cột $a_i$ của hàng thứ $i$, như sau:
    
    Số hiệu hàng $i$: $\{1,2,3,4,5,6\}$
    
    Số hiệu cột $a_i$: $\{2,4,6,1,3,5\}$
    
    Đây chỉ là một phương án đặt quân cờ nhảy. Hãy viết một chương trình tìm tất cả các phương án và xuất chúng theo cách biểu diễn dãy như trên, sắp xếp theo thứ tự từ điển. Bạn chỉ cần xuất $3$ lời giải đầu tiên và xuất tổng số lượng lời giải ở dòng cuối cùng. Lưu ý đặc biệt: bạn cần tối ưu hóa chương trình để đảm bảo hiệu suất khi kích thước bàn cờ lớn hơn.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/search/code/backtracking/backtracking_1.cpp"
    ```

???+ example "[Mê cung](https://www.luogu.com.cn/problem/P1605)"
    Hiện có một mê cung kích thước $N \times M$, trong mê cung có $T$ chướng ngại vật, không thể đi qua các vị trí có chướng ngại vật. Cho tọa độ điểm xuất phát và tọa độ điểm đích, mỗi ô vuông đi qua tối đa một lần, hỏi có bao nhiêu cách đi từ tọa độ điểm xuất phát đến tọa độ điểm đích. Trong mê cung có bốn cách di chuyển: lên, xuống, trái, phải, mỗi lần chỉ được di chuyển một ô vuông. Dữ liệu đảm bảo không có chướng ngại vật tại điểm xuất phát.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/search/code/backtracking/backtracking_2.cpp"
    ```
