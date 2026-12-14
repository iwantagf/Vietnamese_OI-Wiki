## Không gian con riêng

Tất cả các vectơ riêng của ma trận $A$ ứng với $\lambda_0$, cùng với vectơ không, tạo thành một không gian tuyến tính, được gọi là một không gian con riêng của ma trận $A$, ký hiệu là $E(\lambda_0)$. Đó là không gian nghiệm của hệ phương trình tuyến tính thuần nhất:

$$
(\lambda_0 I-A)X=0
$$

Đối với không gian con riêng $E(\lambda_i)=N(\lambda_i I-A)$, theo định lý hạng - số chiều hạt nhân, ta có:

$$
r(\lambda_i I-A)+\operatorname{dim} N(\lambda_i I-A)=n
$$

Do đó, số chiều của không gian con riêng $E(\lambda_i)$ là:

$$
\operatorname{dim} E(\lambda_i)=n-r(\lambda_i I-A)
$$

còn được gọi là **bội hình học** của $\lambda_i$.

## Không gian con bất biến

Khi nghiên cứu biến đổi tuyến tính $T$, người ta thường muốn chọn một cơ sở của không gian $V$ sao cho ma trận của biến đổi tuyến tính $T$ trong cơ sở này đơn giản nhất có thể.

Cho $V$ là một không gian tuyến tính trên trường số $F$, $W$ là một không gian con của $V$, và $T$ là một biến đổi tuyến tính trên $V$. Nếu với mọi vectơ $x$ trong $W$, ta đều có $T(x)$ cũng nằm trong $W$ (còn gọi là không gian bất biến hoặc ổn định dưới phép biến đổi), thì $W$ được gọi là một không gian con bất biến của $T$.

Việc không gian bất biến dưới phép biến đổi không có nghĩa là tọa độ thực sự "không đổi" dưới phép biến đổi; có thể xảy ra phép co giãn hoặc biến dạng nào đó, chỉ là sau khi biến dạng thì kết quả vẫn nằm trong không gian đó.

-   Bất kỳ không gian con nào của không gian tuyến tính $V$ đều là không gian con bất biến của phép nhân vô hướng.
-   Đối với bất kỳ biến đổi tuyến tính $T$ nào trên $V$, không gian $V$ và không gian con không đều là các không gian con bất biến của $T$, gọi là các không gian con bất biến tầm thường.
-   Giao và tổng của các không gian con bất biến cũng là không gian con bất biến.

Cho $W$ là một không gian con bất biến của biến đổi tuyến tính $T$. Nếu chỉ xét tác động của $T$ trên không gian con bất biến $W$, ta thu được một biến đổi tuyến tính của chính không gian con $W$, gọi là hạn chế của $T$ trên không gian con $W$, ký hiệu là ${T|}_W$.

Đối với bất kỳ biến đổi tuyến tính $T$ nào trên $V$, không gian ảnh $R(T)$ và không gian hạt nhân $N(T)$ là các không gian con bất biến của $T$. Ý nghĩa của hai trường hợp này là không gian $V$ trước và sau phép biến đổi đã tự nén lại (không gian ảnh), hoặc bị nén về $0$ (không gian hạt nhân).

Đối với bất kỳ biến đổi tuyến tính $T$ nào trên $V$, các không gian con riêng của $T$ là các không gian con bất biến của $T$.

## Phân tích sơ cấp

Theo định lý cơ bản của đại số, đa thức tối tiểu có thể được phân tích thành:

$$
m_A(\lambda)={(\lambda-\lambda_1)}^{r_1}\cdots{(\lambda-\lambda_S)}^{r_S}
$$

Khi thay biến $\lambda$ trong đa thức tối tiểu bằng ma trận $A$, không gian hạt nhân của từng nhân tử tạo thành một dãy các không gian con bất biến của ma trận $A$:

$$
W_i=N({(\lambda_i I-A)}^{r_i})
$$

Định lý: Số chiều của không gian con bất biến $W_i$ này đúng bằng bội đại số của trị riêng $\lambda_i$.

Nhắc lại rằng, bội đại số là số mũ của từng nhân tử trong đa thức đặc trưng, còn bội hình học là số chiều của không gian con riêng $E(\lambda_i)=N(\lambda_i I-A)$. Không gian con bất biến $W_i$ này và không gian con riêng $E(\lambda_i)$ đều là không gian hạt nhân của ma trận, và hai ma trận tạo thành quan hệ lũy thừa bậc $r_i$ của đa thức tối tiểu. Nói cách khác, số chiều của không gian con riêng là bội hình học; sau khi lấy lũy thừa bậc $r_i$ của đa thức tối tiểu, "không gian con riêng" mở rộng thành một "không gian con bất biến", và số chiều của không gian con bất biến đạt tới bội đại số của đa thức đặc trưng.

Định lý này thực chất là hệ quả của định lý phân tích sơ cấp dưới đây.

Ký hiệu biến đổi tuyến tính tương ứng với ma trận $A$ là $T$, và hạn chế của nó trên mỗi không gian con $W_i$ là $T_i={T|}_{W_i}$. Khi đó, đa thức tối tiểu của $T_i$ là $(x-\lambda_i)^{r_i}$.

Định lý: Cho $V$ là không gian tuyến tính trên trường $F$, $T$ là một biến đổi tuyến tính trên $V$. Khi đó không gian $V$ có thể được phân tích sơ cấp theo biến đổi tuyến tính $T$, tách thành tổng trực tiếp của một số không gian con bất biến $W_i$.

$$
V=W_1\oplus W_2\oplus\cdots\oplus W_S
$$

Điều này có nghĩa là ma trận của $T$ trong một cơ sở nào đó là một ma trận khối đường chéo:

$$
\operatorname{diag}\{A_1,A_2,\cdots,A_S\}
$$

trong đó, $A_i$ là ma trận của $T_i$ trong cơ sở tương ứng.

Định lý này cho thấy có thể sử dụng các không gian con bất biến để đơn giản hóa ma trận của một biến đổi tuyến tính.

## Ma trận chéo hóa được

Đối với ma trận vuông $A$ cấp $n$, nếu $A$ đồng dạng với một ma trận chéo, thì $A$ được gọi là ma trận chéo hóa được, hay còn gọi là ma trận đơn.

-   Tổng, tích và nghịch đảo (nếu tồn tại) của các ma trận chéo vẫn là ma trận chéo, các phần tử trên đường chéo chính chính là các trị riêng của nó.
-   Ma trận của biến đổi tuyến tính $T$ là ma trận chéo hóa được tương đương với việc ma trận của $T$ trong một cơ sở nào đó là ma trận chéo.

Định lý: Cho các trị riêng phân biệt của ma trận $A$ là $\lambda_1,\cdots,\lambda_m$, khi đó các mệnh đề sau tương đương:

-   Ma trận $A$ chéo hóa được.
-   Ma trận $A$ có $n$ vectơ riêng độc lập tuyến tính.
-   Công thức sau đúng:

$$
\operatorname{dim} E(\lambda_1)+\cdots+\operatorname{dim} E(\lambda_m)=n
$$

Như đã nêu ở trên, số mũ của trị riêng trong phân tích đa thức đặc trưng gọi là bội đại số, và số chiều của không gian con riêng gọi là bội hình học. Định lý này cũng chỉ ra rằng ma trận $A$ chéo hóa được tương đương với việc bội đại số của mỗi trị riêng $\lambda$ của $A$ đều bằng bội hình học của nó.

Hệ quả: Nếu ma trận vuông $A$ cấp $n$ có đúng $n$ trị riêng phân biệt, thì nó chắc chắn chéo hóa được. Điều ngược lại chưa chắc đúng.

Định lý: Ma trận $A$ chéo hóa được khi và chỉ khi đa thức tối tiểu của $A$ không có nghiệm bội.

Phép đồng dạng ma trận cũng bảo toàn quan hệ phụ thuộc tuyến tính giữa các vectơ riêng.

Các vectơ riêng hoàn toàn có thể không phải là số thực, và cũng hoàn toàn có thể không tìm được $n$ vectơ riêng độc lập tuyến tính.

Đối với trị riêng bội, các vectơ riêng sinh ra một không gian. Để mô tả không gian này, cần chọn ra các đại diện từ đó. Thông thường người ta sẽ chọn các đại diện độc lập tuyến tính, và số lượng đại diện chính là số chiều của không gian.

Khi chọn các đại diện, người ta thường trực giao hóa và chuẩn hóa chúng. Kết quả cuối cùng thu được là một hệ đại diện trực chuẩn.

Các vectơ riêng không nhất thiết trực giao; các vectơ riêng ứng với các trị riêng khác nhau có thể không trực giao được với nhau. Do đó chỉ có thể trực giao hóa các vectơ riêng ứng với trị riêng bội, nhưng có thể chuẩn hóa bất kỳ vectơ riêng nào.

## Ma trận lũy linh

Cho $T$ là một biến đổi tuyến tính của không gian $V$. Nếu tồn tại một số nguyên dương $r$ sao cho $T^r$ là biến đổi không, thì $T$ được gọi là một biến đổi lũy linh trên không gian $V$.

Ma trận thỏa mãn điều kiện $N^r=0$ với một số nguyên dương $r$ nào đó được gọi là ma trận lũy linh.

Thông thường có thể giả sử thêm rằng $r$ là số nguyên dương nhỏ nhất sao cho $T^r$ là biến đổi không, khi đó đa thức tối tiểu của $T$ là $x^r$. Do đó tồn tại một vectơ $\xi_0$ sao cho:

-   $$
    T^r(\xi_0)=0
    $$
-   $$
    T^{r-1}(\xi_0)\neq 0
    $$

### Không gian con cyclic

Định lý: Cho $T$ là một biến đổi tuyến tính của không gian $V$, $\xi$ là một vectơ của không gian $V$. Nếu tồn tại một số nguyên dương $s$ sao cho:

-   $$
    T^s(\xi)=0
    $$
-   $$
    T^{s-1}(\xi)\neq 0
    $$

thì các vectơ $\xi,T(\xi),\cdots,T^{s-1}(\xi)$ độc lập tuyến tính.

Từ định lý này ta có thể đưa ra một định nghĩa:

Cho $T$ là một biến đổi tuyến tính của không gian $V$, $W$ là một không gian con của $V$. Nếu tồn tại một vectơ $\xi_0$ và một số nguyên dương $r$ sao cho:

-   Các vectơ $\xi_0,T(\xi_0),\cdots,T^{r-1}(\xi_0)$ tạo thành một cơ sở của $W$.
-   Đẳng thức sau đúng:

    $$
    T^r(\xi_0)=0
    $$

thì không gian con $W$ được gọi là một không gian con cyclic đối với $T$, gọi tắt là không gian con $T$-cyclic. Khi đó $\xi_0$ gọi là một vectơ sinh của không gian con cyclic $W$, và các vectơ $\xi_0,T(\xi_0),\cdots,T^{r-1}(\xi_0)$ gọi là một cơ sở cyclic của $W$.

Rõ ràng, một không gian con $T$-cyclic $W$ là bất biến dưới tác động của $T$, và với mọi vectơ $\xi$ trong không gian con cyclic $W$, ta đều có $T^r(\xi)=0$, trong đó $r$ là số chiều của không gian con cyclic.

### Khối Jordan lũy linh

Nếu không gian $W$ là không gian con cyclic của biến đổi $T$, thì hạn chế ${T|}_W$ của $T$ trên $W$ là một biến đổi lũy linh của $W$, và ma trận của ${T|}_W$ đối với cơ sở cyclic được sắp xếp theo thứ tự ngược lại $T^{r-1}(\xi_0),T^{r-2}(\xi_0),\cdots,\xi_0$ của $W$ là ma trận tam giác trên cấp $r$ có dạng sau:

$$
N_r=\begin{pmatrix}
0 & 1 & 0 & \cdots & 0 & 0\\
0 & 0 & 1 & \cdots & 0 & 0\\
0 & 0 & 0 & \cdots & 0 & 0\\
\vdots & \vdots & \vdots &   & \vdots& \vdots\\
0 & 0 & 0 & \cdots & 0 & 1\\
0 & 0 & 0 & \cdots & 0 & 0\\
\end{pmatrix}
$$

Ma trận $N_r$ được gọi là một ma trận Jordan lũy linh cấp $r$, hay khối Jordan lũy linh cấp $r$.

Cho $T$ là một biến đổi lũy linh của không gian $n$ chiều $V$, bộ số nguyên dương được xác định duy nhất $r_1\geq\cdots\geq r_S$ xuất hiện trong phân tích của $V$ thành các không gian con cyclic đối với $T$ được gọi là các chỉ số bất biến của $T$.

Đối với ma trận lũy linh $A$ cấp $n$, $A$ đồng dạng với một ma trận $N$ có dạng như trên, cũng xác định duy nhất một dãy số nguyên dương $r_1\geq\cdots\geq r_S$, gọi là các chỉ số bất biến của ma trận $A$.

Mặc dù ma trận lũy linh không thể đồng dạng với ma trận chéo, nhưng nó có thể đồng dạng với dạng chuẩn tắc như vậy. Trong dạng chuẩn Jordan, bằng cách kết hợp giữa chéo hóa đồng dạng và dạng chuẩn tắc của ma trận lũy linh, ta thu được dạng chuẩn tắc mà một ma trận tổng quát có thể đạt được thông qua phép biến đổi đồng dạng.

### Một số định lý

1.  Cho $T$ là một biến đổi lũy linh của không gian $V$, và

    $$
    h(x)=a_0+a_1x+\cdots+a_mx^m
    $$

    là một đa thức, khi đó biến đổi tuyến tính $h(T)$ có biến đổi nghịch đảo khi và chỉ khi $a_0\neq 0$. Khi $h(T)$ khả nghịch, biến đổi nghịch đảo của $h(T)$ cũng là một đa thức theo $T$.

2.  Cho $T$ là một biến đổi lũy linh của không gian $V$, $W$ là một không gian con $T$-cyclic $r$ chiều, $\xi$ là một vectơ trong $W$. Nếu tồn tại một số nguyên $k$ sao cho

    $$
    T^{r-k}(\xi)=0
    $$

    thì tồn tại vectơ $\eta$ trong $W$ sao cho

    $$
    \xi=T^k(\eta)
    $$

3.  Cho $T$ là một biến đổi lũy linh của không gian $n$ chiều $V$, $x^r$ là đa thức tối tiểu của $T$, đặt $W_1$ là một không gian con $T$-cyclic $r$ chiều, khi đó tồn tại một không gian con bù $W_2$ của $W_1$ sao cho:

    $$
    V=W_1\oplus W_2
    $$

    và $W_2$ cũng bất biến dưới tác động của $T$.

4.  Cho $T$ là một biến đổi lũy linh của không gian $n$ chiều $V$, khi đó $V$ có thể được phân tích thành tổng trực tiếp của các không gian con $T$-cyclic:

    $$
    V=W_1\oplus W_2\oplus\cdots\oplus W_S
    $$

5.  Mỗi ma trận lũy linh cấp $n$ đều đồng dạng với một ma trận có dạng:

    $$
    N=\begin{pmatrix}
    N_{r_1} &   &   & 0\\
      & N_{r_2} &   &  \\
      &   & \cdots &  \\
    0 &   &   & N_{r_S}\\
    \end{pmatrix}
    $$

    trong đó mỗi $N_{r_i}$ là một khối Jordan lũy linh cấp $r_i$.

6.  Nếu quy định các không gian con $T$-cyclic $W_i$ được sắp xếp theo thứ tự giảm dần của số chiều $r_1\geq\cdots\geq r_S$, thì cách phân tích $V$ thành các không gian con $T$-cyclic được xác định duy nhất bởi $T$.
