Trang này chủ yếu giới thiệu các kiến thức cơ bản liên quan đến luồng trên mạng.

## Tổng quan

Mạng (network) là một đồ thị có hướng đặc biệt $G=(V,E)$, điểm khác biệt so với đồ thị có hướng thông thường là có thêm dung lượng và các đỉnh nguồn, đỉnh đích.

-   Mỗi cạnh $(u, v)$ trong $E$ đều có một trọng số gọi là dung lượng (capacity), ký hiệu là $c(u, v)$. Khi $(u,v)\notin E$, có thể giả định $c(u,v)=0$.

-   Trong $V$ có hai đỉnh đặc biệt: đỉnh nguồn (source) $s$ và đỉnh đích (sink) $t$ ($s \neq t$).

Đối với mạng $G=(V, E)$, luồng (flow) là một hàm từ tập cạnh $E$ vào tập số nguyên hoặc tập số thực, thỏa mãn các tính chất sau.

1.  Ràng buộc dung lượng: Đối với mỗi cạnh, lượng luồng đi qua cạnh đó không được vượt quá dung lượng của cạnh đó, tức là $0 \leq f(u,v) \leq c(u,v)$;
2.  Bảo toàn luồng: Ngoại trừ đỉnh nguồn và đỉnh đích, luồng ròng của bất kỳ đỉnh $u$ nào đều bằng $0$. Trong đó, ta định nghĩa luồng ròng của $u$ là $f(u) = \sum_{x \in V} f(u, x) - \sum_{x \in V} f(x, u)$.

Đối với mạng $G = (V, E)$ và luồng $f$ trên đó, ta định nghĩa giá trị của luồng $f$, ký hiệu $|f|$, là luồng ròng của $s$, tức $f(s)$. Theo hệ quả của tính bảo toàn luồng, giá trị này cũng bằng số đối của luồng ròng tại $t$, tức $-f(t)$.

Đối với mạng $G = (V, E)$, nếu $\{S, T\}$ là một phân hoạch của $V$ (tức là $S \cup T = V$ và $S \cap T = \varnothing$), đồng thời thỏa mãn $s \in S, t \in T$, thì ta gọi $\{S, T\}$ là một lát cắt $s$-$t$ (cut) của $G$. Ta định nghĩa dung lượng của lát cắt $s$-$t$ $\{S, T\}$ là $||S, T|| = \sum_{u \in S} \sum_{v \in T} c(u, v)$.

## Các bài toán thường gặp

Các bài toán luồng trên mạng phổ biến bao gồm nhưng không giới hạn ở các dạng bài toán sau.

-   Bài toán luồng cực đại: Đối với mạng $G = (V, E)$, gán giá trị luồng cho mỗi cạnh để thu được một luồng $f$ hợp lệ sao cho giá trị của luồng $f$ lớn nhất có thể. Khi đó ta gọi $f$ là luồng cực đại của $G$.
-   Bài toán lát cắt cực tiểu: Đối với mạng $G = (V, E)$, tìm một lát cắt $s$-$t$ $\{S, T\}$ hợp lệ sao cho tổng dung lượng của $\{S, T\}$ nhỏ nhất có thể. Khi đó ta gọi tổng dung lượng của $\{S, T\}$ là lát cắt cực tiểu của $G$.
-   Bài toán luồng cực đại chi phí cực tiểu: Trên mạng $G = (V, E)$, mỗi cạnh được gán thêm một trọng số $w(u, v)$, gọi là chi phí (cost), mang ý nghĩa chi phí phải trả để một đơn vị luồng đi qua $(u, v)$. Trong tất cả các luồng cực đại có thể của $G$, luồng có tổng chi phí nhỏ nhất được gọi là luồng cực đại chi phí cực tiểu.

Chúng ta sẽ giới thiệu chi tiết về chúng trong các chương sau.

## Bài tập ví dụ: 24 bài toán Luồng trên mạng

24 bài toán Luồng trên mạng là một danh sách bài tập được lưu truyền rộng rãi trên Internet tiếng Trung ([LibreOJ](https://loj.ac/problems/tag/30)/[Luogu](https://www.luogu.com.cn/problem/list?tag=332)), đã tồn tại ít nhất từ khoảng năm 2010. Danh sách bài tập này giới thiệu một số kỹ thuật kinh điển để mô hình hóa các bài toán khác thành bài toán luồng trên mạng. Do hạn chế của thời đại, những bài toán này chưa hẳn là các bài toán luồng trên mạng tiêu biểu nhất, nhưng vẫn rất đáng để những độc giả có định hướng theo đuổi lập trình thi đấu tham khảo.
