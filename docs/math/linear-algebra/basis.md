author: cesonic, Enter-tainer, Great-designer, Ir1d, ksyx, lychees, MegaOwIer, RUIN-RISE, wjy-yy, rsdbkhusky, ouuan, Menci, Tiphereth-A

Nhớ lại khái niệm vector cơ sở trong hình học không gian ở toán trung học phổ thông, chúng ta có thể tìm được một bộ vector cơ sở $\boldsymbol{i}$, $\boldsymbol{j}$, $\boldsymbol{k}$ trong không gian Euclid ba chiều, sau đó mọi vector bất kỳ trong không gian đều có thể được biểu diễn bởi bộ vector cơ sở này. Nói cách khác, ta có thể **dùng hữu hạn các vector cơ sở để mô tả không gian ba chiều vô hạn**, điều này đủ để thấy tầm quan trọng của vector cơ sở.

Không gian Euclid ba chiều là một [không gian tuyến tính](./vector-space.md) đặc biệt; khi tổng quát hóa vector cơ sở của không gian Euclid ba chiều lên không gian tuyến tính tổng quát, ta thu được cơ sở tuyến tính.

Các ứng dụng liên quan đến cơ sở tuyến tính trong OI thường chỉ liên quan đến hai loại không gian tuyến tính: không gian tuyến tính thực $n$ chiều $\mathbf{R}^n$ và không gian tuyến tính $n$ chiều trên [trường Boolean](https://en.wikipedia.org/wiki/Boolean_domain) $\mathbf{Z}_2^n$, chúng tôi sẽ trình bày chi tiết trong mục [Ứng dụng](#ứng-dụng). Nếu bạn chưa quen với đại số tuyến tính, bạn nên bắt đầu đọc từ phần ứng dụng.

Dưới đây sẽ giới thiệu cơ sở tuyến tính xuất phát từ không gian tuyến tính tổng quát, đồng thời đưa ra các tính chất thường gặp của cơ sở tuyến tính.

Kiến thức tiên quyết: [Không gian tuyến tính](./vector-space.md).

Cơ sở tuyến tính là một cơ sở của không gian tuyến tính, là công cụ quan trọng để nghiên cứu không gian tuyến tính.

## Định nghĩa

Một hệ độc lập tuyến tính cực đại của không gian tuyến tính $V$ được gọi là một **cơ sở Hamel** hay **cơ sở tuyến tính** của $V$, gọi tắt là **cơ sở**.

Quy ước cơ sở của không gian tuyến tính $\{\theta\}$ là tập rỗng.

Có thể chứng minh mọi không gian tuyến tính đều tồn tại cơ sở tuyến tính[^existence_basis], ta định nghĩa **số chiều** của không gian tuyến tính $V$ là số phần tử (hay lực lượng) của cơ sở tuyến tính, ký hiệu là $\dim V$.

## Tính chất

1.  Đối với không gian tuyến tính hữu hạn chiều $V$, giả sử số chiều của nó là $n$, khi đó:

    1.  $n+1$ vector bất kỳ trong $V$ phụ thuộc tuyến tính.

    2.  $n$ vector độc lập tuyến tính bất kỳ trong $V$ đều là một cơ sở của $V$.

    3.  Nếu mọi vector trong $V$ đều có thể được biểu diễn tuyến tính bởi hệ vector $a_1,a_2,\dots,a_n$, thì hệ đó là một cơ sở của $V$.

        ???+ note "Chứng minh"
            Lấy một cơ sở bất kỳ $b_1,b_2,\dots,b_n$ trong $V$. Theo giả thiết, hệ vector $b_1,b_2,\dots,b_n$ có thể được biểu diễn tuyến tính bởi $a_1,a_2,\dots,a_n$, do đó
            
            $$
            n=\operatorname{rank}\{b_1,b_2,\dots,b_n\}\leq\operatorname{rank}\{a_1,a_2,\dots,a_n\}\leq n
            $$
            
            Vì vậy $\operatorname{rank}\{a_1,a_2,\dots,a_n\}=n$

    4.  Mọi hệ vector độc lập tuyến tính $a_1,a_2,\dots,a_m$ bất kỳ trong $V$ đều có thể được bổ sung thêm một số vector để trở thành một cơ sở của $V$.

2.  (Công thức số chiều không gian con) Cho $V_1,V_2$ là các không gian tuyến tính hữu hạn chiều trên $\Bbb{P}$, đồng thời $V_1+V_2$ và $V_1\cap V_2$ cũng hữu hạn chiều, khi đó $\dim V_1+\dim V_2=\dim(V_1+V_2)+\dim(V_1\cap V_2)$

    ???+ note "Chứng minh"
        Đặt $\dim V_1=n_1$, $\dim V_2=n_2$, $\dim(V_1\cap V_2)=m$.
        
        Lấy một cơ sở $a_1,a_2,\dots,a_m$ của $V_1\cap V_2$, mở rộng nó thành cơ sở tương ứng trong $V_1$ và $V_2$: $a_1,a_2,\dots,a_m,b_1,b_2,\dots,b_{n_1-m}$ và $a_1,a_2,\dots,a_m,c_1,c_2,\dots,c_{n_2-m}$.
        
        Tiếp theo chỉ cần chứng minh hệ vector $a_1,a_2,\dots,a_m,b_1,b_2,\dots,b_{n_1-m},c_1,c_2,\dots,c_{n_2-m}$ độc lập tuyến tính là được.
        
        Giả sử $\sum_{i=1}^m r_ia_i+\sum_{i=1}^{n_1-m} s_ib_i+\sum_{i=1}^{n_2-m} t_ic_i=\theta$.
        
        Khi đó $\sum_{i=1}^{n_2-m} t_ic_i=-\sum_{i=1}^m r_ia_i-\sum_{i=1}^{n_1-m} s_ib_i$.
        
        Nhận thấy vế trái của đẳng thức trên nằm trong $V_2$, vế phải nằm trong $V_1$, nên cả hai vế đều nằm trong $V_1\cap V_2$, do đó $\sum_{i=1}^{n_2-m} t_ic_i=\sum_{i=1}^m k_ia_i$
        
        Suy ra $t_1=t_2=\dots=t_{n_2-m}=k_1=k_2=\dots=k_m=0$, và do đó $r_1=r_2=\dots=r_m=s_1=s_2=\dots=s_{n_1-m}=t_1=t_2=\dots=t_{n_2-m}=0$

3.  Cho $V_1,V_2$ là các không gian tuyến tính hữu hạn chiều trên $\Bbb{P}$, đồng thời $V_1+V_2$ và $V_1\cap V_2$ cũng hữu hạn chiều, khi đó các mệnh đề sau tương đương:

    1.  $V_1+V_2=V_1\oplus V_2$.

    2.  $\dim V_1+\dim V_2=\dim(V_1+V_2)$.

    3.  Nếu $a_1,a_2,\dots,a_n$ là một cơ sở của $V_1$, $b_1,b_2,\dots,b_m$ là một cơ sở của $V_2$, thì $a_1,a_2,\dots,a_n,b_1,b_2,\dots,b_m$ là một cơ sở của $V_1+V_2$.

    ???+ note "Ghi chú"
        Hai điều 1 và 3 có thể được tổng quát hóa lên không gian tuyến tính vô hạn chiều.

## Ví dụ

Xét cơ sở của $\Bbb{R}^2$.

1.  Như hình vẽ

    ![](./images/basis-1.svg)

    $u,v$ là một cơ sở.

2.  Như hình vẽ

    ![](./images/basis-2.svg)

    $u,v$ là một cơ sở.

3.  Như hình vẽ

    ![](./images/basis-3.svg)

    $u,v$ không phải là một cơ sở, vì $u=-v$.

4.  Như hình vẽ

    ![](./images/basis-4.svg)

    $u,v,w$ không phải là một cơ sở, vì $u+4v+6w=\theta$.

## Cơ sở trực giao và cơ sở trực chuẩn

Nếu một cơ sở $B$ của không gian tuyến tính $V$ thỏa mãn $\forall b,b'\in B,~(b,b')\ne 0\iff b=b'$ (tức là đôi một trực giao), thì cơ sở này được gọi là **cơ sở trực giao**.

Nếu một cơ sở trực giao $B$ của không gian tuyến tính $V$ còn thỏa mãn $\forall b\in B,~|b|=\sqrt{(b,b)}=1$, thì cơ sở này được gọi là **cơ sở trực chuẩn**.

Cơ sở của mọi không gian tuyến tính hữu hạn chiều $V$ đều có thể được biến đổi thành cơ sở trực giao thông qua [trực giao hóa Gram–Schmidt](https://en.wikipedia.org/wiki/Gram%E2%80%93Schmidt_process).

## Ứng dụng

Dựa vào nội dung ở trên, ta có thể dùng cơ sở tuyến tính để thực hiện:

1.  Tìm hạng của một hệ vector cho trước;
2.  Đối với một hệ vector cho trước, tìm một hệ độc lập tuyến tính cực đại (hoặc một cơ sở của không gian tuyến tính do nó sinh ra);
3.  Thêm một số vector vào hệ vector cho trước, tìm một hệ độc lập tuyến tính cực đại trong hệ vector sau khi thêm (hoặc một cơ sở của không gian tuyến tính do nó sinh ra);
4.  Đối với một hệ độc lập tuyến tính cực đại (hoặc cơ sở) đã tìm được, kiểm tra xem một vector nào đó có thể được biểu diễn tuyến tính bởi nó hay không;
5.  Đối với một hệ độc lập tuyến tính cực đại (hoặc cơ sở) đã tìm được, tìm các phần tử đặc biệt (như phần tử lớn nhất, phần tử nhỏ nhất, v.v.) trong không gian tuyến tính do nó sinh ra.

Trong OI, chúng ta thường gọi cơ sở tuyến tính trong không gian tuyến tính thực $n$ chiều $\mathbf{R}^n$ là **cơ sở tuyến tính số thực**, và cơ sở tuyến tính trong không gian tuyến tính $n$ chiều trên trường Boolean $\mathbf{Z}_2^n$ là **cơ sở tuyến tính XOR**.

???+ tip "Mẹo"
    Phép cộng trong $\mathbf{Z}_2$ là XOR, phép nhân là AND; có thể chứng minh $\mathbf{Z}_2$ là một trường.
    
    Có thể chứng minh hệ đại số $(\mathbf{Z}_2^n,+,\cdot,\mathbf{Z}_2)$ là một không gian tuyến tính, trong đó:
    
    $$
    (a_1,\dots,a_n)+(b_1,\dots,b_n):=(a_1+b_1,\dots,a_n+b_n),
    $$
    
    $$
    k\cdot(a_1,\dots,a_n):=(ka_1,\dots,ka_n).
    $$
    
    Tức là phép cộng là XOR, phép nhân vô hướng là AND.

Lấy cơ sở tuyến tính XOR làm ví dụ, từ một dãy Boolean cho trước $X=\{x_1,\dots,x_m\}$, ta có thể xây dựng một cơ sở tuyến tính XOR $B=\{b_1,\dots,b_n\}$ với các tính chất sau:

1.  Tổng XOR của mọi tập con khác rỗng bất kỳ trong $B$ đều khác $0$;
2.  Với mọi phần tử $x$ trong $X$, đều có thể chọn ra một số phần tử trong $B$ sao cho tổng XOR của chúng bằng $x$;
3.  Với mọi tập $B'$ thỏa mãn hai tính chất trên, số phần tử của nó không nhỏ hơn số phần tử của $B$.

Ta có thể sử dụng cơ sở tuyến tính XOR để thực hiện:

1.  Kiểm tra một số có thể biểu diễn thành tổng XOR của một tập con của một tập hợp số hay không;
2.  Tính số cách biểu diễn một số thành tổng XOR của một tập con của một tập hợp số;
3.  Tìm tổng XOR lớn nhất / nhỏ nhất / lớn thứ $k$ / nhỏ thứ $k$ của một tập con của một tập hợp số;
4.  Tìm thứ hạng của một số trong các tổng XOR của tập con của một tập hợp số.

### Phương pháp xây dựng

Vì cơ sở tuyến tính XOR và cơ sở tuyến tính số thực không có sự khác biệt về bản chất, nên sau đây sẽ lấy cơ sở tuyến tính XOR làm ví dụ; mã nguồn phiên bản cơ sở tuyến tính số thực chỉ cần chỉnh sửa đơn giản một chút là được.

#### Phương pháp tham lam

Đổi mỗi số $p$ trong tập hợp ban đầu sang dạng nhị phân, duyệt từ bit cao xuống bit thấp; với bit thứ $x$ bằng $1$, nếu $a_x$ chưa tồn tại thì gán $a_x \leftarrow p$ rồi kết thúc duyệt, nếu đã tồn tại thì gán $p\leftarrow p~\text{xor}~a_x$.

Để truy vấn giá trị lớn nhất của phép $\text{xor}$ một số phần tử bất kỳ trong tập hợp ban đầu, chỉ cần duyệt cơ sở tuyến tính từ bit cao xuống bit thấp; nếu $\text{xor}$ với $a_x$ đang xét làm kết quả lớn lên, thì thực hiện XOR kết quả với $a_x$.

Tại sao cách này lại đúng? Bởi vì khi duyệt từ bit cao xuống bit thấp, nếu đang xét đến bit thứ $i$, điều đó có nghĩa là ta có thể đảm bảo bit thứ $i$ của kết quả bằng $1$, và về sau không còn cơ hội làm thay đổi bit thứ $i$ nữa.

Truy vấn giá trị nhỏ nhất của phép $\text{xor}$ một số phần tử bất kỳ trong tập hợp ban đầu: nếu trong quá trình chèn có số bị XOR thành $0$, thì giá trị nhỏ nhất là $0$; ngược lại, chính là phần tử nhỏ nhất trong tất cả các phần tử của tập cơ sở tuyến tính.

Kiểm tra một số nào đó có thể tạo thành bằng phép XOR hay không: tương tự như khi chèn, nếu cuối cùng số $p$ cần kiểm tra bị XOR thành $0$, thì nó có thể được tạo thành.

??? example "Mã nguồn (Luogu P3812 [【Mẫu】Cơ sở tuyến tính](https://www.luogu.com.cn/problem/P3812))"
    ```cpp
    --8<-- "docs/math/code/basis/basis_1.cpp"
    ```

#### Phương pháp khử Gauss

Phương pháp khử Gauss tương đương với việc xây dựng cơ sở tuyến tính từ góc độ hệ phương trình tuyến tính, tính đúng đắn là hiển nhiên.

??? example "Mã nguồn (Luogu P3812 [【Mẫu】Cơ sở tuyến tính](https://www.luogu.com.cn/problem/P3812))"
    ```cpp
    --8<-- "docs/math/code/basis/basis_2.cpp"
    ```

### Tính chất

Cơ sở tuyến tính xây dựng bằng phương pháp tham lam có các tính chất sau:

-   Cơ sở tuyến tính không có tập con khác rỗng nào có tổng XOR bằng $0$.
-   Các số trong cơ sở tuyến tính có bit cao nhất (MSB) ở dạng nhị phân khác nhau.

Cơ sở tuyến tính xây dựng bằng phương pháp khử Gauss thỏa mãn tính chất sau:

-   Ma trận sau khi khử Gauss là một ma trận bậc thang rút gọn theo hàng.

    > Tính chất này bao hàm cả hai tính chất mà cơ sở tuyến tính xây dựng bằng phương pháp tham lam thỏa mãn

    Nếu chưa hiểu tính đúng đắn của tính chất này, bạn có thể xem thêm [Khử Gauss](../numerical/gauss.md).

Cung cấp một bộ ví dụ mẫu:

```text
5
633 211 169 841 1008
```

Biểu diễn nhị phân:

```text
1001111001
0011010011
0010101001
1101001001
1111110000
```

Cơ sở tuyến tính tạo bởi phương pháp tham lam:

```text
1001111001
0100110000
0011010011
0001111010
0000000000
0000010000
0000000000
0000000000
0000000000
0000000000
```

Cơ sở tuyến tính tạo bởi phương pháp khử Gauss:

```text
1000000011
0100100000
0010101001
0001101010
0000010000
0000000000
0000000000
0000000000
0000000000
0000000000
```

Đây là một tính chất rất tốt, giúp chúng ta giải quyết nhiều bài toán thuận tiện hơn. Ví dụ: cho một số phần tử, chọn một số trong đó để XOR lại và tìm tổng XOR lớn nhất; nếu dùng phương pháp tham lam để xây dựng cơ sở tuyến tính, ta cần thực hiện tham lam thêm một lượt nữa, nếu bit hiện tại của `ans` là `0` thì XOR vào chắc chắn tốt hơn, còn nếu bit hiện tại là `1` thì chắc chắn không tốt hơn; trong khi đó, sau khi dùng phương pháp khử Gauss để xây dựng cơ sở tuyến tính, chỉ cần XOR tất cả các phần tử trong cơ sở tuyến tính lại rồi xuất ra là được.

Đối với các bài toán kinh điển khác (kiểm tra một số có thể tạo được bằng phép XOR hay không, tìm số lớn thứ $k$ có thể tạo được bằng phép XOR, v.v.), cơ sở tuyến tính thu được từ phương pháp khử Gauss cũng giải quyết thuận tiện hơn.

### Độ phức tạp thời gian

Giả sử độ dài vector là $n$, tổng số vector là $m$, khi đó độ phức tạp thời gian là $O(nm)$. Trong đó hằng số của phương pháp khử Gauss lớn hơn một chút.

Nếu là cơ sở tuyến tính số thực, thì độ phức tạp thời gian là $O(n^2m)$.

### Hợp nhất cơ sở tuyến tính

Việc hợp nhất hai cơ sở tuyến tính chỉ cần xử lý trực tiếp, tức là chèn lần lượt các phần tử của cơ sở tuyến tính này vào cơ sở tuyến tính kia. Độ phức tạp thời gian cho một lần hợp nhất là $O(n^2)$ (cơ sở tuyến tính XOR) hoặc $O(n^3)$ (cơ sở tuyến tính số thực).

### Giao của hai cơ sở tuyến tính

Tìm giao của hai cơ sở tuyến tính, nói một cách chặt chẽ, là tìm một cơ sở tuyến tính của không gian giao giữa hai không gian tuyến tính do chúng sinh ra. Mục này giới thiệu hai thuật toán. Với cả hai thuật toán này, độ phức tạp thời gian cho một lần tìm giao đều là $O(n^2)$ (cơ sở tuyến tính XOR) hoặc $O(n^3)$ (cơ sở tuyến tính số thực).

#### Thuật toán cơ bản

Giả sử hai cơ sở tuyến tính cần tìm giao lần lượt là $\alpha$ và $\beta$. Thuật toán tìm giao cơ sở tuyến tính chỉ cần điều chỉnh thuật toán hợp nhất trực tiếp như sau: (lấy cơ sở tuyến tính XOR làm ví dụ)

-   Thử chèn vector $\beta_j$ trong cơ sở tuyến tính $\beta$ vào $\alpha$ bằng [phương pháp tham lam](#phương-pháp-tham-lam), và khởi tạo giao của hai cơ sở tuyến tính $\gamma$ là tập rỗng;
-   Khi chèn, cần ghi lại đóng góp của các phần tử trong cơ sở tuyến tính $\beta$ vào vector đang chèn. Cụ thể, duy trì một vector mới $b$, khởi tạo bằng $\beta_j$, hơn nữa, nếu vector đang chèn được lấy XOR với vector ở vị trí thứ $x$ trong cơ sở tuyến tính, thì đóng góp $b$ cũng phải lấy XOR một lần với đóng góp $b_x$ được ghi tại vị trí thứ $x$;
-   Nếu chèn thành công và chèn được vector $\beta_j'$ vào vị trí thứ $x$ của cơ sở tuyến tính, thì cập nhật $b_x$ được ghi tại vị trí thứ $x$ thành đóng góp $b$ của các phần tử trong cơ sở tuyến tính $\beta$ trong quá trình thu được $\beta_j'$;
-   Nếu chèn không thành công, thì chèn đóng góp $b$ của các phần tử trong cơ sở tuyến tính $\beta$ ghi nhận được trong quá trình đó vào $\gamma$.

Cơ sở tuyến tính $\gamma$ thu được như vậy chính là giao cần tìm; tất nhiên, thuật toán này đồng thời cũng tìm ra hợp của hai cơ sở tuyến tính.

??? note "Giải thích thuật toán"
    Giả sử cơ sở tuyến tính sau khi hợp nhất là $\{\alpha_1,\cdots,\alpha_m,\beta'_{j_1},\cdots,\beta'_{j_\ell}\}$, trong đó $\beta'_{j_k}$ là vector thu được sau cùng khi chèn $\beta_{j_k}$. Khi đó, $\{\alpha_1,\cdots,\alpha_m,\beta_{j_1},\cdots,\beta_{j_\ell}\}$ cũng là một cơ sở tuyến tính sau khi hợp nhất. Ký hiệu $\beta^+$ là tập $\{\beta_{j_1},\cdots,\beta_{j_\ell}\}$, thì cơ sở sau khi hợp nhất có thể viết là $\alpha\cup\beta^+$. Hơn nữa, mỗi vector $c$ trong không gian tổng đều có thể biểu diễn duy nhất dưới dạng
    
    $$
    c = a\oplus b
    $$
    
    trong đó $a\in\operatorname{span}\alpha$ và $b\in\operatorname{span}\beta^+$. Thành phần $b$ trong phép phân tích này chính là thứ mà thuật toán trên **cố gắng** ghi lại như "đóng góp của các phần tử trong cơ sở tuyến tính $\beta$". Nói chặt chẽ hơn, đó chỉ là đóng góp của những vector trong $\beta$ cuối cùng đã chèn thành công.
    
    Đối với các lần chèn thành công, $b$ ghi nhận được sau cùng chính là hạng tử $b$ trong phép phân tích đó. Giả sử $\beta_j\in\beta^+$. Ban đầu, $\beta_j=0\oplus\beta_j$ đã là phép phân tích đúng của $\beta_j$ trên cơ sở $\alpha\cup\beta^+$. Khi cập nhật $\beta'_j=a\oplus b$ thành $\beta'_j\oplus c_x$, vì $\beta_j'\oplus c_x=(a\oplus a_x)\oplus(b\oplus b_x)$, nên chỉ cần cập nhật $b$ thành $b\oplus b_x$ là có thể đảm bảo phép phân tích vẫn đúng. Do đó, theo quy nạp, khi chèn $\beta'_j$ vào cơ sở tuyến tính hợp nhất sau cùng, đóng góp $b$ được ghi lại chính là hạng tử $b$ trong phép phân tích trên.
    
    Đối với các lần chèn không thành công, biến cần chèn cuối cùng chắc chắn sẽ trở thành $0$, và lúc này đóng góp $b$ được chèn vào $\gamma$. Lúc này, nếu lặp lại lập luận trên, ta thấy vẫn luôn đảm bảo được trong quá trình chèn luôn có $\beta_j'=a\oplus b$ với $a\in\operatorname{span}\alpha$, chỉ là $b$ không còn thuộc $\operatorname{span}\beta^+$ nữa. Đó là vì ban đầu trong $\beta_j=0\oplus\beta_j$ thì $\beta_j\notin\beta^+$. Ngoài ra, các hạng tử được XOR vào khi cập nhật đóng góp đều thuộc $\operatorname{span}\beta^+$. Vì vậy, thực tế ta có $b\oplus\beta_j\in\operatorname{span}\beta^+$.
    
    Vậy tại sao khi chèn tất cả các $b$ của những lần chèn không thành công này vào $\gamma$, ta lại thu được cơ sở tuyến tính của không gian giao? Trước hết, khi chèn $\beta_j$ không thành công, cuối cùng chắc chắn thu được $0=a\oplus b$, trong đó $a\in\operatorname{span}\alpha$ và $b\in\operatorname{span}(\beta^+\cup\{\beta_j\})\subseteq\operatorname{span}\beta$. Do đó, $b=a$ tất yếu nằm trong không gian giao $\operatorname{span}\alpha\cap\operatorname{span}\beta$. Ngược lại, giả sử $c$ là một phần tử bất kỳ trong không gian giao; vì $c\in\operatorname{span}\beta$, nên $c$ có thể biểu diễn thành tổ hợp tuyến tính (tổng XOR) của các phần tử trong $\beta$:
    
    $$
    c = \bigoplus_{\beta_j\in\beta}\lambda_j\beta_j,
    $$
    
    trong đó $\lambda_j\in\{0,1\}$. Với mỗi $\beta_j\notin\beta^+$, ký hiệu đóng góp tương ứng được chèn vào $\gamma$ là $b_j$, ta có
    
    $$
    c\oplus\bigoplus_{\beta_j\notin\beta^+}\lambda_jb_j = \bigoplus_{\beta_j\in\beta^+}\lambda_j\beta_j+\bigoplus_{\beta_j\notin\beta^+}\lambda_j(\beta_j\oplus b_j),
    $$
    
    Nhận thấy $b_j$ và $c$ đều nằm trong không gian giao, nên vế trái tất yếu cũng nằm trong không gian giao, suy ra vế trái có thể viết thành tổ hợp tuyến tính của các phần tử trong $\alpha$; đồng thời, mọi hạng tử ở vế phải hoặc là $\beta_j\in\beta^+$, hoặc là $\beta_j\notin\beta^+$ và $\beta_j\oplus b_j\in\beta^+$, nên vế phải thực chất là tổ hợp tuyến tính của các phần tử trong $\beta^+$. Nhưng $\alpha\cup\beta^+$ độc lập tuyến tính, suy ra mọi hệ số đều bằng $0$, tức là $c=\bigoplus_{\beta_j\notin\beta^+}\lambda_jb_j\in\operatorname{span}\{b_1,\cdots,b_j\}$. Điều này chứng tỏ đóng góp $b$ của các vector không chèn được này cùng nhau sinh ra không gian giao.
    
    Theo cách giải thích này, mục đích của việc duy trì đóng góp $b$ trong quá trình thực hiện thực chất là để duy trì phép phân tích $a\oplus b$; hơn nữa, khi chèn đóng góp vào $\gamma$ sau cùng cũng luôn có $a=b$. Do đó, dù duy trì đóng góp của các phần tử trong $\alpha$ hay $\beta$ (tức dù duy trì $a$ hay $b$), kết quả thu được đều đúng. Nếu muốn duy trì đóng góp của các phần tử trong cơ sở tuyến tính $\alpha$, chỉ cần sửa giá trị khởi tạo đóng góp tương ứng: mỗi vector $\alpha_i$ trong $\alpha$ ban đầu có đóng góp $\alpha_i$, còn $\beta_j$ được chèn vào có đóng góp ban đầu là $0$.

Mã nguồn bài mẫu như sau:

??? example "Mã nguồn (Library Checker [Intersection of $\mathbf F_2$ vector spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces))"
    ```cpp
    --8<-- "docs/math/code/basis/basis_intersect_1.cpp"
    ```

#### Thuật toán Zassenhaus

Một cách làm tương đương khác là thuật toán Zassenhaus, cũng có thể tính đồng thời hợp và giao của hai cơ sở tuyến tính. Độ phức tạp hoàn toàn giống như trên.

Các bước cụ thể như sau:

-   Khởi tạo một cơ sở tuyến tính $\gamma$ rỗng có độ dài vector là $2n$, các vector trong đó được viết dưới dạng $(a,b)$, với $a$ và $b$ đều có độ dài $n$;
-   Chèn các phần tử $\alpha_i$ trong $\alpha$ vào $\gamma$ dưới dạng $(\alpha_i,\alpha_i)$;
-   Chèn các phần tử $\beta_j$ trong $\beta$ vào $\gamma$ dưới dạng $(\beta_j,0)$;
-   Trong tất cả các phần tử khác không $(c_k,d_k)$ của cơ sở tuyến tính $\gamma$ thu được sau cùng, tập các thành phần $c_k$ của những vector có $c_k$ khác không tạo thành cơ sở tuyến tính cho hợp của $\alpha$ và $\beta$, còn tập các thành phần $d_k$ của những vector có $c_k$ bằng không tạo thành cơ sở tuyến tính cho giao của $\alpha$ và $\beta$.

Phương pháp xây dựng cơ sở tuyến tính trong thuật toán có thể là [phương pháp tham lam](#phương-pháp-tham-lam) hoặc [phương pháp khử Gauss](#phương-pháp-khử-gauss), miễn là đảm bảo cơ sở tuyến tính trong $\gamma$ tạo thành ma trận bậc thang theo hàng.

So sánh các bước khử của thuật toán Zassenhaus với thuật toán cơ bản ở trên, không khó nhận ra rằng thuật toán Zassenhaus dựa trên phương pháp tham lam tương đương với thuật toán cơ bản duy trì đóng góp của các phần tử trong $\alpha$. Nếu chuyển sang chèn toàn bộ $(\alpha_i,0)$ trước, rồi mới chèn toàn bộ $(\beta_j,\beta_j)$, thì thuật toán Zassenhaus dựa trên phương pháp tham lam sẽ tương đương với thuật toán cơ bản duy trì đóng góp của các phần tử trong $\beta$. Theo tính tương đương của các bước khử, tính đúng đắn của thuật toán Zassenhaus cũng được đảm bảo.

Ngoài ra, có thể đưa ra một chứng minh đại số độc lập và tổng quát hơn:

??? note "Chứng minh tính đúng đắn"
    Giả sử $V$ là một không gian tuyến tính, với các không gian con $U=\operatorname{span}\alpha$ và $W=\operatorname{span}\beta$. Bản thân thuật toán tương đương với việc đưa về dạng bậc thang theo hàng để tìm một cơ sở $\gamma$ cho không gian con
    
    $$
    H = \operatorname{span}(\{(\alpha_i,\alpha_i):\alpha_i\in\alpha\}\cup\{(\beta_j,0):\beta_j\in\beta\}).
    $$
    
    Ở cuối thuật toán, các phần tử $(c_k,d_k)$ trong $\gamma$ cần được chia thành hai loại tùy theo $c_k\neq 0$ hay không, nên ta xét ánh xạ chiếu $\pi:H\rightarrow V$ với $\pi(a,b)=a$. Khi đó, $\pi(H)=U+W$ và dễ dàng kiểm tra
    
    $$
    \begin{aligned}
    \ker\pi &= H\cap(\{0\}\times V) = \{0\}\times(U\cap W).
    \end{aligned}
    $$
    
    Theo [định lý liên quan đến ánh xạ tuyến tính](./linear-mapping.md#không-gian-hạt-nhân-và-không-gian-ảnh-của-ánh-xạ-tuyến-tính), ta có $\dim H = \dim\pi(H)+\dim\ker\pi = \dim(U+W)+\dim(U\cap W)$.
    
    Các cột đầu của một ma trận bậc thang theo hàng vẫn là một ma trận bậc thang theo hàng, do đó số hàng có $c_k\neq 0$ đúng bằng hạng hàng của $\alpha\cup\beta$, tức là $\dim(U+W)$; hơn nữa, tập các $c_k$ ở những hàng này tạo thành một cơ sở của $U+W$. Các hàng khác không còn lại có đúng $\dim(U\cap W)$ hàng, và đều thỏa mãn $c_k=0$. Đối với $d_k$ ở các hàng này, vì $(0,d_k)\in\ker\pi$ nên $d_k\in U\cap W$; hơn nữa, $(0,d_k)$ là các hàng của ma trận bậc thang theo hàng nên tất yếu độc lập tuyến tính, điều này chứng tỏ các $d_k$ này đều độc lập tuyến tính. Tổng hợp lại, các $d_k$ này là một hệ độc lập tuyến tính có kích thước $\dim(U\cap W)$ trong không gian giao $U\cap W$, nên tất yếu cũng là một cơ sở của không gian đó.

Mã nguồn bài mẫu như sau:

??? example "Mã nguồn (Library Checker [Intersection of $\mathbf F_2$ vector spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces))"
    ```cpp
    --8<-- "docs/math/code/basis/basis_intersect_2.cpp"
    ```

Chú ý rằng khi xuất kết quả chỉ cần xét các vector có $n$ bit đầu tiên đều bằng không.

### Mở rộng: Cơ sở tuyến tính tiền tố

Mục này chỉ thảo luận trường hợp cơ sở tuyến tính XOR, và giả sử một vector đơn lẻ có thể lưu trữ trong không gian $O(1)$, đồng thời độ phức tạp mỗi thao tác luôn là $O(1)$.

Đối với trường hợp cần truy vấn nhiều lần giá trị XOR lớn nhất trên đoạn, một cách làm phổ biến là kết hợp [Cây Mèo (Cat Tree)](../../ds/cat-tree.md) với cơ sở tuyến tính, độ phức tạp thời gian là $O(nm\log m+n^2q)$, trong đó $n$ là độ dài vector, $m$ là độ dài dãy, $q$ là số lần truy vấn. Một cách làm khả thi khác là sử dụng cơ sở tuyến tính tiền tố (hay còn gọi là cơ sở tuyến tính dấu thời gian), có thể giảm độ phức tạp xuống còn $O(n(m+q))$.

Cơ sở tuyến tính tiền tố duy trì cơ sở tuyến tính của mọi hậu tố đối với từng tiền tố của dãy, từ đó hỗ trợ truy vấn cơ sở tuyến tính trên đoạn bất kỳ. Nhận thấy rằng đối với một tiền tố $[1,i]$ nào đó của dãy, cơ sở tuyến tính của tất cả các hậu tố $[j,i]$ bao hàm lẫn nhau, tức là cơ sở tuyến tính của $[j,i]$ luôn bao hàm cơ sở tuyến tính của $[j+1,i]$; vì vậy, trong số các cơ sở tuyến tính hậu tố này, có tối đa $n$ loại khác nhau, hơn nữa luôn có thể thu được toàn bộ các cơ sở tuyến tính hậu tố từ $[i,i]$ đến $[1,i]$ bằng cách thêm dần từng vector mới vào tập rỗng. Do đó, tận dụng tính đơn điệu này, chỉ cần đánh dấu cho mỗi vector $v$ được thêm vào chỉ số lớn nhất $t$ mà nó xuất hiện, ta có thể lưu trữ toàn bộ các cơ sở tuyến tính hậu tố trong không gian $O(n)$. Hơn nữa, khi truy vấn cơ sở tuyến tính ứng với đoạn $[j,i]$, chỉ cần giữ lại các vector có nhãn $t\ge j$ trong cơ sở tuyến tính tiền tố tại vị trí $i$ là được.

Có thể gọi nhãn $t$ của mỗi vector $v$ là dấu thời gian (timestamp) của nó. Vector $v$ trong cơ sở tuyến tính luôn có thể biểu diễn thành tổng XOR của một số phần tử trong dãy ban đầu, chẳng hạn $v_{i_1}\oplus v_{i_2}\oplus\cdots\oplus v_{i_k}$. Và trong tất cả các cách biểu diễn khả dĩ như vậy, giá trị lớn nhất của chỉ số nhỏ nhất chính là $t$, tức là

$$
t(v) = \max\{j:\exists i_1,\cdots,i_k\in[j,i]\text{ s.t. }v=v_{i_1}\oplus v_{i_2}\oplus\cdots\oplus v_{i_k}\}.
$$

Biểu thức này chẳng qua chỉ là viết lại phần diễn giải ở đoạn trên bằng ngôn ngữ hình thức. Điều nó gợi ý cho chúng ta là để duy trì dấu thời gian của mỗi vector $v$ trong cơ sở tuyến tính, chỉ cần tham lam chọn vector mới nhất có thể để thay thế vector cũ.

Dựa trên [phương pháp tham lam](#phương-pháp-tham-lam) đã nêu ở trên để xây dựng cơ sở tuyến tính, cơ sở tuyến tính tiền tố điều chỉnh quá trình xây dựng như sau:

-   Lưu một dấu thời gian $t_x$ cho mỗi vector $a_x$ được giữ lại trong cơ sở tuyến tính, ban đầu đều đặt bằng $0$;
-   Để thêm vector thứ $i$ là $v$ trong dãy, vẫn duyệt từ bit cao xuống bit thấp, nhưng đồng thời cần ghi nhận thời gian hiện tại $i$;
-   Nếu bit thứ $x$ của $v$ bằng $1$, hãy so sánh dấu thời gian $t_x$ của vector $a_x$ đã có trong cơ sở tuyến tính với thời gian hiện tại $i$:
    -   Nếu $i>t_x$, tức vector cần thêm có thời gian muộn hơn, thì đặt $a_x$ bằng $v$, cập nhật dấu thời gian thành $i$, và lấy kết quả của $a_x$ cũ XOR với $v$ là $a_x\oplus v$ để tiếp tục quá trình thêm theo thời gian $t_x$ đã ghi nhận trước đó;
    -   Nếu $i<t_x$, tức vector cần thêm có thời gian sớm hơn, thì không cập nhật $a_x$ và $t_x$, chỉ cần lấy $v$ XOR với $a_x$ rồi tiếp tục thêm.

Nói cách khác, nếu vị trí bit hiện tại có thể biểu diễn bằng vector mới hơn, thì dùng trực tiếp vector mới hơn; ngược lại, giữ nguyên vector cũ. Khi cập nhật vector ở vị trí $x$, không thể lưu kết quả XOR $a_x\oplus v$ vào vị trí $x$, vì dấu thời gian của kết quả XOR $a_x\oplus v$ là $\min\{t(a_x),t(v)\}=t(a_x)$, nhỏ hơn dấu thời gian $t(v)$ của biến $v$ cần thêm. Vì lý do tương tự, quá trình cập nhật ngược lên trên khi xây dựng cơ sở tuyến tính bằng [phương pháp khử Gauss](#phương-pháp-khử-gauss) có thể phá vỡ tính chất của dấu thời gian, nên không còn phù hợp để xây dựng cơ sở tuyến tính tiền tố.

Mã nguồn bài mẫu như sau:

??? example "Mã nguồn (Codeforces [1100F Ivan and Burgers](https://codeforces.com/problemset/problem/1100/F))"
    ```cpp
    --8<-- "docs/math/code/basis/prefix_basis.cpp"
    ```

Nếu cần truy vấn trực tuyến (online), cũng có thể dùng không gian $O(mn)$ để lưu lại cơ sở tuyến tính tiền tố tại mỗi tiền tố rồi mới truy vấn; cách này có thể xem như một dạng cơ sở tuyến tính "persistent" (persistent). Nếu cần dùng đến tính chất của cơ sở tuyến tính thu được từ phương pháp khử Gauss, có thể xử lý riêng khi truy vấn.

### Bài tập luyện tập

-   [Luogu P3812 【Mẫu】Cơ sở tuyến tính](https://www.luogu.com.cn/problem/P3812)
-   [Acwing 3164. Cơ sở tuyến tính](https://www.acwing.com/problem/content/description/3167)
-   [SGU 275 to xor or not xor](https://codeforces.com/problemsets/acmsguru/problem/99999/275)
-   [HDU 3949 XOR](https://acm.hdu.edu.cn/showproblem.php?pid=3949)
-   [HDU 6579 Operation](https://acm.hdu.edu.cn/showproblem.php?pid=6579)
-   [Luogu P4151 \[WC2011\] Đường đi có tổng XOR lớn nhất](https://www.luogu.com.cn/problem/P4151)
-   [Library Checker - Intersection of $\mathbf F_2$ vector spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces)
-   [AtCoder Grand Contest 045 A - Xor Battle](https://atcoder.jp/contests/agc045/tasks/agc045_a)
-   [Codeforces 1100F Ivan and Burgers](https://codeforces.com/problemset/problem/1100/F)
-   [Luogu P3292 \[SCOI2016\] Số may mắn](https://www.luogu.com.cn/problem/P3292)

## Tài liệu tham khảo và chú thích

1.  Khâu Duy Thanh (丘维声), 高等代数（下） (Đại số cao cấp - Tập hạ), Nhà xuất bản Đại học Thanh Hoa.
2.  [Basis (linear algebra) - Wikipedia](https://en.wikipedia.org/wiki/Basis_%28linear_algebra%29)
3.  [Vector Basis -- from Wolfram MathWorld](https://mathworld.wolfram.com/VectorBasis.html)
4.  [Zassenhaus algorithm - Wikipedia](https://en.wikipedia.org/wiki/Zassenhaus_algorithm)

[^existence_basis]: [Proof that every vector space has a basis](https://en.wikipedia.org/wiki/Basis_%28linear_algebra%29#Proof_that_every_vector_space_has_a_basis)
