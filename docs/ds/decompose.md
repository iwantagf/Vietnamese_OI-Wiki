author: Ir1d, HeRaNO, Xeonacid

## Giới thiệu

Thực chất, chia khối là một tư tưởng, chứ không phải một cấu trúc dữ liệu.

Từ NOIP đến NOI rồi đến IOI, tư tưởng chia khối ở mọi mức độ khó đều từng xuất hiện.

Tư tưởng cơ bản của chia khối là phân chia dữ liệu gốc một cách hợp lý và tiền xử lý một phần thông tin trên mỗi khối, nhằm đạt được độ phức tạp thời gian tốt hơn so với thuật toán vét cạn thông thường.

Độ phức tạp thời gian của chia khối chủ yếu phụ thuộc vào kích thước khối (block size). Thông thường có thể dùng bất đẳng thức AM-GM để tìm ra kích thước khối tối ưu cho một bài toán cụ thể, cùng với độ phức tạp thời gian tương ứng.

Chia khối là một tư tưởng rất linh hoạt. So với Cây chỉ số nhị phân (Fenwick Tree / BIT) và Cây phân đoạn (Segment Tree), ưu điểm của chia khối là tính tổng quát cao hơn, có thể duy trì nhiều loại thông tin mà Cây chỉ số nhị phân và Cây phân đoạn không thể duy trì được.

Tất nhiên, nhược điểm của chia khối là độ phức tạp tiệm cận không tốt bằng Cây phân đoạn và Cây chỉ số nhị phân.

Tuy nhiên, trong đa số các bài toán, chia khối vẫn là một lựa chọn khá tốt để giải quyết vấn đề.

Dưới đây là một vài ví dụ.

## Tổng đoạn

??? note "Bài tập ví dụ [LibreOJ 6280 Chia khối dãy số cơ bản 4](https://loj.ac/problem/6280)"
    Cho một dãy $\{a_i\}$ có độ dài $n$, cần thực hiện $n$ thao tác. Thao tác chia làm hai loại:
    
    1.  Cộng thêm $x$ vào tất cả các số trong đoạn $a_l \sim a_r$;
    2.  Tính $\sum_{i=l}^r a_i$.
    
        $1 \leq n \leq 5 \times 10^4$

Chúng ta chia dãy thành các khối, mỗi khối gồm $s$ phần tử, và ghi nhận tổng đoạn $b_i$ của mỗi khối.

$$
\underbrace{a_1, a_2, \ldots, a_s}_{b_1}, \underbrace{a_{s+1}, \ldots, a_{2s}}_{b_2}, \dots, \underbrace{a_{(s-1) \times s+1}, \dots, a_n}_{b_{\frac{n}{s}}}
$$

Khối cuối cùng có thể không đầy đủ (vì rất có thể $n$ không phải là bội của $s$), nhưng điều này không ảnh hưởng nhiều đến việc phân tích.

Trước hết xét thao tác truy vấn:

-   Nếu $l$ và $r$ nằm trong cùng một khối, chỉ cần tính tổng trực tiếp bằng vét cạn. Vì độ dài khối là $s$, nên độ phức tạp trong trường hợp xấu nhất là $O(s)$.
-   Nếu $l$ và $r$ không nằm trong cùng một khối, thì đáp án gồm ba phần: khối không đầy đủ bắt đầu từ $l$, các khối đầy đủ ở giữa, và khối không đầy đủ kết thúc tại $r$. Đối với các khối không đầy đủ, vẫn áp dụng cách tính vét cạn như trên; đối với các khối đầy đủ, chỉ cần dùng trực tiếp các giá trị $b_i$ đã tính sẵn để cộng lại. Trong trường hợp này, độ phức tạp xấu nhất là $O(\dfrac{n}{s}+s)$.

Tiếp theo là thao tác cập nhật:

-   Nếu $l$ và $r$ nằm trong cùng một khối, chỉ cần cập nhật trực tiếp bằng vét cạn. Vì độ dài khối là $s$, nên độ phức tạp trong trường hợp xấu nhất là $O(s)$.
-   Nếu $l$ và $r$ không nằm trong cùng một khối, cần cập nhật ba phần: khối không đầy đủ bắt đầu từ $l$, các khối đầy đủ ở giữa, và khối không đầy đủ kết thúc tại $r$. Đối với các khối không đầy đủ, vẫn cập nhật trực tiếp giá trị từng phần tử (đừng quên cập nhật tổng đoạn $b_i$); đối với các khối đầy đủ, chỉ cần cập nhật trực tiếp $b_i$. Trong trường hợp này, độ phức tạp xấu nhất vẫn là $O(\dfrac{n}{s}+s)$.

Áp dụng bất đẳng thức AM-GM, ta thấy khi $\dfrac{n}{s}=s$, tức là $s=\sqrt n$, độ phức tạp thời gian cho mỗi thao tác là tối ưu, đạt $O(\sqrt n)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/ds/code/decompose/decompose_1.cpp"
    ```

## Tổng đoạn 2

Độ phức tạp của cách làm trên là $\Omega(1) , O(\sqrt{n})$.

Ở đây chúng ta giới thiệu một thuật toán có độ phức tạp $O(\sqrt{n}) - O(1)$.

Để truy vấn trong $O(1)$, chúng ta có thể duy trì các loại mảng cộng dồn (Prefix Sum).

Tuy nhiên, trong trường hợp có cập nhật, việc duy trì trở nên bất tiện, nên ta chỉ có thể duy trì mảng cộng dồn trong nội bộ từng khối.

Cùng với mảng cộng dồn xem cả một khối như một đơn vị.

Mỗi lần cập nhật tốn $O(T+\frac{n}{T})$.

Truy vấn: liên quan đến ba phần, mỗi phần đều có thể lấy trực tiếp thông qua mảng cộng dồn, độ phức tạp thời gian là $O(1)$.

## Chia khối trên truy vấn

Cùng bài toán đó, bây giờ dãy có độ dài $n$ và có $m$ thao tác.

Nếu số lượng thao tác ít, có thể lưu lại các thao tác đó, rồi cộng thêm ảnh hưởng của chúng khi truy vấn.

Giả sử lưu tối đa $T$ thao tác, khi đó cập nhật tốn $O(1)$, truy vấn tốn $O(T)$.

Sau $T$ thao tác, tính lại mảng cộng dồn tốn $O(n)$.

Tổng độ phức tạp: $O(mT+n\frac{m}{T})$.

Khi $T=\sqrt{n}$, tổng độ phức tạp là $O(m \sqrt{n})$.

### Các bài toán khác

Tư tưởng chia khối cũng có thể được áp dụng cho các bài toán liên quan đến số nguyên khác: tìm số lượng phần tử bằng 0, tìm phần tử khác 0 đầu tiên, đếm số lượng phần tử thỏa mãn một tính chất nào đó, v.v.

Cũng có một số bài toán khác có thể giải bằng chia khối, chẳng hạn như duy trì một tập hợp cho phép thêm hoặc xóa số, kiểm tra xem một số có thuộc tập hợp hay không, và tìm số lớn thứ $k$. Để giải bài toán này, cần lưu trữ các số theo thứ tự tăng dần và chia thành nhiều khối, mỗi khối chứa $\sqrt{n}$ số. Mỗi khi thêm hoặc xóa một số, phải chia lại khối bằng cách dịch chuyển các số ở ranh giới giữa các khối liền kề.

Một thuật toán ngoại tuyến (offline) rất nổi tiếng là [Thuật toán Mo](../misc/mo-algo.md) cũng được cài đặt dựa trên tư tưởng chia khối.

## Bài tập luyện tập

-   [UVa - 12003 - Array Transformer](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3154)
-   [UVa - 11990 Dynamic Inversion](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3141)
-   [SPOJ - Give Away](http://www.spoj.com/problems/GIVEAWAY/)
-   [Codeforces - Till I Collapse](http://codeforces.com/contest/786/problem/C)
-   [Codeforces - Destiny](http://codeforces.com/contest/840/problem/D)
-   [Codeforces - Holes](http://codeforces.com/contest/13/problem/E)
-   [Codeforces - XOR and Favorite Number](https://codeforces.com/problemset/problem/617/E)
-   [Codeforces - Powerful array](http://codeforces.com/problemset/problem/86/D)
-   [SPOJ - DQUERY](http://www.spoj.com/problems/DQUERY)

    **Trang này chủ yếu được dịch từ bài viết [Sqrt-декомпозиция](http://e-maxx.ru/algo/sqrt_decomposition) và bản dịch tiếng Anh [Sqrt Decomposition](https://cp-algorithms.com/data_structures/sqrt_decomposition.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**
