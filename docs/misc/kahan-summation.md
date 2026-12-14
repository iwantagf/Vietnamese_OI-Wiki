## Giới thiệu

Thuật toán **tổng Kahan** (Kahan summation), còn gọi là tổng bù (compensated summation) hay tổng nhớ (carry summation), là một thuật toán dùng để **giảm sai số khi tính tổng dãy số thực dấu phẩy động có độ chính xác hữu hạn**. Thuật toán này chủ yếu sử dụng một biến riêng biệt (thường đặt tên là $c$) để tích lũy sai số.

Thuật toán này chủ yếu được phát hiện bởi William Kahan vào thập niên 1960. Vì Ivo Babuška cũng từng đề xuất độc lập một thuật toán tương tự, nên thuật toán tổng Kahan còn có tên là thuật toán tổng Kahan–Babuška.

## Sai số làm tròn

Trong các chương trình máy tính, số thực cần được biểu diễn xấp xỉ bằng số lượng bit hữu hạn; ngày nay hầu hết máy tính đều sử dụng số dấu phẩy động theo chuẩn [IEEE-754](https://en.wikipedia.org/wiki/IEEE_754) để thực hiện biểu diễn xấp xỉ này. Với $\frac{1}{3}$, do số bit hữu hạn không thể biểu diễn chính xác giá trị này, nên khi sử dụng biểu diễn IEEE-754, bắt buộc phải làm tròn (round) một phần giá trị. Loại **sai số làm tròn** (Rounding off error) này là một đặc trưng của phép tính dấu phẩy động.

Trong phép cộng dấu phẩy động, tính chất giao hoán (commutativity) vẫn đúng, nhưng tính chất kết hợp (associativity) không còn đúng. Nói cách khác, $a+b = b+a$ nhưng $(a+b)+c \neq a+(b+c)$. Do đó, khi tính tổng một dãy số dấu phẩy động, ta có thể cộng dồn lần lượt từ trái sang phải, hoặc giữ nguyên thứ tự rồi ghép chúng thành từng cặp. Thuật toán thứ hai sẽ chậm hơn tương đối và cần nhiều bộ nhớ hơn, cũng thường được dùng bởi các hàm tính tổng đặc thù của một số ngôn ngữ, nhưng kết quả thu được lại chính xác hơn.

Để thu được kết quả cộng dồn dấu phẩy động chính xác hơn, chúng ta cần sử dụng thuật toán tổng Kahan.

Khi tính $S_{new}=S_{old}+a$ (với $a$ là một giá trị trong dãy số dấu phẩy động), định nghĩa giá trị thực tế được cộng thêm vào $S$ là $a_{eff}=S_{new}-S_{old}$. Nếu $a_{eff}$ lớn hơn $a$, chứng tỏ có sai số làm tròn lên; nếu $a_{eff}$ nhỏ hơn $a$, chứng tỏ có sai số làm tròn xuống. Khi đó, sai số làm tròn được định nghĩa là $E_{roundoff} = a_{eff} - a$. Vậy giá trị dùng để hiệu chỉnh phần sai số làm tròn này là $a-a_{eff}$, tức giá trị đối của $E_{roundoff}$. Định nghĩa $c$ là biến dùng để bù lại phần bit thấp bị mất trong phép toán, ta thu được $c_{new} = c_{old} + (a - a_{eff})$.

## Quy trình

Thuật toán tổng Kahan chủ yếu sử dụng một biến riêng biệt để tích lũy sai số. Như trong mã tham khảo bên dưới, $sum$ là kết quả cộng dồn cuối cùng được trả về. $c$ là biến bù cho phần bit thấp bị mất (phần bị làm tròn bỏ đi), đồng thời là biến bắt buộc trong thuật toán tổng Kahan.

Do $sum$ lớn và $y$ nhỏ, nên các bit thấp của $y$ bị mất. Phép tính $(t - sum)$ triệt tiêu phần bậc cao của $y$, và khi trừ đi $y$ sẽ khôi phục lại giá trị âm của phần bậc thấp của $y$. Về mặt đại số, $c$ luôn bằng $0$. Ở vòng lặp tiếp theo, phần bit thấp bị mất đó sẽ được cập nhật và cộng thêm vào $y$.

## Cài đặt

??? note "Mã tham khảo"
    ```cpp
    float kahanSum(vector<float> nums) {
      float sum = 0.0f;
      float c = 0.0f;
      for (auto num : nums) {
        float y = num - c;
        float t = sum + y;
        c = (t - sum) - y;
        sum = t;
      }
      return sum;
    }
    ```

## Bài tập

Trong OI, tổng Kahan chủ yếu đóng vai trò là công cụ hỗ trợ, giúp cung cấp giá trị có sai số nhỏ hơn cho kết quả tính toán.

???+ note "Bài tập ví dụ [CodeForces Contest 800 Problem A. Voltage Keepsake](https://codeforces.com/contest/800/problem/A)"
    Có $n$ thiết bị được sử dụng đồng thời. Thiết bị thứ $i$ tiêu thụ $a_{i}$ đơn vị điện năng mỗi giây. Việc tiêu thụ này diễn ra liên tục. Nói cách khác, trong $\lambda$ giây, thiết bị sẽ tiêu thụ $\lambda \times a_{i}$ đơn vị điện năng. Thiết bị thứ $i$ hiện đang lưu trữ $b_{i}$ đơn vị điện năng. Tất cả các thiết bị đều có thể lưu trữ lượng điện năng tùy ý. Có một bộ sạc có thể cắm vào bất kỳ thiết bị đơn lẻ nào. Bộ sạc sẽ bổ sung $p$ đơn vị điện năng mỗi giây cho thiết bị đó. Việc sạc này diễn ra liên tục. Nói cách khác, nếu cắm sạc vào thiết bị trong $\lambda$ giây, thiết bị sẽ nhận được $\lambda \times p$ đơn vị điện năng. Chúng ta có thể chuyển đổi thiết bị đang sạc tại bất kỳ đơn vị thời gian nào (bao gồm cả số thực), với thời gian chuyển đổi coi như không đáng kể. Hãy tìm thời gian tối đa có thể sử dụng các thiết bị này trước khi một trong số chúng cạn về $0$ đơn vị điện năng.

???+ note "Bài tập ví dụ [CodeForces Contest 504 Problem B. Misha and Permutations Summation](https://codeforces.com/problemset/problem/504/B)"
    Định nghĩa tổng của hai hoán vị $p$ và $q$ gồm các số $0, 1, \cdots, (n - 1)$ là $Perm((Ord(p)+Ord(q))\bmod n!)$, trong đó $Perm(x)$ là hoán vị thứ $x$ theo thứ tự từ điển (đánh số từ $0$) của các số $0, 1, \cdots, (n-1)$, còn $Ord(p)$ là số thứ tự từ điển của hoán vị $p$. Ví dụ, $Perm(0) = (0, 1, \cdots , n - 2, n - 1)$ và $Perm(n! - 1) = (n - 1, n-2,\cdots, 1,0)$. Misha có hai hoán vị $p$ và $q$, hãy tìm tổng của chúng.

## Phép tính tổng trong các ngôn ngữ lập trình

Thư viện chuẩn của Python cung cấp hàm tính tổng làm tròn chính xác [fsum](https://docs.python.org/3/library/math.html#math.fsum), có thể dùng để trả về tổng dấu phẩy động chính xác của các giá trị trong một đối tượng lặp (iterable); hàm này sử dụng thuật toán Shewchuk để theo dõi nhiều tổng bộ phận trung gian nhằm tránh mất độ chính xác.

Trong ngôn ngữ Julia, cài đặt mặc định của hàm [sum](https://docs.julialang.org/en/v1/base/collections/#Base.sum) là tính tổng theo cặp nhằm đạt độ chính xác cao và hiệu năng tốt. Đồng thời, hàm thư viện ngoài [sum\_kbn](http://www.jlhub.com/julia/manual/en/function/sum_kbn) cung cấp cài đặt của biến thể Neumaier cho các trường hợp cần độ chính xác cao hơn; chi tiết có thể xem tại [KahanSummation.jl](https://github.com/JuliaMath/KahanSummation.jl).

## Tài liệu tham khảo và chú thích

1.  [Kahan\_summation\_algorithm - Wikipedia](https://en.wikipedia.org/wiki/Kahan_summation_algorithm)
2.  [Kahan summation - Rosetta Code](https://rosettacode.org/wiki/Kahan_summation)
3.  [VK Cup Round 2 + Codeforces Round 409 Announcement](https://codeforces.com/blog/entry/51577)
4.  [Rounding off errors in Java - GeeksforGeeks](https://www.geeksforgeeks.org/rounding-off-errors-java/)
