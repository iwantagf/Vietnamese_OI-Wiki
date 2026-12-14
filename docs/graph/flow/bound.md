Trước khi đọc bài viết này, vui lòng đọc [Luồng cực đại](./max-flow.md) và đảm bảo bạn đã nắm vững thuật toán luồng cực đại.

## Tổng quan

Bản chất của luồng trên mạng có chặn trên dưới là thiết lập cho mỗi cạnh của mạng luồng một chặn trên luồng $c(u,v)$ và một chặn dưới luồng $b(u,v)$. Nói cách khác, một luồng hợp lệ phải thỏa mãn $b(u,v) \leq f(u,v) \leq c(u,v)$. Đồng thời, tất cả các đỉnh ngoại trừ đỉnh nguồn và đỉnh đích đều phải thỏa mãn điều kiện cân bằng luồng.

Tùy theo yêu cầu của bài toán, ta có thể sử dụng luồng trên mạng có chặn trên dưới để giải quyết các bài toán khác nhau.

## Luồng khả thi có chặn trên dưới không nguồn đích

Cho một mạng luồng không nguồn đích $G$. Hỏi có tồn tại một cách gán luồng cho mỗi cạnh sao cho luồng trên mỗi cạnh thỏa mãn chặn trên dưới, đồng thời mỗi đỉnh đều cân bằng luồng hay không.

Ta có thể giả sử mỗi cạnh đã chảy sẵn một lượng luồng bằng $b(u,v)$, gọi là luồng ban đầu. Đồng thời, trong đồ thị mới, ta thêm cạnh nối từ $u$ đến $v$ với sức chứa là $c(u,v) - b(u,v)$. Ta sẽ xem xét điều chỉnh trên đồ thị mới này.

Do luồng cực đại cần thỏa mãn điều kiện cân bằng luồng ban đầu (luồng cực đại có thể xem là luồng cực đại có chặn trên dưới với chặn dưới bằng $0$), nhưng luồng ban đầu vừa xây dựng rất có thể không thỏa mãn điều kiện cân bằng luồng ban đầu. Giả sử hiệu giữa tổng luồng đi vào ban đầu và tổng luồng đi ra ban đầu của một đỉnh là $M$.

Nếu $M=0$, lúc này luồng đã cân bằng, không cần thêm cạnh phụ.

Nếu $M>0$, lúc này luồng đi vào quá lớn, cần tạo thêm đỉnh nguồn phụ $S'$, và nối cạnh phụ từ $S'$ đến đỉnh đó với sức chứa $M$.

Nếu $M<0$, lúc này luồng đi ra quá lớn, cần tạo thêm đỉnh đích phụ $T'$, và nối cạnh phụ từ đỉnh đó đến $T'$ với sức chứa $-M$.

Nếu các cạnh phụ đều bão hòa luồng, điều đó có nghĩa là điều kiện cân bằng luồng của đỉnh này có thể được thỏa mãn; ngược lại, điều kiện cân bằng luồng của đỉnh này không được thỏa mãn. (Bởi vì chỉ sau khi cộng thêm luồng phụ vào đồ thị gốc thì mới thỏa mãn cân bằng luồng trong đồ thị gốc.)

Sau khi dựng đồ thị xong, chạy thuật toán luồng cực đại từ $S'$ đến $T'$. Nếu tất cả các cạnh đi ra từ $S'$ đều bão hòa luồng thì tồn tại luồng khả thi, ngược lại thì không tồn tại.

### Bài tập ví dụ

???+ note "[luogu P14578【Mẫu】Luồng khả thi có chặn trên dưới không nguồn đích](https://www.luogu.com.cn/problem/P14578)"
    Cho một đồ thị có hướng $G$ gồm $n$ đỉnh và $m$ cạnh có hướng, mỗi cạnh có chặn dưới luồng $l_i$ và chặn trên luồng $r_i$.
    
    Hãy xây dựng một phương án sao cho luồng $w_i$ của mỗi cạnh thỏa mãn ràng buộc luồng $l_i\leq w_i\leq r_i$, và mỗi đỉnh đều cân bằng luồng, tức là tổng luồng đi vào bằng tổng luồng đi ra tại mỗi đỉnh. Hoặc thông báo vô nghiệm.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/graph/code/flow/bound/bound_1.cpp"
    ```

## Luồng khả thi có chặn trên dưới có nguồn đích

Cho một mạng luồng có nguồn đích $G$. Hỏi có tồn tại một cách gán luồng cho mỗi cạnh sao cho luồng trên mỗi cạnh thỏa mãn chặn trên dưới, đồng thời ngoại trừ đỉnh nguồn và đỉnh đích thì mọi đỉnh khác đều cân bằng luồng hay không.

Giả sử đỉnh nguồn là $S$, đỉnh đích là $T$.

Khi đó, ta có thể thêm một cạnh từ $T$ đến $S$ với chặn trên là $\infty$ và chặn dưới là $0$ để quy về bài toán luồng khả thi có chặn trên dưới không nguồn đích.

Nếu có nghiệm, giá trị luồng khả thi từ $S$ đến $T$ bằng với luồng trên cạnh phụ từ $T$ đến $S$.

## Luồng cực đại có chặn trên dưới có nguồn đích

Cho một mạng luồng có nguồn đích $G$. Hỏi có tồn tại một cách gán luồng cho mỗi cạnh sao cho luồng trên mỗi cạnh thỏa mãn chặn trên dưới, đồng thời ngoại trừ đỉnh nguồn và đỉnh đích thì mọi đỉnh khác đều cân bằng luồng hay không. Nếu tồn tại, tìm giá trị luồng lớn nhất thỏa mãn cách gán đó.

Ta tìm một luồng khả thi bất kỳ trên mạng. Nếu không tìm được nghiệm thì có thể kết thúc ngay.

Ngược lại, xóa tất cả các cạnh phụ, rồi điều chỉnh trên mạng thặng dư.

Ta chạy lại thuật toán luồng cực đại từ $S$ đến $T$ một lần nữa trên mạng thặng dư, cộng giá trị luồng khả thi với giá trị luồng cực đại vừa tìm được sẽ ra đáp án.

??? warning "Một lỗi rất dễ mắc phải"
    Luồng cực đại từ $S$ đến $T$ phải chạy trực tiếp trên mạng thặng dư sau khi chạy xong luồng khả thi có chặn trên dưới có nguồn đích.
    
    Tuyệt đối không được chạy trên mạng luồng ban đầu.

## Luồng cực tiểu có chặn trên dưới có nguồn đích

Cho một mạng luồng có nguồn đích $G$. Hỏi có tồn tại một cách gán luồng cho mỗi cạnh sao cho luồng trên mỗi cạnh thỏa mãn chặn trên dưới, đồng thời ngoại trừ đỉnh nguồn và đỉnh đích thì mọi đỉnh khác đều cân bằng luồng hay không. Nếu tồn tại, tìm giá trị luồng nhỏ nhất thỏa mãn cách gán đó.

Tương tự, ta xem xét đẩy ngược các luồng không cần thiết trong mạng thặng dư về.

Ta tìm một luồng khả thi bất kỳ trên mạng. Nếu không tìm được nghiệm thì có thể kết thúc ngay.

Ngược lại, ta xét mạng thặng dư sau khi đã xóa tất cả các cạnh phụ.

Ta chạy lại thuật toán luồng cực đại từ $T$ đến $S$ một lần nữa trên mạng thặng dư, lấy giá trị luồng khả thi trừ đi giá trị luồng cực đại vừa tìm được sẽ ra đáp án.

??? note "[AHOI 2014 Cốt truyện phụ](https://loj.ac/problem/2226)"
    Với mỗi cạnh cốt truyện từ $x$ đến $y$ có chi phí $v$, đặt chặn trên là $\infty$, chặn dưới là $1$.
    
    Với mỗi đỉnh, nối đến $T$ cạnh có trọng số $c$, chặn trên $\infty$, chặn dưới là $1$.
    
    Đỉnh nguồn $S$ là đỉnh số $1$.
    
    Chỉ cần chạy một lần luồng khả thi chi phí cực tiểu có chặn trên dưới có nguồn đích.
    
    Vì cách giải luồng khả thi chi phí cực tiểu tương tự với luồng khả thi cực tiểu nên không trình bày thêm ở đây.
