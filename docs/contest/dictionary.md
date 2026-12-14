Kiến thức tiên quyết: [Chia khối](../ds/decompose.md).

Lập bảng (precomputation) đơn thuần là việc trong lúc thi đấu, ta tính toán trước và lưu lại đáp án tương ứng với mọi đầu vào có thể có, sau đó khai báo một mảng trong mã nguồn để chứa các đáp án đó và chỉ cần xuất trực tiếp ra kết quả.

Lưu ý rằng kỹ thuật này chỉ áp dụng được cho những bài toán có miền giá trị đầu vào không lớn (ví dụ: đầu vào chỉ có một số và phạm vi rất nhỏ), nếu không có thể dẫn đến mã nguồn quá dài, vượt quá giới hạn bộ nhớ (MLE), thời gian tính toán trước để lập bảng quá lâu, v.v.

???+ note "Bài tập ví dụ"
    Quy định $f(x)$ là số lượng bit $1$ trong biểu diễn nhị phân của số nguyên $x$. Nhập vào một số nguyên dương $n$ ($n\leq 10^9$), xuất ra giá trị của $\sum_{i=1}^n f^2(i)$.

Nếu xuất ra $f(n)$ cho mọi $n$, ngoài khả năng bị MLE, mã nguồn còn có thể vượt quá giới hạn độ dài tối đa, dẫn đến không thể biên dịch.

Ta xem xét tối ưu bảng đáp án này. Áp dụng tư tưởng [Chia khối](../ds/decompose.md), ta đặt một độ dài bước hợp lý $m$ (độ dài bước này thường tùy thuộc vào giới hạn độ dài mã nguồn), đối với khối thứ $i$, tính giá trị của:

$$
\sum_{k=\frac{n}{m}(i-1)+1}^{\frac{ni}{m}} f^2(k)
$$

Sau đó, khi xuất đáp án chỉ cần xử lý theo tư tưởng chia khối. Tức là, đáp án của các khối nguyên vẹn được tính bằng các giá trị đã tiền xử lý, còn phần không trọn khối được tính bằng cách duyệt trực tiếp (vét cạn).

Nhìn chung, với những bài toán mà việc xử lý một giá trị hàm đơn lẻ $f(x)$ rất nhanh, nhưng cần tính tổng (hoặc tích, hay một số phép toán có thể gộp nhanh) của rất nhiều giá trị hàm khiến việc duyệt thông thường bị quá thời gian và ta không tìm được lời giải chuẩn, thì việc lập bảng theo phân đoạn là một lựa chọn rất tốt.

???+ note "Lưu ý"
    Trong bài toán trên, khi số mũ không phải là hằng số cố định nhưng có phạm vi nhỏ, ta cũng có thể cân nhắc việc lập bảng.

### Bài tập ví dụ

[「BZOJ 3798」Số nguyên tố đặc biệt](https://hydro.ac/p/bzoj-P3798): Đếm số lượng số nguyên tố trong đoạn $[l,r]$ có thể phân tích thành tổng bình phương của hai số nguyên dương.

[「Luogu P1822」Dấu vân tay phép thuật](https://www.luogu.com.cn/problem/P1822)
