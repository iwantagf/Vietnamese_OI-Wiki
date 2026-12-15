Bài toán Josephus đã có từ rất lâu đời, và các phương pháp giải bài toán này cũng không ngừng được cải tiến, chỉ là hiện nay vẫn chưa có thuật toán cực kỳ hiệu quả nào (trong phạm vi log) để giải quyết vấn đề này.

## Phát biểu bài toán

> Có $n$ người được đánh số $0,1,\cdots, n-1$. Họ đứng thành một vòng tròn theo chiều ngược kim đồng hồ, bắt đầu từ người số $0$, mỗi lần đếm ngược chiều kim đồng hồ $k$ người tính từ người hiện tại, sau đó cho người đó bị loại. Hỏi người còn lại cuối cùng là ai.

Bài toán kinh điển này được Josephus đề xuất vào thế kỷ thứ 1 sau Công nguyên, mặc dù khi đó ông chỉ xét trường hợp $k=2$. Hiện nay chúng ta có thể dùng nhiều thuật toán hiệu quả để giải quyết bài toán này.

## Quá trình giải

### Thuật toán naive { #thuật-toán-ngây-thơ }

Thuật toán naive nhất không gì khác ngoài việc duyệt trực tiếp. Dùng một danh sách liên kết vòng để mô phỏng quá trình xóa, lặp lại $n-1$ lần để thu được đáp án. Độ phức tạp $\Theta (n^2)$.

### Tối ưu hóa đơn giản

Quá trình tìm người tiếp theo có thể được tối ưu hóa bằng Segment Tree. Cụ thể, tạo một Segment Tree trên $0,1,\cdots, n-1$, sau đó lưu trữ số lượng người còn lại trong đoạn. Việc tìm vị trí người hiện tại và người thứ $k$ tiếp theo có thể thực hiện bằng tìm kiếm nhị phân trên Segment Tree.

### Thuật toán tuyến tính

Gọi $J_{n,k}$ là đáp án của bài toán Josephus với kích thước lần lượt là $n,k$. Ta có công thức truy hồi sau

$$
J_{n,k}=(J_{n-1,k}+k)\bmod n
$$

Công thức này cũng rất dễ suy ra. Bạn đếm $k$ người bắt đầu từ $0$, sau khi loại người thứ $k-1$ thì còn lại $n-1$ người; sau khi tính được đáp án chọn trong $n-1$ người đó, cộng thêm một độ dời tương đối $k$ sẽ thu được đáp án thực sự. Độ phức tạp của thuật toán này hiển nhiên là $\Theta (n)$.

???+ note "Cài đặt"
    ```cpp
    int josephus(int n, int k) {
      int res = 0;
      for (int i = 1; i <= n; ++i) res = (res + k) % i;
      return res;
    }
    ```

### Thuật toán logarit

Đối với trường hợp $k$ nhỏ và $n$ lớn, bài toán này còn có một thuật toán với độ phức tạp $\Theta (k\log n)$.

Xét thấy mỗi lần chúng ta đi $k$ bước và xóa một người, vậy trong một vòng chúng ta có thể xóa đi $\left\lfloor\frac{n}{k}\right\rfloor$ người, sau đó còn lại $n-\left\lfloor\frac{n}{k}\right\rfloor$ người. Lúc này chúng ta đang ở vị trí của người thứ $\left\lfloor\frac{n}{k}\right\rfloor\cdot k$. Và bạn nhận thấy nó bằng $n-n\bmod k$. Do đó ta tiếp tục xử lý đệ quy, sau khi tính xong thì khôi phục lại vị trí tương đối của nó. Cơ sở để khôi phục vị trí tương đối là: mỗi lần thực hiện một lần xóa sẽ xóa đi người thứ $k$ đếm được, số thứ tự của họ được những người phía sau kế thừa lần lượt, tức là khi tính trên vòng $n-\left\lfloor\frac{n}{k}\right\rfloor$ người thì cứ mỗi $k$ người lại có $1$ người bị sai lệch vị trí, vì vậy khi kết quả nhỏ hơn $0$, ta lấy modulo theo $n$ của vòng $n$ người chưa bị xóa các số thứ tự là bội của $k$; khi kết quả lớn hơn hoặc bằng $0$, ta có thể nhân trực tiếp với $\frac{k}{k-1}$, từ đó thu được thuật toán sau:

???+ note "Cài đặt"
    ```cpp
    int josephus(int n, int k) {
      if (n == 1) return 0;
      if (k == 1) return n - 1;
      if (k > n) return (josephus(n - 1, k) + k) % n;  // Thuật toán tuyến tính
      int res = josephus(n - n / k, k);
      res -= n % k;
      if (res < 0)
        res += n;  // mod n
      else
        res += res / (k - 1);  // Khôi phục vị trí
      return res;
    }
    ```

Có thể chứng minh độ phức tạp của thuật toán này là $\Theta (k\log n)$. Giả sử số lần đệ quy của quá trình này là $x$, khi đó mỗi lần kích thước bài toán sẽ trở thành xấp xỉ $\displaystyle n\left(1-\frac{1}{k}\right)$, từ đó thu được

$$
n\left(1-\frac{1}{k}\right)^x=1
$$

Giải phương trình này ta được

$$
x=-\frac{\ln n}{\ln\left(1-\frac{1}{k}\right)}
$$

Dưới đây chúng ta chứng minh độ phức tạp của thuật toán này là $\Theta (k\log n)$.

???+ note "Chứng minh"
    Xét $\displaystyle \lim _{k \rightarrow \infty} k \log \left(1-\frac{1}{k}\right)$, ta có
    
    $$
    \begin{aligned}
    \lim _{k \rightarrow \infty} k \log \left(1-\frac{1}{k}\right)&=\lim _{k \rightarrow \infty} \frac{\log \left(1-\frac{1}{k}\right)}{1 / k}\\
    &=\lim _{k \rightarrow \infty} \frac{\frac{\mathrm d}{\mathrm d k} \log \left(1-\frac{1}{k}\right)}{\frac{\mathrm d}{\mathrm d k}\left(\frac{1}{k}\right)}\\
    &=\lim _{k \rightarrow \infty} \frac{\frac{1}{k^{2}\left(1-\frac{1}{k}\right)}}{-\frac{1}{k^{2}}}\\
    &=\lim _{k \rightarrow \infty}-\frac{k}{k-1}\\
    &=-\lim _{k \rightarrow \infty} \frac{1}{1-\frac{1}{k}}\\
    &=-1
    \end{aligned}
    $$
    
    Do đó $x \sim k \ln n, k\to \infty$, tức $-\dfrac{\ln n}{\ln\left(1-\frac{1}{k}\right)}= \Theta (k\log n)$

**Trang này chủ yếu được dịch từ bài viết [Задача Иосифа](https://e-maxx.ru/algo/joseph_problem) và bản dịch tiếng Anh [Josephus Problem](https://cp-algorithms.com/others/josephus_problem.html). Trong đó, bản tiếng Nga có giấy phép bản quyền Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền CC-BY-SA 4.0.**
