Trong lập trình thi đấu đôi khi ta sử dụng các [thuật toán ngẫu nhiên hóa](../../misc/rand-technique.md). Tính đúng đắn cũng như độ phức tạp thời gian và không gian của những thuật toán này thường phụ thuộc vào tiền đề rằng «xác suất xảy ra một số biến cố ngẫu nhiên nào đó là rất nhỏ». Ví dụ, độ phức tạp của thuật toán sắp xếp nhanh (Quick Sort) phụ thuộc vào việc biến cố «phần tử `pivot` được chọn gần như là phần tử nhỏ nhất hoặc lớn nhất» ít khi xảy ra.

Bài viết này sẽ giới thiệu sơ lược một số công cụ dùng để phân tích thuật toán ngẫu nhiên hóa và đưa ra vài ví dụ áp dụng đơn giản.

## Union Bound

Ký hiệu $A_1, \cdots, A_m$ là các biến cố ngẫu nhiên, khi đó

$$
P\left\{ \bigcup_{i=1}^m A_i \right\} \leq \sum_{i=1}^m P\{A_i\}
$$

Tức là: xác suất để ít nhất một biến cố trong một nhóm các biến cố xảy ra không vượt quá tổng xác suất xảy ra của từng biến cố.

Thực tế, kết luận này còn có thể làm chặt hơn một chút:

-   Xác suất để ít nhất một biến cố xảy ra **không nhỏ hơn** tổng xác suất xảy ra của từng biến cố, trừ đi tổng xác suất xảy ra đồng thời của từng cặp hai biến cố.
-   Xác suất để ít nhất một biến cố xảy ra **không vượt quá** tổng xác suất xảy ra của từng biến cố, trừ đi tổng xác suất xảy ra đồng thời của từng cặp hai biến cố, cộng với tổng xác suất xảy ra đồng thời của từng bộ ba biến cố.
-   ……

Khi số tầng tăng lên, các cận trên và cận dưới xuất hiện xen kẽ nhau cũng ngày càng chặt hơn. Chuỗi kết luận này có dạng tương tự như nguyên lý bao hàm - loại trừ, và quá trình chứng minh cũng tương tự bao hàm - loại trừ, xin được lược bỏ ở đây.

## Bất đẳng thức Markov

Giả sử $X$ là một biến ngẫu nhiên nhận giá trị không âm, khi đó với mọi số thực dương $a$, ta có

$$
P\{ X \geq a \} \leq \frac{EX}{a}
$$

Trên thực tế, vì bản thân bất đẳng thức Markov không sử dụng bất kỳ thông tin nào liên quan đến phân phối của biến ngẫu nhiên ngoài kỳ vọng, nên ràng buộc thu được khi áp dụng trực tiếp bất đẳng thức này thường rất lỏng.

### Chứng minh

Ký hiệu $I$ là hàm chỉ thị của biến cố $X \geq a$, khi đó ta có

$$
I \leq \frac{X}{a}
$$

Suy ra

$$
P\{ X \geq a \} = EI \leq E \left[ \frac{X}{a} \right] = \frac{EX}{a}
$$

## Bất đẳng thức Chebyshev

Giả sử $X$ là một biến ngẫu nhiên, khi đó với mọi $a > 0$ ta đều có

$$
P \{ |X - EX| \geq a \} \leq \frac{DX}{a^2}
$$

Đặc biệt, khi lấy $a = k\sigma$ thì ta có

$$
P \{ |X - EX| \geq k\sigma \} \leq \frac{1}{k^2}
$$

trong đó $\sigma$ là độ lệch chuẩn của $X$.

### Chứng minh

Từ giả thiết, ta có

$$
P \{ |X - EX| \geq a \} = P \{ (X - EX)^2 \geq a^2 \}
$$

Lưu ý rằng $(X - EX)^2$ không âm, do đó theo bất đẳng thức Markov ta suy ra

$$
P \{ (X - EX)^2 \geq a^2 \} \leq \frac{E(X - EX)^2}{a^2} = \frac{DX}{a^2}
$$

## Bất đẳng thức Chernoff

Bất đẳng thức Chernoff tổng quát có thể được suy ra trực tiếp bằng cách áp dụng bất đẳng thức Markov cho biến ngẫu nhiên $\mathrm{e}^{tX}$:

Giả sử $X$ là một biến ngẫu nhiên, khi đó với mọi $t > 0$ ta đều có

$$
P\{ X \geq a \} = P\{ \mathrm{e}^{tX} \geq \mathrm{e}^{ta} \} \leq \frac{E \mathrm{e}^{tX}}{\mathrm{e}^{ta}}
$$

Tương tự, khi $t < 0$ ta có

$$
P\{ X \leq a \} = P\{ \mathrm{e}^{tX} \geq \mathrm{e}^{ta} \} \leq \frac{E \mathrm{e}^{tX}}{\mathrm{e}^{ta}}
$$

### Bất đẳng thức Chernoff cho tổng các phép thử Poisson

Các biến ngẫu nhiên thường gặp trong lập trình thi đấu không quá «tổng quát» như vậy, mà có thể được mô tả bằng phép thử Poisson trong lý thuyết xác suất.

Phép thử Poisson là phép thử ngẫu nhiên chỉ có hai kết quả có thể xảy ra.

Kết quả của một phép thử Poisson có thể được biểu diễn bởi biến ngẫu nhiên $X$ nhận giá trị $0$ hoặc $1$, với phân phối xác suất là

$$
P\{ X = i \} = \begin{cases}
    p_i, & i = 1 \\
    1 - p_1, & i = 0
\end{cases}
$$

Đối với phép thử Poisson, ta có kết luận sau:

Với $n$ phép thử Poisson độc lập $X_1, X_2, \cdots, X_n$, ký hiệu $X = \sum_{i=1}^{n} X_i$ và $\mu = EX$, khi đó với mọi $0 < \epsilon < 1$ ta có

$$
P\left\{ |X - \mu| \geq \epsilon \mu \right\} \leq 2 \exp\left( - \frac{1}{3} \mu \epsilon^2 \right)
$$

## Bất đẳng thức Hoeffding

Nếu $X_1, \cdots, X_n$ là các biến ngẫu nhiên thực độc lập lẫn nhau và $X_i\in [a_i,b_i]$, ký hiệu biến ngẫu nhiên $X=\sum\limits_{i=1}^n X_i$, khi đó

$$
P\{ |X - EX| \geq \epsilon \} \leq 2\exp \left( \frac {-2\epsilon^2}{\sum\limits_{i=1}^n (b_i-a_i)^2} \right)
$$

Cả bất đẳng thức Chernoff và bất đẳng thức Hoeffding đều giới hạn mức độ sai lệch của biến ngẫu nhiên so với giá trị kỳ vọng của nó. Quá trình chứng minh hai bất đẳng thức này khá dài dòng, bạn đọc quan tâm có thể tham khảo các chương liên quan trong cuốn sách *Probability and Computing*.

Theo kinh nghiệm, nếu $EX$ không quá gần $a_1+\cdots+a_n$, thì cận mà bất đẳng thức này đưa ra thường tương đối chặt; còn nếu rất gần (ví dụ như trong [cách giải hoàn toàn mới cho UOJ #72](https://matthew99.blog.uoj.ac/blog/5511)), cận đưa ra thường rất lỏng, lúc này lựa chọn tốt hơn là sử dụng bất đẳng thức Chernoff.

## Ví dụ áp dụng

### Ví dụ: Ước lượng số pi bằng cách rải điểm ngẫu nhiên

Xét thuật toán ước lượng giá trị chính xác của số pi ($\pi$) sau đây:

Trong miền hình vuông $[-1, 1]^2$, sinh ngẫu nhiên $n$ điểm, ký hiệu số điểm rơi vào hình tròn đơn vị $x^2 + y^2 \leq 1$ là $m$, khi đó có thể lấy $\dfrac{4m}{n}$ làm giá trị xấp xỉ của $\pi$.

Bài toán: Nếu muốn đảm bảo thuật toán trên trả về kết quả có sai số tương đối không vượt quá $\epsilon$ với xác suất ít nhất $(1 - \delta)$, thì nên chọn $n$ như thế nào?

??? note "Lời giải"
    Ký hiệu $X_i$ là hàm chỉ thị của biến cố «điểm thứ $i$ được sinh ngẫu nhiên nằm trong hình tròn đơn vị», khi đó tổng số điểm trong hình tròn là $X = \sum_{i=1}^{n} X_i$. Ta cần tìm một giá trị $n$ thích hợp sao cho
    
    $$
    P\left\{ \left| \frac{4X}{n} - \pi \right| \geq \epsilon \pi \right\} \leq \delta
    $$
    
    Bất đẳng thức trên tương đương với
    
    $$
    P\left\{ \left| X - \frac{\pi}{4}n \right| \geq \epsilon \cdot \frac{\pi}{4}n  \right\} \leq \delta
    $$
    
    Theo bất đẳng thức Chernoff, ta chỉ cần đặt
    
    $$
    2 \exp\left( - \frac{1}{3} \epsilon^2 \cdot \frac{\pi}{4}n \right) \leq \delta
    $$
    
    là được, từ đó giải ra
    
    $$
    n \geq \frac{12}{\pi} \epsilon^{-2} \ln \frac{2}{\delta}
    $$
    
    Tức là khi $n = \Omega(\epsilon^{-2} \ln \frac{1}{\delta})$ thì có thể đạt được độ chính xác mong muốn.

### Ví dụ: Bài toán rút thăm trúng thưởng

Trong một chiếc hộp có $n$ quả bóng, trong đó có đúng $k$ quả bóng tương ứng với giải thưởng lớn. Bạn sẽ thực hiện một số lần rút ngẫu nhiên độc lập với xác suất bằng nhau, sau mỗi lần rút sẽ bỏ lại quả bóng vào hộp. Hỏi cần rút bao nhiêu lần để đảm bảo với xác suất ít nhất $(1 - \epsilon)$, **mỗi** quả bóng trúng thưởng đều được rút trúng ít nhất một lần?

??? note "Lời giải"
    Giả sử chỉ có một quả bóng trúng thưởng, thì chỉ cần rút $M=n\log\epsilon^{-1}$ lần là đảm bảo, vì xác suất để cả $M$ lần đều không trúng là
    
    $$
    \Big(1-\dfrac 1n\Big)^{n\log\epsilon^{-1}}\leq e^{\log\epsilon}=\epsilon
    $$
    
    Bây giờ có $k>1$ quả bóng trúng thưởng, theo Union Bound, ta chỉ cần đảm bảo xác suất mỗi quả bóng trúng thưởng bị bỏ sót đều không vượt quá $\dfrac \epsilon k$ là được. Do đó đáp án là $n \log \dfrac{k}{\epsilon}$.

### Ví dụ: Chọn ngẫu nhiên một nửa số phần tử

Hãy đưa ra một thuật toán chọn ngẫu nhiên với xác suất đều một tập con có kích thước $\dfrac{n}{2}$ từ $n$ phần tử, đảm bảo $n$ là số chẵn. Nguồn ngẫu nhiên duy nhất bạn có thể sử dụng là một đồng xu đồng chất, đồng thời hãy cố gắng giảm thiểu số lần tung đồng xu (không yêu cầu ít nhất).

??? note "Lời giải"
    Trước tiên có thể nghĩ đến thuật toán sau:
    
    -   Thông qua việc tung đồng xu $n$ lần, có thể chọn ngẫu nhiên với xác suất đều một tập con trong tất cả các tập con.
    -   Lặp lại liên tục quá trình này cho đến khi kích thước của tập con được chọn đúng bằng $\dfrac n2$.
        -   Lưu ý rằng các tập con có kích thước $\dfrac n2$ chiếm ít nhất $\dfrac 1n$ tổng số tập con, do đó giá trị kỳ vọng của số lần lặp lại $\leq n$.
    
    Thuật toán này cần tung đồng xu kỳ vọng tối đa $n^2$ lần.
    
    Một thuật toán khác:
    
    -   Ta có thể thực hiện việc chọn ngẫu nhiên 1 trong $n$ phần tử bằng cách tung đồng xu kỳ vọng tối đa $2\lceil\log_2 n\rceil$ lần.
        -   Cách làm cụ thể: sinh ngẫu nhiên một số nhị phân $\lceil\log_2 n\rceil$ bit, nếu lớn hơn hoặc bằng $n$ thì sinh lại ngẫu nhiên, ngược lại chọn phần tử tương ứng với chỉ số đó (chỉ số bắt đầu từ 0) và kết thúc quá trình.
    -   Sau đó ta chọn một phần tử từ tất cả các phần tử, rồi chọn tiếp một phần tử từ các phần tử còn lại, cứ thế tiếp tục cho đến khi chọn đủ $\dfrac n2$ phần tử.
    
    Thuật toán này cần tung đồng xu kỳ vọng tối đa $n\lceil\log_2 n\rceil$ lần.
    
    Kết hợp hai thuật toán lại với nhau:
    
    -   Đầu tiên dùng thuật toán thứ nhất để thu được ngẫu nhiên một tập con.
    -   Nếu kích thước tập con đó chưa đạt $\dfrac n2$, thì dùng thuật toán thứ hai để thêm dần các phần tử vào cho đến khi bù đủ kích thước $\dfrac n2$.
    -   Nếu kích thước tập con đó vượt quá $\dfrac n2$, thì dùng thuật toán thứ hai để xóa dần các phần tử đi cho đến khi giảm về kích thước $\dfrac n2$.
    
    Thử phân tích số lần thao tác (tức số lần thêm/xóa phần tử) cần thiết ở bước thứ hai và thứ ba:
    
    -   Ký hiệu biến ngẫu nhiên 0-1 $X_i$ cho biết phần tử $i$ có được chọn vào tập con ban đầu hay không, đặt $X:=X_1+\cdots+X_n$ là kích thước tập con, khi đó số lần thao tác cần thiết ở bước thứ hai và thứ ba bằng $\big|X-\mathrm{E}[X]\big|$. Trong bất đẳng thức Hoeffding, chọn $t=c\cdot\sqrt n$ (với $c$ là hằng số tùy ý), ta thu được $\mathrm{Pr}\Big[\big|X-\mathrm{E}[X]\big|\geq t\Big]\leq 2\mathrm{e}^{-c^2}$. Nói cách khác, chỉ cần cho phép độ lệch ở mức $\Theta(\sqrt n)$ là có thể đạt được xác suất thất bại ở mức hằng số nhỏ tùy ý.
    
    Đến đây ta đã chứng minh được: thuật toán này có thể đảm bảo với xác suất rất lớn rằng số lần tung đồng xu nằm trong khoảng $n+\Theta(\sqrt n\log n)$.
    
    -   Trong đó $n$ đến từ số lần tung đồng xu để thu được tập con ban đầu; $\Theta(\sqrt n\log n)$ là tổng chi phí của $\Theta(\sqrt n)$ lần thêm/xóa phần tử.
    
    ??? note "Tính độ phức tạp kỳ vọng"
        Ta phân tích lại từ một góc độ khác, thử tính số lần tung đồng xu kỳ vọng của thuật toán này.
        
        Dùng bất đẳng thức Hoeffding để tìm cận trên cho giá trị kỳ vọng của số lần thao tác ở bước thứ hai và thứ ba:
        
        $$
        E|X - EX| = \int_0^\infty P\{ |X - E[X]| \geq t \} \mathrm{d}t \leq 
        2 \int_0^\infty \exp \left(-\frac {t^2}{n}\right) \mathrm{d}t=\sqrt{\pi n}
        $$
        
        Từ đó giá trị kỳ vọng của số lần tung đồng xu cần thiết ở bước thứ hai và thứ ba không vượt quá $\sqrt{\pi n}\cdot2\lceil\log_2 n\rceil$.
        
        Tóm lại, thuật toán này cần tung đồng xu kỳ vọng tối đa $n+2\sqrt{\pi n}\lceil\log_2 n\rceil$ lần.

### Bài tập: Balls and Bins

Ném $n$ quả bóng một cách độc lập và ngẫu nhiên vào $n$ chiếc hộp, hãy chứng minh rằng: số bóng trong chiếc hộp nhiều bóng nhất không ít hơn $\Omega \left( \dfrac{\log n}{\log \log n} \right)$ với xác suất $1 - \dfrac{1}{n}$.
