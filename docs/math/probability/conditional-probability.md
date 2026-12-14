## Tổng quan

Khi một biến cố đã xảy ra, xác suất của một số biến cố ngẫu nhiên sẽ thay đổi do lượng thông tin đã biết tăng lên. Ví dụ, khi quay gacha trong game mobile, ta có thể cho rằng trong một lần quay, việc ra 6 sao và không ra 6 sao có xác suất bằng nhau; nhưng khi đã quay liên tiếp $50$ lần mà vẫn không ra 6 sao nào, việc tiếp tục khăng khăng rằng "ra 6 sao và không ra 6 sao có xác suất bằng nhau" rõ ràng không còn hợp lý nữa.

Tóm lại, việc nghiên cứu xác suất xảy ra của biến cố dưới một số điều kiện đã biết là rất cần thiết.

## Xác suất có điều kiện

### Định nghĩa

Nếu biết biến cố $A$ đã xảy ra, xác suất để biến cố $B$ xảy ra dưới điều kiện này được gọi là **xác suất có điều kiện** (conditional probability), ký hiệu là $P(B|A)$.

Trong không gian xác suất $(\Omega, \mathcal{F}, P)$, nếu biến cố $A \in \mathcal{F}$ thỏa mãn $P(A) > 0$, thì xác suất có điều kiện $P(\cdot|A)$ được định nghĩa là

$$
P(B|A) = \frac{P(AB)}{P(A)} \quad \forall B \in \mathcal{F}
$$

Có thể kiểm chứng rằng $P(\cdot|A)$ được định nghĩa theo công thức trên là một hàm xác suất trên $(\Omega, \mathcal{F})$.

Từ định nghĩa xác suất có điều kiện, ta có thể suy ra trực tiếp hai đẳng thức sau:

-   **Công thức nhân xác suất**: Trong không gian xác suất $(\Omega, \mathcal{F}, P)$, nếu $P(A) > 0$, thì với mọi biến cố $B$ ta đều có

$$
P(AB) = P(A)P(B|A)
$$

-   **Công thức xác suất toàn phần**: Trong không gian xác suất $(\Omega, \mathcal{F}, P)$, nếu một họ các biến cố $A_1, \cdots, A_n$ đôi một xung khắc và có hợp là $\Omega$, thì với mọi biến cố $B$ ta đều có

$$
P(B) = \sum_{i=1}^{n} P(A_i)P(B|A_i)
$$

### Công thức Bayes

Nói chung, giả sử các nguyên nhân có thể dẫn đến biến cố $B$ xảy ra là $A_1, A_2, \cdots, A_n$, khi đã biết $P(A_i)$ và $P(B|A_i)$, ta có thể tính xác suất xảy ra biến cố $B$ thông qua công thức xác suất toàn phần. Tuy nhiên, trong nhiều trường hợp, ta cần dựa vào kết quả "biến cố $B$ đã xảy ra" để suy ngược lại xác suất xảy ra của từng biến cố nguyên nhân. Khi đó ta có

$$
P(A_i|B) = \frac{P(A_iB)}{P(B)} = \frac{P(A_i)P(B|A_i)}{\sum_{j=1}^{n} P(A_j)P(B|A_j)}
$$

Công thức trên chính là công thức Bayes.

## Tính độc lập của biến cố

Khi nghiên cứu xác suất có điều kiện, có thể xảy ra trường hợp $P(B|A) = P(B)$. Về mặt trực giác, việc biến cố $B$ có xảy ra hay không không cung cấp cho ta bất kỳ thông tin nào về biến cố $A$, tức là biến cố $B$ và biến cố $A$ "không liên quan" đến nhau. Do đó, ta có định nghĩa sau

### Định nghĩa

Nếu hai biến cố $A, B$ trong cùng một không gian xác suất thỏa mãn

$$
P(AB) = P(A)P(B)
$$

thì ta nói $A, B$ **độc lập** (independent). Đối với nhiều biến cố $A_1, A_2, \cdots, A_n$, ta nói chúng độc lập với nhau khi và chỉ khi với mọi tập con các biến cố $\{ A_{i_k} : 1 \leq i_1 < i_2 < \cdots < i_r \leq n \}$ ta đều có

$$
P( A_{i_1}A_{i_2} \cdots A_{i_r} ) = \prod_{k=1}^{r} P(A_{i_k})
$$

### Tính độc lập của nhiều biến cố

Đối với nhiều biến cố, nói chung không thể suy ra tính độc lập của tất cả các biến cố từ việc chúng độc lập từng đôi một. Xét phản ví dụ sau:

Có một viên xúc xắc hình tứ diện đều, trong đó ba mặt lần lượt được tô màu đỏ, xanh lục, xanh lam, và mặt còn lại có cả ba màu. Bây giờ tung viên xúc xắc này một lần, gọi các biến cố $A, B, C$ lần lượt là mặt tiếp xúc với mặt bàn có chứa màu đỏ, xanh lục, xanh lam.

Không khó để tính được $P(A) = P(B) = P(C) = \frac{1}{2}$, còn $P(AB) = P(BC) = P(CA) = P(ABC) = \frac{1}{4}$.

Rõ ràng $A, B, C$ độc lập từng đôi một, nhưng vì $P(ABC) \neq P(A)P(B)P(C)$ nên $A, B, C$ không độc lập.
