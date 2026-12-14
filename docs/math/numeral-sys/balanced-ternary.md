author: Enter-tainer, Falicitas, HeRaNO, iamtwz, ImpleLee, Tiphereth-A, Xeonacid, Yanjun-Zhao

## Định nghĩa

Hệ tam phân cân bằng (Balanced Ternary), còn gọi là hệ tam phân đối xứng. Đây là một hệ đếm có nhớ tổng quát.

Các chữ số trong hệ tam phân thông thường được cấu thành từ `0`, `1`, `2`, còn các chữ số trong hệ tam phân cân bằng được cấu thành từ `-1`, `0`, `1`. Cơ số của nó cũng là `3` (vì có ba giá trị có thể). Do việc viết `-1` như một chữ số không thuận tiện, chúng ta sẽ dùng chữ cái `Z` để thay thế cho `-1`.

## Giải thích

Dưới đây là một vài ví dụ:

| Thập phân | Tam phân cân bằng | Thập phân | Tam phân cân bằng |
| --------- | ----------------- | --------- | ----------------- |
| `0`       | `0`               | `5`       | `1ZZ`             |
| `1`       | `1`               | `6`       | `1Z0`             |
| `2`       | `1Z`              | `7`       | `1Z1`             |
| `3`       | `10`              | `8`       | `10Z`             |
| `4`       | `11`              | `9`       | `100`             |

Trong hệ số này, để biểu diễn số âm, ta chỉ cần đảo dấu từng chữ số của số dương tương ứng (`Z` đổi thành `1`, `1` đổi thành `Z`).

| Thập phân | Tam phân cân bằng |
| --------- | ----------------- |
| `-1`      | `Z`               |
| `-2`      | `Z1`              |
| `-3`      | `Z0`              |
| `-4`      | `ZZ`              |
| `-5`      | `Z11`             |

Dễ thấy rằng chữ số hàng cao nhất của số âm là `Z`, còn chữ số hàng cao nhất của số dương là `1`.

## Quá trình chuyển đổi

Trong phương pháp chuyển đổi sang hệ tam phân cân bằng, trước tiên ta cần viết biểu diễn của một số `x` cho trước trong hệ tam phân chuẩn. Khi `x` được biểu diễn ở hệ tam phân chuẩn, mỗi chữ số của nó đều là `0`, `1` hoặc `2`. Duyệt từ chữ số hàng thấp nhất trở đi, ta có thể bỏ qua mọi chữ số `0` và `1`, nhưng nếu gặp `2` thì cần đổi nó thành `Z` và cộng thêm `1` vào chữ số kế tiếp. Còn nếu gặp chữ số `3` thì phải chuyển thành `0` và cộng thêm `1` vào chữ số kế tiếp.

### Ví dụ áp dụng 1

Chuyển đổi `64` sang hệ tam phân cân bằng.

Trước tiên, ta viết lại số này bằng hệ tam phân chuẩn:

$$
\text 64_{10} = 02101_3
$$

Ta bắt đầu xử lý từ chữ số có ảnh hưởng nhỏ nhất đến toàn bộ số (chữ số hàng thấp nhất):

-   Bỏ qua `101` (vì trong hệ tam phân cân bằng cho phép `0` và `1`);
-   `2` biến thành `Z`, chữ số bên trái nó cộng thêm `1`, thu được `1Z101`;
-   Bỏ qua `1`, thu được `1Z101`.

Kết quả cuối cùng là `1Z101`.

Ta chuyển đổi ngược lại nó sang hệ thập phân:

$$
\texttt {1Z101}=81 \times 1 +27 \times (-1) + 9 \times 1 + 3 \times 0 + 1 \times 1 = 64_{10}
$$

### Ví dụ áp dụng 2

Chuyển đổi `237` sang hệ tam phân cân bằng.

Trước tiên, ta viết lại số này bằng hệ tam phân chuẩn:

$$
\text 237_{10} = 22210_3
$$

-   Bỏ qua `0` và `1` (vì trong hệ tam phân cân bằng cho phép `0` và `1`);
-   `2` biến thành `Z`, chữ số bên trái cộng thêm `1`, thu được `23Z10`;
-   `3` biến thành `0`, chữ số bên trái cộng thêm `1`, thu được `30Z10`;
-   `3` biến thành `0`, chữ số bên trái (mặc định là `0`) cộng thêm `1`, thu được `100Z10`;
-   Bỏ qua `1`, thu được `100Z10`.

Kết quả cuối cùng là `100Z10`.

Ta chuyển đổi ngược lại nó sang hệ thập phân:

$$
\texttt{100Z10} = 243 \cdot 1 + 81 \cdot 0 + 27 \cdot 0 + 9 \cdot (-1) + 3 \cdot 1 + 1 \cdot 0 = 237_{10}
$$

## Tính chất

Với một số tam phân cân bằng $X_3$, nhân mỗi chữ số $x_i$ với trọng số tương ứng $3^i$ rồi cộng lại, ta sẽ thu được duy nhất một số thập phân $Y_{10}$.

Vậy đối với một số thập phân $Y_{10}$, liệu nó có **tương ứng duy nhất với một số tam phân cân bằng** hay không?

Câu trả lời là có, tính chất này được gọi là tính duy nhất của hệ tam phân cân bằng.

???+ note "Chứng minh"
    Ta sử dụng **phương pháp phản chứng** để chứng minh:
    
    Giả sử với một số thập phân $Y_{10}$, tồn tại hai **số tam phân cân bằng khác nhau** $A_3,B_3$ mà khi chuyển sang hệ thập phân đều bằng $Y_{10}$, tức là cần chứng minh $A_3 = B_3$. Xét từng trường hợp:
    
    1.  Khi $Y_{10}=0$, hiển nhiên $A_3 = B_3 = 0_3$, mâu thuẫn với giả thiết.
    2.  Khi $Y_{10}>0$:
    
        -   Đánh số các chữ số của $A_3$ và $B_3$ từ hàng thấp đến hàng cao, ký hiệu $a_i$ là chữ số thứ $i$ của $A_3$, $b_i$ là chữ số thứ $i$ của $B_3$. Trong $A_3,B_3$, chắc chắn tồn tại $i$ sao cho $a_i\neq b_i$. Có thể thấy các chữ số thứ $i-1,i-2,\dots,0$ đều không liên quan đến phép chứng minh. Do đó, dịch phải từng vị trí của $A_3,B_3$ đi $i$ chữ số để thu được $A_3',B_3'$, bài toán ban đầu tương đương với việc chứng minh $A_3'=B_3'$.
        -   Đối với chữ số thứ $0$ của $A_3',B_3'$, ta có $a_0 \neq b_0$. Giả sử $b_0 > a_0$ (trường hợp $a_0>b_0$ cho kết quả tương tự), dễ thấy $b_0 - a_0 \in \{1,2\}$. Phần đóng góp của các chữ số $i=1,2,3,\dots$ của $A_3'$ vào giá trị của $A_3'$ là $S_1 = a_1 \times 3^1 + a_2 \times 3^2+ \dots$, và phần đóng góp của các chữ số $i=1,2,3,\dots$ của $B_3'$ vào giá trị của $B_3'$ là $S_2 = b_1 \times 3^1 + b_2 \times 3^2 + \dots$. Do $A_3' = B_3'$, ta suy ra $S_1 - S_2 = b_0 - a_0$. $S_1,S_2$ đều có nhân tử chung là $3$, trong khi $b_0 - a_0$ không chia hết cho $3$, mâu thuẫn với giả thiết, do đó $A_3'\neq B_3'$.
    3.  Khi $Y_{10}<0$, cách chứng minh giống như trường hợp $Y_{10}>0$.
    
    Vậy với mọi số thập phân $Y_{10}$, luôn tồn tại duy nhất một số tam phân cân bằng $X_3$ tương ứng.

## Bài tập luyện tập

[Topcoder SRM 604 PowerOfThree](https://archive.topcoder.com/ProblemStatement/pm/12917)

**Một phần nội dung trang này được dịch từ bài viết [Троичная сбалансированная система счисления](http://e-maxx.ru/algo/balanced_ternary) và bản dịch tiếng Anh [Balanced Ternary](https://cp-algorithms.com/algebra/balanced-ternary.html). Trong đó, bản tiếng Nga thuộc giấy phép Public Domain + Leave a Link; bản tiếng Anh thuộc giấy phép CC-BY-SA 4.0.**
