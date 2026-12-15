author: Early0v0, frank-xjh, Great-designer, ksyx, qiqistyle, Tiphereth-A , Saisyc, shuzhouliu, Xeonacid, xyf007

Trang này sẽ giới thiệu ngắn gọn về thuật toán duyệt (vét cạn).

## Giới thiệu

Duyệt (Enumerate) là một chiến lược giải quyết vấn đề dựa trên các kiến thức đã có để đoán đáp án.

Tư tưởng của phương pháp duyệt là liên tục phỏng đoán, thử lần lượt từ tập hợp các khả năng có thể xảy ra, sau đó kiểm tra xem điều kiện của bài toán có được thỏa mãn hay không.

## Các điểm chính

### Xác định không gian nghiệm

Xây dựng mô hình toán học ngắn gọn.

Khi duyệt cần suy nghĩ rõ: các trường hợp có thể xảy ra là gì? Cần duyệt những yếu tố nào?

### Thu hẹp không gian duyệt

Phạm vi duyệt là gì? Có cần thiết phải duyệt tất cả mọi thứ không?

Khi giải quyết vấn đề bằng phương pháp duyệt, nhất định phải suy nghĩ kỹ hai điều này, nếu không sẽ gây ra chi phí thời gian không cần thiết.

### Chọn thứ tự duyệt phù hợp

Đánh giá tùy theo đề bài. Ví dụ, nếu đề bài yêu cầu tìm số nguyên tố lớn nhất thỏa mãn điều kiện, thì hiển nhiên duyệt từ lớn đến nhỏ sẽ phù hợp hơn.

## Bài tập ví dụ

Dưới đây là một ví dụ về việc sử dụng phương pháp duyệt để giải bài toán và tối ưu phạm vi duyệt.

??? note "Bài tập ví dụ"
    Cho một mảng có tất cả các phần tử đôi một khác nhau và đều khác $0$. Hãy tìm số lượng cặp số có thứ tự trong mảng có tổng bằng $0$.

??? note "Ý tưởng giải"
    Đoạn mã duyệt hai số có thể viết ra rất dễ dàng.
    
    === "C++"
        ```cpp
        for (int i = 0; i < n; ++i)
          for (int j = 0; j < n; ++j)
            if (a[i] + a[j] == 0) ++ans;
        ```
    
    === "Python"
        ```python
        for i in range(n):
            for j in range(n):
                if a[i] + a[j] == 0:
                    ans += 1
        ```
    
    === "Java"
        ```java
        for (int i = 0; i < n; ++i)
          for (int j = 0; j < n; ++j)
            if (a[i] + a[j] == 0) ++ans;
        ```
    
    Hãy xem cách tối ưu phạm vi duyệt. Nếu $(a_i,a_j)$ thỏa mãn điều kiện, thì $(a_j,a_i)$ cũng thỏa mãn điều kiện; hơn nữa vì các phần tử đều khác $0$, khi thỏa mãn điều kiện chắc chắn phải có $i\ne j$. Do đó ta có thể chỉ duyệt $j<i$, sao cho mỗi cặp không có thứ tự chỉ được thống kê một lần, sau đó nhân kết quả với $2$ để thu được số cặp có thứ tự. Mã nguồn như sau:
    
    === "C++"
        ```cpp
        for (int i = 0; i < n; ++i)
          for (int j = 0; j < i; ++j)
            if (a[i] + a[j] == 0) ++ans;
        ans *= 2;
        ```
    
    === "Python"
        ```python
        for i in range(n):
            for j in range(i):
                if a[i] + a[j] == 0:
                    ans += 1
        ans *= 2
        ```
    
    === "Java"
        ```java
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
                if (a[i] + a[j] == 0) ++ans;
        ans *= 2;
        ```
    
    Không khó để nhận thấy ở đây phạm vi duyệt của $j$ đã được giảm bớt, làm giảm chi phí thời gian của đoạn mã này.
    
    Trên cơ sở đó, chúng ta có thể tối ưu hơn nữa.
    
    Có nhất thiết phải duyệt cả hai số hay không? Sau khi duyệt một trong hai số, điều kiện của bài toán đã xác định điều kiện cho yếu tố còn lại (số kia); nếu tìm được một cách để kiểm tra trực tiếp xem số mà đề bài yêu cầu có tồn tại hay không, ta có thể tiết kiệm được thời gian duyệt số thứ hai. Nâng cao hơn, nếu giới hạn dữ liệu cho phép, chúng ta có thể sử dụng bucket[^1] để ghi lại các số đã đi qua.
    
    === "C++"
        ```cpp
        --8<-- "docs/basic/code/enumerate/enumerate_1.cpp"
        ```
    
    === "Python"
        ```python
        met = [False] * (MAXN * 2 + 1)
        for i in range(n):
            if met[MAXN - a[i]]:
                ans += 1
            met[a[i] + MAXN] = True
        ans *= 2
        ```
    
    === "Java"
        ```java
        boolean[] met = new boolean[MAXN * 2 + 1];
        for (int i = 0; i < n; ++i) {
            if (met[MAXN - a[i]]) ++ans;
            met[MAXN + a[i]] = true;
        }
        ans *= 2;
        ```

### Phân tích độ phức tạp

-   Phân tích độ phức tạp thời gian: Chỉ cần duyệt qua mảng $a$ một lượt là có thể hoàn thành yêu cầu bài toán; khi $n$ đủ lớn, độ phức tạp thời gian là $O(n)$.
-   Phân tích độ phức tạp không gian: $O(n+\max\{|x|:x\in a\})$.

## Bài tập

-   [2811: Bài toán tắt đèn - OpenJudge](http://bailian.openjudge.cn/practice/2811/)

## Tài liệu tham khảo và chú thích

[^1]: [Sắp xếp theo thùng (Bucket Sort)](../basic/bucket-sort.md), [Bài toán phần tử chiếm đa số](../misc/main-element.md#thuật-toán-ngoại-tuyến-offline) và [Giải thích về cấu trúc dữ liệu bucket trên Stack Overflow](https://stackoverflow.com/questions/42399355/what-is-a-bucket-or-double-bucket-data-structure) (tiếng Anh)
