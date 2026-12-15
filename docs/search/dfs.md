## Giới thiệu

DFS là một khái niệm trong lý thuyết đồ thị, xem chi tiết tại trang [DFS (Lý thuyết đồ thị)](../graph/dfs.md). Trong **thuật toán tìm kiếm**, thuật ngữ này thường chỉ thuật toán sử dụng hàm đệ quy để dễ dàng cài đặt việc duyệt vét cạn, có những điểm tương đồng nhất định với thuật toán DFS trong lý thuyết đồ thị, nhưng không hoàn toàn giống nhau.

## Giải thích

Xét ví dụ sau:

???+ note "Bài tập ví dụ"
    Phân tích số nguyên dương $n$ thành tổng của $3$ số nguyên dương, ví dụ $6=1+2+3$, số đứng sau phải lớn hơn hoặc bằng số đứng trước, in ra tất cả các cách phân tích.

Đối với bài toán này, nếu chưa biết về tìm kiếm thì phải làm thế nào? Tất nhiên là dùng ba vòng lặp lồng nhau, mã nguồn tham khảo như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        for (int i = 1; i <= n; ++i)
          for (int j = i; j <= n; ++j)
            for (int k = j; k <= n; ++k)
              if (i + j + k == n) printf("%d = %d + %d + %d\n", n, i, j, k);
        ```
    
    === "Python"
        ```python
        for i in range(1, n + 1):
            for j in range(i, n + 1):
                for k in range(j, n + 1):
                    if i + j + k == n:
                        print("%d = %d + %d + %d" % (n, i, j, k))
        ```
    
    === "Java"
        ```Java
        for (int i = 1; i < n + 1; i++) {
            for (int j = i; j < n + 1; j++) {
                for (int k = j; k < n + 1; k++) {
                    if (i + j + k == n) System.out.printf("%d = %d + %d + %d%n", n, i, j, k);
                }
            }
        }
        ```

Vậy nếu phân tích thành bốn số nguyên thì sao? Thêm một vòng lặp nữa ư? Thế còn phân tích thành không quá $m$ số nguyên thì sao?

Lúc này ta cần sử dụng đến tìm kiếm đệ quy. Đặc điểm của loại thuật toán tìm kiếm này là chia mục tiêu cần tìm kiếm thành nhiều "tầng", mỗi tầng đưa ra quyết định dựa trên trạng thái của các tầng trước đó, cho đến khi đạt được trạng thái mục tiêu.

Xét bài toán trên, tức là phân tích số nguyên dương $n$ thành tổng của không quá $m$ số nguyên dương, sao cho số đứng sau phải lớn hơn hoặc bằng số đứng trước, và in ra tất cả các cách phân tích.

Giả sử một cách phân tích biểu diễn số nguyên dương $n$ thành tổng của $k$ số nguyên dương $a_1, a_2, \ldots, a_k$. Chia bài toán thành các tầng, tầng thứ $i$ quyết định giá trị $a_i$. Quyết định ở tầng thứ $i$ cần ghi nhận ba biến trạng thái: $n-\sum_{j=1}^{i-1}{a_j}$, biểu thị tổng của tất cả các số nguyên dương phía sau; $a_{i-1}$, biểu thị số nguyên dương ở tầng trước đó, nhằm đảm bảo dãy số nguyên dương không giảm; và $i$, nhằm đảm bảo ta in ra tối đa $m$ số nguyên dương. Để lưu lại cách phân tích, ta dùng mảng `arr`, phần tử thứ $i$ biểu thị $a_i$. Lưu ý rằng `arr` thực chất là một ngăn xếp có độ dài $i-1$.

Mã nguồn như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        int m, arr[103];  // arr dùng để lưu cách phân tích
        
        void dfs(int n, int i, int a) {
          if (n == 0) {
            for (int j = 1; j <= i - 1; ++j) printf("%d ", arr[j]);
            printf("\n");
          }
          if (i <= m) {
            for (int j = a; j <= n; ++j) {
              arr[i] = j;
              dfs(n - j, i + 1, j);  // Hãy suy nghĩ kỹ ý nghĩa của dòng này.
            }
          }
        }
        
        // Hàm main
        scanf("%d%d", &n, &m);
        dfs(n, 1, 1);
        ```
    
    === "Python"
        ```python
        arr = [0] * 103  # arr dùng để lưu cách phân tích
        
        
        def dfs(n, i, a):
            if n == 0:
                print(arr[1:i])
            if i <= m:
                for j in range(a, n + 1):
                    arr[i] = j
                    dfs(n - j, i + 1, j)  # Hãy suy nghĩ kỹ ý nghĩa của dòng này.
        
        
        # Hàm main
        n, m = map(int, input().split())
        dfs(n, 1, 1)
        ```
    
    === "Java"
        ```Java
        static int m;
        
        // arr dùng để lưu cách phân tích
        static int[] arr = new int[103];
        
        public static void dfs(int n, int i, int a) {
            if (n == 0) {
                for (int j = 1; j <= i - 1; j++) System.out.printf("%d ", arr[j]);
                System.out.println();
            }
            if (i <= m) {
                for (int j = a; j <= n; ++j) {
                    arr[i] = j;
                    dfs(n - j, i + 1, j); // Hãy suy nghĩ kỹ ý nghĩa của dòng này.
                }
            }
        }
        
        // Hàm main
        final int N = new Scanner(System.in).nextInt();
        m = new Scanner(System.in).nextInt();
        dfs(N, 1, 1);
        ```

## Bài tập ví dụ

???+ note "[Luogu P1706 Bài toán hoán vị toàn phần](https://www.luogu.com.cn/problem/P1706)"
    ```cpp
    --8<-- "docs/search/code/dfs/dfs_1.cpp"
    ```
