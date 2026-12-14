author: fudonglai, AngelKitty, labuladong

Trang này sẽ giới thiệu sự khác biệt và cách kết hợp giữa thuật toán đệ quy và chia để trị.

## Đệ quy

### Định nghĩa

Đệ quy (Recursion), trong toán học và khoa học máy tính, chỉ phương pháp sử dụng chính hàm đó trong định nghĩa của hàm; trong khoa học máy tính còn đặc biệt chỉ một phương pháp giải quyết vấn đề bằng cách lặp đi lặp lại việc phân rã bài toán thành các bài toán con cùng loại.

### Giới thiệu

Để hiểu đệ quy, trước hết phải hiểu đệ quy là gì.

Tư tưởng cơ bản của đệ quy là một hàm trực tiếp hoặc gián tiếp gọi lại chính nó, biến đổi bài toán ban đầu thành nhiều bài toán con có tính chất giống hệt nhưng quy mô nhỏ hơn. Khi giải, chỉ cần quan tâm làm sao chia bài toán gốc thành các bài toán con thỏa mãn điều kiện, mà không cần quá bận tâm đến việc giải từng bài toán con đó như thế nào.

Dưới đây là một số ví dụ giúp hiểu về đệ quy:

1.  [Đệ quy là gì?](./divide-and-conquer.md)
2.  Làm sao để sắp xếp một dãy số? Đáp: Chia làm hai nửa, sắp xếp nửa bên trái trước rồi sắp xếp nửa bên phải, cuối cùng gộp lại là xong; còn làm sao để sắp xếp bên trái và bên phải, xin vui lòng đọc lại câu này.
3.  Năm nay bạn bao nhiêu tuổi? Đáp: Tuổi năm ngoái cộng thêm một tuổi, tôi sinh năm 1999.
4.  ![Một ví dụ giúp hiểu về đệ quy](images/divide-and-conquer-1.png)

Đệ quy rất phổ biến trong toán học. Ví dụ, định nghĩa chính thức của lý thuyết tập hợp về số tự nhiên là: 1 là một số tự nhiên, mỗi số tự nhiên đều có một số kế sau, và số kế sau này cũng là một số tự nhiên.

Hai đặc trưng quan trọng nhất của code đệ quy: điều kiện dừng và tự gọi lại chính mình. Tự gọi lại là để giải quyết bài toán con, còn điều kiện dừng định nghĩa đáp án cho bài toán con đơn giản nhất.

```cpp
int func(传入数值) {
  if (终止条件) return 最小子问题解;
  return func(缩小规模);
}
```

### Tại sao nên viết đệ quy

1.  Cấu trúc rõ ràng, tính đọc hiểu cao. Ví dụ, cài đặt [Sắp xếp trộn (Merge Sort)](./merge-sort.md) bằng các phương pháp khác nhau:

    === "C++"
        ```cpp
        --8<-- "docs/basic/code/divide-and-conquer/divide-and-conquer_1.cpp:sort"
        ```

    === "Python"
        ```python
        --8<-- "docs/basic/code/divide-and-conquer/divide-and-conquer_1.py:sort"
        ```

    Hàm `merge(a, front, mid, end)` trong cả hai đoạn code đều gộp tại chỗ hai đoạn đóng đã được sắp xếp `[front,mid]` và `[mid+1,end]` của cùng một mảng.

2.  Rèn luyện khả năng phân tích cấu trúc bài toán. Khi phát hiện bài toán có thể phân rã thành các bài toán nhỏ có cấu trúc giống nhau, viết đệ quy nhiều sẽ giúp nhận ra đặc điểm này một cách nhạy bén, từ đó giải quyết vấn đề hiệu quả.

### Nhược điểm của đệ quy

Trong quá trình thực thi chương trình, đệ quy được cài đặt bằng ngăn xếp (stack). Mỗi khi đi vào một lời gọi hàm, ngăn xếp sẽ tăng thêm một tầng stack frame; mỗi khi hàm trả về, ngăn xếp sẽ giảm đi một tầng stack frame. Tuy nhiên ngăn xếp không phải là vô hạn, khi số tầng đệ quy quá lớn sẽ gây ra hậu quả **tràn ngăn xếp (stack overflow)**.

Cài đặt đệ quy có thể cần thêm ngăn xếp lời gọi (call stack), trong khi cài đặt lặp (truy hồi) có thể chỉ sử dụng không gian phụ trợ hằng số. Ví dụ, cho đầu một danh sách liên kết, tính độ dài của nó:

```cpp
// Khung duyệt lặp điển hình
int size(Node *head) {
  int size = 0;
  for (Node *p = head; p != nullptr; p = p->next) size++;
  return size;
}

// Duyệt đệ quy, mỗi tầng xử lý một nút
int size_recursion(Node *head) {
  if (head == nullptr) return 0;
  return size_recursion(head->next) + 1;
}
```

[![So sánh giữa hai cách](images/divide-and-conquer-2.svg)](https://quick-bench.com/q/rZ7jWPmSdltparOO5ndLgmS9BVc)

### Tối ưu hóa đệ quy

Trang chính: [Tối ưu hóa tìm kiếm](../search/opt.md) và [Tìm kiếm có nhớ (Memoization)](../dp/memo.md)

Những cài đặt đệ quy khá sơ khai có thể có số lần đệ quy quá nhiều, dễ bị quá thời gian (TLE). Lúc này cần tối ưu hóa đệ quy.[^ref1]

## Chia để trị

### Định nghĩa

Chia để trị (Divide and Conquer), giải thích theo nghĩa đen là "chia ra để trị", tức là chia một bài toán phức tạp thành hai hay nhiều bài toán con giống hoặc tương tự nhau, cho đến khi bài toán con cuối cùng có thể giải trực tiếp, và nghiệm của bài toán gốc chính là sự hợp nhất nghiệm của các bài toán con.

### Quy trình

Tư tưởng cốt lõi của thuật toán chia để trị chính là "chia ra để trị".

Quy trình đại khái có thể chia thành ba bước: Phân rã -> Giải quyết -> Hợp nhất.

1.  Phân rã bài toán gốc thành các bài toán con có cấu trúc giống nhau;
2.  Sau khi phân rã đến một biên dễ giải quyết nào đó, giải bằng đệ quy;
3.  Hợp nhất nghiệm của các bài toán con thành nghiệm của bài toán gốc.

Các bài toán có thể giải bằng phương pháp chia để trị thường có những đặc điểm sau:

-   Quy mô của bài toán đó khi thu nhỏ đến một mức độ nhất định thì có thể giải quyết một cách dễ dàng.
-   Bài toán đó có thể phân rã thành một số bài toán giống nhau có quy mô nhỏ hơn, tức là bài toán có tính chất cấu trúc con tối ưu (optimal substructure), có thể dùng nghiệm của các bài toán con được phân rã ra để hợp nhất thành nghiệm của bài toán đó.
-   Các bài toán con được phân rã từ bài toán đó độc lập với nhau, tức là giữa các bài toán con không chứa bài toán con chung.

???+ warning "Lưu ý"
    Nếu các bài toán con không độc lập với nhau, thì phương pháp chia để trị sẽ phải giải lặp đi lặp lại các bài toán con chung, tức là làm rất nhiều công việc không cần thiết. Lúc này tuy vẫn có thể dùng chia để trị, nhưng thông thường dùng [Quy hoạch động (DP)](../dp/basic.md) sẽ tốt hơn.

Lấy sắp xếp trộn (merge sort) làm ví dụ. Giả sử tên hàm cài đặt sắp xếp trộn là `merge_sort`. Xác định rõ trách nhiệm của hàm này, đó là **sắp xếp một mảng được truyền vào**. Bài toán này rõ ràng có thể phân rã. Sắp xếp toàn bộ mảng tương đương với việc sắp xếp riêng biệt nửa trái và nửa phải, sau đó gộp chúng lại thành một mảng đã sắp xếp.

```cpp
void merge_sort(一个数组) {
  if (可以很容易处理) return;
  merge_sort(左半个数组);
  merge_sort(右半个数组);
  merge(左半个数组, 右半个数组);
}
```

Truyền cho nó nửa mảng, thì sau khi xử lý xong nửa mảng này đã có thứ tự rồi. Lưu ý rằng `merge_sort` cực kỳ giống với khuôn mẫu duyệt hậu tự (post-order traversal) của cây nhị phân. Bởi vì mô thức của thuật toán chia để trị là **Phân rã -> Giải quyết (chạm đáy) -> Hợp nhất (quay lui)**, phân rã trái phải trước rồi mới xử lý hợp nhất, quay lui chính là rút khỏi ngăn xếp, tức là tương đương với duyệt hậu tự.

Cách cài đặt hàm `merge` giống với việc gộp hai danh sách liên kết đã sắp xếp.

## Điểm cốt lõi

### Điểm cốt lõi khi viết đệ quy

**Hiểu rõ tác dụng của một hàm và tin tưởng rằng nó có thể hoàn thành nhiệm vụ này, tuyệt đối đừng nhảy vào bên trong hàm đó để cố gắng tìm hiểu thêm chi tiết,** nếu không sẽ rơi vào vô vàn chi tiết không thể thoát ra được — bộ não con người đâu thể đẩy bao nhiêu tầng ngăn xếp chứ.

Lấy việc duyệt cây nhị phân làm ví dụ.

```cpp
void traverse(TreeNode* root) {
  if (root == nullptr) return;
  traverse(root->left);
  traverse(root->right);
}
```

Vài dòng code này đã đủ để duyệt bất kỳ cây nhị phân nào. Đối với hàm đệ quy `traverse(root)`, chỉ cần tin rằng đưa cho nó một nút gốc `root` thì nó có thể duyệt toàn bộ cây đó. Vì vậy chỉ cần truyền lần lượt nút con trái và nút con phải của nút này cho hàm đó.

Tương tự mở rộng ra việc duyệt một cây $N$-phân. Cách viết hoàn toàn giống với cây nhị phân. Tuy nhiên, đối với cây $N$-phân, rõ ràng không có khái niệm duyệt trung tự (in-order traversal).

```cpp
void traverse(TreeNode* root) {
  if (root == nullptr) return;
  for (auto child : root->children) traverse(child);
}
```

## Sự khác biệt

### Sự khác biệt giữa đệ quy và duyệt (vét cạn)

Sự khác biệt giữa đệ quy và duyệt nằm ở chỗ: duyệt chia bài toán theo chiều ngang, sau đó lần lượt giải từng bài toán con; còn đệ quy phân rã bài toán theo từng cấp, là sự chia tách theo chiều dọc.

### Sự khác biệt giữa đệ quy và chia để trị

Đệ quy là một kỹ thuật lập trình, một phương thức tư duy để giải quyết vấn đề; thuật toán chia để trị phần lớn dựa trên đệ quy, là một tư tưởng thuật toán để giải quyết các bài toán cụ thể hơn.

## Bài tập ví dụ chi tiết

???+ note "[437. Tổng đường đi III](https://leetcode-cn.com/problems/path-sum-iii/)"
    Cho một cây nhị phân, mỗi nút của nó đều lưu trữ một giá trị số nguyên.
    
    Tìm tổng số đường đi có tổng giá trị bằng một số cho trước.
    
    Đường đi không cần bắt đầu từ nút gốc và cũng không cần kết thúc ở nút lá, nhưng hướng đi phải đi xuống (chỉ có thể đi từ nút cha đến nút con).
    
    Cây nhị phân có không quá 1000 nút, và phạm vi giá trị của các nút là số nguyên trong $[-10^6,10^6]$.
    
    Ví dụ:
    
    ```text
    root = [10,5,-3,3,2,null,11,3,-2,null,1], sum = 8
    
          10
         /  \
        5   -3
       / \    \
      3   2   11
     / \   \
    3  -2   1
    
    Trả về 3. Các đường đi có tổng bằng 8 là:
    
    1.  5 -> 3
    2.  5 -> 2 -> 1
    3. -3 -> 11
    ```
    
    ```cpp
    --8<-- "docs/basic/code/divide-and-conquer/divide-and-conquer_2.h"
    ```

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/basic/code/divide-and-conquer/divide-and-conquer_2.cpp"
    ```

??? note "Phân tích bài toán"
    Đề bài trông có vẻ rất phức tạp, nhưng code lại cực kỳ súc tích.
    
    Trước tiên cần xác định rõ, giải bài toán trên cây bằng đệ quy tất yếu phải duyệt toàn bộ cây, nên khung duyệt cây nhị phân (gọi đệ quy chính hàm đó lần lượt cho cây con trái và cây con phải) tất yếu phải xuất hiện trong hàm chính `pathSum`. Vậy với mỗi nút, nó phải làm gì? Nó phải thống kê xem bản thân nó và cây con của nó chứa bao nhiêu đường đi thỏa mãn điều kiện. Như vậy bài toán này đã được giải quyết.
    
    Theo kỹ thuật đã nói ở trên, dựa vào phân tích vừa rồi để định nghĩa rõ ràng việc mỗi hàm đệ quy cần làm:
    
    Hàm `pathSum`: Cho một nút và một giá trị mục tiêu, trả về tổng số đường đi có tổng bằng giá trị mục tiêu trong cây lấy nút này làm gốc.
    
    Hàm `count`: Cho một nút và một giá trị mục tiêu, trả về tổng số đường đi bắt đầu từ nút đó và có tổng bằng giá trị mục tiêu trong cây lấy nút này làm gốc.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/basic/code/divide-and-conquer/divide-and-conquer_2.cpp"
        ```
    
    Vẫn là câu nói đó: **Hiểu rõ việc mỗi hàm có thể làm, và tin tưởng rằng chúng có thể hoàn thành.**
    
    Tóm lại, hàm `pathSum` cung cấp khung duyệt cây nhị phân, trong quá trình duyệt sẽ gọi hàm `count` tại mỗi nút (ở đây dùng duyệt tiền tự, nhưng duyệt trung tự hay hậu tự cũng được). Hàm `count` cũng là một phép duyệt cây nhị phân, dùng để tìm các đường đi có tổng bằng giá trị mục tiêu bắt đầu từ nút đó.

## Bài tập

-   [Bài tập chuyên đề đệ quy trên LeetCode](https://leetcode.com/explore/learn/card/recursion-i/)
-   [Bài tập chuyên đề thuật toán chia để trị trên LeetCode](https://leetcode.com/tag/divide-and-conquer/)

## Tài liệu tham khảo và chú thích

[^ref1]: [Ghi chép thuật toán của labuladong - Giải thích chi tiết về đệ quy](https://labuladong.gitbook.io/algo/suan-fa-si-wei-xi-lie/di-gui-xiang-jie)
