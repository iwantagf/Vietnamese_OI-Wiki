author: Marcythm, hsfzLZH1, abc1763613206, greyqz, Ir1d, billchenchina, Chrogeek, Enter-tainer, StudyingFather, MrFoodinChina, luoguyuntianming, sshwy, wood3

## Bài toán mở đầu

???+ note "[「HNOI2008」Đóng gói đồ chơi](https://loj.ac/problem/10188)"
    Có $n$ món đồ chơi xếp thành một hàng, món đồ chơi thứ $i$ có giá trị là $c_i$. Yêu cầu chia $n$ món đồ chơi này thành nhiều đoạn. Đối với một đoạn $[l,r]$, chi phí của nó là $(r-l+\sum_{i=l}^r c_i-L)^2$. Trong đó $L$ là một hằng số, hãy tìm tổng chi phí chia đoạn nhỏ nhất.
    
    $1\le n\le 5\times 10^4, 1\le L, c_i\le 10^7$.

### Cách làm DP naive { #cách-làm-dp-ngây-thơ }

Gọi $f_i$ là chi phí nhỏ nhất để chia $i$ vật phẩm đầu tiên thành các đoạn.

Công thức chuyển trạng thái: $f_i=\min_{j<i}\{f_j+(i-(j+1)+pre_i-pre_j-L)^2\}=\min_{j<i}\{f_j+(pre_i-pre_j+i-j-1-L)^2\}$.

Trong đó $pre_i$ biểu thị tổng của $i$ số đầu tiên, tức là $\sum_{j=1}^i c_j$.

Độ phức tạp thời gian của cách làm này là $O(n^2)$, không thể giải được bài toán này.

### Tối ưu hóa

Xét việc đơn giản hóa công thức chuyển trạng thái trên: đặt $s_i=pre_i+i,L'=L+1$, khi đó $f_i=\min_{j<i}\{f_j+(s_i-s_j-L')^2\}$.

Đưa các thành phần không liên quan đến $j$ ra ngoài, ta thu được

$$
f_i - (s_i-L')^2=\min_{j<i}\{f_j+s_j^2 + 2s_j(L'-s_i) \} 
$$

Xét phương trình đường thẳng dạng hệ số góc - tung độ gốc $y=kx+b$, chuyển vế ta được $b=y-kx$. Ta biểu diễn thông tin liên quan đến $j$ dưới dạng $y$, biểu diễn thông tin liên quan đồng thời đến cả $i,j$ dưới dạng $kx$, và biểu diễn thông tin cần tối thiểu hóa (thông tin liên quan đến $i$) dưới dạng $b$, tức là tung độ gốc. Cụ thể, đặt

$$
\begin{aligned}
x_j&=s_j\\
y_j&=f_j+s_j^2\\
k_i&=-2(L'-s_i)\\
b_i&=f_i-(s_i-L')^2\\
\end{aligned}
$$

Khi đó công thức chuyển trạng thái được viết thành $b_i = \min_{j<i}\{ y_j-k_ix_j \}$. Ta coi $(x_j,y_j)$ là các điểm trên mặt phẳng hai chiều, khi đó $k_i$ biểu thị hệ số góc của đường thẳng, còn $b_i$ biểu thị tung độ gốc của đường thẳng có hệ số góc $k_i$ đi qua điểm $(x_j,y_j)$. Bài toán được quy về việc chọn $j$ phù hợp ($1\le j<i$) để tối thiểu hóa tung độ gốc của đường thẳng.

![slope\_optimization](../images/optimization.svg)

Như hình vẽ, ta tịnh tiến đường thẳng có hệ số góc $k_i$ này từ dưới lên trên cho đến khi có một điểm $(x_p,y_p)$ nằm trên đường thẳng này, khi đó $b_i=y_p-k_ix_p$, và lúc này $b_i$ đạt giá trị nhỏ nhất. Sau khi tính xong $f_i$, ta thêm điểm $(x_i,y_i)$ vào tập hợp điểm để làm quyết định DP mới. Vậy, ta cần duy trì tập hợp điểm này như thế nào?

Dễ thấy, những điểm có khả năng làm cho $b_i$ đạt giá trị nhỏ nhất chắc chắn phải nằm trên bao lồi dưới. Do đó khi tìm $p$, ta không cần duyệt qua tất cả $i-1$ điểm mà chỉ cần xét các điểm trên bao lồi. Trong bài toán này, $k_i$ tăng dần theo $i$, nên ta có thể dùng hàng đợi đơn điệu để duy trì bao lồi.

Cụ thể, gọi $K(a,b)$ là hệ số góc của đường thẳng đi qua $(x_a,y_a)$ và $(x_b,y_b)$. Xét hàng đợi $q_l,q_{l+1},\ldots,q_r$ duy trì các điểm trên bao lồi dưới. Tức là, với mọi $l<i<r$, luôn có $K(q_{i-1},q_i) < K(q_i,q_{i+1})$.

Ta duy trì một con trỏ $e$ để tính giá trị nhỏ nhất của $b_i$. Ta cần tìm một $e$ thỏa mãn $K(q_{e-1},q_e)\le k_i< K(q_e,q_{e+1})$ (đặc biệt, cần kiểm tra riêng khi $e=l$ hoặc $e=r$), khi đó $p=q_e$, nghĩa là $q_e$ là điểm quyết định tối ưu của $i$. Do $k_i$ đơn điệu tăng, số lần di chuyển của $e$ là $O(1)$ khấu hao.

Khi chèn một điểm $(x_i,y_i)$, ta kiểm tra xem $K(q_{r-1},q_r)<K(q_r,i)$ có đúng không; nếu bất đẳng thức không thỏa mãn thì đẩy $q_r$ ra khỏi hàng đợi cho đến khi bất đẳng thức thỏa mãn. Sau đó chèn $i$ vào cuối hàng đợi $q$.

Như vậy ta đã tối ưu hóa độ phức tạp của DP xuống $O(n)$.

Tóm tắt lại thuật toán cho bài toán mẫu tối ưu hóa hệ số góc trên:

1.  Đưa trạng thái ban đầu vào hàng đợi.
2.  Mỗi lần dùng một đường thẳng $f(i)$ liên quan đến $i$ để tiếp xúc với bao lồi đang duy trì, tìm quyết định tối ưu và cập nhật $dp_i$.
3.  Thêm trạng thái $dp_i$. Nếu một trạng thái (tức một điểm trên bao lồi) không còn nằm trên bao lồi sau khi thêm $dp_i$, cần loại bỏ nó trước khi thêm $dp_i$.

Tiếp theo, chúng ta sẽ giới thiệu các ứng dụng nâng cao của tối ưu hóa hệ số góc, kết hợp tối ưu hóa hệ số góc với tìm kiếm nhị phân / chia để trị / cấu trúc dữ liệu, v.v., để duy trì các phương trình DP có tính chất không quá đẹp (thiếu một số tính chất đơn điệu).

## Tối ưu hóa DP bằng Tìm kiếm nhị phân / CDQ / Cây cân bằng

Khi tìm quyết định tối ưu tại điểm $i$, ta sẽ dùng một đường thẳng $f(i)$ liên quan đến $i$ để tiếp xúc với bao lồi đang duy trì. Điểm tiếp xúc chính là quyết định tối ưu.

Trong bài toán ví dụ trên, hệ số góc của đường thẳng biến thiên đơn điệu theo $i$, nhưng đối với một số bài toán, hệ số góc không đơn điệu. Lúc này ta cần duy trì mọi đỉnh trên bao lồi, rồi mỗi lần dùng đường thẳng hiện tại tiếp xúc với bao lồi này. Quá trình này có thể giải quyết bằng tìm kiếm nhị phân, vì hệ số góc giữa hai điểm kề nhau trên bao lồi có tính đơn điệu.

???+ note "Đóng gói đồ chơi (biến thể)"
    Có $n$ món đồ chơi xếp thành một hàng, món đồ chơi thứ $i$ có giá trị là $c_i$. Yêu cầu chia $n$ món đồ chơi này thành nhiều đoạn. Đối với một đoạn $[l,r]$, chi phí của nó là $(r-l+\sum_{i=l}^r c_i-L)^2$. Trong đó $L$ là một hằng số, hãy tìm tổng chi phí chia đoạn nhỏ nhất.
    
    $1\le n\le 5\times 10^4,1\le L\le 10^7,-10^7\le c_i\le 10^7$.

Điểm khác biệt duy nhất giữa bài toán này và bài «Đóng gói đồ chơi» là giá trị của đồ chơi có thể âm. Tiếp nối ý tưởng trước đó, gọi $f_i$ là chi phí nhỏ nhất để chia $i$ vật phẩm đầu tiên thành các đoạn.

Công thức chuyển trạng thái: $f_i=\min_{j<i}\{f_j+(pre_i-pre_j+i-j-1-L)^2\}$.

Trong đó $pre_i = \sum_{j=1}^i c_j$.

Thực hiện phép biến đổi tương tự với phương trình

$$
f_i - (s_i-L')^2=\min_{j<i}\{f_j+s_j^2 + 2s_j(L'-s_i) \} 
$$

Tuy nhiên lúc này có hai điều kiện không còn đúng nữa:

1.  Hệ số góc của đường thẳng không còn đơn điệu;
2.  Hoành độ của các điểm quyết định được thêm vào mỗi lần không còn đơn điệu.

Vẫn xét việc duy trì bao lồi dưới.

Khi tìm điểm quyết định tối ưu, tức là khi dùng đường thẳng tiếp xúc với bao lồi dưới, ta đổi từ việc tìm ở đầu hàng đợi đơn điệu sang: tìm kiếm nhị phân trên bao lồi dưới. Ta tìm kiếm nhị phân ra cạnh của bao lồi dưới có hệ số góc gần với hệ số góc của đường thẳng nhất, từ đó tìm được quyết định tối ưu.

Khi thêm một điểm quyết định, tức là thêm một điểm vào bao lồi dưới, ta có hai cách để duy trì.

Cách thứ nhất là dùng trực tiếp cây cân bằng để duy trì bao lồi dưới. Khi đó thao tác tìm kiếm nhị phân điểm quyết định chuyển thành tìm kiếm nhị phân trên cây cân bằng, còn việc chèn điểm quyết định chuyển thành chèn một nút vào cây cân bằng và xóa đi các điểm bị đẩy ra khỏi bao lồi. Cách này có ý tưởng ngắn gọn nhưng cài đặt phức tạp.

Dưới đây giới thiệu một cách làm dựa trên [Chia để trị CDQ](../../misc/cdq-divide.md).

Gọi $\text{CDQ}(l,r)$ là việc tính $f_i,i\in [l,r]$. Xét $\text{CDQ}(1,n)$:

-   Trước tiên ta gọi $\text{CDQ}(1,mid)$ để tính $f_i,i\in[1,mid]$. Sau đó ta dựng bao lồi dưới cho các điểm quyết định trong đoạn $[1,mid]$, rồi dùng bao lồi dưới này để cập nhật $f_i,i\in [mid+1,n]$. Lúc này tập hợp điểm quyết định của ta là cố định, không giống như trước đây vừa tính giá trị DP vừa thêm điểm quyết định, nên ta có thể sắp xếp các $f_i$ với $i \in [mid+1,n]$ theo hệ số góc $k_i$ của đường thẳng trước, rồi dùng hàng đợi đơn điệu để tính giá trị DP. Tất nhiên, cũng có thể dùng tìm kiếm nhị phân trên bao lồi dưới tĩnh để tính giá trị DP.

-   Đối với mỗi điểm trong $[mid+1,n]$, nếu vị trí quyết định tối ưu của nó nằm trong đoạn $[1,mid]$, thì ở bước thao tác này nó sẽ được cập nhật thành đáp án tối ưu. Sau khi thực hiện xong bước này, ta thấy tất cả các điểm trong $[1,mid]$ đã phát huy hết tác dụng, việc chúng có còn tồn tại trong bao lồi hay không không còn ảnh hưởng đến việc cập nhật đáp án sau này nữa. Vì vậy ta có thể bỏ qua luôn các điểm quyết định của đoạn này và dùng $\text{CDQ}(mid+1,n)$ để giải quyết phần bài toán còn lại ở nửa phải.

Độ phức tạp thời gian $O(n\log^2 n)$.

So sánh giữa «Đóng gói đồ chơi» và «Đóng gói đồ chơi (biến thể)», ta có thể rút ra hai điểm sau:

-   Tìm kiếm nhị phân / CDQ / cây cân bằng, v.v. có thể tối ưu hóa việc tính toán phương trình DP, làm giảm độ phức tạp ở một mức độ nhất định, nhưng không thể thay đổi bản thân phương trình đó.
-   Tính chất của phương trình DP phụ thuộc vào đặc trưng của dữ liệu, nhưng bản thân phương trình DP lại phụ thuộc vào mô hình toán học trong bài toán.

## Tổng kết

DP tối ưu hóa hệ số góc cần được vận dụng linh hoạt, tôn chỉ của nó là chuyển bài toán tối ưu hóa thành bài toán tìm cực trị của tung độ gốc liên quan đến bao lồi trên mặt phẳng hai chiều. Khi gặp phương trình có tính chất không quá đẹp, đôi khi cần kết hợp thêm các cấu trúc dữ liệu để giải quyết, khi đó cần tùy vào từng bài toán cụ thể mà xử lý.

## Bài tập

-   [「SDOI2016」Hành trình](https://loj.ac/problem/2035)
-   [「ZJOI2007」Xây dựng nhà kho](https://loj.ac/problem/10189)
-   [「APIO2010」Đội đặc nhiệm](https://loj.ac/problem/10190)
-   [「JSOI2011」Chanh](https://www.luogu.com.cn/problem/P5504)
-   [「Codeforces 311B」Cats Transport](http://codeforces.com/problemset/problem/311/B)
-   [「NOI2007」Đổi tiền tệ](https://loj.ac/problem/2353)
-   [「NOI2019」Đường về nhà](https://loj.ac/problem/3156)
-   [「NOI2016」Nhật ký uống nước của quốc vương](https://uoj.ac/problem/223)
-   [「NOI2014」Mua vé](https://uoj.ac/problem/7)
