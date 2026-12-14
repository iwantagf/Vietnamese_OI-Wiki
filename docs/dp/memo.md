## Định nghĩa

Tìm kiếm có nhớ (Memoization) là một phương pháp cài đặt tìm kiếm giúp tránh duyệt lại cùng một trạng thái nhiều lần bằng cách lưu lại thông tin của các trạng thái đã được duyệt qua.

Vì tìm kiếm có nhớ đảm bảo mỗi trạng thái chỉ được truy cập một lần, nên đây cũng là một cách cài đặt phổ biến của Quy hoạch động (DP).

## Giới thiệu

???+ note "[\[NOIP2005\] Hái thuốc](https://www.luogu.com.cn/problem/P1048)"
    Trong hang động có $M$ cây thuốc khác nhau, để hái mỗi cây cần một khoảng thời gian $t_i$, và mỗi cây cũng có giá trị riêng $v_i$. Cho bạn một khoảng thời gian $T$, trong khoảng thời gian này, bạn có thể hái một số cây thuốc. Hãy làm cho tổng giá trị các cây thuốc hái được là lớn nhất.
    
    $1 \leq T \leq 10^3$, $1 \leq t_i,v_i,M \leq 100$

### Cách làm [DFS](../search/dfs.md) ngây thơ

Một cách làm ngây thơ dễ cài đặt là: khi tìm kiếm, ta ghi nhận ba tham số gồm chỉ số vật phẩm hiện tại, thời gian còn lại và giá trị đã thu được, sau đó duyệt hai lựa chọn có chọn vật phẩm hiện tại hay không để chuyển sang trạng thái tương ứng.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        --8<-- "docs/dp/code/memo/memo_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/dp/code/memo/memo_1.py"
        ```

Độ phức tạp thời gian của cách làm này là hàm mũ, không thể vượt qua bài toán này.

### Tối ưu hóa

Tại sao cách làm trên lại kém hiệu quả? Bởi vì quá trình tìm kiếm sẽ truy cập cùng một trạng thái nhiều lần.

Sau mỗi lần truy vấn xong một trạng thái, nếu lưu lại thông tin của nó thì khi truy cập lại ta có thể dùng trực tiếp luôn, từ đó tránh được việc tính toán lặp lại. Điều này tận dụng triệt để đặc điểm có nhiều bài toán con gối nhau trong quy hoạch động, thuộc tư tưởng «nhớ lại» (memoization) đánh đổi không gian lấy thời gian.

Trong bài này, trên nền tảng DFS ngây thơ, ta có thể thêm mảng `mem` để ghi lại giá trị trả về của mỗi `dfs(pos,tleft)`. Ban đầu đặt mọi giá trị trong `mem` thành `-1` (biểu thị chưa được giải). Mỗi khi cần truy cập một trạng thái, nếu giá trị tương ứng trong `mem` là `-1` thì đệ quy vào trạng thái đó. Ngược lại, chỉ cần sử dụng trực tiếp giá trị đã lưu trong `mem`.

Như vậy có thể đảm bảo mỗi trạng thái chỉ được truy cập đúng một lần, do đó độ phức tạp thời gian của thuật toán này là $O(TM)$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        --8<-- "docs/dp/code/memo/memo_2.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/dp/code/memo/memo_2.py"
        ```

## Mối liên hệ và sự khác biệt với truy hồi

Khi giải các bài toán quy hoạch động, tìm kiếm có nhớ và truy hồi sử dụng cùng một cách biểu diễn trạng thái và chuyển trạng thái tương tự nhau, vì vậy hình thức mã nguồn rất giống nhau và độ phức tạp thời gian thường cũng như nhau.

Dưới đây là mã nguồn truy hồi (để tiện đối chiếu, không sử dụng tối ưu mảng trượt), có thể thấy hình thức của hai cách cài đặt khá tương đồng.

```cpp
--8<-- "docs/dp/code/memo/memo_3.cpp"
```

Khi giải bài toán quy hoạch động, cả tìm kiếm có nhớ và truy hồi đều đảm bảo giải mỗi trạng thái tối đa một lần. Cách cài đặt của cả hai hơi khác nhau: truy hồi thiết lập một thứ tự truy cập rõ ràng để tránh truy cập lặp lại; tìm kiếm có nhớ tuy không quy định rõ thứ tự truy cập, nhưng sẽ đánh dấu các trạng thái đã thăm để đạt được cùng mục đích đó.

So với truy hồi, vì không cần quy định rõ thứ tự truy cập, tìm kiếm có nhớ đôi khi có độ khó cài đặt thấp hơn truy hồi và có thể xử lý các trường hợp biên khá thuận tiện; đây là một ưu thế lớn của tìm kiếm có nhớ. Tuy nhiên, đồng thời tìm kiếm có nhớ khó áp dụng các tối ưu như mảng trượt, và do có đệ quy nên hiệu năng chạy sẽ thấp hơn truy hồi. Vì vậy cần tùy theo từng bài toán để lựa chọn cách cài đặt phù hợp hơn.

## Cách viết tìm kiếm có nhớ

### Phương pháp 1

1.  Viết ra trạng thái và công thức DP của bài toán
2.  Dựa vào chúng để viết hàm dfs
3.  Thêm mảng ghi nhớ

Ví dụ:

$dp_{i} = \max\{dp_{j}+1\}\quad (1 \leq j < i \land a_{j}<a_{i})$ (Dãy con tăng dài nhất)

Chuyển thành

=== "C++"
    ```cpp
    int dfs(int i) {
      if (mem[i] != -1) return mem[i];
      int ret = 1;
      for (int j = 1; j < i; j++)
        if (a[j] < a[i]) ret = max(ret, dfs(j) + 1);
      return mem[i] = ret;
    }
    
    int main() {
      memset(mem, -1, sizeof(mem));
      // Lược bỏ phần nhập dữ liệu
      int ret = 0;
      for (int j = 1; j <= n; j++) {
        ret = max(ret, dfs(j));
      }
      cout << ret << endl;
    }
    ```

=== "Python"
    ```python
    def dfs(i):
        if mem[i] != -1:
            return mem[i]
        ret = 1
        for j in range(1, i):
            if a[j] < a[i]:
                ret = max(ret, dfs(j) + 1)
        mem[i] = ret
        return mem[i]
    ```

### Phương pháp 2

1.  Viết chương trình tìm kiếm vét cạn cho bài toán (tốt nhất là [dfs](../search/dfs.md))
2.  Chuyển hàm dfs này thành dạng dfs «không cần biến bên ngoài»
3.  Thêm mảng ghi nhớ

Ví dụ: bài toán «Hái thuốc» trong bài viết này