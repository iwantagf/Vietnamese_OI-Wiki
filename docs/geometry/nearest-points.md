## Giới thiệu

Cho $n$ điểm trên mặt phẳng hai chiều, hãy tìm một cặp điểm có khoảng cách Euclid nhỏ nhất.

Dưới đây, chúng ta sẽ giới thiệu một thuật toán chia để trị có độ phức tạp thời gian $O(n\log n)$ để giải quyết bài toán này. Thuật toán này được đề xuất vào năm 1975 bởi [Franco P. Preparata](https://en.wikipedia.org/wiki/Franco_P._Preparata); Preparata và [Michael Ian Shamos](https://en.wikipedia.org/wiki/Michael_Ian_Shamos) đã chứng minh rằng thuật toán này là tối ưu dưới mô hình cây quyết định.

## Quá trình

Giống như các thuật toán chia để trị thông thường, chúng ta chia tập hợp gồm $n$ điểm này thành hai tập hợp có kích thước bằng nhau $S_1, S_2$ và liên tục đệ quy xuống. Tuy nhiên, chúng ta gặp phải một vấn đề khó: làm thế nào để hợp nhất? Tức là làm thế nào để tìm cặp điểm gần nhất với một điểm nằm trong $S_1$ và điểm kia nằm trong $S_2$? Ở đây ta tạm giả sử độ phức tạp thời gian của thao tác hợp nhất là $O(n)$, khi đó tổng độ phức tạp của thuật toán là $T(n) = 2T(\frac{n}{2}) + O(n) = O(n\log n)$.

Trước tiên, ta sắp xếp tất cả các điểm theo khóa chính là $x_i$ và khóa phụ là $y_i$, sau đó lấy điểm $p_m (m = \lfloor \frac{n}{2} \rfloor)$ làm điểm phân chia, tách tập điểm thành $A_1, A_2$:

$$
\begin{aligned}
A_1 &= \{p_i \ \big | \ i = 0 \ldots m \}\\
A_2 &= \{p_i \ \big | \ i = m + 1 \ldots n-1 \}
\end{aligned}
$$

Sau đó đệ quy xuống để tìm cặp điểm gần nhất bên trong mỗi tập điểm, gọi khoảng cách là $h_1, h_2$, và đặt $h$ là giá trị nhỏ hơn trong hai giá trị đó.

Bây giờ đến bước hợp nhất! Chúng ta cố gắng tìm một cặp điểm sao cho một điểm thuộc $A_1$, điểm còn lại thuộc $A_2$, và khoảng cách giữa hai điểm nhỏ hơn $h$. Do đó, ta đưa tất cả các điểm có giá trị tuyệt đối của hiệu hoành độ với $x_m$ nhỏ hơn $h$ vào tập $B$:

$$
B = \{ p_i \ \big | \ \lvert x_i - x_m \rvert < h \}
$$

Kết hợp với hình minh họa, đường thẳng $m$ chia các điểm thành hai phần. Phía bên trái của $m$ là tập điểm $A_1$, phía bên phải là tập điểm $A_2$.

Tiếp theo, dựa theo quy tắc $B = \{ p_i \ \big | \ \lvert x_i - x_m \rvert < h \}$, ta thu được tập điểm $B$ gồm các điểm màu xanh lục.![nearest-points1](./images/nearest-points-1.svg)

Đối với mỗi điểm $p_i$ trong $B$, mục tiêu hiện tại của chúng ta là tìm một điểm cũng nằm trong $B$ và có khoảng cách đến nó nhỏ hơn $h$. Để tránh xét qua lại giữa hai điểm, ta chỉ xét những điểm có tung độ nhỏ hơn $y_i$. Rõ ràng với một điểm hợp lệ $p_j$, $y_i - y_j$ phải nhỏ hơn $h$. Từ đó ta thu được một tập hợp $C(p_i)$:

$$
C(p_i) = \{ p_j\ \big |\ p_j \in B,\ y_i - h < y_j \le y_i \}
$$

Chọn một điểm $p_i$ trong tập điểm $B$, dựa theo quy tắc $C(p_i) = \{ p_j\ \big |\ p_j \in B,\ y_i - h < y_j \le y_i \}$, ta thu được tập điểm $C$ gồm các điểm màu vàng nằm trong khung hình chữ nhật màu đỏ.

![nearest-points2](./images/nearest-points-2.svg)

Nếu ta sắp xếp các điểm trong $B$ theo $y_i$, thì $C(p_i)$ sẽ rất dễ thu được, đó chính là một vài điểm liên tiếp nằm ngay sát $p_i$.

Từ đây ta có các bước hợp nhất:

1.  Xây dựng tập hợp $B$.
2.  Sắp xếp các điểm trong $B$ theo $y_i$. Cách làm thông thường mất $O(n\log n)$, nhưng ta có thể thay đổi chiến lược để tối ưu xuống $O(n)$ (sẽ trình bày bên dưới).
3.  Với mỗi $p_i \in B$, xét các điểm $p_j \in C(p_i)$, tính khoảng cách cho mỗi cặp $(p_i, p_j)$ và cập nhật đáp án (cặp điểm gần nhất của tập hiện tại).

Ở trên có nhắc đến hai lần sắp xếp. Vì tọa độ các điểm không đổi trong suốt quá trình, lần sắp xếp thứ nhất chỉ cần thực hiện một lần trước khi bắt đầu chia để trị. Ta cho mỗi lần đệ quy trả về kết quả của tập điểm hiện tại đã được sắp xếp theo $y_i$; đối với lần sắp xếp thứ hai, tầng trên chỉ cần trộn (merge) trực tiếp hai tập điểm đã được sắp xếp riêng biệt từ hai tầng dưới là được.

Thoạt nhìn thuật toán này có vẻ vẫn chưa tối ưu, $|C(p_i)|$ có thể ở bậc $O(n)$, dẫn đến tổng độ phức tạp không đúng. Thực tế không phải vậy, kích thước lớn nhất của nó chỉ là $7$, dưới đây là chứng minh:

## Chứng minh độ phức tạp

Chúng ta đã biết rằng tung độ của mọi điểm trong $C(p_i)$ đều nằm trong khoảng $(y_i - h, y_i]$; và hoành độ của mọi điểm trong $C(p_i)$ cũng như chính $p_i$ đều nằm trong khoảng $(x_m - h, x_m + h)$. Điều này tạo thành một hình chữ nhật kích thước $2h \times h$.

Ta tiếp tục chia hình chữ nhật này thành hai hình vuông kích thước $h \times h$. Không xét $p_i$, các điểm trong một hình vuông là $C(p_i) \cap A_1$, và trong hình vuông còn lại là $C(p_i) \cap A_2$, đồng thời khoảng cách giữa hai điểm bất kỳ trong cùng một hình vuông không nhỏ hơn $h$ (vì chúng đến từ cùng một nhánh đệ quy ở tầng dưới).

Ta chia một hình vuông $h \times h$ thành bốn hình vuông nhỏ kích thước $\frac{h}{2} \times \frac{h}{2}$. Có thể thấy mỗi hình vuông nhỏ chứa tối đa $1$ điểm: bởi vì khoảng cách lớn nhất giữa hai điểm bất kỳ trong hình vuông nhỏ đó là độ dài đường chéo, tức $\frac{h}{\sqrt 2}$, giá trị này nhỏ hơn $h$.

![nearest-points3](./images/nearest-points-3.svg)

Do đó, mỗi hình vuông chứa tối đa $4$ điểm, hình chữ nhật chứa tối đa $8$ điểm, trừ đi bản thân $p_i$, suy ra $\max(C(p_i)) = 7$.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/geometry/code/nearest-points/nearest-points_1.cpp"
    ```

## Mở rộng: Tam giác có chu vi nhỏ nhất trên mặt phẳng

Thuật toán trên có thể mở rộng một cách thú vị sang bài toán sau: trong một tập hợp các điểm cho trước, chọn ra ba điểm sao cho tổng khoảng cách từng đôi một giữa chúng là nhỏ nhất.

Thuật toán về cơ bản giữ nguyên: mỗi lần cố gắng tìm một tam giác có chu vi nhỏ hơn đáp án $d$ hiện tại, ta đưa tất cả các điểm có giá trị tuyệt đối của hiệu hoành độ với $x_m$ nhỏ hơn $\frac{d}{2}$ vào tập $B$ rồi thử cập nhật đáp án (cạnh dài nhất của tam giác có chu vi $d$ nhỏ hơn $\frac{d}{2}$).

## Thuật toán không dùng chia để trị

Thực ra, ngoài thuật toán chia để trị nêu trên, còn có một thuật toán khác không dùng chia để trị nhưng cũng có độ phức tạp thời gian là $O(n \log n)$.

Ta có thể vận dụng một tư tưởng thống kê trên dãy phổ biến: duyệt qua từng phần tử và cộng đóng góp của nó với tất cả các phần tử bên trái vào đáp án. Bài toán cặp điểm gần nhất trên mặt phẳng cũng có thể áp dụng tư tưởng này.

Cụ thể, ta sắp xếp tất cả các điểm theo khóa chính là $x_i$ và khóa phụ là $y_i$, đồng thời duy trì một `multiset` với khóa là $y_i$. Tại mỗi vị trí $i$, ta thực hiện các thao tác sau:

1.  Xóa khỏi tập hợp tất cả các điểm thỏa mãn $x_i - x_j \ge d$. Chúng sẽ không còn đóng góp vào đáp án nữa.
2.  Đối với tất cả các điểm trong tập hợp thỏa mãn $\lvert y_i - y_j \rvert < d$, tính khoảng cách giữa chúng và $p_i$.
3.  Chèn $p_i$ vào tập hợp.

Vì mỗi điểm được chèn và xóa tối đa một lần, độ phức tạp thời gian cho việc chèn và xóa điểm là $O(n \log n)$, còn phần thống kê đáp án có thể phân tích độ phức tạp tương tự như thuật toán chia để trị, bạn đọc có thể tự thử chứng minh.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/geometry/code/nearest-points/nearest-points_2.cpp"
    ```

## Cách làm tuyến tính kỳ vọng

Thực tế, ngoài các cách làm có độ phức tạp thời gian $O(n \log n)$ nêu trên, còn có một thuật toán với độ phức tạp **kỳ vọng** là $O(n)$.

Trước tiên, [xáo trộn ngẫu nhiên](../misc/random.md#shuffle) các điểm, ta sẽ duy trì đáp án cho tập điểm tiền tố. Xét việc tính đáp án cho $i$ điểm đầu tiên từ $i - 1$ điểm đầu tiên.

Gọi khoảng cách của cặp điểm gần nhất trong $i - 1$ điểm đầu tiên là $s$. Ta chia mặt phẳng thành lưới các ô vuông có cạnh bằng $s$, lưu lại các điểm nằm trong mỗi ô (sử dụng [bảng băm](../ds/hash.md)), sau đó kiểm tra tất cả các điểm nằm trong 9 ô xung quanh ô chứa điểm thứ $i$ và cập nhật đáp án. Lưu ý rằng số lượng điểm cần kiểm tra là $O(1)$, vì khoảng cách cặp điểm gần nhất của $i - 1$ điểm đầu là $s$, nên mỗi ô chứa không quá $4$ điểm.

Nếu đáp án được cập nhật trong quá trình này, ta xây dựng lại lưới ô vuông; ngược lại thì không cần xây dựng lại. Trong $i$ điểm đầu tiên, xác suất để cặp điểm gần nhất chứa điểm $i$ là $O\left(\frac{1}{i}\right)$, còn chi phí xây dựng lại lưới là $O(i)$, do đó chi phí kỳ vọng cho điểm thứ $i$ là $O(1)$. Vậy với $n$ điểm, độ phức tạp kỳ vọng của thuật toán này là $O(n)$.

## Bài tập

-   [UVa 10245 "The Closest Pair Problem"\[Độ khó: Dễ\]](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1186)
-   [SPOJ #8725 CLOPPAIR "Closest Point Pair"\[Độ khó: Dễ\]](https://www.spoj.com/problems/CLOPPAIR/)
-   [CODEFORCES Team Olympiad Saratov - 2011 "Minimum amount"\[Độ khó: Trung bình\]](http://codeforces.com/contest/120/problem/J)
-   [SPOJ #7029 CLOSEST "Closest Triple"\[Độ khó: Trung bình\]](https://www.spoj.com/problems/CLOSEST/)
-   [Google Code Jam 2009 Final "Min Perimeter"\[Độ khó: Trung bình\]](https://github.com/google/coding-competitions-archive/blob/main/codejam/2009/world_finals/min_perimeter/statement.pdf)

## Tài liệu tham khảo và đọc thêm

**Phần thuật toán chia để trị trong trang này chủ yếu được dịch từ bài viết [Нахождение пары ближайших точек](http://e-maxx.ru/algo/nearest_points) và bản dịch tiếng Anh [Finding the nearest pair of points](https://github.com/e-maxx-eng/e-maxx-eng/blob/master/src/geometry/nearest_points.md). Trong đó bản tiếng Nga có giấy phép bản quyền Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền CC-BY-SA 4.0.**

[Chuyên mục Zhihu: Hình học tính toán - Bài toán cặp điểm gần nhất](https://zhuanlan.zhihu.com/p/74905629)
