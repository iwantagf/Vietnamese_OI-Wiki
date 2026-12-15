## Giới thiệu

Số Catalan thường xuyên xuất hiện trong nhiều bài toán đếm khác nhau. Nhà toán học người Bỉ Eugène Charles Catalan đã phát hiện ra dãy số này vào năm 1958 khi nghiên cứu bài toán đếm dãy ngoặc, và dãy số cũng được đặt theo tên ông. Nhà toán học thời Thanh Minh An Đồ (Ming Antu) đã phát hiện ra dãy số này từ những năm 1730.

Số Catalan thỏa mãn hệ thức truy hồi sau:

$$
C_n = \begin{cases}
1, & n = 0, \\
\sum_{i=0}^{n-1} C_{i}C_{n-1-i}, & n > 0.
\end{cases}\tag{1}
$$

Các số hạng đầu tiên của dãy là: ([OEIS: A000108](https://oeis.org/A000108), chỉ số bắt đầu từ $0$)

$$
1,1,2,5,14,42,132,429,1430,\ldots
$$

## Ứng dụng

Hệ thức truy hồi của số Catalan $C_n$ mang cấu trúc đệ quy tự nhiên: bài toán đếm kích thước $n$ là $C_n$ có thể được tách thành hai bài toán con có kích thước $i$ và $(n-1-i)$ bằng cách duyệt điểm phân chia. Hệ thức truy hồi này khiến số Catalan xuất hiện rộng rãi trong nhiều bài toán có cấu trúc đệ quy tương tự.

-   **Bài toán đếm đường đi**: Cho một lưới ô vuông kích thước $n\times n$, góc dưới bên trái là $(0, 0)$, góc trên bên phải là $(n, n)$. Xuất phát từ góc dưới bên trái, mỗi bước chỉ được đi sang phải hoặc đi lên trên một đơn vị, với điều kiện không đi lên phía trên đường chéo $y=x$ (nhưng có thể chạm vào đường chéo), tổng số đường đi đến góc trên bên phải là $C_n$.

    ??? note "Chứng minh"
        Gọi số cách đi là $T_n$. Xét trường hợp $n \ge 2$. Gọi điểm mà đường đi **lần đầu tiên** chạm tới đường chéo $y=x$ là $(k,k)~(k \in [1,n])$. Xét các đường đi từ $(0,0)$ đến $(k,k)$ mà ngoài điểm đầu và điểm cuối, các điểm ở giữa **không đi qua đường chéo (không được chạm vào)**.
        
        ![catalan2](./images/catalan-2.svg)
        
        Như hình minh họa, bước đầu tiên của các đường đi này chắc chắn đi sang phải, từ $(0,0)$ đến $(1,0)$; bước cuối cùng chắc chắn đi lên trên, từ $(k,k-1)$ đến $(k,k)$. Do đó, các đường đi này chính là các đường đi từ $(1,0)$ đến $(k,k-1)$ không vượt quá đường thẳng $y=x-1$, số lượng đường đi như vậy chính là $T_{k-1}$. Đồng thời, số đường đi hợp lệ từ $(k,k)$ đến $(n,n)$ là $T_{n-k}$. Theo quy tắc nhân, số đường đi chạm đường chéo lần đầu tiên tại $(k,k)$ là $T_{k-1} T_{n-k}$. Duyệt tất cả các khả năng của $k$, tổng số đường đi hợp lệ là
        
        $$
        T_n = \sum_{k=1}^n T_{k-1}T_{n-k}.
        $$
        
        Đặt $k=i+1$, ta thấy đây chính là hệ thức truy hồi của số Catalan. Vì $T_0=1$ nên suy ra $T_n = C_n$.

    <!-- To make bot happy. Do NOT delete this line. -->

-   **Bài toán đếm dây cung không giao nhau trong đường tròn**: Trên đường tròn có $2n$ điểm, số cách nối các điểm này thành từng cặp sao cho $n$ đoạn thẳng thu được đôi một không giao nhau là $C_n$.

    ??? note "Chứng minh"
        Gọi số cách nối với $2n$ điểm là $T_n$. Đánh số $2n$ điểm theo chiều kim đồng hồ là $1,2,\ldots,2n$. Do các dây cung đôi một không giao nhau, điểm $1$ chỉ có thể nối với điểm có chỉ số chẵn; nếu không, số lượng lẻ các điểm nằm giữa hai đầu dây cung sẽ không thể ghép cặp với nhau mà không cắt đoạn thẳng nối hai điểm đó. Nếu nối $1$ với $2k~(k\in[1,n])$, thì bên trái có $2k-2$ điểm, bên phải có $2n-2k$ điểm; theo quy tắc nhân, số cách nối như vậy là $T_{k-1}T_{n-k}$. Do đó, duyệt qua $k$, ta có $T_n = \sum_{k=1}^n T_{k-1} T_{n-k}$. Đặt $k=i+1$, ta thu được hệ thức truy hồi của số Catalan. Vì $T_0=1$ nên suy ra $T_n=C_n$.

    <!-- To make bot happy. Do NOT delete this line. -->

-   **Bài toán đếm phép chia tam giác**: Với điều kiện các đường chéo không giao nhau, số cách chia một đa giác lồi $(n+2)$ cạnh thành các tam giác là $C_n$.

    ??? note "Chứng minh"
        Gọi số cách chia tam giác của đa giác $(n+2)$ cạnh là $T_n$. Trước tiên chọn cố định một cạnh $(1,n+2)$ làm cạnh đáy, cạnh này chắc chắn thuộc về một tam giác, gọi đỉnh thứ ba của tam giác đó là $k~(k\in[2,n+1])$. Khi đó, đa giác lồi ban đầu được chia thành ba phần:
        
        -   Tam giác $(1,k,n+2)$.
        -   Đa giác $k$ cạnh với các đỉnh $1\sim k$.
        -   Đa giác $(n+3-k)$ cạnh với các đỉnh $k\sim (n+2)$.
        
        Hai phần sau đều là các bài toán con, vì vậy ta có hệ thức truy hồi
        
        $$
        T_n = \sum_{k=2}^{n+1} T_{k-2}T_{n+1-k}.
        $$
        
        Đặt $k=i+2$, ta thu được hệ thức truy hồi của số Catalan. Vì $T_0=T_1=1$ nên suy ra $T_n=C_n$.

    <!-- To make bot happy. Do NOT delete this line. -->

-   **Bài toán đếm cây nhị phân**: Số lượng cây nhị phân có hình dạng khác nhau gồm $n$ nút là $C_n$. Tương đương, số lượng cây nhị phân đầy đủ có hình dạng khác nhau gồm $n$ nút không phải lá là $C_{n}$.

    ??? note "Chứng minh"
        Gọi số lượng cây nhị phân gồm $n$ nút là $T_n$. Chọn một nút gốc bất kỳ, duyệt kích thước cây con trái và phải. Giả sử kích thước cây con trái là $i\in[0,n-1]$, thì kích thước cây con phải là $(n-1-i)$. Cây con trái và phải đều là các bài toán con, vì vậy ta có hệ thức truy hồi
        
        $$
        T_n = \sum_{i=0}^{n-1}T_iT_{n-1-i}.
        $$
        
        Đây chính là hệ thức truy hồi của số Catalan. Vì $T_0=T_1=1$ nên suy ra $T_n=C_n$.

    <!-- To make bot happy. Do NOT delete this line. -->

-   **Bài toán đếm dãy ngoặc**: Số lượng dãy ngoặc hợp lệ gồm $n$ cặp ngoặc là $C_n$.

    ??? note "Chứng minh"
        Liên hệ với bài toán đếm đường đi. Coi dấu ngoặc mở là đi lên trên, dấu ngoặc đóng là đi sang phải. Dãy ngoặc hợp lệ nghĩa là tại mọi vị trí, số lượng dấu ngoặc mở không ít hơn số lượng dấu ngoặc đóng. Điều này tương đương với việc trong bài toán đếm đường đi, tại mọi thời điểm, số lần đi lên không ít hơn số lần đi sang phải. Do đó, tồn tại một song ánh giữa tập các dãy ngoặc hợp lệ và tập các đường đi hợp lệ. Số lượng dãy ngoặc hợp lệ cũng là $C_n$.

    <!-- To make bot happy. Do NOT delete this line. -->

-   **Bài toán đếm thứ tự xuất ngăn xếp (stack)**: Một ngăn xếp (kích thước vô hạn) có thứ tự đẩy vào là $1,2,3, \ldots ,n$, số lượng thứ tự lấy ra hợp lệ là $C_n$.

    ??? note "Chứng minh"
        Liên hệ với bài toán đếm dãy ngoặc. Coi thao tác đẩy vào (push) là dấu ngoặc mở, thao tác lấy ra (pop) là dấu ngoặc đóng. Tại mọi thời điểm, số lần đẩy vào không ít hơn số lần lấy ra. Do đó, tồn tại một song ánh giữa các thứ tự lấy ra hợp lệ và các dãy ngoặc hợp lệ. Số lượng thứ tự lấy ra hợp lệ cũng là $C_n$.

    <!-- To make bot happy. Do NOT delete this line. -->

-   **Bài toán đếm dãy số**: Trong các dãy số $a_1,a_2, \ldots ,a_{2n}$ gồm $n$ số $+1$ và $n$ số $-1$, số lượng dãy số có tổng tiền tố thỏa mãn $a_1+a_2+ \ldots +a_k \geq 0~(k=1,2,3, \ldots ,2n)$ là $C_n$.

    ??? note "Chứng minh"
        Liên hệ với bài toán đếm dãy ngoặc. Coi $+1$ là dấu ngoặc mở, $-1$ là dấu ngoặc đóng. Tại mọi thời điểm, số lượng $+1$ không ít hơn số lượng $-1$. Do đó, tồn tại một song ánh giữa các dãy số hợp lệ và các dãy ngoặc hợp lệ. Số lượng dãy số hợp lệ cũng là $C_n$.

Mặc dù hệ thức truy hồi này được ứng dụng rộng rãi, nhưng việc tính trực tiếp có độ phức tạp khá cao, cần tìm ra các công thức đơn giản hơn.

## Các dạng thường gặp

Số Catalan có các biểu thức thường gặp sau đây:

$$
C_n = \frac{1}{n+1}\binom{2n}{n} = \dfrac{(2n)!}{n!(n+1)!},~ n\ge 0. \tag{2}
$$

$$
C_n = \binom{2n}{n} - \binom{2n}{n+1},~n \ge 0. \tag{3}
$$

$$
C_n = \frac{(4n-2)}{n+1}C_{n-1},~ n > 0,~ C_0 = 1. \tag{4}
$$

Các dạng này của số Catalan đều có thể tính toán hiệu quả: hai dạng đầu chuyển bài toán về tính giai thừa và tổ hợp, còn dạng thứ ba cung cấp công thức truy hồi để tính tuần tự.

Đối với ba dạng thường gặp này, bài viết trình bày hai cách chứng minh.

### Chứng minh đại số

Việc rút ra các biểu thức trên của số Catalan bằng phương pháp đại số gồm hai bước. Trước tiên, kiểm chứng ba dạng là tương đương lẫn nhau.

??? note "Chứng minh các biểu thức $(2)\sim(4)$ tương đương"
    Chỉ cần chứng minh biểu thức $(3)$ có thể biến đổi thành dạng giai thừa ở biểu thức $(2)$:
    
    $$
    \begin{aligned}
    C_n &= \binom{2n}{n} - \binom{2n}{n+1} \\
    &= \frac{(2n)!}{n!n!} - \frac{(2n)!}{(n-1)!(n+1)!} \\
    &= \frac{(2n)!}{n!n!}\left(1 - \frac{n!}{(n-1)!(n+1)}\right) \\
    &= \frac{(2n)!}{n!n!}\left(1- \frac{n}{n+1}\right) \\
    &= \dfrac{(2n)!}{n!(n+1)!}.
    \end{aligned}
    $$
    
    Và biểu thức $(4)$ cũng có thể biến đổi thành dạng giai thừa ở biểu thức $(2)$:
    
    $$
    C_n = \prod_{i=1}^n\frac{(4i-2)}{i+1} = \prod_{i=1}^n\frac{2i(2i-1)}{i(i+1)} = \dfrac{(2n)!}{n!(n+1)!}.
    $$
    
    Do đó, ba biểu thức tương đương lẫn nhau.

Tiếp theo, kiểm chứng rằng các dạng này thực sự là nghiệm của công thức truy hồi số Catalan. Để làm điều này, ta sử dụng phương pháp hàm sinh để giải trực tiếp công thức truy hồi $(1)$.

??? note "Giải công thức truy hồi $(1)$ bằng phương pháp hàm sinh"
    Xét hàm sinh thường của số Catalan $C(x)=\sum_{n=0}^{\infty}C_nx^n$. Do hệ thức truy hồi của số Catalan rất giống với dạng tích chập, ta nghĩ đến việc dùng tích chập để thiết lập phương trình cho $C(x)$:
    
    $$
    \begin{aligned}
    C(x)&=\sum_{n=0}^{\infty}C_nx^n\\
    &=1+\sum_{n=1}^{\infty}\left(\sum_{i=0}^{n-1}C_iC_{n-i-1}\right)x^{n}\\
    &=1+x\sum_{n=1}^{\infty}\sum_{i=0}^{n-1}C_ix^iC_{n-i-1}x^{n-i-1}\\
    &=1+x\sum_{i=0}^{\infty}C_ix^i\sum_{j=0}^{\infty}C_jx^j\\
    &=1+xC^2(x).
    \end{aligned}
    $$
    
    Trong đó, dấu bằng thứ tư đổi thứ tự lấy tổng và đặt $j=n-1-i$. Từ đó, giải ra được:
    
    $$
    C(x)=\dfrac{1\pm \sqrt{1-4x}}{2x} = \frac{2}{1\mp \sqrt{1-4x}}.
    $$
    
    Từ điều kiện ban đầu $C_0=1$, suy ra $C(0)=1$. Thay vào kiểm tra ta thấy nghiệm khả dĩ duy nhất là
    
    $$
    C(x) = \dfrac{1- \sqrt{1-4x}}{2x}.
    $$
    
    Tiếp theo, cần khai triển biểu thức này thành dạng chuỗi lũy thừa. Sử dụng [khai triển chuỗi lũy thừa](../poly/intro.md#các-khai-triển-chuỗi-lũy-thừa-thường-gặp) của $(1+x)^a$, ta có:
    
    $$
    \sqrt{1-4x} = \sum_{n=0}^{\infty} \dfrac{\left(\frac{1}{2}\right)_{-n}}{n!}(-4x)^n,
    $$
    
    trong đó $\left(\dfrac{1}{2}\right)_{-n}$ là giai thừa giảm (falling factorial):
    
    $$
    \begin{aligned}
    \left(\frac{1}{2}\right)_{-n} &= \prod_{k=0}^{n-1}\left(\dfrac{1}{2}-k\right) = \dfrac{1}{2^n}\prod_{k=1}^{n-1}(1-2k) = \dfrac{(-1)^{n-1}}{2^n}\prod_{k=1}^{n-1}(2k-1)\\
    &= \dfrac{(-1)^{n-1}}{2^{2n-1}}\prod_{k=1}^{n-1}\dfrac{(2k-1)2k}{k} = \dfrac{(-1)^{n-1}}{2^{2n-1}}\dfrac{(2n-2)!}{(n-1)!}.
    \end{aligned}
    $$
    
    Thay vào biểu thức của $C(x)$, ta có
    
    $$
    \begin{aligned}
    C(x) &= \dfrac{1}{2x}\left(1-\sum_{n=0}^{\infty} \dfrac{\left(\frac{1}{2}\right)_{-n}}{n!}(-4x)^n\right)\\
    &= -\dfrac{1}{2x}\sum_{n=1}^\infty \dfrac{(-4x)^n}{n!}\left(\frac{1}{2}\right)_{-n} \\
    &= -\dfrac{1}{2x}\sum_{n=1}^\infty \dfrac{(-4x)^n}{n!}\dfrac{(-1)^{n-1}}{2^{2n-1}}\dfrac{(2n-2)!}{(n-1)!} \\
    &= \sum_{n=1}^{\infty}\dfrac{(2n-2)!}{(n-1)!n!}x^{n-1}\\
    &= \sum_{n=0}^{\infty}\dfrac{(2n)!}{n!(n+1)!}x^n.
    \end{aligned}
    $$
    
    Từ đó, ta thu được biểu thức $(2)$ của $C_n$.

### Ý nghĩa tổ hợp

Vì số Catalan có ý nghĩa tổ hợp rõ rệt, nên chỉ sử dụng các phương pháp đếm tổ hợp cũng có thể chứng minh được các dạng này. Mục này cung cấp một chứng minh theo ý nghĩa tổ hợp cho từng biểu thức trong ba biểu thức trên.

??? note "Chứng minh biểu thức $(2)$"
    Xét bài toán đếm dãy số. Với một dãy bất kỳ $\{a_i\}_{i=1}^{2n}$ gồm $\pm 1$, định nghĩa tổng tiền tố của nó là $S_i = \sum_{j=1}^{i}a_j$, và định nghĩa **độ vượt** (exceedance) của nó là số lượng chỉ số $i$ thỏa mãn $S_i < 0$ và $a_i = -1$. Độ vượt bằng $0$ tương đương với việc dãy số hợp lệ; miền giá trị của độ vượt là $[0,n]$, có tổng cộng $(n+1)$ giá trị có thể. Ta cần chứng minh rằng số lượng dãy số ứng với các độ vượt khác nhau thực chất là bằng nhau.
    
    Để làm được điều này, ta có thể xây dựng một ánh xạ $f$ từ tập các dãy có độ vượt $e > 0$ sang tập các dãy có độ vượt $(e-1)$. Với dãy $\{a_i\}$ có độ vượt $e > 0$, chọn chỉ số $k$ là chỉ số nhỏ nhất thỏa mãn $S_i = 0$ và $a_i = +1$. Hoán đổi hai phần bên trái và bên phải của $a_k$, ta thu được dãy $\{a'_i\}$ như sau:
    
    $$
    a_{k+1},a_{k+2},\cdots,a_{2n},a_k,a_{1},a_{2},\cdots,a_{k-1}.
    $$
    
    Vì phần bên phải của $a_k$ trong dãy ban đầu có dãy tổng tiền tố tương ứng không đổi trước và sau khi hoán đổi, nên đóng góp của chúng vào độ vượt cũng không đổi. Đối với phần bên trái của $a_k$ trong dãy ban đầu, các tổng tiền tố tương ứng của chúng đều tăng thêm $1$ sau khi hoán đổi; do đó, đóng góp của chúng vào độ vượt sẽ giảm đi, và lượng giảm đi đúng bằng số lượng chỉ số trong phần bên trái của $a_k$ ở dãy ban đầu thỏa mãn $S_i=-1$ và $a_i=-1$. Vì cách chọn $a_k$ đảm bảo có duy nhất một chỉ số như vậy, nên độ vượt của dãy $\{a'_i\}$ đúng bằng $(e-1)$. Nói cách khác, ánh xạ $f$ làm giảm độ vượt của dãy đi đúng $1$.
    
    Ánh xạ $f$ là khả nghịch. Lưu ý rằng trong dãy $\{a'_i\}$, vị trí tương ứng với $a_k$ chính là chỉ số lớn nhất thỏa mãn $S'_i=+1$ và $a'_i = +1$. Điều này là do sau khi hoán đổi, các tổng tiền tố này đều lớn hơn đúng $1$ so với tổng tiền tố tương ứng trước khi hoán đổi; vì vậy tổng tiền tố hiện tại bằng $+1$ tương ứng với tổng tiền tố bằng $0$ trước khi hoán đổi. Tuy nhiên, theo cách chọn $k$, phần trước khi hoán đổi này (tức phần bên trái $a_k$ trong dãy ban đầu) không có chỉ số nào thỏa mãn $S_i = 0$ và $a_i = +1$.
    
    Từ đó, ánh xạ $f$ tạo thành một song ánh giữa các dãy có độ vượt $e>0$ và các dãy có độ vượt $(e-1)$. Điều này chứng tỏ số lượng dãy ứng với các độ vượt khác nhau thực chất là bằng nhau. Vì tổng số dãy là $\dbinom{2n}{n}$, số lượng dãy hợp lệ (tức dãy có độ vượt bằng $0$) sẽ bằng
    
    $$
    C_n = \dfrac{1}{n+1}\dbinom{2n}{n}.
    $$
    
    Điều này chứng minh biểu thức $(2)$ của số Catalan.

??? note "Chứng minh biểu thức $(3)$"
    Xét bài toán đếm đường đi. Đây là bài toán đếm đường đi trên lưới điển hình, có thể giải bằng nguyên lý phản xạ (reflection principle). Cụ thể trong bài toán này, ta lấy tổng số đường đi trừ đi số đường đi không hợp lệ. Tổng số đường đi cần đi $2n$ bước, trong đó $n$ bước sang phải, nên số cách là $\dbinom{2n}{n}$. Một đường đi không hợp lệ khi và chỉ khi nó chạm vào đường thẳng $y = x+1$. Với bất kỳ đường đi không hợp lệ nào, ta tìm vị trí đầu tiên nó chạm đường thẳng $y = x+1$, và lấy đối xứng phần đường đi sau vị trí đó qua đường thẳng $y=x+1$. Khi đó, một đường đi không hợp lệ từ $(0,0)$ đến $(n,n)$ sẽ biến thành một đường đi từ $(0,0)$ đến $(n-1,n+1)$.
    
    ![catalan1](./images/catalan-1.svg)
    
    Do mọi đường đi từ $(0,0)$ đến $(n-1,n+1)$ chắc chắn phải cắt đường thẳng $y = x+1$, nên mỗi đường đi như vậy tương ứng với một đường đi không hợp lệ từ $(0,0)$ đến $(n,n)$. Tương tự cách tính tổng số đường đi, tổng số đường đi không hợp lệ là $\dbinom{2n}{n+1}$. Vì vậy, tổng số đường đi hợp lệ là
    
    $$
    C_n = \binom{2n}{n} - \binom{2n}{n+1}.
    $$
    
    Đây chính là biểu thức $(3)$ của số Catalan.

??? note "Chứng minh biểu thức $(4)$"
    Xét bài toán đếm phép chia tam giác. Gọi $P$ là đa giác lồi $(n+2)$ cạnh, cố định một cạnh của nó làm cạnh đáy. Với mỗi phép chia tam giác của đa giác $P$, ta đều có thể chọn một cạnh không phải cạnh đáy (bao gồm cả các cạnh mới thêm vào khi chia tam giác) để đánh dấu và định hướng. Có tổng cộng $(4n+2)C_n$ phương án chia tam giác kèm đánh dấu như vậy. Lại gọi $Q$ là đa giác lồi $(n+3)$ cạnh, vẫn cố định một cạnh của nó làm cạnh đáy. Với đa giác $Q$, ta có thể chọn một cạnh không phải cạnh đáy để đánh dấu, sau đó mới thực hiện chia tam giác. Có tổng cộng $(n+2)C_{n+1}$ phương án đánh dấu kèm chia tam giác như vậy.
    
    ![](./images/catalan-triangulation.svg)
    
    Như hình minh họa, tồn tại một song ánh rõ ràng giữa kết quả của hai nhóm thao tác này. Với một kết quả chia tam giác và đánh dấu của $P$, ta có thể mở rộng cạnh được đánh dấu thành một tam giác, mở rộng điểm cuối mà hướng chỉ tới thành một cạnh mới, và đánh dấu cạnh mới này, từ đó thu được một kết quả đánh dấu và chia tam giác cho $Q$; với một kết quả đánh dấu và chia tam giác của $Q$, ta có thể co cạnh được đánh dấu thành một điểm, và đánh dấu đường chéo thu được sau khi co với hướng chỉ về đỉnh vừa co thành, từ đó thu được một kết quả chia tam giác và đánh dấu cho $P$. Vì vậy,
    
    $$
    (4n+2)C_n = (n+2)C_{n+1}.
    $$
    
    Biến đổi gọn lại, kết hợp với $C_0=1$, ta thu được biểu thức $(4)$ của số Catalan.

## Bài tập ví dụ

???+ example "[Luogu P1044 Ngăn xếp](https://www.luogu.com.cn/problem/P1044)"
    Thứ tự đẩy vào ngăn xếp là $1,2,\ldots ,n$, hãy tìm tổng số thứ tự lấy ra có thể có.

??? note "Code tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/combinatorics/catalan/catalan_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/combinatorics/catalan/catalan_1.py"
        ```

## Bài tập

-   [Luogu P2532 \[AHOI2012\] Cầu thang nhà cây](https://www.luogu.com.cn/problem/P2532)
-   [Luogu P1641 \[SCOI2010\] Tạo chuỗi](https://www.luogu.com.cn/problem/P1641)
-   [Luogu P3200 \[HNOI2009\] Dãy số thú vị](https://www.luogu.com.cn/problem/P3200)
-   [AtCoder Beginner Contest 205 E - White and Black Balls](https://atcoder.jp/contests/abc205/tasks/abc205_e)
-   [AtCoder Regular Contest 145 C - Split and Maximize](https://www.luogu.com.cn/problem/AT_arc145_c)
-   [Luogu P5014 Tam giác nước (Bản chỉnh sửa)](https://www.luogu.com.cn/problem/P5014)
-   [Luogu P3978 \[TJOI2015\] Lý thuyết xác suất](https://www.luogu.com.cn/problem/P3978)

## Tài liệu tham khảo và chú thích

-   [Catalan number - Wikipedia](https://en.wikipedia.org/wiki/Catalan_number)
