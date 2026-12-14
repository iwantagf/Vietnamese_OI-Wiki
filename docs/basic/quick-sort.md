Trang này sẽ giới thiệu sơ lược về sắp xếp nhanh (Quicksort).

## Định nghĩa

Sắp xếp nhanh (Quicksort), còn gọi là sắp xếp phân hoạch đổi chỗ (partition-exchange sort), là một thuật toán sắp xếp được sử dụng rộng rãi.

## Nguyên lý cơ bản và cài đặt

### Quy trình

Sắp xếp nhanh sử dụng [Chia để trị](./divide-and-conquer.md) để sắp xếp mảng.

Sắp xếp nhanh gồm ba bước:

1.  Chia dãy số thành hai phần (đảm bảo quan hệ thứ tự tương đối về kích thước);
2.  Gọi đệ quy sắp xếp nhanh lần lượt trên hai dãy con;
3.  Không cần bước gộp, vì lúc này toàn bộ dãy số đã có thứ tự hoàn chỉnh.

Khác với sắp xếp trộn (Merge Sort), bước đầu tiên không chia trực tiếp thành hai dãy trước sau, mà trong quá trình chia phải đảm bảo quan hệ thứ tự tương đối. Cụ thể, bước 1 chia dãy số thành hai phần sao cho mọi phần tử trong dãy con thứ nhất đều không lớn hơn mọi phần tử trong dãy con thứ hai. Để đảm bảo độ phức tạp thời gian trung bình, thông thường ta chọn ngẫu nhiên một phần tử $m$ làm mốc phân hoạch (pivot) cho hai dãy con.

Sau đó, duy trì hai con trỏ $p$ và $q$ ở phía trước và phía sau, lần lượt xét xem phần tử hiện tại đã nằm đúng vị trí cần đặt (trước hay sau) chưa. Nếu phần tử hiện tại chưa nằm đúng vị trí, chẳng hạn con trỏ phía sau $q$ gặp một số nhỏ hơn $m$, thì có thể hoán đổi giá trị tại vị trí $p$ và $q$, rồi dịch $p$ sang phải một bước. Khi các phần tử hiện tại đã nằm đúng vị trí, tiếp tục dịch con trỏ để xử lý cho đến khi hai con trỏ gặp nhau.

Thực tế, sắp xếp nhanh không quy định cứng cách cài đặt cụ thể bước đầu tiên; cả việc chọn $m$ lẫn quá trình phân hoạch đều có nhiều cách cài đặt khác nhau.

Ở bước thứ ba, hai dãy con đều đã có thứ tự và mọi phần tử ở dãy thứ nhất đều không lớn hơn mọi phần tử ở dãy thứ hai, nên chỉ cần nối trực tiếp lại là xong.

Dưới đây là các cài đặt cơ bản chọn chốt cố định: bản C++ không đệ quy chọn phần tử cuối của mảng con hiện tại, còn bản C++ đệ quy và bản Python chọn phần tử đầu tiên. Chúng không chọn chốt ngẫu nhiên nên trong các trường hợp như dữ liệu đầu vào đã có thứ tự có thể suy biến về $O(n^2)$.

=== "C++"
    === "Cài đặt không đệ quy[^ref2]"
        ```cpp
        --8<-- "docs/basic/code/quick-sort/quick-sort_1.cpp:sort"
        ```
    
    === "Cài đặt đệ quy"
        ```cpp
        --8<-- "docs/basic/code/quick-sort/quick-sort_2.cpp:sort"
        ```

=== "Python[^ref2]"
    ```python
    --8<-- "docs/basic/code/quick-sort/quick-sort_2.py:sort"
    ```

## Tính chất

### Tính ổn định

Sắp xếp nhanh là một thuật toán sắp xếp không ổn định.

### Độ phức tạp thời gian

Độ phức tạp thời gian tốt nhất và trung bình của sắp xếp nhanh là $O(n\log n)$, độ phức tạp thời gian tệ nhất là $O(n^2)$.

Trong trường hợp tốt nhất, mỗi lần chọn giá trị chốt đều là trung vị của dãy, khi đó độ phức tạp thời gian của thuật toán thỏa mãn hệ thức truy hồi $T(n) = 2T(\dfrac{n}{2}) + \Theta(n)$, theo định lý Master, $T(n) = \Theta(n\log n)$.

Trong trường hợp tệ nhất, mỗi lần chọn giá trị chốt đều là giá trị cực trị (lớn nhất hoặc nhỏ nhất) của dãy, khi đó độ phức tạp thời gian của thuật toán thỏa mãn hệ thức truy hồi $T(n) = T(n - 1) + \Theta(n)$, cộng dồn lại thu được $T(n) = \Theta(n^2)$.

Phân tích kỳ vọng dưới đây giả sử các khóa đôi một phân biệt và mỗi lần chọn ngẫu nhiên đều một phần tử chốt từ mảng con hiện tại.

??? note "Chứng minh"
    Dưới đây ta sẽ chứng minh độ phức tạp thời gian của thuật toán trong trường hợp này là $O(n\log n)$.
    
    **Bổ đề 1:** Khi sắp xếp nhanh một mảng gồm $n$ phần tử, gọi $X$ là số cặp phần tử phân biệt được so sánh trong quá trình phân hoạch, khi đó độ phức tạp thời gian của sắp xếp nhanh là $O(n + X)$.
    
    Mỗi lần phân hoạch đều chọn một phần tử làm chốt, nên có tối đa $n$ lần phân hoạch. Hơn nữa, trong quá trình phân hoạch mỗi cặp phần tử chỉ so sánh một số hằng lần, khối lượng công việc so sánh cùng bậc với số lần thực hiện các thao tác cơ bản khác, nên tổng độ phức tạp thời gian là $O(n + X)$.
    
    Gọi $a_i$ là phần tử nhỏ thứ $i$ trong mảng ban đầu, định nghĩa $A_{i,j}$ là tập $\{ a_i, a_{i+1}, \dots, a_j \}$, và $X_{i,j}$ là một biến ngẫu nhiên rời rạc nhận giá trị $0$ hoặc $1$ biểu thị việc $a_i$ và $a_j$ có được so sánh với nhau trong quá trình sắp xếp hay không.
    
    Hiển nhiên giá trị chốt được chọn ở mỗi lần là khác nhau, mà các phần tử chỉ so sánh với giá trị chốt, nên số cặp phần tử phân biệt được so sánh là
    
    $$
    \begin{aligned} X = \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {j = i + 1} ^ n X_{i,j} \end{aligned}
    $$
    
    Theo tính tuyến tính của kỳ vọng,
    
    $$
    \begin{aligned} E[X] & = E \left[ \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {j = i + 1} ^ n X_{i,j} \right] \\ & = \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {j = i + 1} ^ n E[X_{i,j}] \\ & = \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {j = i + 1} ^ n P(a_i\ \text{và}\ a_j\ \text{được so sánh}) \end{aligned}
    $$
    
    **Bổ đề 2:** Điều kiện cần và đủ để $a_i$ và $a_j$ được so sánh với nhau là $a_i$ hoặc $a_j$ là giá trị chốt được chọn đầu tiên trong tập $A_{i,j}$.
    
    Trước hết chứng minh điều kiện cần, tức là nếu cả $a_i$ và $a_j$ đều không phải giá trị chốt được chọn đầu tiên trong tập $A_{i,j}$, thì $a_i$ và $a_j$ không được so sánh với nhau.
    
    Nếu cả $a_i$ và $a_j$ đều không phải giá trị chốt được chọn đầu tiên trong tập $A_{i,j}$, thì chắc chắn tồn tại một $x$ thỏa mãn $i < x < j$ sao cho $a_x$ là giá trị chốt được chọn đầu tiên trong $A_{i,j}$. Trong lần phân hoạch lấy $a_x$ làm chốt, $a_i$ và $a_j$ bị chia vào hai dãy con khác nhau của mảng, do đó về sau $a_i$ và $a_j$ chắc chắn không so sánh với nhau. Lại vì các phần tử chỉ so sánh với giá trị chốt, nên $a_i$ và $a_j$ cũng không so sánh với nhau trước và trong lần phân hoạch này. Vậy $a_i$ và $a_j$ không được so sánh với nhau.
    
    Tiếp theo chứng minh điều kiện đủ, tức là nếu $a_i$ hoặc $a_j$ là giá trị chốt được chọn đầu tiên trong tập $A_{i,j}$, thì $a_i$ và $a_j$ được so sánh với nhau.
    
    Không mất tính tổng quát, giả sử $a_i$ là giá trị chốt được chọn đầu tiên trong tập $A_{i,j}$. Do chưa có phần tử nào khác trong $A_{i,j}$ được chọn làm chốt, nên toàn bộ các phần tử trong $A_{i,j}$ đều đang nằm trong cùng một dãy con của mảng. Trong lần phân hoạch lấy $a_i$ làm chốt, $a_i$ được so sánh với tất cả các phần tử trong dãy con hiện tại, nên $a_i$ và $a_j$ cũng được so sánh với nhau.
    
    Xét việc tính $P(a_i\ \text{và}\ a_j\ \text{được so sánh})$. Trước khi một phần tử nào đó trong $A_{i,j}$ được chọn làm chốt, mọi phần tử trong $A_{i,j}$ đều nằm trong cùng một dãy con của mảng. Do đó mỗi phần tử trong $A_{i,j}$ đều có xác suất như nhau để trở thành giá trị chốt đầu tiên. Vì $A_{i,j}$ có $j - i + 1$ phần tử, theo Bổ đề 2,
    
    $$
    P(a_i \text{ và } a_j \text{ được so sánh}) = P(a_i \text{ hoặc } a_j \text{ là giá trị chốt được chọn đầu tiên trong tập } A_{i,j}) = \dfrac{2}{j-i+1}
    $$
    
    Do đó
    
    $$
    \begin{aligned} E[X] & = \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {j = i + 1} ^ n P(a_i\ \text{và}\ a_j\ \text{được so sánh}) \\ & = \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {j = i + 1} ^ n \dfrac{2}{j - i + 1} \\ & = \sum \limits _ {i = 1} ^ {n - 1} \sum \limits _ {k = 2} ^ {n - i + 1} \dfrac{2}{k} \\ & = \sum \limits _ {i = 1} ^ {n - 1} O(\log n) \\ & = O(n \log n) \end{aligned}
    $$
    
    Từ đó, độ phức tạp thời gian kỳ vọng của sắp xếp nhanh là $O(n \log n)$.

Việc chọn chốt ngẫu nhiên giúp giảm xác suất gặp phải phân hoạch tệ nhất. Ngoài ra, việc truy cập bộ nhớ của sắp xếp nhanh tuân theo nguyên lý cục bộ (locality of reference), điều này giúp thuật toán đạt hiệu năng tốt trong thực tế.[^ref1]

## Tối ưu hóa

### Các ý tưởng tối ưu đơn giản

Nếu chỉ cài đặt sắp xếp nhanh theo ý tưởng cơ bản nêu trên (hoặc chép nguyên mẫu cơ bản), thông thường sẽ không vượt qua được bài mẫu [P1177【模板】快速排序](https://www.luogu.com.cn/problem/P1177), vì có thể tạo dữ liệu làm sắp xếp nhanh thông thường suy biến thành $O(n^2)$.

Vì vậy, ta cần tối ưu hóa tư tưởng sắp xếp nhanh cơ bản. Có ba hướng tối ưu phổ biến sau đây[^ref3].

-   Dùng **trung vị của ba số (tức chọn trung vị trong ba phần tử đầu, cuối và giữa)** làm phần tử phân hoạch (tức mốc so sánh) cho hai dãy con. Cách này giúp tránh suy biến do các dữ liệu cực đoan (như dãy tăng dần hoặc giảm dần).
-   Khi dãy con đủ ngắn, sử dụng **sắp xếp chèn (Insertion Sort)** sẽ cho hiệu quả cao hơn.
-   Sau mỗi lượt sắp xếp, **gom các phần tử bằng với phần tử chốt về xung quanh phần tử chốt**, cách này giúp tránh suy biến do các dữ liệu cực đoan (như dãy có phần lớn các phần tử bằng nhau).

Dưới đây liệt kê một số phương pháp tối ưu sắp xếp nhanh đã hoàn thiện hơn.

### Sắp xếp nhanh ba đường (3-way Quicksort)

#### Định nghĩa

Sắp xếp nhanh ba đường (3-way Quicksort) chia các phần tử thành ba phần dựa theo quan hệ lớn nhỏ với chốt. Ý tưởng thuật toán của nó bắt nguồn từ lời giải cho [bài toán cờ Hà Lan (Dutch national flag problem)](https://en.wikipedia.org/wiki/Dutch_national_flag_problem).

#### Quy trình

Khác với sắp xếp nhanh ban đầu, sau khi chọn ngẫu nhiên điểm chốt $m$, sắp xếp nhanh ba đường chia dãy cần sắp xếp thành ba phần: nhỏ hơn $m$, bằng $m$ và lớn hơn $m$. Cách làm này đạt được đúng hiệu quả gom các phần tử bằng với phần tử chốt về xung quanh phần tử chốt.

#### Tính chất

Khi xử lý mảng chứa nhiều giá trị trùng lặp, sắp xếp nhanh ba đường hiệu quả hơn hẳn sắp xếp nhanh ban đầu. Độ phức tạp thời gian tốt nhất của nó là $O(n)$.

#### Cài đặt

Sắp xếp nhanh ba đường cài đặt rất đơn giản, dưới đây là cài đặt tham khảo cho sắp xếp nhanh ba đường.

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/quick-sort/quick-sort_3.cpp:sort"
    ```

=== "Python[^ref2]"
    ```python
    --8<-- "docs/basic/code/quick-sort/quick-sort_3.py:sort"
    ```

### Introsort (Sắp xếp nội tỉnh)

#### Định nghĩa

Introsort (Introspective sort)[^ref4] là sự kết hợp giữa sắp xếp nhanh và [sắp xếp vun đống (Heap Sort)](./heap-sort.md), do David Musser phát minh vào năm 1997. Thực chất Introsort là một tối ưu của sắp xếp nhanh, đảm bảo độ phức tạp thời gian tệ nhất là $O(n\log n)$.

#### Tính chất

Introsort giới hạn độ sâu phân hoạch của sắp xếp nhanh, cận trên thường lấy là $2\lfloor \log_2n \rfloor$[^ref5]; khi vượt quá giới hạn sẽ chuyển sang sắp xếp vun đống. Cách này vừa giữ được tính cục bộ khi truy cập bộ nhớ của sắp xếp nhanh, vừa ngăn chặn được việc sắp xếp nhanh bị suy biến hiệu năng về $O(n^2)$ trong một số trường hợp.

#### Cài đặt

Từ tháng 6 năm 2000, hàm `sort()` trong `stl_algo.h` của SGI C++ STL đã sử dụng thuật toán Introsort.

## Tìm phần tử có chỉ số thứ tự tăng dần là k trong thời gian tuyến tính

Trong các đoạn mã ví dụ dưới đây, phần tử có chỉ số thứ tự tăng dần là $k$ được định nghĩa là phần tử nằm ở vị trí thứ $k$ khi dãy được sắp xếp tăng dần (đánh số từ 0).

Để tìm phần tử có chỉ số thứ tự tăng dần là $k$ (K-th order statistic), cách đơn giản nhất là sắp xếp trước rồi lấy trực tiếp phần tử ở vị trí $k$. Độ phức tạp thời gian của cách này là $O(n\log n)$, không tối ưu cho bài toán này.

Ta có thể vận dụng ý tưởng của sắp xếp nhanh để giải quyết bài toán này. Xét quá trình phân hoạch của sắp xếp nhanh: sau khi kết thúc bước «phân hoạch», dãy $A_{p} \cdots A_{r}$ được chia thành $A_{p} \cdots A_{q}$ và $A_{q+1} \cdots A_{r}$. Lúc này có thể dựa vào quan hệ lớn nhỏ giữa số lượng phần tử bên trái ($q - p + 1$) và $k$ để quyết định chỉ cần gọi đệ quy giải ở nửa bên trái hay nửa bên phải.

Tương tự sắp xếp nhanh, độ phức tạp thời gian của phương pháp này phụ thuộc vào giá trị chốt được chọn ở mỗi lần phân hoạch. Nếu chọn ngẫu nhiên giá trị chốt, có thể chứng minh độ phức tạp thời gian kỳ vọng của chương trình là $O(n)$.

???+ note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/basic/code/quick-sort/quick-sort_4.cpp:sort"
    ```

### Trung vị của các trung vị (Median of medians)

Trung vị của các trung vị (tiếng Anh: Median of medians) cung cấp một phương pháp tất định để chọn giá trị chốt trong quá trình phân hoạch, qua đó giúp thuật toán «tìm phần tử có chỉ số thứ tự tăng dần là $k$» đạt được độ phức tạp thời gian tuyến tính ngay cả trong trường hợp tệ nhất.

Quy trình của thuật toán này như sau:

1.  Chia dãy thành $\lceil n/5\rceil$ nhóm, mỗi nhóm tối đa năm phần tử, giữ lại nhóm cuối có ít hơn năm phần tử;
2.  Sắp xếp từng nhóm và lấy trung vị; khi độ dài chẵn thì thống nhất lấy trung vị nhỏ hơn;
3.  Gọi đệ quy để chọn trung vị của các trung vị này làm chốt, phân hoạch ba đường theo nhỏ hơn, bằng và lớn hơn chốt, chỉ đệ quy vào khoảng nhỏ hơn ngặt hoặc lớn hơn ngặt chứa mục tiêu.

#### Chứng minh độ phức tạp thời gian

Gọi số nhóm trung vị là $g=\lceil n/5\rceil$. Ở mỗi phía của chốt (tính cả dấu bằng) có ít nhất $\lfloor g/2\rfloor$ trung vị nhóm; sau khi loại trừ nhóm cuối, mỗi nhóm đầy đủ đóng góp ít nhất ba phần tử không lớn hơn hoặc không nhỏ hơn chốt. Do đó mỗi phía có ít nhất $3n/10-O(1)$ phần tử như vậy, suy ra kích thước của cả khoảng nhỏ hơn ngặt và lớn hơn ngặt đều tối đa là $7n/10+O(1)$. Khoảng giá trị bằng chốt không cần đệ quy tiếp. Việc chia nhóm, tìm trung vị từng nhóm và phân hoạch tốn tổng cộng $O(n)$. Tóm lại, ta thu được bất đẳng thức sau:

$$
T(n)\le T(\lceil n/5\rceil)+T(7n/10+O(1))+O(n).
$$

Chọn các hằng số cố định $a,b$ sao cho tổng kích thước hai lời gọi đệ quy ở vế phải tối đa là $9n/10+a$, và chi phí không đệ quy tối đa là $bn$. Khi $n\ge20a$, tổng này tối đa là $19n/20$. Theo giả thiết quy nạp $T(m)\le cm$, chỉ cần chọn $c\ge20b$ và tăng $c$ để bao phủ hữu hạn các trường hợp cơ sở, ta sẽ có $T(n)\le19cn/20+bn\le cn$. Do đó độ phức tạp thời gian tệ nhất là $O(n)$.

## Tài liệu tham khảo và chú thích

[^ref1]: [C++ 性能榨汁机之局部性原理 - I'm Root lee !](http://irootlee.com/juicer_locality/)

[^ref2]: [算法实现/排序/快速排序 - 维基教科书，自由的教学读本](https://zh.wikibooks.org/wiki/%E7%AE%97%E6%B3%95%E5%AE%9E%E7%8E%B0/%E6%8E%92%E5%BA%8F/%E5%BF%AB%E9%80%9F%E6%8E%92%E5%BA%8F)

[^ref3]: [三种快速排序以及快速排序的优化](https://blog.csdn.net/insistGoGo/article/details/7785038)

[^ref4]: [introsort](https://en.wikipedia.org/wiki/Introsort)

[^ref5]: Ví dụ [libstdc++ 14.2.0：`__introsort_loop` và `__sort`](https://github.com/gcc-mirror/gcc/blob/releases/gcc-14.2.0/libstdc%2B%2B-v3/include/bits/stl_algo.h#L1876-L1908). Thực tế chỉ cần giới hạn độ sâu là $O(\log n)$ và chuyển sang dùng sắp xếp vun đống khi đạt giới hạn là đã đảm bảo tổng độ phức tạp thời gian là $O(n\log n)$.
