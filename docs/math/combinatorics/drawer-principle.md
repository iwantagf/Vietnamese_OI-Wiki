## Định nghĩa

Nguyên lý ngăn kéo, hay còn gọi là nguyên lý chuồng bồ câu (the pigeonhole principle).

Nguyên lý này thường được dùng trong chứng minh sự tồn tại và tìm nghiệm trong trường hợp xấu nhất.

## Trường hợp đơn giản

Chia $n+1$ vật thể vào $n$ nhóm, khi đó có ít nhất một nhóm chứa từ hai vật thể trở lên.

Định lý này khá hiển nhiên; ta có thể chứng minh bằng phương pháp phản chứng: giả sử mỗi nhóm có tối đa $1$ vật thể, khi đó có nhiều nhất $1\times n$ vật thể, trái với thực tế là có $n+1$ vật thể (mâu thuẫn).

## Tổng quát hóa

Chia $n$ vật thể vào $k$ nhóm, khi đó tồn tại ít nhất một nhóm chứa số vật thể lớn hơn hoặc bằng $\left \lceil \dfrac{n}{k} \right \rceil$.

Dạng tổng quát cũng có thể được chứng minh bằng phản chứng: nếu mỗi nhóm chứa ít hơn $\left \lceil \dfrac{n}{k} \right \rceil$ vật thể, thì tổng số vật thể $S\leq (\left \lceil \dfrac{n}{k} \right \rceil -1 ) \times k=k\left\lceil \dfrac{n}{k} \right\rceil-k < k(\dfrac{n}{k}+1)-k=n$, dẫn đến mâu thuẫn.

Ngoài ra, phép phân hoạch còn có thể được làm yếu thành phép phủ mà kết luận không đổi.  
Cho tập hợp $S$, xét một họ các tập con khác rỗng của $S$ là $\{A_1,A_2\ldots A_k\}$

-   Nếu thỏa mãn $\bigcup_{i=1}^k A_i=S$ thì được gọi là một phép phủ (cover) của $S$.
-   Nếu một phép phủ còn thỏa mãn $i\neq j\to A_i\cap A_j=\varnothing$ thì được gọi là một phân hoạch của $S$.

Nguyên lý chuồng bồ câu có thể được phát biểu như sau: với một phép phủ $\{A_1,A_2\ldots A_k\}$ của $S$, tồn tại ít nhất một tập hợp $A_i$ thỏa mãn $\left\vert A_i \right\vert \geq \left\lceil \dfrac{\left\vert S \right\vert}{k} \right\rceil$.

## Tài liệu tham khảo

-   [Wikipedia: Pigeonhole principle](https://en.wikipedia.org/wiki/Pigeonhole_principle)
-   *Discrete Mathematics and Its Applications*: Chapter 6, Section 1
