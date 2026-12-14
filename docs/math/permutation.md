author: 2008verser, aofall, CoelacanthusHex, Early0v0, Great-designer, Marcythm, Persdre, shuzhouliu, Tiphereth-A, Enter-tainer, gavinliu266, gi-b716, hjsjhn, Ir1d, MegaOwIer, wjy-yy, c-forrest

Phép thế và hoán vị là những khái niệm rất phổ biến trong nhiều dạng bài toán khác nhau.

???+ warning "Bài viết này không bàn về số chỉnh hợp"
    Chủ đề của bài viết này là hoán vị (toàn phần), không phải số chỉnh hợp trong tổ hợp. Để biết thêm về số chỉnh hợp, bạn nên tham khảo [Tổ hợp](./combinatorics/combination.md).

???+ info "Quy ước"
    Nếu không có giải thích gì thêm, bài viết này luôn xét các tập hợp hữu hạn.

## Định nghĩa

Một song ánh (tức tương ứng một-một) $\sigma$ từ tập hợp $X$ vào chính nó được gọi là một **phép thế** (permutation) của $X$. Nếu trên tập hợp $X$ còn có quan hệ [thứ tự toàn phần](./order-theory.md#quan-hệ-hai-ngôi), thì một phép thế của nó cũng thường được gọi là một **hoán vị** (permutation). Quan hệ thứ tự toàn phần này được gọi là thứ tự tự nhiên trên tập hợp.

??? info "«Phép thế» và «Hoán vị»"
    Trong ngữ cảnh tiếng Trung, «phép thế» (置换) thường chỉ việc thay đổi thứ tự các phần tử, còn «hoán vị» (排列) thường chỉ việc sắp xếp các phần tử thành một hàng. Khi giữa các phần tử tồn tại một thứ tự tự nhiên, hai khái niệm này là một: «hoán vị» có thể xem là kết quả của «phép thế»; ngược lại, so với thứ tự tự nhiên của các phần tử, thứ tự các phần tử trong «hoán vị» chính là cách xác định «phép thế». Vì khi dùng từ «hoán vị» trong bài viết này luôn ngầm định tập hợp có sẵn thứ tự tự nhiên, nên bài viết sẽ không cố ý phân biệt hai khái niệm này.
    
    Tất nhiên, các phần tử không có thứ tự tự nhiên vẫn có thể thực hiện «sắp xếp / hoán vị». Loại sắp xếp này thường xuất hiện trong các bài toán đếm tổ hợp và nằm ngoài phạm vi thảo luận của bài viết này.

Giả sử kích thước của tập hợp $X$ là $n$, khi đó tổng số phép thế trên $X$ là $n!$. Đặc biệt, $0!=1$, tức là trên tập rỗng có duy nhất một phép thế, đó là phép thế rỗng.

???+ info "Ký hiệu"
    Phép thế xét mối quan hệ tương ứng giữa các phần tử mà không quan tâm cụ thể các phần tử là gì. Do đó, khi thảo luận về một tập hợp có kích thước $n$, người ta thường giả sử tập hợp đang xét là $\{1,2,\cdots,n\}$; và khi cần thứ tự tự nhiên trên tập hợp, thường giả sử sử dụng thứ tự tự nhiên của các số tự nhiên.

## Cách biểu diễn

Có nhiều cách để biểu diễn một phép thế. Ở đây, ta lấy phép thế sau làm ví dụ để thảo luận về các cách biểu diễn khác nhau:

$$
\sigma(1) = 2,\
\sigma(2) = 6,\
\sigma(3) = 5,\
\sigma(4) = 4,\
\sigma(5) = 3,\
\sigma(6) = 1.
$$

### Ký hiệu hai dòng

Phép thế trên tập hợp $X=\{x_1,x_2,\cdots,x_n\}$ có thể được biểu diễn dưới dạng

$$
\sigma=\begin{pmatrix}x_1&x_2&\cdots&x_n\\
x_{p_1}&x_{p_2}&\cdots&x_{p_n}
\end{pmatrix}.
$$

Cách viết này biểu thị phép thế $\sigma$ ánh xạ phần tử $x_i$ tới $x_{p_i}$. Tất nhiên, ở đây cần có $X=\{x_{p_1},x_{p_2},\cdots,x_{p_n}\}$. Trong biểu diễn ký hiệu hai dòng của phép thế, thứ tự xuất hiện của các phần tử ở dòng đầu tiên không quan trọng, điều quan trọng là mối quan hệ tương ứng giữa hai dòng.

Ví dụ, phép thế ở trên có thể được viết theo ký hiệu hai dòng là

$$
\sigma=
\begin{pmatrix}
1 & 2 & 3 & 4 & 5 & 6 \\
2 & 6 & 5 & 4 & 3 & 1
\end{pmatrix},
$$

tất nhiên cũng có thể viết là

$$
\sigma=
\begin{pmatrix}
6 & 5 & 4 & 3 & 2 & 1 \\
1 & 3 & 4 & 5 & 6 & 2
\end{pmatrix}.
$$

### Ký hiệu một dòng

Trong nhiều trường hợp, tập hợp $X$ có sẵn thứ tự tự nhiên. Nếu trong ký hiệu hai dòng ta mặc định viết dòng đầu tiên theo thứ tự tự nhiên và lược bỏ dòng đầu đó đi, thì phép thế có thể được biểu diễn là

$$
\sigma=\sigma(1)\sigma(2)\cdots\sigma(n).
$$

Cách viết này gần với khái niệm hoán vị trong ngôn ngữ tự nhiên hơn. Vì vậy, đôi khi người ta cũng gọi bộ có thứ tự này là «hoán vị».

Ví dụ ở trên khi viết bằng ký hiệu một dòng sẽ là

$$
\sigma=265431.
$$

Ký hiệu một dòng này thường được dùng để so sánh thứ tự giữa các hoán vị khác nhau.

### Biểu diễn xích

Phép thế còn có một cách biểu diễn gọn gàng hơn, gọi là biểu diễn xích của phép thế. Cách này biểu diễn phép thế thành tích của một loạt các xích rời nhau. Dưới đây là các bước để viết một phép thế cho trước dưới dạng biểu diễn xích.

Cho một phép thế $\sigma$, ta có thể viết dưới dạng biểu diễn xích qua các bước sau:

1.  Nếu trong $X$ vẫn còn phần tử chưa được viết ra, hãy viết một dấu ngoặc mở, rồi viết một phần tử bất kỳ trong số đó;
2.  Khi phần tử vừa viết trước đó là $x$:
    -   Nếu $\sigma(x)$ đã được viết trước đó, hãy viết dấu ngoặc đóng và quay lại bước 1;
    -   Nếu $\sigma(x)$ chưa được viết trước đó, hãy viết $\sigma(x)$ và tiếp tục bước 2;
3.  Lặp lại các bước trên cho đến khi tất cả các phần tử của $X$ đều đã được viết ra.

Mỗi cặp dấu ngoặc là một xích (cycle). Số lượng phần tử trong ngoặc được gọi là độ dài của xích tương ứng. Trong thực tế, người ta thường lược bỏ các xích có độ dài bằng một.

Ví dụ ở trên khi viết bằng biểu diễn xích sẽ là

$$
\sigma=(126)(35)(4)=(126)(35).
$$

Trong phép biến đổi đồng nhất, mọi xích đều có độ dài bằng một, thường được ký hiệu là $(1)$ thay vì lược bỏ toàn bộ.

## Phép hợp

Phép hợp của hai phép thế chính là phép hợp của hai ánh xạ. Phép hợp của hai phép thế cũng thường được gọi là phép nhân hai phép thế.

Cho hai phép thế

$$
\sigma=\begin{pmatrix}x_1&x_2&\cdots&x_n\\ x_{p_1}&x_{p_2}&\cdots&x_{p_n}\end{pmatrix},\ \pi=\begin{pmatrix}x_{p_1}&x_{p_2}&\cdots&x_{p_n}\\ x_{q_1}&x_{q_2}&\cdots&x_{q_n}\end{pmatrix},
$$

khi đó, tích của chúng $\pi\circ\sigma$ là

$$
\pi\circ\sigma=\begin{pmatrix}x_1&x_2&\cdots&x_n\\
x_{q_1}&x_{q_2}&\cdots&x_{q_n}\end{pmatrix}.
$$

Nói một cách đơn giản, đầu tiên đi qua ánh xạ $\sigma$, sau đó đi qua ánh xạ $\pi$. Lưu ý rằng trong ký hiệu hai dòng ở trên, thứ tự ở dòng thứ hai của ánh xạ bên trong $\sigma$ khớp với thứ tự ở dòng thứ nhất của ánh xạ bên ngoài $\pi$.

Vì phép thế $\sigma$ và $\pi$ về bản chất là hai ánh xạ, nên $(\pi\circ\sigma)(x)=\pi(\sigma(x))$. Thứ tự thực hiện phép hợp hai phép thế là từ phải sang trái. Phép nhân phép thế không có tính chất giao hoán, vì vậy tính toán sai thứ tự có thể dẫn đến kết quả sai.

Việc hợp liên tiếp nhiều lần cùng một phép thế được gọi là lũy thừa của phép thế, có thể dùng [Lũy thừa nhanh](./binary-exponentiation.md#hoán-vị-nhiều-lần) để tăng tốc tính toán.

### Phép thế nghịch đảo

Vì phép thế là một song ánh, nên mọi phép thế luôn có phép thế nghịch đảo tương ứng.

Cho phép thế

$$
\sigma=\begin{pmatrix}x_1&x_2&\cdots&x_n\\ x_{p_1}&x_{p_2}&\cdots&x_{p_n}\end{pmatrix},
$$

phép thế nghịch đảo của nó là

$$
\sigma^{-1}=\begin{pmatrix}x_{p_1}&x_{p_2}&\cdots&x_{p_n}\\x_1&x_2&\cdots&x_n\end{pmatrix}.
$$

Trong biểu diễn xích, chỉ cần lấy nghịch đảo của từng xích là sẽ thu được nghịch đảo của phép thế ban đầu; mà để lấy nghịch đảo của một xích, ta chỉ cần đảo ngược thứ tự viết các phần tử trong xích đó. Ví dụ, biểu diễn xích của phép thế nghịch đảo của $\sigma$ trong ví dụ trên là

$$
\sigma^{-1} = (621)(53) = (162)(35).
$$

Cho một hoán vị của $1\sim n$, nó và dãy vị trí xuất hiện của từng phần tử trong hoán vị đó là hai hoán vị nghịch đảo của nhau.

## Xích

Bản thân **xích** (cycle) là một phép thế đặc biệt. Đặc trưng của xích là từ bất kỳ phần tử $x$ nào trong xích, ta đều có thể thu được bất kỳ phần tử $y$ nào khác trong xích đó bằng cách áp dụng lặp lại phép thế $\sigma$. Một xích có độ dài $k$ còn được gọi là **$k$-xích** ($k$-cycle). Áp dụng lặp lại một $k$-xích đúng $k$ lần sẽ thu được phép biến đổi đồng nhất, tức là mọi phần tử đều quay trở về vị trí ban đầu.

Biểu diễn xích của một phép thế có thể được xem như việc viết phép thế đó thành tích của các phép thế đặc biệt này (tức các xích), do đó biểu diễn xích còn được gọi là **phân tích xích** (cycle decomposition) của phép thế. Đối với mỗi phép thế, cách phân tích nó thành tích các xích là duy nhất (nếu không xét thứ tự của các xích). Xích có thể được xem là đơn vị cơ bản cấu thành nên phép thế.

Phân tích xích của một phép thế có ý nghĩa hình học rất rõ ràng. Nếu xem mỗi cặp có thứ tự $(x,\sigma(x))$ trong phép thế trên tập $X$ như một cạnh của đồ thị có hướng với tập đỉnh là $X$, thì các xích chính là các chu trình trên đồ thị này. Nếu phép thế $\sigma$ có thể phân tích thành $m$ xích, điều đó có nghĩa là đồ thị có hướng tương ứng có tổng cộng $m$ chu trình (bao gồm cả khuyên). Các chu trình này tự nhiên rời nhau từng đôi một.

### Điểm bất động

Các phần tử nằm trong $1$-xích chính là **điểm bất động** (fixed point) của phép thế. Đối với phép thế $\sigma$ trên tập hợp $X$, người ta thường dùng $X^\sigma$ để ký hiệu tập hợp các điểm bất động của $\sigma$, tức là $X^\sigma=\{x\in X:\sigma(x)=x\}$.

### Phép chuyển vị

$2$-xích còn được gọi là **phép chuyển vị** (transposition). Nói cách khác, phép chuyển vị là phép thế chỉ hoán đổi vị trí của đúng một cặp phần tử. Biểu diễn xích của nó là $(x_ix_j)$, biểu thị việc nó đổi chỗ $x_i$ và $x_j$ cho nhau.

Mọi phép thế đều có thể được viết thành tích của một loạt các phép chuyển vị. Điều này tương đương với việc: mọi hoán vị ở thứ tự bất kỳ đều có thể khôi phục về thứ tự tăng dần chuẩn thông qua một loạt các thao tác đổi chỗ hai phần tử. Đây chính là điều mà các thuật toán sắp xếp dựa trên phép đổi chỗ thực hiện.

Hơn thế nữa, tính đúng đắn của [thuật toán sắp xếp nổi bọt (Bubble Sort)](../basic/bubble-sort.md) thực chất cho thấy mọi phép thế đều có thể viết thành tích của một loạt các phép chuyển vị kề nhau. Ở đây, **phép chuyển vị kề nhau** (adjacent transposition) chỉ phép chuyển vị chỉ đổi chỗ hai phần tử nằm liền kề nhau.

## Tính chất

Trong các ứng dụng, ta thường cần quan tâm đến tính chất của từng phép thế riêng lẻ.

### Tính chẵn lẻ

Cách phân tích một xích thành các phép chuyển vị không phải là duy nhất. Ví dụ:

$$
(123)=(13)(12)=(12)(23)=(12)(13)(12)(13).
$$

Tuy nhiên, khi phân tích một phép thế thành một loạt các phép chuyển vị, tính chẵn lẻ của số lượng phép chuyển vị cần dùng là cố định. Tính chẵn lẻ của số lượng phép chuyển vị trong một phân tích phép thế được gọi là **tính chẵn lẻ** (parity) của phép thế đó.

Phép thế có thể phân tích thành tích của một số chẵn các phép chuyển vị được gọi là phép thế chẵn, còn phép thế phân tích thành tích của một số lẻ các phép chuyển vị được gọi là phép thế lẻ. Khi $n\ge2$, trong các phép thế $n$ phần tử, số lượng phép thế chẵn và số lượng phép thế lẻ bằng nhau.

### Dấu

Dựa vào tính chẵn lẻ của phép thế, ta có thể định nghĩa **dấu** (sign) của phép thế, ký hiệu là $\operatorname{sgn}\sigma$. Dấu của phép thế chẵn được định nghĩa là $+1$, dấu của phép thế lẻ được định nghĩa là $-1$.

Dấu của tích hai phép thế bằng tích dấu của chúng, tức là

$$
\operatorname{sgn}(\pi\circ\sigma)=\operatorname{sgn}
\pi\cdot\operatorname{sgn}\sigma.
$$

Nói cách khác, hợp của hai phép thế cùng tính chẵn lẻ là một phép thế chẵn, còn hợp của hai phép thế khác tính chẵn lẻ là một phép thế lẻ. Kết luận này là hiển nhiên khi nhìn từ góc độ phân tích thành các phép chuyển vị.

Đặc biệt, một phép chuyển vị đơn lẻ chắc chắn sẽ làm thay đổi tính chẵn lẻ của phép thế. Vì vậy, mặc dù cách phân tích cùng một phép thế thành các phép chuyển vị không duy nhất, nhưng tính chẵn lẻ của số lượng phép chuyển vị cần thiết là xác định.

Dấu của phép thế xuất hiện trong [khai triển Leibniz của định thức](./linear-algebra/determinant.md#định-nghĩa-bằng-phương-pháp-hoán-vị-toàn-phần).

### Bậc của phép thế

**Bậc** (order) của một phép thế là số nguyên dương $a$ nhỏ nhất thỏa mãn điều kiện: sau khi lặp lại phép thế đó $a$ lần, tất cả các phần tử đều quay trở lại vị trí ban đầu. Tức là

$$
\operatorname{ord}\sigma=\min\{a\in\mathbf N_+:\sigma^a=(1)\}.
$$

Trên một tập hợp hữu hạn, bậc của mọi phép thế đều là hữu hạn. Điều này có nghĩa là xuất phát từ thứ tự ban đầu, chỉ cần lặp lại việc xáo trộn một dãy theo một quy luật cố định, trong một thời gian hữu hạn ta luôn có thể đưa dãy về lại trạng thái ban đầu.

### Dạng của phép thế

Khi phân tích xích một phép thế gồm $n$ phần tử, **dạng** (cycle type) của phép thế chính là đa tập hợp (multiset) chứa độ dài các xích trong phân tích đó. Độ dài các xích này tạo thành một phân hoạch số nguyên của $n$. Nếu trong phân tích thu được có tổng cộng $\alpha_k$ xích độ dài $k$, thì dạng của phép thế thường được ký hiệu là

$$
1^{\alpha_1}2^{\alpha_2}\cdots n^{\alpha_n},
$$

và các số mũ này thỏa mãn $\sum_{k=1}^nk\alpha_k=n$.

Với một dạng phép thế cho trước, số lượng các phép thế khác nhau có dạng đó là

$$
\frac{n!}{1^{\alpha_1}2^{\alpha_2}\cdots n^{\alpha_n}\alpha_1!\alpha_2!\cdots\alpha_n!}.
$$

??? note "Phân tích"
    Điều này là do với bất kỳ hoán vị nào của $1\sim n$, ta đều có thể chia nó thành phân tích xích tương ứng theo dạng phép thế đã cho. Tuy nhiên, thứ tự giữa các xích có cùng độ dài không làm thay đổi phép thế, nên tổng số cách cần chia cho $\prod_k\alpha_k!$. Ngoài ra, bên trong cùng một xích thực chất là một hoán vị vòng tròn, việc chọn điểm bắt đầu cũng không làm thay đổi phép thế, nên cần chia tiếp cho $\prod_kk^{\alpha_k}$. Từ đó ta thu được công thức trên.

Nếu chỉ cho trước số lượng xích $k$ trong phân tích của phép thế, thì số lượng các phép thế khác nhau là [Số Stirling loại một](./combinatorics/stirling.md#số-stirling-loại-một-stirling-number) $\begin{bmatrix}n\\ k\end{bmatrix}$. Số lượng các dạng khác nhau chính là [số phân hoạch](./combinatorics/partition.md) $p_n$ của $n$.

Từ dạng của phép thế, ta có thể dễ dàng xác định các tính chất như bậc và tính chẵn lẻ của phép thế đó.

Vì bậc của một $k$-xích là $k$ và các xích khác nhau thì rời nhau, nên bậc của phép thế $\sigma$ chính là

$$
\operatorname{lcm}\{k:\alpha_k>0\}.
$$

Tương tự, vì tính chẵn lẻ của một $k$-xích ngược với tính chẵn lẻ của $k$, nên tính chẵn lẻ của phép thế $\sigma$ chính là tính chẵn lẻ của

$$
\sum_k(k-1)\alpha_k=\sum_{k}k\alpha_k-\sum_{k}\alpha_k=n-c(\sigma).
$$

Ở đây, $c(\sigma)$ là số lượng các xích (bao gồm cả $1$-xích, tức các điểm bất động).

Dạng của phép thế đóng vai trò quan trọng trong [định lý đếm Pólya](./combinatorics/polya.md).

## Các vấn đề liên quan đến hoán vị

Nếu bản thân tập hợp $X$ có thứ tự tự nhiên, khi đó phép thế $\sigma$ thường được gọi là hoán vị và được biểu diễn bằng ký hiệu một dòng

$$
\sigma(1)\sigma(2)\cdots\sigma(n).
$$

Lưu ý không nhầm lẫn cách viết này với xích.

### Số nghịch thế

Trong một hoán vị, nếu có một số lớn hơn đứng trước một số nhỏ hơn, ta nói hai số đó tạo thành một **nghịch thế** (inversion). Phép so sánh ở đây được thực hiện theo thứ tự tự nhiên.

Tổng số nghịch thế xuất hiện trong một hoán vị được gọi là **số nghịch thế** của hoán vị đó. Số nghịch thế của một hoán vị chính là số lần thực hiện phép chuyển vị kề nhau tối thiểu cần thiết để đưa hoán vị đó về dãy tăng dần. Do đó, tính chẵn lẻ của số nghịch thế trùng với tính chẵn lẻ của phép thế tương ứng. Điều này có thể được dùng làm định nghĩa tương đương cho tính chẵn lẻ của phép thế.

Thuật toán tìm số nghịch thế có thể sử dụng [Sắp xếp trộn (Merge Sort)](../basic/merge-sort.md#cặp-nghịch-thế) hoặc [Cây chỉ số nhị phân (Fenwick Tree / BIT)](../ds/fenwick.md#cặp-nghịch-thế-toàn-cục-thứ-tự-bộ-phận-2-chiều-toàn-cục), cả hai đều có độ phức tạp thời gian là $O(n\log n)$. Phần giải thích của hai thuật toán xem chi tiết tại các chương tương ứng, dưới đây là cài đặt tham khảo của chúng.

??? example "Cài đặt tham khảo"
    === "Sắp xếp trộn (Merge Sort)"
        ```cpp
        --8<-- "docs/math/code/permutation/inversion_2.cpp"
        ```
    
    === "Cây chỉ số nhị phân (Fenwick Tree / BIT)"
        ```cpp
        --8<-- "docs/math/code/permutation/inversion_1.cpp"
        ```

### Thứ tự

Các hoán vị có thể so sánh lớn nhỏ với nhau. Vì mỗi ký hiệu một dòng là một chuỗi, nên thứ tự của các hoán vị chính là [thứ tự từ điển](../string/basic.md#thứ-tự-từ-điển) trên chuỗi đó.

Trong thư viện chuẩn C++, tệp tiêu đề `<algorithm>` cung cấp `prev_permutation` và `next_permutation` để lần lượt tìm hoán vị liền trước và liền sau của hoán vị hiện tại theo thứ tự từ điển.

### Thứ hạng

Khi liệt kê tất cả các hoán vị của $n$ phần tử theo thứ tự từ điển từ nhỏ đến lớn, vị trí của một hoán vị trong dãy này chính là thứ hạng của hoán vị đó. Nó thiết lập một tương ứng một-một giữa các hoán vị và các số nguyên dương, thường được dùng để nén trạng thái trong các bài toán liên quan đến hoán vị.

Trong cộng đồng lập trình thi đấu tiếng Trung, thứ hạng này thường được gọi là «Khai triển Cantor» (康托展开) của hoán vị, nhưng tên gọi này không hoàn toàn chuẩn xác. Cách nói chặt chẽ hơn là: **khai triển Cantor** (Cantor expansion) của thứ hạng một hoán vị tương ứng với **mã Lehmer** (Lehmer code) của hoán vị đó.

??? info "Về «Khai triển Cantor»"
    Đúng như tên gọi, khai triển Cantor chỉ một phương pháp khai triển số tự nhiên thành một dãy số. Nó có thể được xem là một hệ cơ số đặc biệt, còn gọi là [hệ cơ số giai thừa](./numeral-sys/base.md#hệ-cơ-số-hỗn-hợp). Trong hệ cơ số này, các hàng chữ số khác nhau có cơ số (radix) không giống nhau. Chẳng hạn, số thập phân $463_{10}$ có thể biểu diễn trong hệ cơ số giai thừa là
    
    $$
    463_{10}=341010_{!}.
    $$
    
    Nó mang ý nghĩa sau
    
    $$
    463=3\times 5!+4\times 4!+1\times 3!+0\times 2!+1\times 1!+0\times 0!.
    $$
    
    Cantor từng nghiên cứu loại hệ cơ số hỗn hợp này, do đó biểu diễn chữ số của số tự nhiên trong hệ cơ số này cũng thường được gọi là khai triển Cantor của số tự nhiên.

??? example "Ví dụ"
    Bạn đọc chưa quen với cách tính thứ hạng có thể thông qua ví dụ đơn giản này để hiểu ý tưởng cơ bản của thuật toán bên dưới.
    
    Để tính thứ hạng của hoán vị $\sigma=452631$, ta cần đếm xem có bao nhiêu hoán vị có thứ tự từ điển nhỏ hơn $\sigma$, rồi cộng thêm $1$. Tư tưởng ở đây tương tự như [Quy hoạch động chữ số](../dp/number.md), đều xét từng vị trí một.
    
    -   Để vị trí thứ $1$ nhỏ hơn $\sigma$, chỉ có thể chọn từ $\{1,2,3\}$, $5$ vị trí sau có thể chọn tùy ý, có tổng cộng $3\times 5!$ hoán vị thỏa mãn;
    -   Nếu vị trí thứ $1$ cũng chọn $4$, thì vị trí thứ $2$ cần chọn nhỏ hơn $\sigma$, chỉ có thể chọn từ $\{1,2,3\}$ (ở đây $4$ đã được chọn rồi), $4$ vị trí sau có thể chọn tùy ý, có tổng cộng $3\times 4!$ hoán vị thỏa mãn;
    -   Tương tự, khi $2$ vị trí đầu giống $\sigma$, vị trí thứ $3$ cần nhỏ hơn $\sigma$, chỉ có thể chọn từ $\{1\}$, $3$ vị trí sau có thể chọn tùy ý, có tổng cộng $1\times 3!$ hoán vị thỏa mãn;
    -   Khi $3$ vị trí đầu giống $\sigma$, vị trí thứ $4$ cần nhỏ hơn $\sigma$, chỉ có thể chọn từ $\{1,3\}$, $2$ vị trí sau có thể chọn tùy ý, có tổng cộng $2\times 2!$ hoán vị thỏa mãn;
    -   Khi $4$ vị trí đầu giống $\sigma$, vị trí thứ $5$ cần nhỏ hơn $\sigma$, chỉ có thể chọn từ $\{1\}$, $1$ vị trí sau có thể chọn tùy ý, có tổng cộng $1\times 1!$ hoán vị thỏa mãn;
    -   Khi $5$ vị trí đầu giống $\sigma$, không có cách chọn nào ở vị trí thứ $6$ tạo ra hoán vị nhỏ hơn $\sigma$, nên có tổng cộng $0\times 0!$ hoán vị thỏa mãn.
    
    Do đó, thứ hạng của hoán vị $\sigma$ là
    
    $$
    1+3\times 5!+3\times 4!+1\times 3!+2\times 2!+1\times 1!+0\times 0!=444.
    $$
    
    Đối với các hoán vị khác nhau, điểm mấu chốt nằm ở việc xác định các hệ số đứng trước giai thừa. Thực tế, các hệ số này chính là số lượng phần tử đứng sau vị trí đang xét nhưng lại có giá trị nhỏ hơn phần tử tại vị trí đó.

Từ ví dụ trên có thể thấy, thuật toán tìm thứ hạng của một hoán vị cho trước có thể chia thành hai bước:

1.  Chuyển hoán vị độ dài $n$ cho trước thành mã Lehmer của nó, tức là dãy $L_\sigma$ độ dài $n$, trong đó phần tử thứ $i$ là

    $$
    L_\sigma(i)=\#\{j>i:\sigma(j)<\sigma(i)\},
    $$

    tức là số lượng phần tử trong hoán vị đứng sau vị trí thứ $i$ nhưng lại nhỏ hơn $\sigma(i)$. Nó bằng thứ hạng (trừ đi $1$) của phần tử đã cho trong tập các phần tử chưa được sử dụng.

2.  Xem mã Lehmer như khai triển Cantor của một số tự nhiên, tính ra số tự nhiên ban đầu rồi cộng thêm $1$. Nói cách khác, thứ hạng cuối cùng bằng

    $$
    \operatorname{rank}\sigma=1+L_\sigma(1)(n-1)!+L_\sigma(2)(n-2)!+\cdots+L_\sigma(n)0!.
    $$

Để giải bài toán ngược lại, tức cho trước thứ hạng và tìm hoán vị tương ứng, chỉ cần thực hiện ngược lại quá trình trên. Tổng các chữ số trong mã Lehmer thu được trong quá trình này chính là số nghịch thế của hoán vị.

Khi cài đặt, điểm mấu chốt là phải tính nhanh được «thứ hạng của một phần tử cho trước trong số các phần tử chưa sử dụng» (khi tìm thứ hạng) và «phần tử có thứ hạng cho trước trong số các phần tử chưa sử dụng» (khi tìm hoán vị). Những thao tác này đều có thể duy trì bằng các cấu trúc dữ liệu như [Cây chỉ số nhị phân (Fenwick Tree / BIT)](../ds/fenwick.md) hoặc [Cây phân đoạn (Segment Tree)](../ds/seg.md). Độ phức tạp thời gian cho cả chiều xuôi và chiều ngược đều là $O(n\log n)$.

??? example "Cài đặt tham khảo"
    === "Tìm thứ hạng của hoán vị cho trước"
        ```cpp
        --8<-- "docs/math/code/permutation/perm_rank.cpp"
        ```
    
    === "Tìm hoán vị có thứ hạng cho trước"
        ```cpp
        --8<-- "docs/math/code/permutation/rank_perm.cpp"
        ```

## Tài liệu tham khảo và chú thích

-   [Permutation - Wikipedia](https://en.wikipedia.org/wiki/Permutation)
-   [Lehmer code - Wikipedia](https://en.wikipedia.org/wiki/Lehmer_code)
-   [Factorial number system - Wikipedia](https://en.wikipedia.org/wiki/Factorial_number_system)
