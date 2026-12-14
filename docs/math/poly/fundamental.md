## Định nghĩa

Mọi phương trình đa thức một biến bậc $n$ với hệ số phức ($n$ ít nhất bằng $1$) đều có ít nhất một nghiệm trên trường số phức.

Từ đó suy ra, phương trình đa thức bậc $n$ với hệ số phức có đúng $n$ nghiệm trong trường số phức, trong đó nghiệm bội được tính theo số bội của nó.

Đôi khi định lý này cũng được phát biểu là:

Mọi đa thức một biến khác không bậc $n$ với hệ số phức đều có chính xác $n$ nghiệm phức.

Chứng minh của định lý cơ bản của đại số thường sử dụng giải tích phức hoặc đại số hiện đại, do đó thường được áp dụng trực tiếp như một kết quả đã biết.

Theo định lý cơ bản của đại số, một đa thức hệ số phức $f(x)=a_nx^n+a_{n-1}x^{n-1}+\ldots+a_0$ chắc chắn có thể phân tích duy nhất thành:

$$
f(x)=a_n{(x-x_1)}^{k_1}{(x-x_2)}^{k_2}\ldots{(x-x_t)}^{k_t}
$$

Trong đó mỗi nghiệm đều là số phức, và $k_1+k_2+\ldots+k_t=n$.

## Định lý cặp nghiệm ảo

Đối tượng nghiên cứu của định lý cơ bản của đại số là đa thức hệ số phức. Khi nghiên cứu đa thức hệ số thực, tuy vẫn có thể phân tích ra các nghiệm phức, nhưng lại cần mở rộng phạm vi nghiên cứu, khá bất tiện.

Nghiệm ảo: nghiệm không phải là số thực.

Định lý: Số phức liên hợp của một nghiệm của đa thức hệ số thực cũng là nghiệm của đa thức đó.

Chứng minh: Chỉ cần lấy liên hợp trực tiếp ở hai vế của đẳng thức trong định lý cơ bản của đại số là xong.

Nếu bản thân nghiệm là số thực, thì khi lấy liên hợp vẫn là chính nó, không bị ảnh hưởng.

Nếu nghiệm là nghiệm ảo, thì số phức liên hợp của nghiệm ảo đó cũng là nghiệm của đa thức ban đầu. Như vậy, hai nghiệm ảo có thể ghép thành một cặp.

Định lý: Các nghiệm ảo liên hợp của phương trình hệ số thực nhất định xuất hiện theo cặp, và số bội của các nghiệm ảo liên hợp là bằng nhau.

Chứng minh: Giả sử một nghiệm là $a+b\mathrm{i}$, thì nghiệm còn lại là $a-b\mathrm{i}$. Điều này có nghĩa là trong biểu thức phân tích tồn tại hai hạng tử:

$$
(x-a-b\mathrm{i})(x-a+b\mathrm{i})=x^2-2ax+a^2+b^2
$$

Có thể thấy khi nhân hai hạng tử lại với nhau, tất cả các hệ số đều trở thành số thực. Đa thức bậc hai hệ số thực ở vế phải của đẳng thức này chia hết đa thức ban đầu.

Do đó, trong đẳng thức của định lý cơ bản của đại số, khi chia cả hai vế cho tam thức bậc hai này, ta vẫn thu được một đẳng thức của đa thức hệ số thực. Lặp lại thao tác này với đẳng thức mới, khi bậc giảm dần, sau một số hữu hạn bước sẽ không còn nghiệm ảo nữa.

Vì vậy, mỗi cặp nghiệm ảo liên hợp có số bội bằng nhau. Điều phải chứng minh.

Dưới đây là các hệ quả của định lý cặp nghiệm ảo:

-   Đa thức bậc lẻ hệ số thực có ít nhất một nghiệm thực, và tổng cộng có một số lẻ nghiệm thực.
-   Đa thức bậc chẵn hệ số thực có thể không có nghiệm thực nào, và tổng cộng có một số chẵn nghiệm thực.

Gọi tam thức bậc hai nói trên $x^2-2ax+a^2+b^2=x^2+px+q$ là nhân tử bậc hai hệ số thực bất khả quy. Bất khả quy có nghĩa là nó không thể phân tích tiếp trong phạm vi số thực.

Định lý: Đa thức hệ số thực chắc chắn là tích của các nhân tử bất khả quy bậc nhất hoặc bậc hai có hệ số thực.

Chứng minh:

Chỉ cần đa thức hệ số thực có một nghiệm thực $c$, thì có một nhân tử hệ số thực $x-c$ tương ứng với nó; có một cặp nghiệm ảo $a\pm b\mathrm{i}$, thì có một nhân tử hệ số thực $x^2-2ax+a^2+b^2$ tương ứng với nó.

Do đó, chỉ cần ghép cặp trong biểu thức phân tích ban đầu của định lý cơ bản của đại số bằng cách sử dụng định lý cặp nghiệm ảo là chứng minh xong.

Theo định lý cặp nghiệm ảo, một đa thức hệ số thực $f(x)=a_nx^n+a_{n-1}x^{n-1}+\ldots+a_0$ chắc chắn có thể phân tích duy nhất thành:

$$
f(x)=a_n{(x-x_1)}^{k_1}{(x-x_2)}^{k_2}\ldots{(x-x_t)}^{k_t}{(x^2+p_1x+q_1)}^{l_1}{(x^2+p_2x+q_2)}^{l_2}\ldots{(x^2+p_sx+q_s)}^{l_s}
$$

Trong đó tất cả các hệ số đều là số thực, và $k_1+k_2+\ldots+k_t+2(l_1+l_2+\ldots+l_s)=n$.

## Thuật toán Lâm Sĩ Ngạc

### Giới thiệu

Làm thế nào để phân tích đa thức hệ số thực theo định lý cơ bản của đại số? Nếu mở rộng trường số lên số phức thì sẽ rất phức tạp.

Nếu chỉ phân tích trong phạm vi số thực, chỉ có thể đảm bảo rằng khi bậc lớn hơn $2$, chắc chắn tồn tại nhân tử là tam thức bậc hai hệ số thực.

Đó là vì nếu đa thức này có nghiệm ảo, chỉ cần ghép trực tiếp một cặp nghiệm ảo liên hợp là được. Nếu đa thức này chỉ có nghiệm thực, lấy bất kỳ hai nhân tử bậc nhất tương ứng với hai nghiệm thực nhân lại với nhau cũng thu được nhân tử tam thức bậc hai hệ số thực.

Sau khi tìm được nhân tử tam thức bậc hai, việc giải tìm nghiệm thực hoặc nghiệm phức từ phương trình bậc hai trở nên cực kỳ dễ dàng. Từ đó mới có phương pháp tính toán lần lượt **tìm ra một nhân tử bậc hai** để giải tìm nghiệm phức của phương trình; phương pháp này tránh được các phép toán trên số phức.

Vào các tháng 8 năm 1940, tháng 8 năm 1943 và tháng 7 năm 1947, Lâm Sĩ Ngạc (Lin Shih-Nge) đã lần lượt công bố chính thức 3 bài báo trên tạp chí *Journal of Mathematics and Physics* do MIT xuất bản về phương pháp giải nghiệm phức của phương trình bậc cao[^note1], mỗi lần đều có sự cải tiến.

Máy tính hiện đại vẫn dùng phương pháp này để tính toán nhanh, nguyên lý của các chương trình tìm nghiệm đa thức trong các gói phần mềm máy tính (như MATLAB) cũng dựa trên thuật toán này.

### Quá trình

Muốn tìm một nhân tử tam thức bậc hai, ta cần phân tích đa thức thành:

$$
f(x)=(x^2+p_1x+q_1)g(x)
$$

Do không thể tìm ra ngay nhân tử tam thức bậc hai, theo hướng giải lặp, với giá trị khởi tạo ta có:

$$
f(x)=(x^2+px+q)g(x)+rx+s
$$

Sẽ sinh ra một đa thức bậc nhất làm phần dư. Chỉ cần phần dư đủ nhỏ, ta có thể tìm được xấp xỉ nhân tử cần tìm.

Ta mong muốn nghiệm cuối cùng là giá trị khởi tạo cộng thêm một lượng hiệu chỉnh độ lệch:

$$
p_1=p+dp
$$

$$
q_1=q+dq
$$

Hai số $(r, s)$ trong đa thức dư được quyết định bởi các hệ số cho trước $(p, q)$ của đa thức chia. Ta có quan hệ đạo hàm riêng:

$$
dr=\frac{\partial r}{\partial p}dp+\frac{\partial r}{\partial q}dq
$$

$$
ds=\frac{\partial s}{\partial p}dp+\frac{\partial s}{\partial q}dq
$$

Trong đẳng thức ban đầu, đa thức bị chia $f(x)$ là cho trước, đa thức thương $g(x)$ và đa thức dư $rx+s$ thay đổi theo đa thức chia $x^2+px+q$. Do đó có quan hệ đạo hàm riêng

$$
0=xg(x)+\frac{\partial g(x)}{\partial p}(x^2+px+q)+\frac{\partial r}{\partial p}x+\frac{\partial s}{\partial p}
$$

$$
0=g(x)+\frac{\partial g(x)}{\partial q}(x^2+px+q)+\frac{\partial r}{\partial q}x+\frac{\partial s}{\partial q}
$$

Chú ý rằng đạo hàm riêng chỉ là một giá trị số, không liên quan đến biến $x$. Do đó có quan hệ chia hết

$$
xg(x)=-\frac{\partial g(x)}{\partial p}(x^2+px+q)-\frac{\partial r}{\partial p}x-\frac{\partial s}{\partial p}
$$

$$
g(x)=-\frac{\partial g(x)}{\partial q}(x^2+px+q)-\frac{\partial r}{\partial q}x-\frac{\partial s}{\partial q}
$$

Kết luận ở đây là các đạo hàm riêng cần tìm chính xác là số đối của các hệ số đa thức dư khi tiếp tục chia đa thức thương. Phép chia đa thức cho tam thức bậc hai cho trước có thể tính trực tiếp. Đến đây ta đã tìm được bốn đạo hàm riêng.

Ta mong muốn $s$ và $r$ cộng với độ lệch $ds$ và $dr$ cho kết quả bằng $0$, tức là $ds$ và $dr$ là số đối của $s$ và $r$. Do đó cần giải hệ phương trình:

$$
-\frac{\partial r}{\partial p}dp-\frac{\partial r}{\partial q}dq=r
$$

$$
-\frac{\partial s}{\partial p}dp-\frac{\partial s}{\partial q}dq=s
$$

Từ hệ phương trình trên giải ra độ lệch $dp$ và $dq$ tương ứng của $p$ và $q$, chỉ cần giải trực tiếp bằng định thức cấp hai.

### Cài đặt

```C
// a là đa thức ban đầu, n là bậc của đa thức, p là hệ số bậc nhất cần tìm, q là hằng số tự do cần tìm
void Shie(double a[], int n, double *p, double *q) {
  // Mảng b là thương của phép chia đa thức a cho tam thức bậc hai ở bước lặp hiện tại
  memset(b, 0, sizeof(b));
  // Mảng c là thương của phép chia đa thức b nhân với x bình phương cho tam thức bậc hai ở bước lặp hiện tại
  memset(c, 0, sizeof(c));
  *p = 0;
  *q = 0;
  double dp = 1;
  double dq = 1;
  while (dp > eps || dp < -eps || dq > eps || dq < -eps)  // tự thiết lập giá trị eps
  {
    double p0 = *p;
    double q0 = *q;
    b[n - 2] = a[n];
    c[n - 2] = b[n - 2];
    b[n - 3] = a[n - 1] - p0 * b[n - 2];
    c[n - 3] = b[n - 3] - p0 * b[n - 2];
    int j;
    for (j = n - 4; j >= 0; j--) {
      b[j] = a[j + 2] - p0 * b[j + 1] - q0 * b[j + 2];
      c[j] = b[j] - p0 * c[j + 1] - q0 * c[j + 2];
    }
    double r = a[1] - p0 * b[0] - q0 * b[1];
    double s = a[0] - q0 * b[0];
    double rp = c[1];
    double sp = b[0] - q0 * c[2];
    double rq = c[0];
    double sq = -q0 * c[1];
    dp = (rp * s - r * sp) / (rp * sq - rq * sp);
    dq = (r * sq - rq * s) / (rp * sq - rq * sp);
    *p += dp;
    *q += dq;
  }
}
```

## Tài liệu tham khảo và chú thích

[^note1]: [林士谔．论劈因法解高阶特征方程根值的应用问题．数学进展，1963(03):207-217.](https://cnki.net/kcms/detail/detail.aspx?filename=SXJZ196303000&dbcode=CJFD&dbname=CJFD1979)
