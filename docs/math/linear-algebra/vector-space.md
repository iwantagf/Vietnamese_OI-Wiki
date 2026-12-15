author: codewasp942, Tiphereth-A

Không gian tuyến tính là sự mở rộng của không gian Euclid $d$ chiều ($0\leq d\leq 3$), v.v.; mối liên hệ giữa các khái niệm liên quan có thể tham khảo tại [Mối quan hệ giữa không gian Euclid và không gian tuyến tính](#mối-quan-hệ-giữa-không-gian-euclid-và-không-gian-tuyến-tính).

Kiến thức tiên quyết: Nhóm Abel, Trường.

Nói một cách nôm na, một tập hợp đóng đối với một phép toán, thỏa mãn tính kết hợp, có phần tử đơn vị và phần tử nghịch đảo thì tạo thành một nhóm. Nếu thỏa mãn thêm tính giao hoán, nó tạo thành một nhóm Abel.

Nếu một tập hợp đóng đối với bốn phép toán số học cơ bản, nó tạo thành một trường. Định nghĩa chi tiết xem tại [Các khái niệm cơ bản của đại số trừu tượng](../algebra/basic.md#trường).

## Định nghĩa

Không gian tuyến tính (hay không gian vectơ) là khái niệm cơ bản và đối tượng nghiên cứu quan trọng của đại số tuyến tính. Không gian tuyến tính là một cấu trúc đại số dạng mô-đun gồm tập hợp các vectơ $V$, trường $\Bbb{P}$, phép cộng $+$ và phép nhân vô hướng.

Cụ thể, giả sử $(V,+)$ là một nhóm Abel và $\Bbb{P}$ là một trường.

Định nghĩa một phép toán đại số giữa các số trong $\Bbb{P}$ và các phần tử trong $V$, gọi là **phép nhân vô hướng**: $\cdot:\Bbb{P}\times V\mapsto V$, ký hiệu là $p\cdot v$ hoặc $pv$, trong đó $p$ thuộc trường $\Bbb{P}$ và $v$ thuộc nhóm Abel $V$. Yêu cầu phép nhân vô hướng này phải đóng, kết quả phép toán luôn có nghĩa và cũng nằm trong nhóm $V$.

Đồng thời thỏa mãn các điều kiện sau:

1.  **Tính phân phối của phép nhân vô hướng đối với phép cộng vectơ**: Với mọi $\mathbf u,\mathbf v\in V,a\in \Bbb{P}$, $a(\mathbf u+\mathbf v)=a\mathbf u+a\mathbf v$
2.  **Tính phân phối của phép nhân vô hướng đối với phép cộng vô hướng**: Với mọi $a,b\in \Bbb{P},\mathbf u\in V$, $(a+b)\mathbf u=a\mathbf u+b\mathbf u$
3.  **Tính kết hợp của phép nhân vô hướng (nhất quán với phép nhân trên trường)**: Với mọi $a,b\in \Bbb{P},\mathbf u\in V$, $a(b\mathbf u)=(ab)\mathbf u$
4.  **Phần tử đơn vị của phép nhân vô hướng**: Gọi $1\in \Bbb{P}$ là phần tử đơn vị nhân của $\Bbb{P}$, thì với mọi $u\in V$, $1\mathbf u=\mathbf u$

Khi đó hệ đại số $(V,+,\cdot,\mathbb{P})$ được gọi là một **không gian tuyến tính** trên $\Bbb{P}$ của $V$ đối với $+,\cdot$; $\Bbb{P}$ là **trường cơ sở** của không gian tuyến tính, phần tử trong $V$ gọi là **vectơ**, phần tử trong $\Bbb{P}$ gọi là **vô hướng**. Khi trường $\Bbb{P}$ là trường số thực, ta gọi là không gian tuyến tính thực. Khi trường $\Bbb{P}$ là trường số phức, ta gọi là không gian tuyến tính phức.

Bất kể là một dãy số, một mũi tên, hay bất cứ thứ gì khác, chỉ cần thỏa mãn các tiên đề trên thì đều có thể coi là vectơ, và đều có thể sử dụng lý thuyết đại số tuyến tính để nghiên cứu.

Phần tử không trong nhóm cộng được gọi là vectơ không, ký hiệu là $\mathbf 0$ hoặc $\mathbf\theta$.

Phép cộng trừ vectơ trong nhóm Abel ban đầu và phép nhân vô hướng mới định nghĩa trong không gian tuyến tính được gọi chung là **các phép toán tuyến tính**.

???+ note "Lưu ý"
    Để thuận tiện trình bày, trong phần sau:
    
    1.  Các phần tử trong $V$ sẽ không được in đậm.
    2.  Hệ đại số $(V,+,\cdot,\mathbb{P})$ thỏa mãn định nghĩa không gian tuyến tính cũng được gọi là không gian tuyến tính.
    
    Xin lưu ý phân biệt.

### Cách hiểu trực quan

Nói một cách không quá chặt chẽ, phép nhân vô hướng tương ứng với một sự "**co giãn**", các phần tử trong trường cơ sở $\Bbb{P}$ đại diện cho "**tỉ lệ**" co giãn, còn phép cộng vectơ tương ứng với sự "**chồng chất**". Đồng thời, các phần tử trong $\Bbb{P}$ cũng đại diện cho phạm vi giá trị "**tọa độ**" của vectơ.

Các điều kiện 1–4 mô tả mối liên hệ giữa "co giãn" và "chồng chất". Có thể liên hệ với các mũi tên trên mặt phẳng hai chiều để dễ hình dung.

### Các tính chất đơn giản

???+ note "Lưu ý"
    Các tính chất dưới đây có thể tìm thấy trong lý thuyết nhóm, v.v.

Đối với không gian tuyến tính $(V,+,\cdot,\Bbb{P})$,

1.  $\theta$ là duy nhất
2.  $\forall\alpha\in V$, $-\alpha$ là duy nhất
3.  $\exists 0\in\mathbb{P}$, $\forall\alpha\in V$, có $0\alpha=\theta$
4.  $\forall k\in\mathbb{P}$, có $k\theta=\theta$
5.  $(-1)\alpha=-\alpha,~\forall\alpha\in V$
6.  Không có ước của không: $\forall\alpha\in V,k\in\mathbb{P}$, có $k\alpha=\theta\implies k=0\lor\alpha=\theta$
7.  Luật giản ước của phép cộng: $\forall\alpha,\beta,\gamma\in V$, có $\alpha+\beta=\alpha+\gamma\implies\beta=\gamma$

    > Thực chất, luật giản ước của phép cộng là tính chất của nhóm Abel.

### Ví dụ

1.  $\Bbb{P}^n$ đối với phép cộng và phép nhân trên trường số $\Bbb{P}$ tạo thành một không gian tuyến tính trên $\Bbb{P}$. Ví dụ $\Bbb{P}$ có thể là $\Bbb{R}$, $\Bbb{C}$, $\Bbb{Z}_p$ ($p$ là số nguyên tố), v.v.
2.  Tập các ma trận cỡ $n\times m$ trên trường số $\Bbb{P}$, ký hiệu $\Bbb{P}^{n\times m}$, đối với phép cộng ma trận và phép nhân vô hướng tạo thành một không gian tuyến tính trên $\Bbb{P}$.
3.  Vành đa thức một biến trên trường số $\Bbb{P}$, ký hiệu $\Bbb{P}[x]$, đối với phép cộng đa thức và phép nhân vô hướng tạo thành một không gian tuyến tính trên $\Bbb{P}$.
4.  Tập hợp tất cả các hàm số liên tục trên đoạn $[a,b]$ (ký hiệu là $C[a,b]$) đối với "phép cộng hàm số" và "phép nhân vô hướng giữa giá trị và hàm liên tục" tạo thành một không gian tuyến tính trên trường giá trị.

## Các khái niệm liên quan

### Phụ thuộc tuyến tính, độc lập tuyến tính

Đối với không gian tuyến tính $(V,+,\cdot,\Bbb{P})$:

1.  Gọi $a_1,a_2,\dots,a_n\in V$ là một **hệ vectơ** của $V$.
2.  Với $k_1,k_2,\dots,k_n\in\Bbb{P}$, gọi $\sum_{i=1}^nk_ia_i$ là một **tổ hợp tuyến tính** của hệ vectơ $a_1,a_2,\dots,a_n$.
3.  Nếu vectơ $\beta\in V$ có thể biểu diễn dưới dạng một tổ hợp tuyến tính của hệ vectơ $a_1,a_2,\dots,a_n$, thì ta nói $\beta$ có thể **biểu thị tuyến tính** qua hệ vectơ $a_1,a_2,\dots,a_n$.
4.  Với $k_1,k_2,\dots,k_n\in\Bbb{P}$, nếu hệ vectơ $a_1,a_2,\dots,a_n$ thỏa mãn $\sum_{i=1}^nk_ia_i=\theta\iff k_i=0, i=1,2,\dots,n$, thì hệ vectơ $a_1,a_2,\dots,a_n$ được gọi là **độc lập tuyến tính**, ngược lại gọi là **phụ thuộc tuyến tính**.

Quy ước vectơ không phụ thuộc tuyến tính với mọi vectơ.

Biểu thức biểu thị tuyến tính hoặc phụ thuộc tuyến tính có thể viết dưới dạng phép nhân ma trận:

$$
\beta=k_1a_1+k_2a_2+\cdots+k_ra_r=(a_1,a_2,\cdots,a_r)\begin{pmatrix} k_1 \\ k_2 \\ \vdots \\ k_r \end{pmatrix}
$$

Theo thói quen, ta viết các vectơ $a$ xếp hàng ngang theo thứ tự ở bên trái; viết các vô hướng $k$ xếp dọc theo thứ tự ở bên phải, tạo thành một "vectơ cột".

Lưu ý: "Vectơ cột" tạo bởi các vô hướng ở đây chỉ là ký hiệu hình thức cho tiện, không nằm trong không gian $V$, và khác biệt về bản chất so với các vectơ bên trái. Nếu các vectơ bên trái tình cờ cũng là vectơ cột, thì khi ghép ngang lại có thể tạo thành một "ma trận" về mặt hình thức, và tích trên chính là dạng "ma trận nhân với vectơ cột ở bên phải" thường thấy.

Phần dưới sẽ chỉ ra rằng biểu thị tuyến tính ở đây cũng tương đương với việc vectơ $\beta$ nằm trong không gian ảnh của ma trận $(a_1,a_2\cdots,a_r)$.

Theo định nghĩa ở phần dưới, vectơ không chắc chắn nằm trong không gian ảnh. Nếu nhìn theo quan điểm biến đổi tuyến tính, phụ thuộc tuyến tính tương đương với việc sau phép biến đổi có nhiều vectơ bị biến thành vectơ không, còn độc lập tuyến tính tương đương với việc chỉ có chính vectơ không bị biến thành vectơ không.

#### Tính chất

Đối với không gian tuyến tính $(V,+,\cdot,\Bbb{P})$,

1.  Nếu một phần của hệ vectơ phụ thuộc tuyến tính, thì cả hệ vectơ đó phụ thuộc tuyến tính. Nếu một hệ vectơ độc lập tuyến tính, thì mọi phần khác rỗng của nó đều độc lập tuyến tính. Ghi nhớ ngắn gọn là: **"Hệ lớn độc lập thì hệ nhỏ độc lập"; "Hệ nhỏ phụ thuộc thì hệ lớn phụ thuộc"**.
2.  Hệ vectơ có chứa $\theta$ thì phụ thuộc tuyến tính.
3.  Hệ vectơ phụ thuộc tuyến tính khi và chỉ khi có ít nhất một vectơ trong hệ biểu thị tuyến tính được qua các vectơ còn lại.
4.  Nếu vectơ $\beta$ biểu thị tuyến tính được qua hệ vectơ $a_1,a_2,\dots,a_n$, thì cách biểu thị đó là duy nhất khi và chỉ khi hệ vectơ $a_1,a_2,\dots,a_n$ độc lập tuyến tính.
5.  Nếu hệ vectơ $a_1,a_2,\dots,a_n$ độc lập tuyến tính, thì vectơ $\beta$ biểu thị tuyến tính được qua hệ vectơ $a_1,a_2,\dots,a_n$ khi và chỉ khi hệ vectơ $a_1,a_2,\dots,a_n,\beta$ phụ thuộc tuyến tính.

### Hệ độc lập tuyến tính cực đại, Hạng

Phụ thuộc tuyến tính có thể hiểu là "dư thừa", nghĩa là trong nội bộ hệ vectơ có những vectơ có thể biểu thị qua các vectơ khác và có thể xóa đi. Sau khi xóa hết các vectơ dư thừa, phần còn lại chính là hệ độc lập tuyến tính cực đại.

Đối với không gian tuyến tính $(V,+,\cdot,\Bbb{P})$:

1.  Với hệ vectơ $b_1,b_2,\dots,b_m$, đặt $\{a_1,a_2,\dots,a_n\}\subseteq\{b_1,b_2,\dots,b_m\}$, nếu có:

    -   Hệ vectơ $a_1,a_2,\dots,a_n$ độc lập tuyến tính.
    -   $\forall\beta\in\{b_1,b_2,\dots,b_m\}\setminus\{a_1,a_2,\dots,a_n\}$, hệ vectơ $a_1,a_2,\dots,a_n,\beta$ phụ thuộc tuyến tính.

    Thì hệ vectơ $a_1,a_2,\dots,a_n$ được gọi là một **hệ độc lập tuyến tính cực đại** trong hệ vectơ $b_1,b_2,\dots,b_m$. Tương tự, có thể định nghĩa hệ độc lập tuyến tính cực đại của không gian tuyến tính $V$.

    Quy ước hệ độc lập tuyến tính cực đại của hệ vectơ $\theta,\theta,\dots,\theta$ là tập rỗng, do đó hệ độc lập tuyến tính cực đại của hệ vectơ tương ứng với ma trận toàn $0$ là tập rỗng.

    Cách xóa vectơ khỏi hệ vectơ không duy nhất, do đó hệ độc lập tuyến tính cực đại cũng không duy nhất. Thông thường ta xóa theo thứ tự từ trái sang phải.

    Rất khéo léo là, nếu xóa theo thứ tự, các vectơ giữ lại chính xác là các cột chứa phần tử $1$ trong ma trận bậc thang rút gọn theo hàng còn lại sau phép khử Gauss (theo góc nhìn "nhìn theo hàng").

    Số lượng phần tử của hệ độc lập tuyến tính cực đại của hệ vectơ $b_1,b_2,\dots,b_m$ được gọi là **hạng** của hệ vectơ, ký hiệu là $\operatorname{rank}\{b_1,b_2,\dots,b_m\}$, quy ước $\operatorname{rank}\{\theta,\theta,\dots,\theta\}=0$.

    Như vậy, định nghĩa hạng của hệ vectơ hoàn toàn nhất quán với định nghĩa hạng của ma trận.

2.  Nếu hệ vectơ $a_1,a_2,\dots,a_n$ có thể biểu thị tuyến tính tất cả các vectơ trong hệ vectơ $b_1,b_2,\dots,b_m$, ta nói hệ vectơ $b_1,b_2,\dots,b_m$ có thể **biểu thị tuyến tính** qua hệ vectơ $a_1,a_2,\dots,a_n$.

3.  Nếu hệ vectơ $a_1,a_2,\dots,a_n$ biểu thị tuyến tính được qua hệ vectơ $b_1,b_2,\dots,b_m$, và hệ vectơ $b_1,b_2,\dots,b_m$ cũng biểu thị tuyến tính được qua hệ vectơ $a_1,a_2,\dots,a_n$, thì ta nói hai hệ vectơ **tương đương**, ký hiệu là $\{a_1,a_2,\dots,a_n\}\cong\{b_1,b_2,\dots,b_m\}$.

    Sự **tương đương** của hai hệ vectơ chính là không gian sinh bởi hai hệ vectơ đó giống nhau. Hai hệ vectơ có không gian sinh giống nhau thì tương đương nhau, có không gian sinh khác nhau thì không tương đương.

    Tương đương hệ vectơ là điều kiện mạnh hơn tương đương ma trận: không chỉ yêu cầu hạng bằng nhau, mà còn yêu cầu không gian hoàn toàn giống nhau. Do đó, khi ghép hai ma trận lại **theo chiều ngang**, hạng không được thay đổi.

    Tương đương ma trận chỉ yêu cầu hạng bằng nhau, do đó tương đương ma trận biểu thị rằng ma trận hoặc không gian trước có thể đi đến ma trận hoặc không gian sau thông qua các phép biến đổi khả nghịch.

#### Tính chất

Đối với không gian tuyến tính $(V,+,\cdot,\Bbb{P})$,

1.  Giả sử hệ vectơ $a_1,a_2,\dots,a_n$ biểu thị tuyến tính được qua hệ vectơ $b_1,b_2,\dots,b_m$.
    -   Nếu $n>m$, thì hệ vectơ $a_1,a_2,\dots,a_n$ phụ thuộc tuyến tính.
    -   Nếu hệ vectơ $a_1,a_2,\dots,a_n$ độc lập tuyến tính, thì $n\leq m$.

2.  Các hệ vectơ độc lập tuyến tính tương đương nhau thì có kích thước bằng nhau.

    Mọi hệ độc lập tuyến tính cực đại của một hệ vectơ đều có kích thước bằng nhau.

3.  Hệ vectơ độc lập tuyến tính khi và chỉ khi hạng của nó bằng kích thước của nó.

4.  Nếu hệ vectơ $a_1,a_2,\dots,a_n$ biểu thị tuyến tính được qua hệ vectơ $b_1,b_2,\dots,b_m$, thì $\operatorname{rank}\{a_1,a_2,\dots,a_n\}\leq\operatorname{rank}\{b_1,b_2,\dots,b_m\}$.

5.  Các hệ vectơ tương đương nhau thì có hạng bằng nhau.

### Bao tuyến tính

Đối với hệ vectơ $a_1,a_2,\dots,a_n$ trong không gian tuyến tính $(V,+,\cdot,\Bbb{P})$, tập hợp $\left\{v=\sum_{i=1}^nk_ia_i:k_i\in\Bbb{P},i=1,2,\dots,n\right\}$ cũng tạo thành một không gian tuyến tính, gọi là không gian tuyến tính **sinh bởi** hệ vectơ $a_1,a_2,\dots,a_n$ (hay **bao tuyến tính**), ký hiệu là $\operatorname{span}\{a_1,a_2,\dots,a_n\}$.

$n$ vectơ $a$ ở đây không nhất thiết phải độc lập tuyến tính.

### Không gian con tuyến tính

Đối với không gian tuyến tính $(V,+,\cdot,\Bbb{P})$, nếu hệ đại số $(V_1,+,\cdot,\Bbb{P})$ thỏa mãn:

1.  $\varnothing\ne V_1$
2.  $V_1\subseteq V$
3.  $V_1$ tạo thành một không gian tuyến tính trên $\mathbb{P}$ đối với $+,\cdot$

Thì $V_1$ được gọi là một không gian con tuyến tính của $V$, gọi tắt là không gian con, ký hiệu là $V_1\leq V$.

Mọi không gian $V$ đều có hai **không gian con tầm thường**: chính bản thân $V$ và không gian con không. Không gian con không chỉ chứa vectơ không và không chứa vectơ độc lập tuyến tính nào.

Nếu thay $\subseteq$ ở điều kiện 2 bằng $\subset$, thì $V_1$ được gọi là không gian con tuyến tính thực sự của $V$, ký hiệu là $V_1<V$.

Không khó để chứng minh: tập con khác rỗng $V_1$ của không gian tuyến tính $V$ là không gian con tuyến tính của nó khi và chỉ khi các phép toán tuyến tính đóng trên $V_1$, tức là:

1.  $\forall u,v\in V_1$, $u+v\in V_1$
2.  $\forall v\in V_1$, $\forall k\in \Bbb{P}$, $kv\in V_1$

### Giao, tổng, tổng trực tiếp và tích trực tiếp

Đối với hai không gian tuyến tính $(V_1,+,\cdot,\Bbb{P})$ và $(V_2,+,\cdot,\Bbb{P})$:

1.  Không khó để kiểm chứng: phép cộng và phép nhân vô hướng đóng trên $V_1\cap V_2$, do đó có thể gọi $V_1\cap V_2$ là **giao** của hai không gian tuyến tính $V_1$ và $V_2$.

    Tương tự, có thể định nghĩa giao của nhiều không gian tuyến tính $\bigcap_{i=1}^m V_i$.

2.  Nếu không gian tuyến tính $V$ thỏa mãn $V=\{u+v|u\in V_1,v\in V_2\}$, thì $V$ được gọi là **tổng** của hai không gian tuyến tính $V_1$ và $V_2$, ký hiệu là $V=V_1+V_2$.

    Có thể kiểm chứng: $V_1+V_2$ là không gian con nhỏ nhất chứa $V_1\cup V_2$.

    Tương tự, có thể định nghĩa tổng của nhiều không gian tuyến tính $\sum_{i=1}^m V_i$.

3.  Giả sử $V=V_1+V_2$, nếu với mọi phần tử $v$ trong không gian tuyến tính $V$, chỉ có thể tìm được duy nhất một cặp vectơ $v_1,v_2$ thỏa mãn $v=v_1+v_2$, thì $V$ được gọi là **tổng trực tiếp** (direct sum) của hai không gian tuyến tính $V_1$ và $V_2$, ký hiệu là $V_1\oplus V_2$.

    Tương tự, có thể định nghĩa tổng trực tiếp của nhiều không gian tuyến tính $\bigoplus_{i=1}^m V_i$.

4.  **Tích trực tiếp** $V_1\times V_2$ của $V_1$ và $V_2$ được định nghĩa là tích Descartes của hai tập hợp tạo thành một không gian tuyến tính trên $\Bbb{P}$ đối với phép cộng và phép nhân vô hướng sau:

    1.  $+:(V_1\times V_2)\times(V_1\times V_2)\mapsto V_1\times V_2; ((u_1,v_1),(u_2,v_2))\to (u_1+u_2,v_1+v_2)$
    2.  $\cdot:\Bbb{P}\times(V_1\times V_2)\mapsto V_1\times V_2; (k,(u,v))\to (ku,kv)$

    Tương tự, có thể định nghĩa tích trực tiếp của nhiều không gian tuyến tính $\prod_{i=1}^m V_i$.

#### Ví dụ

Đối với không gian tuyến tính $V=\Bbb{R}^3$, đặt các không gian tuyến tính:

-   $V_1:=\{(x,0,0)|x\in\Bbb{R}\}$
-   $V_2:=\{(x,y,0)|x,y\in\Bbb{R}\}$
-   $V_3:=\{(0,y,z)|y,z\in\Bbb{R}\}$
-   $V_4:=\{(x,0,z)|x,z\in\Bbb{R}\}$

Khi đó

1.  $V_1<V_2<V$, $V_3<V$
2.  $V_2=V_1+V_2$
3.  $V=V_1\oplus V_3=V_2+V_3$
4.  $V_2+V_3\leq V$

#### Tính chất

1.  Gọi $V_1,V_2,V_3$ là các không gian tuyến tính trên $\Bbb{P}$. Giống như giao của các tập hợp, giao của các không gian tuyến tính tuân theo các quy tắc sau:
    1.  Tính giao hoán: $V_1\cap V_2=V_2\cap V_1$
    2.  Tính kết hợp: $V_1\cap(V_2\cap V_3)=(V_1\cap V_2)\cap V_3$
2.  Gọi $V_1,V_2,V_3$ là các không gian tuyến tính trên $\Bbb{P}$. Tương tự hợp của các tập hợp, tổng của các không gian tuyến tính tuân theo các quy tắc sau:
    1.  Tính giao hoán: $V_1+V_2=V_2+V_1$
    2.  Tính kết hợp: $V_1+(V_2+V_3)=(V_1+V_2)+V_3$
3.  Gọi $V_1,V_2,V_3$ là các không gian tuyến tính trên $\Bbb{P}$. Giao và tổng của các không gian tuyến tính có mối quan hệ sau:
    1.  $V_1\cap (V_2+V_3)\supseteq (V_1\cap V_2)+(V_1\cap V_3)$
    2.  $V_1+(V_2\cap V_3)\subseteq (V_1+V_2)\cap (V_1+V_3)$
4.  $\operatorname{span}\{a_1,a_2,\dots,a_n\}+\operatorname{span}\{b_1,b_2,\dots,b_m\}=\operatorname{span}\{a_1,a_2,\dots,a_n,b_1,b_2,\dots,b_m\}$
5.  Gọi $V_1,V_2$ là các không gian tuyến tính trên $\Bbb{P}$, khi đó các mệnh đề sau tương đương:

    1.  $V_1+V_2=V_1\oplus V_2$

    2.  $\exists \beta\in V_1+V_2$, sao cho cách phân tích thành tổng hai vectơ trong $V_1$ và $V_2$ là duy nhất (với mọi $\to$ tồn tại)

    3.  Cách phân tích $\theta$ thành tổng các vectơ trong $V_1$ và $V_2$ là duy nhất

    4.  $V_1\cap V_2=\{\theta\}$

    ???+ note "Chứng minh"
        $1\implies 2$: Suy trực tiếp từ định nghĩa.
        
        $2 \implies 3$:
        
        Đặt $\beta=\beta_1+\beta_2$, với $\beta_1\in V_1, \beta_2\in V_2$. Nếu $\theta=\alpha_1+\alpha_2$, $\theta\ne\alpha_1\in V_1,\alpha_2\in V_2$, thì $\beta=\beta+\theta=(\beta_1+\alpha_1)+(\beta_2+\alpha_2)$.
        
        Mà $\beta_1\ne\beta_1+\alpha_1$, mâu thuẫn với giả thiết.
        
        $3 \implies 4$:
        
        Nếu trong $V_1$ và $V_2$ lấy một vectơ khác không $\alpha$, thì $\theta=\alpha+(-\alpha)=(-\alpha)+\alpha$, điều này mâu thuẫn với giả thiết.
        
        $4 \implies 1$:
        
        Nếu $V_1+V_2$ không phải tổng trực tiếp, thì tồn tại $\beta\in V_1+V_2$ sao cho $\beta=\beta_1+\beta_2=\gamma_1+\gamma_2$, với $\beta_1,\gamma_1\in V_1,\beta_2,\gamma_2\in V_2$ và $\beta_1\ne\gamma_1$.
        
        Suy ra $\theta\ne\beta_1-\gamma_1=\gamma_2-\beta_2\in V_1\cap V_2$, mâu thuẫn với giả thiết.

### Đẳng cấu

Giả sử $V,V'$ đều là các không gian tuyến tính trên trường $\Bbb{P}$. Nếu tồn tại song ánh $\sigma:V\mapsto V'$ bảo toàn phép cộng và phép nhân vô hướng, tức là $\forall u,v\in V$, $\forall k\in\Bbb{P}$ thỏa mãn:

1.  $\sigma(u+v)=\sigma(u)+\sigma(v)$
2.  $\sigma(ku)=k\sigma(u)$

Thì $\sigma$ được gọi là **ánh xạ đẳng cấu** từ $V$ vào $V'$, lúc này ta nói $V$ và $V'$ **đẳng cấu** với nhau, ký hiệu là $V\cong V'$.

???+ note "Lưu ý"
    Nếu $\sigma$ là đơn ánh, có thể định nghĩa **đơn cấu**; nếu $\sigma$ là toàn ánh, có thể định nghĩa **toàn cấu**.

#### Tính chất

1.  Hai không gian tuyến tính trên trường $\Bbb{P}$ đẳng cấu với nhau khi và chỉ khi số chiều của chúng bằng nhau. (Định nghĩa số chiều xem tại [Cơ sở tuyến tính](./basis.md).)
2.  (Hệ quả của 1) Không gian tuyến tính $n$ chiều trên trường $\Bbb{P}$ đẳng cấu với không gian tuyến tính $\Bbb{P}^n$.

    ???+ note "Lưu ý"
        Tính chất này cho thấy về cơ bản chúng ta có thể coi tọa độ và vectơ là như nhau.

## Mối quan hệ giữa không gian Euclid và không gian tuyến tính

Lấy không gian Euclid ba chiều quen thuộc nhất làm ví dụ, sự tương ứng của một số khái niệm liên quan trong không gian tuyến tính được thể hiện trong bảng sau:

| Không gian Euclid ba chiều     | Không gian tuyến tính              |
| ------------------------------ | ---------------------------------- |
| Vectơ                          | Vectơ                              |
| Vuông góc                      | Trực giao (tức tích vô hướng $=0$) |
| Ba vectơ cộng tuyến/đồng phẳng | $k$ vectơ phụ thuộc tuyến tính     |
| Ba vectơ không đồng phẳng      | $k$ vectơ độc lập tuyến tính       |
| Vectơ cơ sở                    | [Cơ sở tuyến tính](./basis.md)     |
| Số chiều của không gian        | Số chiều của không gian            |

## Ứng dụng

Từ mục này trở đi chủ yếu trình bày góc nhìn "nhìn theo cột" đối với hệ phương trình tuyến tính.

Bản thân ma trận $A$ cũng được cấu thành từ các vectơ cột. Coi bản thân $A$ như một hệ vectơ cột, còn $x$ là các hệ số ẩn, ta suy nghĩ xem liệu hệ vectơ cột trong $A$ có thể kết hợp với các ẩn số để ghép ra vectơ cột $b$ hay không. Lúc này vectơ cột $x$ hoàn toàn chưa biết.

Phương trình $Ax=b$ đang xét lúc này được viết lại thành:

$$
\alpha_1 x_1 +\alpha_2 x_2 +\cdots+\alpha_n x_n=b 
$$

Khi đó, trong phép nhân ma trận, ma trận $A$ nằm bên trái có thể coi là một hệ vectơ, tức một tập các vectơ cột. Hệ vectơ cột này đóng vai trò như một hệ sinh, sinh ra một không gian, và ta khảo sát xem vectơ cột $b$ có nằm trong không gian này hay không.

### Nhìn nghiệm của hệ phương trình tuyến tính theo cột

Hạng là số lượng vectơ trong hệ độc lập tuyến tính cực đại, đại diện cho "ràng buộc". Vậy các vectơ còn lại sẽ mang lại bậc tự do cho nghiệm, tức là cho phép gán các vectơ dư thừa theo các hướng khác.

Nếu ký hiệu $n$ là số cột của ma trận $A$, tức số lượng vectơ cột chứa trong nó, ký hiệu $r(A)$ là hạng của ma trận $A$, thì ta có bậc tự do $S$:

$$
S=n-r(A)
$$

Tập tất cả các nghiệm của hệ phương trình cũng tạo thành một hệ vectơ, bậc tự do $S$ chính là hạng của hệ vectơ nghiệm của $Ax=0$, tức số chiều của không gian hạch được đề cập bên dưới.

### Hệ phương trình tương đương

Nghiệm chung của hai hệ phương trình được định nghĩa là giao của hai tập nghiệm.

Hai hệ phương trình **tương đương** (đồng nghiệm) nghĩa là tập nghiệm của hai hệ phương trình bằng nhau. Các hệ phương trình có tập nghiệm bằng nhau thì tương đương, có tập nghiệm không bằng nhau thì không tương đương.

Điều kiện để hai hệ phương trình tương đương cũng mạnh hơn điều kiện tương đương ma trận: không chỉ yêu cầu hạng bằng nhau, mà còn yêu cầu sau khi ghép hai ma trận lại **theo chiều dọc**, hạng vẫn không thay đổi.

Đối chiếu với tương đương hệ vectơ ở đây: tương đương hệ vectơ yêu cầu ghép ma trận theo chiều ngang mà hạng không đổi. Do đó, có mối quan hệ sau:

Hai ma trận tương đương thì chưa chắc các hệ vectơ tương ứng đã tương đương hoặc các hệ phương trình tương ứng đã tương đương, nhưng nếu có tương đương hệ vectơ hoặc tương đương hệ phương trình thì chắc chắn các ma trận tương ứng phải tương đương (hạng bằng nhau).

Nếu các hệ vectơ tương ứng của hai ma trận tương đương nhau, thì sau khi chuyển vị ma trận, các hệ phương trình tương ứng sẽ tương đương nhau, và ngược lại.

### Không gian hạch và không gian ảnh của ma trận

Không gian hạch và không gian ảnh trong phần này được trình bày dưới góc độ không gian tuyến tính.

Đối với ma trận $A$, gọi $W$ là tập hợp tất cả các nghiệm $x$ của phương trình $Ax=0$, thì $W$ là một không gian tuyến tính, với trường vô hướng của $W$ trùng với trường chứa các phần tử của $A$.

Lúc này $W$ được gọi là **không gian hạch** (hạt nhân) của ma trận $A$, ký hiệu là $N(A)$.

Không gian hạch $N(A)$ của ma trận $A$ chính là **không gian nghiệm** của phương trình $Ax=0$. Theo định nghĩa cơ sở ở phần sau, **hệ nghiệm cơ bản** của phương trình này chính là cơ sở của không gian hạch.

Nếu ma trận $A$ là ma trận khả nghịch, thì không gian hạch $N(A)$ của $A$ chỉ chứa vectơ không.

Đối với ma trận $A$, $n$ cột của nó là các vectơ $\alpha$; không gian sinh bởi $n$ vectơ cột $\alpha$ được gọi là **không gian ảnh** của $A$, hoặc gọi là **không gian cột**, ký hiệu là:

$$
R(A)=\operatorname{span}\{\alpha_1,\alpha_2,\cdots,\alpha_n\}
$$

Theo định nghĩa số chiều ở phần sau, số chiều của không gian ảnh bằng hạng của ma trận $A$.

Từ định nghĩa, với mỗi phần tử $y$ trong không gian ảnh $R(A)$, đều có biểu diễn tương ứng:

$$
y=k_1\alpha_1+k_2\alpha_2+\cdots+k_n\alpha_n=(\alpha_1,\alpha_2,\cdots,\alpha_n)\begin{pmatrix}k_1\\k_2\\\vdots\\k_n\end{pmatrix}=A\begin{pmatrix}k_1\\k_2\\\vdots\\k_n\end{pmatrix}
$$

Do đó không gian ảnh $R(A)$ chính là **miền giá trị** của $Ax$ với mọi vectơ $x$.

Tương tự có thể định nghĩa **không gian hàng** của $A$, tức miền giá trị của chuyển vị của $A$, ký hiệu $R(A^T)$.

Do hạng hàng của ma trận bằng hạng cột, số chiều của không gian hàng cũng bằng hạng của ma trận, do đó phép chuyển vị làm thay đổi không gian ảnh, nhưng không làm thay đổi số chiều của không gian ảnh.

Tại đây ta có thể thiết lập mối tương ứng với phần trước:

Hai hệ vectơ tương đương nhau tương đương với việc không gian ảnh $R(A)$ của các ma trận tương ứng giống nhau.

Hai hệ phương trình tương đương nhau tương đương với việc không gian hàng $R(A^T)$ của các ma trận tương ứng giống nhau.

## Tài liệu tham khảo và chú thích

1.  Khâu Duy Thanh (丘维声), *Đại số cao cấp (Quyển hạ)* (高等代数（下）). Nhà xuất bản Đại học Thanh Hoa.
2.  [Vector space](https://en.wikipedia.org/w/index.php?title=Vector_space&oldid=1108546097).*Wikipedia, The Free Encyclopedia*.
