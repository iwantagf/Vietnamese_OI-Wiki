author: chu-yuehan

SAT là viết tắt của bài toán thỏa mãn (Satisfiability). Dạng tổng quát là bài toán k-thỏa mãn, viết tắt là k-SAT. Khi $k>2$, bài toán này là NP-đầy đủ (NP-complete). Vì vậy chúng ta chỉ nghiên cứu trường hợp $k=2$.

## Định nghĩa

2-SAT, nói một cách đơn giản là cho $n$ phương trình Boolean, mỗi phương trình liên quan đến hai biến, chẳng hạn như $a \vee b$, biểu thị ít nhất một trong hai biến $a, b$ phải thỏa mãn. Sau đó xác định xem có tồn tại phương án khả thi hay không; hiển nhiên có thể có nhiều phương án lựa chọn, thông thường đề bài chỉ yêu cầu tìm một phương án là đủ. Ngoài ra, $\neg a$ biểu thị phép phủ định của $a$.

## Ý tưởng giải quyết

???+ example "[Luogu P4782「Mẫu」2-SAT](https://www.luogu.com.cn/problem/P4782)"
    Có $n$ biến Boolean $x_1\sim x_n$, cùng với $m$ điều kiện cần thỏa mãn, mỗi điều kiện đều có dạng "$x_i$ là `true`/`false` hoặc $x_j$ là `true`/`false`". Ví dụ: "$x_1$ đúng hoặc $x_3$ sai", "$x_7$ sai hoặc $x_2$ sai".
    
    Mục tiêu của bài toán 2-SAT là gán giá trị cho mỗi biến sao cho tất cả các điều kiện đều được thỏa mãn.

Sử dụng phương trình Boolean để biểu diễn bài toán trên. Đặt $a$ biểu thị $x_a$ đúng ($\neg a$ biểu thị $x_a$ sai). Nếu có một người đưa ra yêu cầu lần lượt là $a$ và $b$, tức $(a \vee b)$ (ít nhất một trong hai biến $a, b$ thỏa mãn). Dựng đồ thị có hướng cho các mối quan hệ giữa các biến này, biểu diễn việc $a$ đúng hoặc không đúng bằng các đỉnh trong đồ thị, $\neg a\to b$ $\neg b\to a$, biểu thị nếu $a$ **không thỏa mãn** thì $b$ **nhất định phải thỏa mãn**; tương tự, nếu $b$ **không thỏa mãn** thì $a$ **nhất định phải thỏa mãn**. Sau khi dựng đồ thị, ta có thể dùng thuật toán gộp đỉnh để giải bài toán 2-SAT.

|    Biểu thức gốc   |            Dựng đồ thị           |
| :----------------: | :------------------------------: |
|   $\neg a \vee b$  | $a \to b$ và $\neg b \to \neg a$ |
|     $a \vee b$     | $\neg a \to b$ và $\neg b \to a$ |
| $\neg a\vee\neg b$ | $a \to \neg b$ và $b \to \neg a$ |

Nhiều bài toán 2-SAT đều cần tìm ra các mối quan hệ dạng nếu $a$ **không thỏa mãn**, thì $b$ **thỏa mãn**.

## Cách giải

Hãy suy nghĩ xem hai đỉnh nằm trong cùng một thành phần liên thông mạnh (SCC) có ý nghĩa gì. Theo ý nghĩa logic của các cạnh đã nêu ở trên: nếu hai đỉnh nằm trong cùng một thành phần liên thông mạnh, thì điều kiện mà hai đỉnh này đại diện **hoặc cùng thỏa mãn, hoặc cùng không thỏa mãn**.

Sau khi dựng đồ thị, chúng ta sử dụng [thuật toán Tarjan tìm SCC](./scc.md) để kiểm tra xem với bất kỳ biến Boolean $a$ nào, đỉnh biểu diễn $a$ thỏa mãn và đỉnh biểu diễn $a$ không thỏa mãn có nằm trong cùng một SCC hay không (cùng một điều kiện không thể vừa thỏa mãn vừa không thỏa mãn, hoặc vừa không thỏa mãn vừa không phải không thỏa mãn); nếu có thì in ra vô nghiệm, ngược lại là có nghiệm.

Khi xuất ra phương án, ta có thể xác định giá trị của biến thông qua thứ tự Topo của biến đó trong đồ thị. Nếu thứ tự Topo của biến $x$ đứng sau $\neg x$, thì gán giá trị của $x$ là đúng. Áp dụng vào việc gộp đỉnh của thuật toán Tarjan, tức là khi chỉ số SCC chứa $x$ đứng trước $\neg x$, thì chọn $x$ là đúng. Bởi vì thuật toán Tarjan sử dụng ngăn xếp (stack) khi tìm thành phần liên thông mạnh, nếu sau khi chạy Tarjan để gộp đỉnh mà thứ tự Topo lớn hơn, thì trong Tarjan đỉnh đó sẽ được duyệt tới muộn hơn, nên sẽ được lấy ra khỏi ngăn xếp và gộp thành phần sớm hơn, dẫn đến chỉ số thành phần sẽ nhỏ hơn; do đó chỉ số SCC mà Tarjan tìm được tương đương với **thứ tự Topo đảo ngược**.

Thuật toán sẽ duyệt qua toàn bộ đồ thị một lần. Vì trong đồ thị này $n$ và $m$ cùng bậc, độ phức tạp khi tính đáp án là $O(n)$, do đó tổng độ phức tạp là $O(n)$.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/graph/code/2-sat/2-sat_3.cpp"
    ```

## Bài tập ví dụ

### Ví dụ 1

???+ example "[HDU3062 Party](https://acm.hdu.edu.cn/showproblem.php?pid=3062)"
    Có $n$ cặp vợ chồng được mời tham dự một bữa tiệc. Vì vấn đề địa điểm, mỗi cặp vợ chồng chỉ có một người được phép tham dự. Trong số $2n$ người, giữa một số người có mâu thuẫn rất lớn (tất nhiên giữa vợ chồng với nhau thì không có mâu thuẫn), hai người có mâu thuẫn sẽ không cùng xuất hiện tại bữa tiệc. Liệu có khả năng có $n$ người cùng tham dự hay không?

Theo phân tích ở trên, nếu người chồng trong cặp $a_1$ và người vợ trong cặp $a_2$ bất hòa, chúng ta sẽ nối cạnh giữa người chồng trong $a_1$ với người chồng trong $a_2$, và nối cạnh giữa người vợ trong $a_2$ với người vợ trong $a_1$, sau đó gộp đỉnh, tô màu và kiểm tra là được.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/2-sat/2-sat_1.cpp"
    ```

### Ví dụ 2

???+ example "[2018-2019 ACM-ICPC Asia Seoul Regional K TV Show Game](https://codeforces.com/gym/101987/problem/K)"
    Có $k$ bóng đèn, mỗi bóng đèn có màu đỏ hoặc màu xanh lam, nhưng ban đầu không biết màu của các bóng đèn. Có $n$ người, mỗi người chọn ba bóng đèn và đoán màu của chúng. Một người đoán đúng màu của từ hai bóng đèn trở lên sẽ nhận được phần thưởng. Hãy xác định xem có tồn tại một phương án tô màu cho các bóng đèn sao cho mọi người đều có thể nhận thưởng hay không; nếu có, hãy in ra một phương án tô màu bóng đèn.

Theo [Ngũ Dục - "Giải bài toán 2-sat bằng tính đối xứng"](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2003%E8%AE%BA%E6%96%87%E9%9B%86/%E4%BC%8D%E6%98%B1--%E7%94%B1%E5%AF%B9%E7%A7%B0%E6%80%A7%E8%A7%A32-SAT%E9%97%AE%E9%A2%98/%E4%BC%8D%E6%98%B1.ppt), chúng ta có thể rút ra: nếu muốn xuất ra một nghiệm khả thi của bài toán 2-SAT, chỉ cần thực hiện chọn và xóa theo thứ tự từ dưới lên trên DAG thu được sau khi gộp đỉnh bằng Tarjan.

Khi cài đặt cụ thể, có thể dựng đồ thị đảo ngược của DAG, rồi sắp xếp Topo trên đồ thị đảo ngược đó; cũng có thể dựa vào tính chất sau khi gộp đỉnh bằng Tarjan: chỉ số thành phần liên thông càng nhỏ thì đỉnh càng gần đỉnh lá, từ đó ưu tiên chọn đỉnh có chỉ số thành phần liên thông nhỏ.

Dưới đây là code cho phương pháp cài đặt thứ hai.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/2-sat/2-sat_2.cpp"
    ```

## Bài tập

-   [Luogu P5782 Ủy ban Hòa bình](https://www.luogu.com.cn/problem/P5782)
-   [POJ3683 Priest John's Busiest Day](http://poj.org/problem?id=3683)
