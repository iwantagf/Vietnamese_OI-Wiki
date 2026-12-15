Trang này sẽ giới thiệu ngắn gọn bài toán khớp string và các cách giải của nó.

## Bài toán khớp string { #bài-toán-khớp-xâu }

### Định nghĩa

Còn gọi là khớp mẫu (pattern matching). Bài toán có thể được tóm tắt là «Cho hai string $S$ và $T$, tìm substring $T$ trong string chính $S$». String $T$ được gọi là string mẫu (pattern).

### Phân loại

-   Khớp đơn string: Cho một string mẫu và một string cần khớp, tìm tất cả các vị trí xuất hiện của string mẫu trong string cần khớp.
-   Khớp đa string: Cho nhiều string mẫu và một string cần khớp, tìm tất cả các vị trí xuất hiện của các string mẫu này trong string cần khớp.
    -   Khi có nhiều string cần khớp, có thể nối trực tiếp chúng lại để xử lý như một string cần khớp duy nhất.
    -   Có thể xử lý trực tiếp như khớp đơn string, nhưng hiệu quả không đủ cao.
-   Các loại khác: Ví dụ như khớp một hậu tố bất kỳ của một string, khớp một hậu tố bất kỳ của nhiều string……

## Cách làm vét cạn

Gọi tắt là thuật toán BF (Brute Force). Ý tưởng cơ bản của thuật toán này là bắt đầu so sánh ký tự đầu tiên của string chính $S$ với ký tự đầu tiên của string mẫu $T$; nếu bằng nhau thì tiếp tục so sánh các ký tự kế tiếp của cả hai; ngược lại, string mẫu $T$ quay lùi về ký tự đầu tiên, so sánh lại với ký tự thứ hai của string chính $S$. Cứ lặp lại như vậy cho đến khi tất cả các ký tự trong $S$ hoặc $T$ được so sánh xong.

### Cài đặt

=== "C++"
    ```cpp
    /*
     * s: xâu chính cần khớp
     * t: xâu mẫu
     * n: độ dài của xâu chính
     * m: độ dài của xâu mẫu
     */
    std::vector<int> match(char *s, char *t, int n, int m) {
      std::vector<int> ans;
      int i, j;
      for (i = 0; i < n - m + 1; i++) {
        for (j = 0; j < m; j++) {
          if (s[i + j] != t[j]) break;
        }
        if (j == m) ans.push_back(i);
      }
      return ans;
    }
    ```

=== "Python"
    ```python
    def match(s, t, n, m):
        if m < 1:
            return []
    
        ans = []
        for i in range(0, n - m + 1):
            for j in range(0, m):
                if s[i + j] != t[j]:
                    break
            else:
                ans.append(i)
        return ans
    ```

### Độ phức tạp thời gian

Đặt $n$ là độ dài của string chính, $m$ là độ dài của string mẫu. Mặc định $m\ll n$.

Khi thuật toán BF khớp thành công, trong trường hợp tốt nhất, chỉ có một lượt khớp thành công với số lần so sánh là $m$, còn mỗi lượt khớp không thành công còn lại đều xảy ra ngay ở ký tự đầu tiên của string mẫu, cần thêm $n-m$ lần so sánh, tổng số lần so sánh là $n$, do đó độ phức tạp thời gian là $O(n)$; trong trường hợp xấu nhất, số lượt khớp thành công là $n-m+1$, mỗi lượt cần $m$ lần so sánh, tổng số lần so sánh là $m(n-m+1)$, do đó độ phức tạp thời gian là $O(mn)$.

Khi thuật toán BF khớp thất bại, trong trường hợp tốt nhất, mỗi lượt khớp không thành công đều xảy ra ở ký tự đầu tiên của string mẫu, thuật toán BF thực hiện $n-m+1$ lần so sánh, độ phức tạp thời gian là $O(n)$; trong trường hợp xấu nhất, mỗi lượt khớp không thành công đều xảy ra ở ký tự cuối cùng của string mẫu, thuật toán BF phải thực hiện $m(n-m+1)$ lần so sánh, độ phức tạp thời gian là $O(mn)$.

Nếu string mẫu có ít nhất hai ký tự khác nhau, độ phức tạp thời gian trung bình của thuật toán BF là $O(n)$. Tuy nhiên, trong các bài toán OI, các string được cho thường không hoàn toàn ngẫu nhiên.

## Phương pháp Hash

Tham khảo: [Hash string](./hash.md)

## Thuật toán KMP

Tham khảo: [Hàm tiền tố và thuật toán KMP](./kmp.md)
