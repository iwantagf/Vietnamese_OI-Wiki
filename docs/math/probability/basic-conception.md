## Tổng quan

Khi nghiên cứu một hiện tượng ngẫu nhiên cụ thể, chúng ta thường tập trung vào các yếu tố sau:

-   Không gian mẫu $\Omega$, chỉ rõ tất cả các kết quả có thể xảy ra của hiện tượng ngẫu nhiên.
-   Trường biến cố $\mathcal{F}$, biểu thị tất cả các biến cố mà chúng ta quan tâm.
-   Xác suất $P$, mô tả mức độ khả năng xảy ra của mỗi biến cố.

## Không gian mẫu, biến cố ngẫu nhiên

### Định nghĩa

Một kết quả có thể xảy ra trong hiện tượng ngẫu nhiên mà không thể chia nhỏ hơn nữa được gọi là **điểm mẫu**. Tập hợp tất cả các điểm mẫu được gọi là **không gian mẫu**, thường được ký hiệu là $\Omega$.

Một **biến cố ngẫu nhiên** là một tập con của không gian mẫu $\Omega$, được cấu thành từ một số điểm mẫu, thường được ký hiệu bằng các chữ cái in hoa $A, B, C, \cdots$.

Đối với một kết quả $\omega$ của hiện tượng ngẫu nhiên và một biến cố ngẫu nhiên $A$, ta nói biến cố $A$ **đã xảy ra** khi và chỉ khi $\omega \in A$.

Ví dụ, số chấm thu được khi gieo một con xúc xắc là một hiện tượng ngẫu nhiên, không gian mẫu của nó có thể biểu diễn là $\Omega=\{1,2,3,4,5,6\}$. Đặt biến cố ngẫu nhiên $A$ là "số chấm thu được lớn hơn $4$", khi đó $A = \{ 5, 6 \}$. Nếu một lần gieo xúc xắc thu được số chấm $\omega = 3$, vì $\omega \notin A$, nên biến cố $A$ đã không xảy ra.

### Phép toán trên biến cố

Vì biến cố ngẫu nhiên được định nghĩa là tập con của không gian mẫu $\Omega$, các phép toán tập hợp (như giao, hợp, phần bù, v.v.) cũng áp dụng được cho biến cố ngẫu nhiên. Ký hiệu được giữ nhất quán với các phép toán tập hợp.

Đặc biệt, phép hợp biến cố $A \cup B$ cũng có thể ký hiệu là $A + B$, phép giao biến cố $A \cap B$ cũng có thể ký hiệu là $AB$, khi đó chúng cũng có thể được gọi tương ứng là **biến cố tổng** và **biến cố tích**.

## Trường biến cố

Khi nghiên cứu một hiện tượng ngẫu nhiên cụ thể, chúng ta cần xác định rõ những biến cố nào là những biến cố mà ta quan tâm. Theo định nghĩa của biến cố ngẫu nhiên, hiển nhiên ta có $\mathcal{F} \subset 2^{\Omega}$ (ký hiệu $2^{\Omega}$ biểu thị tập lũy thừa của $\Omega$), nhưng $\mathcal{F} = 2^{\Omega}$ lại không phải là điều bắt buộc. Điều này có thể hơi khó hiểu khi không gian mẫu $\Omega$ là hữu hạn, bởi suy cho cùng $2^{\Omega}$ tuy lớn hơn nhưng vẫn hữu hạn. Còn khi $\Omega$ là tập vô hạn, lực lượng của $2^{\Omega}$ trở nên lớn hơn nhiều, trong đó khó tránh khỏi việc xuất hiện một số biến cố "có tính chất không tốt lắm" mà ta không quan tâm; lúc này, việc từ bỏ một số tính chất chỉ để bao quát các biến cố đó sẽ trở nên lợi bất cập hại.

Mặc dù $\mathcal{F} = 2^{\Omega}$ không bắt buộc, điều này không có nghĩa là bất kỳ tập con nào của $2^{\Omega}$ cũng có thể trở thành trường biến cố. Chúng ta thường quan tâm đến xác suất của các biến cố thu được từ các phép toán trên biến cố, do đó mong muốn trường biến cố $\mathcal{F}$ thỏa mãn các điều kiện sau:

-   $\varnothing \in \mathcal{F}$;
-   Nếu $A \in \mathcal{F}$, thì biến cố đối $\bar{A} \in \mathcal{F}$;
-   Nếu có một dãy các biến cố $A_n \in \mathcal{F}, n = 1, 2, 3\dots$, thì $\bigcup A_n \in \mathcal{F}$.

Nói một cách ngắn gọn, trường biến cố $\mathcal{F}$ đóng dưới phép lấy phần bù và phép hợp đếm được, đồng thời chứa phần tử $\varnothing$.

Có thể chứng minh rằng trường biến cố $\mathcal{F}$ thỏa mãn ba điều kiện trên cũng đóng dưới phép giao đếm được.

Lấy ví dụ gieo xúc xắc, khi không gian mẫu được ký hiệu là $\Omega=\{1,2,3,4,5,6\}$, hai tập hợp sau đây đều có thể trở thành trường biến cố:

-   $\mathcal{F}_1 = \{ \varnothing, \Omega \}$
-   $\mathcal{F}_2 = \{ \varnothing, \{1, 3, 5\}, \{2, 4, 6\}, \Omega \}$

Nhưng hai tập hợp sau đây thì không thể:

-   $\mathcal{F}_3 = \{ \varnothing, \{1\}, \Omega \}$ (không đóng dưới phép lấy phần bù)
-   $\mathcal{F}_4 = \{ \{1, 3, 5\}, \{2, 4, 6\} \}$ (không chứa $\varnothing$ và không đóng dưới phép hợp)

## Xác suất

### Định nghĩa

#### Định nghĩa cổ điển

Trong thực tiễn giai đoạn đầu của lý thuyết xác suất, do các hiện tượng ngẫu nhiên được đề cập đều tương đối đơn giản, biểu hiện cụ thể là không gian mẫu $\Omega$ là tập hữu hạn và theo trực giác mọi điểm mẫu đều có khả năng xuất hiện như nhau, nên người ta đã đúc kết ra định nghĩa dưới đây:

Nếu một hiện tượng ngẫu nhiên thỏa mãn:

-   Chỉ có hữu hạn kết quả cơ bản;
-   Khả năng xuất hiện của mỗi kết quả cơ bản là như nhau;

Thì với mỗi biến cố $A$, xác suất của nó được định nghĩa là:

$$
P(A)=\frac{\#(A)}{\#(\Omega)}
$$

Trong đó $\#(\cdot)$ biểu thị độ đo kích thước của biến cố ngẫu nhiên (một tập hợp).

Về sau người ta nhận thấy định nghĩa này có thể mở rộng trực tiếp sang một phần các tình huống mà $\Omega$ vô hạn, từ đó hình thành nên cái gọi là [Mô hình xác suất hình học](https://baike.baidu.com/item/%E5%87%A0%E4%BD%95%E6%A6%82%E5%9E%8B/4035773).

#### Định nghĩa tiên đề hóa

Định nghĩa dựa trên nhận thức trực quan nêu trên có một lỗ hổng rất lớn về mặt logic: khi định nghĩa khái niệm "xác suất" lại dùng đến cách nói "khả năng", gây ra vấn đề định nghĩa vòng quanh. Đồng thời khái niệm "khả năng như nhau" khi không gian mẫu vô hạn sẽ gây ra sự nhập nhằng, từ đó dẫn đến một loạt vấn đề bao gồm cả [Nghịch lý Bertrand](https://baike.baidu.com/item/%E8%B4%9D%E7%89%B9%E6%9C%97%E6%82%96%E8%AE%BA/9241081).

Qua quá trình tìm tòi không ngừng, nhà toán học Liên Xô Kolmogorov vào năm 1933 trong cuốn sách *Cơ sở của Lý thuyết Xác suất* của mình lần đầu tiên đã đưa ra định nghĩa tiên đề hóa cho xác suất:

Hàm xác suất $P$ là một ánh xạ từ trường biến cố $\mathcal{F}$ vào đoạn đóng $[0, 1]$, và thỏa mãn:

-   **Tính chuẩn hóa**: Giá trị xác suất của biến cố $\Omega$ là $1$, tức là $P(\Omega)=1$.
-   **Tính cộng tính đếm được**: Nếu một dãy các biến cố $A_1, A_2, \cdots$ đôi một rời nhau, thì $P\left( \bigcup_{i \geq 1} A_i \right) = \sum_{i \geq 1} P(A_i)$.

### Tính chất của hàm xác suất

Với mọi biến cố ngẫu nhiên $A, B \in \mathcal{F}$, ta có:

-   **Tính đơn điệu**: Nếu $A \subset B$, thì có $P(A) \leq P(B)$.
-   **Nguyên lý bao hàm - loại trừ**: $P(A+B) = P(A) + P(B) - P(AB)$.
-   $P(A - B) = P(A) - P(AB)$, ở đây $A - B$ biểu thị hiệu hai tập hợp.

## Không gian xác suất

Như đã đề cập ở phần đầu, khi nghiên cứu một hiện tượng ngẫu nhiên cụ thể, chúng ta thường quan tâm đến không gian mẫu $\Omega$, trường biến cố $\mathcal{F}$ và hàm xác suất $P$. Chúng ta gọi bộ ba $(\Omega, \mathcal{F}, P)$ là một không gian xác suất.

Xác suất chỉ có ý nghĩa khi được thảo luận trong một không gian xác suất xác định. Nghịch lý Bertrand mà chúng ta đã nhắc đến ở trên suy cho cùng chính là phát sinh do định nghĩa không rõ ràng về không gian mẫu $\Omega$.

## Tài liệu tham khảo và chú thích

-   [Lý thuyết xác suất (nhánh toán học)\_Baidu Baike](https://baike.baidu.com/item/概率论/829122)
-   [Probability - Wikipedia](https://en.wikipedia.org/wiki/Probability)
