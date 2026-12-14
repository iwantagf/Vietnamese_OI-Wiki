Kiến thức tiên quyết: [Các khái niệm cơ bản về đại số trừu tượng](./basic.md), [Lý thuyết nhóm](./group-theory.md)

## Giới thiệu

**Lý thuyết vành** (ring theory) nghiên cứu các loại vành khác nhau.

Nội dung lý thuyết vành trong bài viết này gắn bó mật thiết với lý thuyết chia hết trong số học. Trước hết, tương tự như nhóm con chuẩn tắc trong lý thuyết nhóm, bài viết giới thiệu hạt nhân của đồng cấu vành, được gọi là i-đê-an của vành; thực chất, đây là sự mở rộng của khái niệm số trong số học lên vành tổng quát. Sau đó, khi xét việc mở rộng các khái niệm trên vành số nguyên như số nguyên tố, thuật toán Euclid, phân tích thừa số nguyên tố sang vành tổng quát, ta thu được các khái niệm về những loại miền nguyên khác nhau.

Nhiều kết luận trong số học vẫn tiếp tục đúng trên các vành quen thuộc khác. Một phần công việc của lý thuyết vành là thảo luận xem các kết luận số học đó có còn đúng trên một vành tổng quát hay không; nếu không, cần đặt thêm những điều kiện hạn chế nào lên vành để chúng trở thành đúng.

???+ info "Ký hiệu"
    Khi không gây nhầm lẫn, bài viết có thể lược bỏ ký hiệu phép nhân của vành, và viết vành $(R,+,\cdot)$ là vành $R$. Trong vành $R$, phần tử đơn vị phép cộng còn được gọi là phần tử không, ký hiệu là $0$; phần tử đơn vị phép nhân còn được gọi là phần tử đơn vị, ký hiệu là $1$.

??? warning "Định nghĩa vành trong bài viết này không yêu cầu có phần tử đơn vị"
    Lưu ý rằng định nghĩa vành trong bài viết này không yêu cầu có đơn vị. Một số tài liệu yêu cầu vành phải có đơn vị, khi đó cách phát biểu một phần kết luận trong bài viết này sẽ cần điều chỉnh đôi chút. Chẳng hạn, trong bài viết này i-đê-an có thể được định nghĩa dựa trên vành con, nhưng trong các tài liệu khác có thể cần định nghĩa dựa trên nhóm con cộng.

## I-đê-an

Tương tự trường hợp của nhóm, ta có thể xây dựng khái niệm vành con và đồng cấu vành.

???+ abstract "Vành con"
    Đối với vành $(R,+,\cdot)$ và tập con $S$ của nó, nếu $(S,+,\cdot)$ cũng là một vành, thì $S$ được gọi là **vành con** (subring) của $R$.

???+ example "Ví dụ: Vành số nguyên $\mathbf Z$"
    Với mọi số nguyên $n$, ta đều có $n\mathbf Z=\{nk:k\in\mathbf Z\}$ là một vành con của $\mathbf Z$.

???+ abstract "Đồng cấu vành"
    Đối với các vành $(R,+,\cdot)$ và $(S,\oplus,\odot)$, nếu $\pi$ bảo toàn các phép toán cộng và nhân của vành, tức là với mọi $r_1,r_2\in R$ đều có $\pi(r_1+r_2)=\pi(r_1)\oplus\pi(r_2)$ và $\pi(r_1\cdot r_2)=\pi(r_1)\odot\pi(r_2)$, thì ánh xạ $\pi:R\rightarrow S$ được gọi là một **đồng cấu** (homomorphism) từ vành $R$ vào vành $S$.

??? info "Trường hợp định nghĩa vành yêu cầu có đơn vị"
    Nếu định nghĩa vành yêu cầu phải có phần tử đơn vị, thì định nghĩa đồng cấu vành cũng thường yêu cầu ánh xạ biến phần tử đơn vị thành phần tử đơn vị. Đối với đồng cấu giữa các vành khác không có đơn vị, yêu cầu bổ sung này chỉ nhằm đảm bảo đồng cấu không ánh xạ toàn bộ vành có đơn vị về phần tử không.

???+ example "Ví dụ: Vành số nguyên $\mathbf Z$ (tiếp)"
    Với mọi số nguyên khác không $n$, ánh xạ lấy phần dư theo modulo $n$, tức là $\pi:\mathbf Z\rightarrow\mathbf Z/n\mathbf Z$, trong đó $\pi(a)=\bar a$, đều là đồng cấu vành.

Các [thảo luận](./group-theory.md#đồng-cấu-nhóm) về hạt nhân và ảnh của đồng cấu nhóm có thể được chuyển gần như nguyên vẹn sang đây. Kích thước (tương đối) của ảnh đồng cấu quyết định đồng cấu có phải toàn ánh hay không, còn việc hạt nhân của đồng cấu có tầm thường hay không quyết định đồng cấu có phải đơn ánh hay không. Hạt nhân của đồng cấu vành được định nghĩa như sau:

???+ abstract "Hạt nhân của đồng cấu"
    **Hạt nhân** (kernel) của đồng cấu $\pi:R\rightarrow S$ từ vành $R$ vào vành $S$ là $\{r\in R:\pi(r)=0\}$, ký hiệu là $\ker\pi$, trong đó $0$ là phần tử đơn vị phép cộng của $S$.

Hiển nhiên, hạt nhân và ảnh của một đồng cấu vành đều là các vành con. Ngược lại, không phải mọi vành con đều có thể trở thành hạt nhân của một đồng cấu vành nào đó. Các vành con có thể trở thành hạt nhân của đồng cấu vành được gọi là i-đê-an của vành.

???+ abstract "I-đê-an"
    Đối với vành $R$ và vành con $I$ của nó, ta gọi $I$ là
    
    -   **i-đê-an trái** (left ideal) của $R$, nếu với mọi $r\in R$, đều có $rI\subseteq I$, ở đây $rI=\{ra:a\in I\}$;
    -   **i-đê-an phải** (right ideal) của $R$, nếu với mọi $r\in R$, đều có $Ir\subseteq I$, ở đây $Ir=\{ar:a\in I\}$;
    -   **i-đê-an** (ideal) của $R$, nếu $I$ vừa là i-đê-an trái, vừa là i-đê-an phải của $R$.

Ở đây yêu cầu i-đê-an $I$ phải đóng đối với phép nhân trái và nhân phải với mọi phần tử của vành $R$. Điều kiện này là tự nhiên. Bởi vì các phần tử trong i-đê-an sẽ được ánh xạ tới phần tử không qua đồng cấu vành, mà bất kỳ số nào nhân trái hoặc nhân phải với không đều phải bằng không; đó chính là tính đóng được yêu cầu. Ngoài ra, vì cấu trúc cộng của vành là nhóm Abel nên mọi nhóm con đều là nhóm con chuẩn tắc; còn cấu trúc nhân của vành lại rất sơ khai, không đặt thêm ràng buộc phụ nào lên cấu trúc con. Điều này cho thấy điều kiện đóng với phép nhân trái và nhân phải cũng là điều kiện đủ.

???+ example "Ví dụ: Vành số nguyên $\mathbf Z$ (tiếp)"
    Làm ví dụ, vành con $n\mathbf Z$ được nhắc ở trên thực chất là một i-đê-an của $\mathbf Z$. Đó là tập hợp gồm tất cả các bội của $n$. Một bội của $n$, khi nhân với bất kỳ số nguyên nào, đều cho ra một bội của $n$. Trên thực tế, mọi i-đê-an của $\mathbf Z$ đều có dạng như vậy; những vành như thế được gọi là [miền i-đê-an chính](#miền-i-đê-an-chính). Đối với vành tổng quát, có những i-đê-an không phải là tập hợp các bội của một phần tử nào đó; sự tồn tại của những vành tổng quát như vậy chính là động lực ban đầu để nghiên cứu i-đê-an (thay vì chỉ nghiên cứu bội số một cách đơn thuần)[^ideal-history].

### Vành thương

Giống như với nhóm, dựa trên i-đê-an của vành, ta có thể định nghĩa **vành thương** (quotient ring) trên tập hợp tất cả các lớp kề (theo nghĩa nhóm cộng). Xét tập hợp

$$
R/I=\{a+I:a\in R\},
$$

ở đây, lớp kề $a+I=\{a+b:b\in I\}$. Có thể chứng minh rằng khi và chỉ khi $I$ là i-đê-an thì các phép toán

$$
\begin{aligned}
(a+I)+(b+I)&=(a+b)+I,\\
(a+I)(b+I)&=(ab)+I
\end{aligned}
$$

là xác định tốt, tức là kết quả của các phép toán này không phụ thuộc vào việc chọn phần tử đại diện trong lớp kề. Dưới các phép toán này, $R/I$ lập thành một vành. Một lần nữa tương tự như trường hợp của nhóm, ta có thể thiết lập **định lý đồng cấu thứ nhất** (first isomorphism theorem) cho vành, và tồn tại đồng cấu tự nhiên từ vành lên vành thương của nó. Những điều này chứng tỏ rằng i-đê-an của vành và nhóm con chuẩn tắc của nhóm đóng vai trò giống nhau trong đồng cấu của cấu trúc tương ứng.

???+ note "Định lý đồng cấu thứ nhất"
    Giả sử $\pi:R\rightarrow S$ là đồng cấu từ vành $R$ vào vành $S$, khi đó $\ker\pi$ là i-đê-an của $R$, và $R/\ker\pi\cong\pi(R)$ là vành con của $S$.

???+ abstract "Đồng cấu tự nhiên"
    Đối với vành $R$ và i-đê-an $I$ của nó, ánh xạ $\pi:R\rightarrow R/I$ cho bởi $\pi(r)=r+I$ là một toàn đồng cấu từ $R$ lên $R/I$, được gọi là **đồng cấu tự nhiên** (natural homomorphism) từ vành $R$ lên vành thương $R/I$.

???+ example "Ví dụ: Vành số nguyên $\mathbf Z$ (tiếp)"
    Làm ví dụ, vành $\mathbf Z/n\mathbf Z$ tạo bởi các lớp đồng dư modulo $n$ của số nguyên chính là vành thương thu được khi lấy $\mathbf Z$ chia cho i-đê-an $n\mathbf Z$ của nó. Điều này cũng giải thích ý nghĩa của ký hiệu $\mathbf Z/n\mathbf Z$. Ánh xạ lấy phần dư modulo $n$ là $\pi:\mathbf Z\rightarrow\mathbf Z/n\mathbf Z$ được nhắc ở trên chính là ánh xạ tự nhiên được đề cập ở đây, với hạt nhân tương ứng chính là i-đê-an $n\mathbf Z$.

Trong trường hợp của vành, các định lý đồng cấu khác cũng vẫn đúng.

???+ note "Định lý đồng cấu thứ hai"
    Giả sử vành $R$ có vành con $A$ và i-đê-an $B$, khi đó $A+B=\{a+b:a\in A,b\in B\}$ cũng là vành con của $R$, còn $A\cap B$ là i-đê-an của $A$, $B$ là i-đê-an của $A+B$, và $(A+B)/B\cong A/(A\cap B)$.

???+ note "Định lý đồng cấu thứ ba"
    Giả sử vành $R$ có các i-đê-an $I,J$ thỏa mãn $I\subseteq J$, khi đó $J/I$ cũng là i-đê-an của $R/I$, và $(R/I)/(J/I)\cong R/J$.

???+ note "Định lý tương ứng"
    Giả sử vành $R$ có i-đê-an $I$, khi đó giữa tập hợp tất cả các vành con của $R$ chứa $I$, tức $\mathcal S=\{S:I\subseteq S\subseteq R\}$, và tập hợp tất cả các vành con của vành thương $R/I$, tức $\mathcal T=\{T:T\text{ is a subring of }R/I\}$, tồn tại một song ánh $\varphi:\mathcal S\rightarrow\mathcal T$ ánh xạ $S\in\mathcal S$ tới $S/I\in\mathcal T$. Song ánh này bảo toàn quan hệ bao hàm giữa các vành con, và mọi i-đê-an của vành $R$ luôn được ánh xạ thành i-đê-an của $R/I$.

Các định lý này sẽ đóng vai trò nền tảng khi thảo luận về cấu trúc của vành và i-đê-an ở phần sau.

### Các phép toán trên i-đê-an

Trên các i-đê-an của vành có thể định nghĩa nhiều phép toán khác nhau. Điều này tương tự như việc trên cấu trúc chia hết của số nguyên có thể định nghĩa các khái niệm ước chung lớn nhất, bội chung nhỏ nhất, v.v.

???+ abstract "Các phép toán trên i-đê-an"
    Giả sử vành $R$ có các i-đê-an $I,J$, có thể định nghĩa các phép toán sau:
    
    -   **Tổng** (sum) của các i-đê-an: $I+J=\{a+b:a\in I,b\in J\}$;
    -   **Tích** (product) của các i-đê-an: $IJ=\{\sum_{i=1}^na_ib_i:a_i\in I,b_i\in J\}$, tức là tập hợp gồm tất cả các tổng hữu hạn của các tích có dạng $ab$;
    -   **Giao** (intersection) của các i-đê-an: $I\cap J$.

Dễ dàng kiểm tra được rằng kết quả của các phép toán này vẫn đều là i-đê-an của vành.

???+ example "Ví dụ: Vành số nguyên $\mathbf Z$ (tiếp)"
    Xét trường hợp vành số nguyên $\mathbf Z$. Đối với các i-đê-an $n\mathbf Z$ và $m\mathbf Z$, ta thu được
    
    $$
    \begin{aligned}
    n\mathbf Z+m\mathbf Z&=\gcd(m,n)\mathbf Z,\\
    (n\mathbf Z)(m\mathbf Z)&=(mn)\mathbf Z,\\
    (n\mathbf Z)\cap(m\mathbf Z)&=\mathrm{lcm}(m,n)\mathbf Z.
    \end{aligned}
    $$

Tổng quát, đối với vành $R$ và các i-đê-an $I$ và $J$ của nó, luôn có

$$
IJ\subseteq I\cap J\subseteq I,J\subseteq I+J.
$$

Sử dụng các định nghĩa này, ta có thể mở rộng Định lý thặng dư Trung Hoa cho số nguyên sang vành tổng quát. Nhưng trước đó, cần tiếp tục mở rộng các khái niệm như số nguyên tố và nguyên tố cùng nhau sang vành tổng quát.

### I-đê-an cực đại

Thông qua cấu trúc i-đê-an của vành, ta có thể hiểu được các tính chất của vành.

Vành khác không $R$ luôn có hai i-đê-an tầm thường là $\{0\}$ và $R$. Nếu vành $R$ lại là vành giao hoán khác không có đơn vị, thì một vành chỉ có đúng hai i-đê-an này khi và chỉ khi nó là một trường[^simple-ring].

???+ note "Định lý"
    Giả sử $R$ là vành giao hoán khác không có đơn vị, khi đó $R$ là trường khi và chỉ khi $R$ chỉ có các i-đê-an tầm thường $\{0\}$ và $R$.

??? note "Chứng minh"
    Nếu $R$ là trường, thì với mọi i-đê-an khác không $I$ đều có thể lấy tùy ý một phần tử khác không $a\in I$, khi đó mọi phần tử $r\in R$ trong trường đều thỏa $r=(ra^{-1})a\in (ra^{-1})I\subseteq I$, do đó $I=R$. Ngược lại, với mọi $a\in R$ và $a\neq 0$, có thể kiểm tra $aR=\{ar:r\in R\}$ là một i-đê-an, nó tất yếu phải bằng $R$, do đó tồn tại $b\in R$ sao cho $ab=1$, điều này chứng tỏ $a$ có phần tử nghịch đảo, vì vậy $R$ là trường.

Ở đây điều kiện vành giao hoán là cần thiết; nếu không, cần đồng thời ràng buộc cả i-đê-an trái và i-đê-an phải đều tầm thường thì mới đảm bảo vành là một thể.

Kết luận ở đây có thể được mở rộng sang trường hợp bản thân vành không phải là trường. Tuy nhiên, lúc này cần chuyển sang xét vành thương, thảo luận điều kiện để vành thương của vành giao hoán khác không có đơn vị là một trường. Vành thương $R/I$ là trường có nghĩa là trong vành thương $R/I$ chỉ có các i-đê-an tầm thường; theo định lý tương ứng, trong vành $R$ ban đầu không có i-đê-an nào nằm thực sự giữa i-đê-an bị chia $I$ và vành $R$ ban đầu. I-đê-an $I$ như vậy được gọi là i-đê-an cực đại.

???+ abstract "I-đê-an cực đại"
    Đối với vành $R$ và i-đê-an $M$ của nó, nếu $M\neq R$, và các i-đê-an của $R$ chứa $M$ chỉ có đúng hai i-đê-an là $M$ và $R$, thì i-đê-an $M$ được gọi là một **i-đê-an cực đại** (maximal ideal).

???+ note "Định lý"
    Giả sử vành giao hoán khác không có đơn vị $R$ có i-đê-an $M$, khi đó vành thương $R/M$ là trường khi và chỉ khi $M$ là i-đê-an cực đại.

???+ example "Ví dụ: Vành số nguyên $\mathbf Z$ (tiếp)"
    Chẳng hạn, i-đê-an $n\mathbf Z$ trong vành số nguyên $\mathbf Z$ là i-đê-an cực đại khi và chỉ khi $n$ là số nguyên tố. Đối với số nguyên tố $p$, vành thương $\mathbf Z/p\mathbf Z$ là trường, còn được ký hiệu là $\mathbf F_p$.

Không phải mọi vành đều có i-đê-an cực đại, nhưng trong vành khác không có đơn vị thì luôn có i-đê-an cực đại.

???+ note "Định lý (Krull)"
    Đối với mọi i-đê-an $I\neq R$ của vành khác không có đơn vị $R$, luôn tồn tại i-đê-an cực đại $M$ của $R$ sao cho $I\subseteq M$.

??? note "Chứng minh"
    Ý tưởng là sử dụng bổ đề Zorn. Xét tập hợp $\mathcal S$ gồm tất cả các i-đê-an thực sự (tức các i-đê-an không bằng $R$) của $R$ chứa $I$. Vì $I\in\mathcal S$ nên tập này khác rỗng, và lập thành tập sắp thứ tự bộ phận dưới quan hệ bao hàm. Đối với bất kỳ xích nào $J_0\subseteq J_1\subseteq\cdots\subseteq J_n\subseteq\cdots$ trong đó, gọi hợp của chúng là $J$, thì dễ kiểm tra đây cũng là một i-đê-an. Hơn nữa, $J\neq R$, nếu không thì $1\in J$, tức tồn tại $n$ sao cho $1\in J_n$, điều này mâu thuẫn với việc $J_n$ là i-đê-an thực sự. Từ đó, theo bổ đề Zorn, tồn tại i-đê-an cực đại $M\supseteq I$.

I-đê-an cực đại, khi đối chiếu sang lý thuyết chia hết, chính là phần tử bất khả quy. Đó là vì quan hệ bao hàm của i-đê-an chính là quan hệ chia hết của số nguyên; không có i-đê-an nào làm tập cha thực sự tương ứng với việc không có ước nào chia hết được nó. Tuy nhiên, khái niệm i-đê-an cực đại rộng hơn khái niệm phần tử bất khả quy, bởi vì không phải mọi i-đê-an đều là i-đê-an chính.

### I-đê-an nguyên tố

Điều kiện để là trường khắt khe hơn so với miền nguyên. I-đê-an có thể đảm bảo vành thương là miền nguyên được gọi là i-đê-an nguyên tố, nó tương tự như khái niệm số nguyên tố trong lý thuyết chia hết.

???+ abstract "I-đê-an nguyên tố"
    Đối với vành giao hoán $R$ và i-đê-an $P$ của nó, nếu $P\neq R$, và với mọi phần tử $a,b\in R$, hễ $ab\in P$ thì luôn có $a\in P$ hoặc $b\in P$, thì i-đê-an $P$ được gọi là một **i-đê-an nguyên tố** (prime ideal).

Định nghĩa này thoạt nhìn có vẻ hơi đột ngột, nhưng nếu đối chiếu với [định nghĩa số nguyên tố](../number-theory/basic.md#định-lý-cơ-bản-của-số-học), định nghĩa i-đê-an nguyên tố này cũng rất tự nhiên.

???+ note "Định lý"
    Giả sử vành giao hoán khác không có đơn vị $R$ có i-đê-an $P$, khi đó vành thương $R/P$ là miền nguyên khi và chỉ khi $P$ là i-đê-an nguyên tố.

??? note "Chứng minh"
    Đối với vành giao hoán khác không có đơn vị $R$, vành thương $R/P$ là miền nguyên khi và chỉ khi $R/P$ không có ước của không. Ký hiệu lớp kề $a+P$ là $\bar a$. Vành thương $R/P$ không có ước của không tương đương với việc $\bar a\bar b=\bar 0$ luôn suy ra được $\bar a=\bar 0$ hoặc $\bar b=\bar 0$. Theo định nghĩa vành thương, điều này tương đương với việc $ab\in P$ luôn suy ra được $a\in P$ hoặc $b\in P$.

Trong vành số nguyên $\mathbf Z$, $n\mathbf Z$ là i-đê-an cực đại khi và chỉ khi $n$ là số nguyên tố; còn $n\mathbf Z$ là i-đê-an nguyên tố khi và chỉ khi $n$ là số nguyên tố hoặc $n=0$. Trong vành giao hoán tổng quát, i-đê-an cực đại luôn suy ra được i-đê-an nguyên tố, tất nhiên điều ngược lại chưa chắc đúng; điều này có thể thấy từ tính chất của các vành thương tương ứng.

???+ note "Định lý"
    Đối với vành giao hoán khác không có đơn vị $R$, mọi i-đê-an cực đại của nó tất yếu là i-đê-an nguyên tố.

Ít nữa ta sẽ thấy rằng, chỉ trong những vành có tính chất tốt, đủ giống với vành số nguyên thì mệnh đề đảo mới đúng.

### I-đê-an chính

Tương tự khái niệm nhóm con sinh bởi một tập, trong thảo luận về vành cũng thường cần xét đến i-đê-an sinh bởi một tập con nào đó.

???+ abstract "I-đê-an sinh bởi tập con"
    Đối với vành khác không có đơn vị $R$ và tập con khác rỗng $A\subseteq R$, nếu $I$ là i-đê-an nhỏ nhất (theo quan hệ bao hàm) trong số các i-đê-an của $R$ chứa $A$, thì i-đê-an $I$ được gọi là **i-đê-an sinh bởi tập con $A$** (ideal generated by a subset), và ký hiệu là $(A)$. Khi đó, $A$ được gọi là **tập sinh** (generating set) của $(A)$.

???+ abstract "I-đê-an chính"
    I-đê-an sinh bởi một phần tử đơn lẻ $a\in R$ được gọi là **i-đê-an chính** (principal ideal), ký hiệu là $(a)$. Khi đó, $a$ được gọi là **phần tử sinh** (generator) của $(a)$.

Đối với tập $A$, ta có thể đưa ra cách kiến thiết i-đê-an sinh bởi nó. Trước tiên, có định nghĩa sau

$$
\begin{aligned}
RA&=\{r_1a_1+\cdots+r_na_n:r_i\in R,a_i\in A,n\in\mathbf N_+\},\\
AR&=\{a_1r_1+\cdots+a_nr_n:r_i\in R,a_i\in A,n\in\mathbf N_+\}.
\end{aligned}
$$

Thực chất chúng lần lượt là i-đê-an trái và i-đê-an phải sinh bởi $A$. Sau đó, i-đê-an sinh bởi tập con $A$ chính là $RAR$. Đối với vành giao hoán, các cấu trúc được định nghĩa này đều giống nhau.

Mọi i-đê-an $n\mathbf Z$ trong vành số nguyên đều là i-đê-an chính, ở phần sau thường ký hiệu là $(n)$.

## Miền nguyên

Miền nguyên là vành khác không giao hoán, có đơn vị và không có ước của không. Khái niệm này chính là sự mở rộng của vành số nguyên. Tuy nhiên, vành thu được như vậy chưa chắc đã có tính chất đủ tốt để cho phép sao chép nguyên xi mọi kết luận trong lý thuyết chia hết của số nguyên. Để có thể mở rộng các kết luận trong số học, có thể đặt thêm các điều kiện hạn chế lên miền nguyên. Trong đó, ba loại miền nguyên phổ biến nhất lần lượt là miền Euclid, miền i-đê-an chính và miền phân tích duy nhất; khái niệm đứng trước nằm chặt bên trong khái niệm đứng sau.

### Quan hệ chia hết

Trước hết, ở đây mở rộng các khái niệm liên quan trong lý thuyết chia hết của số nguyên sang vành giao hoán tổng quát.

???+ abstract "Chia hết"
    Giả sử vành giao hoán $R$ có các phần tử $a,b\in R$, nếu tồn tại $x\in R$ thỏa mãn $a=bx$, thì ta nói $b$ **chia hết** (divide) $a$, ký hiệu là $b\mid a$. Khi đó gọi $b$ là **ước** (divisor) của $a$.

???+ abstract "Liên kết"
    Giả sử vành giao hoán $R$ có các phần tử $a,b\in R$, nếu chúng chỉ sai khác nhau một phần tử khả nghịch, tức tồn tại phần tử khả nghịch $u\in R$ thỏa mãn $a=bu$, thì ta nói $a$ và $b$ **liên kết** (associate) với nhau.

Quan hệ chia hết là một quan hệ [thứ tự bộ phận](../order-theory.md#quan-hệ-hai-ngôi) trên vành, còn quan hệ liên kết là một quan hệ tương đương trên vành. Xét từ góc độ i-đê-an, $a\mid b$ tương đương với $(b)\subseteq (a)$, còn $a$ và $b$ liên kết tương đương với $(a)=(b)$. Do đó, khi thảo luận về các phần tử trong vành, người ta thường không phân biệt sự khác nhau giữa các phần tử liên kết. Tương tự trường hợp số nguyên, ước chung lớn nhất của $a$ và $b$ trong vành giao hoán được định nghĩa là cận dưới đúng của $\{a,b\}$.

???+ abstract "Ước chung lớn nhất"
    Đối với vành giao hoán $R$ và các phần tử $a,b\in R$ của nó, nếu tồn tại phần tử khác không $d\in R$ thỏa mãn $d\mid a$ và $d\mid b$, đồng thời với mọi $d'$ thỏa mãn $d'\mid a$ và $d'\mid b$ đều có $d'\mid d$, thì $d$ được gọi là **ước chung lớn nhất** (greatest common divisor) của $a$ và $b$, ký hiệu là $\gcd(a,b)$.

Trong miền nguyên, ước chung lớn nhất được xác định duy nhất theo nghĩa liên kết. Các thảo luận dưới đây sẽ giới hạn trong miền nguyên.

Trong miền nguyên cũng có thể xây dựng các khái niệm tương tự số nguyên tố. Trong lý thuyết số nguyên, số nguyên tố tồn tại hai định nghĩa tương đương, nhưng trong miền nguyên tổng quát, hai định nghĩa này tương ứng với hai khái niệm khác nhau:

???+ abstract "Phần tử nguyên tố"
    Giả sử miền nguyên $R$ có phần tử khác không $p\in R$, nếu $(p)$ là i-đê-an nguyên tố, nói cách khác, $p$ không phải phần tử khả nghịch, và $p\mid ab$ luôn suy ra được $p\mid a$ hoặc $p\mid b$, thì $p$ được gọi là **phần tử nguyên tố** (prime).

???+ abstract "Phần tử bất khả quy"
    Giả sử miền nguyên $R$ có phần tử khác không $r\in R$, nếu $r$ không phải phần tử khả nghịch, hơn nữa với mọi $a,b\in R$ mà $r=ab$ thì đều có $a$ hoặc $b$ là phần tử khả nghịch, thì $r$ được gọi là **phần tử bất khả quy** (irreducible), hoặc nói $r$ bất khả quy. Ngược lại, nếu $r=ab$ với cả $a,b\in R$ đều không phải phần tử khả nghịch, thì nói $r$ khả quy.

Có thể chỉ ra rằng i-đê-an chính $(r)$ tương ứng với phần tử bất khả quy $r$ nhất định là cực đại trong số tất cả các i-đê-an chính thực sự của vành; tuy nhiên, trong miền nguyên tổng quát, không phải mọi i-đê-an đều là i-đê-an chính, nên khái niệm phần tử bất khả quy và i-đê-an cực đại không tương đương nhau.

Tương tự như việc chứng minh trong miền i-đê-an chính thì i-đê-an nguyên tố nhất định là i-đê-an cực đại, một cách tổng quát có thể chứng minh kết luận sau:

???+ note "Định lý"
    Giả sử $R$ là miền nguyên, nếu $a\in R$ là phần tử nguyên tố, thì $a$ cũng nhất định là phần tử bất khả quy.

??? note "Chứng minh"
    Giả sử $r\in R$ là phần tử nguyên tố, và $a,b\in R$ thỏa mãn $r=ab$. Vì $r$ là phần tử nguyên tố, không mất tính tổng quát giả sử $r\mid a$, khi đó $a=cr=cba$. Vì luật giản ước đúng trên miền nguyên, ta có $1=bc$, do đó $b$ có phần tử nghịch đảo là $c$. Điều này chứng tỏ $r$ là phần tử bất khả quy.

Ngược lại, kết luận này không đúng.

??? example "Phản ví dụ"
    Trong vành số nguyên bậc hai $\mathbf Z[\sqrt{-5}]$, $3$ là phần tử bất khả quy, nhưng $9=3\cdot 3=(2+\sqrt{-5})(2-\sqrt{-5})$, nên nó không phải phần tử nguyên tố.
    
    Ở đây đưa ra chứng minh cho phản ví dụ này; bạn đọc chưa quen với vành số nguyên bậc hai vui lòng đọc phần [Vành số nguyên bậc hai](#ví-dụ-vành-số-nguyên-bậc-hai) trước. Giả sử $N(\cdot)$ là chuẩn trên vành số nguyên bậc hai. Với mọi phân tích $3=ab$ đều có $N(a)N(b)=N(3)=9$. Nếu cả $a,b$ đều không phải phần tử khả nghịch, thì $N(a)$ và $N(b)$ đều lớn hơn $1$, do đó tất yếu phải có $N(a)=N(b)=3$. Nhưng trên $\mathbf Z[\sqrt{-5}]$ không có phần tử nào như vậy, tức là $x^2+5y^2=3$ không có nghiệm nguyên. Điều này chứng tỏ $3$ là phần tử bất khả quy. Còn việc $3$ không phải phần tử nguyên tố, chính là cần chứng minh $3$ không chia hết $2\pm\sqrt{-5}$, điều này hiển nhiên.

### Miền Euclid

Đọc thêm: [Thuật toán Euclid (mở rộng)](../number-theory/gcd.md), [Định lý Bézout](../number-theory/bezouts.md)

Miền Euclid là miền nguyên cho phép thực hiện phép chia Euclid (tức thuật toán Euclid).

???+ abstract "Miền Euclid"
    Đối với miền nguyên $R$, nếu tồn tại ánh xạ $N:R\setminus\{0\}\rightarrow\mathbf N$ thỏa mãn với mọi $a,b\in R$ và $b\neq 0$, đều tồn tại $q,r\in R$ sao cho $a=qb+r$ và $r=0$ hoặc $N(r)<N(b)$, thì miền nguyên $R$ được gọi là **miền Euclid** (Euclidean domain, ED). Ánh xạ $N$ được gọi là chuẩn (norm) của các phần tử trong miền Euclid.

??? info "Các định nghĩa tương đương khác"
    Định nghĩa dùng trong bài viết này chỉ định nghĩa chuẩn tại các phần tử khác không. Các tài liệu khác nhau có thể xử lý định nghĩa miền Euclid hơi khác. Ví dụ, có tài liệu bổ sung định nghĩa $N(0)=0$; nhưng trong phép chia có dư sau đó không dùng đến giá trị của $N(0)$, nên điều này không quan trọng. Lại ví dụ, định nghĩa trên [Wikipedia](https://en.wikipedia.org/wiki/Euclidean_domain) còn yêu cầu chuẩn $N$ thỏa mãn tính chất: với mọi $a,b\in R$ khác không đều có $N(a)\le N(ab)$. Tuy nhiên, dễ dàng kiểm tra rằng nếu miền Euclid $R$ có chuẩn $N(\cdot)$ thỏa mãn tính chất yêu cầu trong định nghĩa của bài viết này, thì ta có thể định nghĩa chuẩn $N'(a)=\min_{b\in R\setminus\{0\}} N(ab)$ sao cho nó thỏa mãn thêm tính chất $N'(a)\le N'(ab)$. Vì vậy, các định nghĩa khác nhau này đều tương đương.

Định nghĩa này thực chất là sự mở rộng của phép chia có dư trong số nguyên. Chuẩn có thể đo lường kích thước tương đối giữa số dư và số chia. Khi thực hiện thuật toán Euclid, chuẩn của số dư giảm dần; vì chuẩn nhận giá trị tự nhiên nên quá trình này tất yếu kết thúc tại $r=0$. Từ đó thu được thuật toán Euclid trên miền Euclid.

Có thể thực hiện thuật toán Euclid đồng nghĩa với việc trên miền Euclid có thể tính ước chung lớn nhất một cách hiệu quả. Hoàn toàn tương tự lý thuyết chia hết của số nguyên, có thể chứng minh rằng kết quả của thuật toán Euclid nhất định là ước chung lớn nhất, hơn nữa định lý Bézout vẫn đúng, và các hệ số trong đó có thể được xác định thông qua thuật toán Euclid mở rộng.

???+ note "Định lý"
    Đối với miền Euclid $R$ và các phần tử $a,b\in R$ của nó, kết quả $d$ thu được khi thực hiện thuật toán Euclid cho $a$ và $b$ là ước chung lớn nhất của $a$ và $b$, và tồn tại $x,y\in R$ sao cho $d=ax+by$; ngược lại, mọi phần tử có dạng $ax+by$ đều là bội của $d$.

Lưu ý rằng trong ngôn ngữ của lý thuyết vành, tất cả các phần tử có dạng $ax+by$ chính là các phần tử trong i-đê-an $(a,b)$, và định lý này cho thấy $(a,b)$ nhất định là i-đê-an chính $(d)$.

Thực chất, mọi i-đê-an trong miền Euclid nhất định là i-đê-an chính.

???+ note "Định lý"
    Mọi i-đê-an trong miền Euclid nhất định là i-đê-an chính.

??? note "Chứng minh"
    Giả sử $R$ là miền Euclid, và $I$ là i-đê-an của nó. Nếu $I=\{0\}$, nó hiển nhiên là i-đê-an chính. Giả sử $I$ là i-đê-an khác không. Theo định nghĩa, trên vành $R$ có chuẩn $N(\cdot)$, do đó có thể chọn phần tử khác không $d$ có chuẩn nhỏ nhất trong $I$. Khi đó, với mọi $a\in I$, đều có $a=qd+r$ thỏa mãn $r=0$ hoặc $N(r)< N(d)$. Lại vì $r=a-qd\in I$, nên theo cách chọn $d$ suy ra $r=0$, tức là $a=qd\in (d)$. Điều này chứng tỏ $I$ tất yếu là i-đê-an chính.

### Miền i-đê-an chính

Miền nguyên mà mọi i-đê-an đều là i-đê-an chính được gọi là miền i-đê-an chính. Đây là một lớp miền nguyên có tính chất rất tốt và cũng rất phổ biến. Trong các miền nguyên này, khái niệm i-đê-an trong vành đồng nhất với khái niệm bội số trong số nguyên.

???+ abstract "Miền i-đê-an chính"
    Đối với miền nguyên $R$, nếu mọi i-đê-an của nó đều là i-đê-an chính, thì nó được gọi là **miền i-đê-an chính** (principal ideal domain, PID).

Do đó, định lý cuối cùng ở mục trước có thể được phát biểu lại như sau:

???+ note "Định lý"
    Miền Euclid nhất định là miền i-đê-an chính.

Trong miền i-đê-an chính, i-đê-an cực đại tương đương với i-đê-an sinh bởi phần tử bất khả quy. Tương tự như trong số nguyên thì số nguyên tố và phần tử bất khả quy tương đương nhau, trong miền i-đê-an chính hai khái niệm này cũng tương đương nhau, do đó i-đê-an cực đại và i-đê-an nguyên tố cũng hoàn toàn tương đương.

???+ note "Định lý"
    Giả sử miền i-đê-an chính $R$ có i-đê-an khác không $I$, khi đó $I$ là i-đê-an nguyên tố khi và chỉ khi $I$ là i-đê-an cực đại.

??? note "Chứng minh"
    Chỉ cần chứng minh mọi i-đê-an nguyên tố đều là i-đê-an cực đại. Giả sử trong miền i-đê-an chính $R$ có i-đê-an nguyên tố khác không $(p)$, và đồng thời có i-đê-an $(a)$ thỏa mãn $(p)\subseteq(a)\subseteq R$. Điều này cho thấy $a\mid p$, do đó tồn tại $b\in R$ sao cho $p=ab$. Nhưng vì $(p)$ là i-đê-an nguyên tố, $ab\in(p)$ có nghĩa là $a\in(p)$ hoặc $b\in(p)$. Nếu $a\in(p)$, suy ra $(a)\subseteq (p)$, do đó $(a)=(p)$; nếu $b\in(p)$, suy ra $b=cp$, do đó $p=acp$, lại vì $p\neq 0$ nên có $1=ac$, tức $a$ có nghịch đảo $c$, suy ra $(a)=R$. Điều này chứng tỏ $(p)$ là i-đê-an cực đại.

???+ note "Hệ quả"
    Giả sử miền i-đê-an chính $R$ có phần tử khác không $r$, khi đó $r$ là phần tử nguyên tố khi và chỉ khi $r$ là phần tử bất khả quy.

Phân tích về định lý Bézout ở mục trước có thể được chuyển sang miền i-đê-an chính.

???+ note "Định lý"
    Giả sử $R$ là miền i-đê-an chính, và $a,b\in R$ là các phần tử khác không. Giả sử $d\in R$ là phần tử sinh của i-đê-an $(a,b)$. Khi đó, ước chung lớn nhất của $a$ và $b$ là $d$, và duy nhất theo nghĩa liên kết; hơn nữa, tồn tại $x,y\in R$ sao cho $ax+by=d$.

Nói cách khác, [định lý Bézout](../number-theory/bezouts.md) vẫn đúng trong miền i-đê-an chính. Cùng là tồn tại ước chung lớn nhất, sự khác biệt lớn nhất giữa miền Euclid và miền i-đê-an chính nằm ở chỗ trong miền Euclid, ước chung lớn nhất có thể được tính hiệu quả thông qua thuật toán Euclid, nhưng trong miền i-đê-an chính thì nhìn chung không có thuật toán hiệu quả như vậy.

### Miền phân tích duy nhất

Khái niệm tổng quát hơn miền i-đê-an chính là miền phân tích duy nhất. Định lý phân tích duy nhất của số nguyên được gọi là [Định lý cơ bản của số học](../number-theory/basic.md#định-lý-cơ-bản-của-số-học). Định lý phân tích duy nhất tương tự thực ra vẫn đúng trong một số miền nguyên không phải là miền i-đê-an chính. Những miền nguyên như vậy được gọi là miền phân tích duy nhất.

???+ abstract "Miền phân tích duy nhất"
    Đối với miền nguyên $R$, nếu mọi phần tử khác không và không khả nghịch $r$ đều có thể viết dưới dạng $r=p_1\cdots p_n$, ở đây $p_1,\cdots,p_n$ là các phần tử bất khả quy có thể lặp lại, và cách phân tích như vậy là duy nhất theo nghĩa liên kết và sắp xếp lại thứ tự, thì miền nguyên $R$ được gọi là **miền phân tích duy nhất** (unique factorization domain, UFD).

Định lý cơ bản của số học cho thấy vành số nguyên $\mathbf Z$ là miền phân tích duy nhất.

Ở trên đã đưa ra phản ví dụ về việc phần tử bất khả quy không phải phần tử nguyên tố, trong đó miền nguyên $\mathbf Z[\sqrt{-5}]$ được đề cập không còn thỏa mãn định lý phân tích duy nhất. Tuy nhiên, trên mọi miền phân tích duy nhất, phần tử bất khả quy và phần tử nguyên tố đều tương đương nhau.

???+ note "Định lý"
    Đối với miền phân tích duy nhất $R$ và phần tử khác không $a\in R$ của nó, $a$ là phần tử nguyên tố khi và chỉ khi $a$ là phần tử bất khả quy.

??? note "Chứng minh"
    Chỉ cần chứng minh mọi phần tử bất khả quy đều là phần tử nguyên tố. Với phần tử bất khả quy $r$, nếu $r\mid ab$, thì tồn tại $c\in R$ sao cho $ab=rc$. Vì $R$ là miền phân tích duy nhất nên có thể phân tích tất cả $a,b,c\in R$ thành tích các phần tử bất khả quy. So sánh hai vế, theo tính duy nhất của phép phân tích suy ra $r$ tất yếu liên kết với một nhân tử bất khả quy nào đó của $a$ hoặc $b$, do đó $r$ chia hết một trong hai phần tử $a$ hoặc $b$. Điều này chứng tỏ $r$ cũng là phần tử nguyên tố.

Mọi miền i-đê-an chính đều là miền phân tích duy nhất.

???+ note "Định lý"
    Miền i-đê-an chính nhất định là miền phân tích duy nhất.

??? note "Chứng minh"
    Giả sử $R$ là miền i-đê-an chính, và $r\in R$ không phải phần tử không, cũng không phải phần tử khả nghịch. Để chứng minh $r$ có thể phân tích duy nhất thành tích một dãy các phần tử bất khả quy, có thể chia làm hai bước: trước tiên chứng minh sự tồn tại của phép phân tích, sau đó chứng minh tính duy nhất của phép phân tích.
    
    Sự tồn tại của phép phân tích khá tự nhiên. Nếu $r$ đã là phần tử bất khả quy thì không cần phân tích tiếp; nếu không, tất yếu tồn tại $r_1,r_2$ sao cho $r=r_1r_2$ và cả $r_1,r_2$ đều không phải phần tử khả nghịch. Tiếp theo, nếu $r_1$ và $r_2$ đều là phần tử bất khả quy thì cũng không cần phân tích tiếp; nếu không, đối với phần tử chưa bất khả quy trong $r_1$ và $r_2$ có thể phân tích tiếp, khi đó $r$ cũng có thể viết thành tích của nhiều phần tử hơn. Do đó, miễn là trong tích chưa toàn là các phần tử bất khả quy, ta có thể tiếp tục quá trình phân tích mãi. Phép phân tích tất yếu phải dừng sau hữu hạn bước. Nếu không, tiên đề chọn đảm bảo có thể lấy ra từ $R$ một xích phần tử dài vô hạn $\{r_{(i)}\}_{i=0}^\infty$ thỏa mãn $r_{(0)}=r$ và $r_{(i+1)}\mid r_{(i)}$ với mọi $i\in\mathbf N$, đồng thời các quan hệ chia hết này đều là thực sự, tức trong xích không tồn tại các phần tử liên kết. Nói bằng ngôn ngữ i-đê-an, điều này tương ứng với một dãy i-đê-an tăng thực sự vô hạn: $I_{0}\subset I_{1}\subset \cdots\subset I_{i}\subset\cdots\subset R$, trong đó $I_i=(r_{(i)})$. Dễ dàng kiểm tra hợp của các i-đê-an này là $I=\bigcup_{i=0}^\infty I_i$ vẫn là một i-đê-an, do đó tất yếu là i-đê-an chính. Gọi $a$ là phần tử sinh của i-đê-an chính $I$, khi đó tồn tại $n\in\mathbf N$ thỏa mãn $a\in I_n$. Vì vậy, $I=(a)\subseteq I_n$. Điều này cho thấy dãy i-đê-an tăng thực sự vô hạn này không tồn tại, do đó quá trình phân tích nói trên tất yếu dừng trong hữu hạn bước.
    
    Tiếp theo chứng minh tính duy nhất của phép phân tích. Có thể quy nạp theo số lượng nhân tử trong phép phân tích. Bước then chốt của phép quy nạp nằm ở việc kiểm tra rằng nếu $r=p_1p_2\cdots p_n=q_1q_2\cdots q_m$ với $n\le m$, thì tất yếu có $p_1$ liên kết với một $q_j$ nào đó. Ở đây cần dùng kết luận trước đó: trong miền i-đê-an chính, phần tử bất khả quy đều là phần tử nguyên tố. Đã biết $p_1$ là phần tử bất khả quy trong $R$, do đó nó cũng là phần tử nguyên tố, nên đối với tích ở vế phải có thể quy nạp để chỉ ra tất yếu tồn tại một phần tử $q_j$ nào đó sao cho $p_1\mid q_j$. Vì vậy, tồn tại $c\in R$ sao cho $q_j=p_1c$, mà $q_j$ là phần tử bất khả quy và $p_1$ cũng là phần tử bất khả quy, theo định nghĩa chỉ có thể có $c$ là phần tử khả nghịch, do đó $p_1$ liên kết với $q_j$. Như vậy có thể dùng luật giản ước để giản ước lần lượt $p_1$ và $q_j$ ở hai vế trái và phải, rồi nhân phần tử liên kết sai khác giữa hai phần tử đó vào một phần tử bất kỳ còn lại. Theo giả thiết quy nạp, tất yếu số lượng phần tử bất khả quy trong $p_2\cdots p_n$ và $q_1\cdots q_{j-1}q_{j+1}\cdots q_m$ bằng nhau, và giống nhau theo nghĩa liên kết. Định lý được chứng minh.

Cuối cùng, sự tồn tại của ước chung lớn nhất vẫn đúng trên miền phân tích duy nhất.

???+ note "Định lý"
    Giả sử miền phân tích duy nhất $R$ có các phần tử khác không $a,b\in R$, và chúng có thể phân tích thành dạng $a=up_1^{r_1}\cdots p_n^{r_n}$ và $b=vp_1^{s_1}\cdots p_n^{s_n}$, trong đó $u,v$ là các phần tử khả nghịch, $p_1,\cdots,p_n$ là các phần tử bất khả quy đôi một khác nhau, $r_i,s_i$ đều là số tự nhiên, khi đó một ước chung lớn nhất của chúng là $d=p_1^{\min\{r_1,s_1\}}\cdots p_n^{\min\{r_n,s_n\}}$.

Điều này thực chất cho thấy tính chất tồn tại ước chung lớn nhất còn yếu hơn so với việc thỏa mãn định lý phân tích duy nhất[^gcd-domain].

### Ví dụ: Vành số nguyên bậc hai

Đọc thêm: [Trường bậc hai](../number-theory/quadratic.md)

Việc hiểu đại số trừu tượng không thể tách rời khỏi các ví dụ. Chính vì quá trình nghiên cứu Định lý lớn Fermat đòi hỏi phải nghiên cứu tính chất của một lớp số nguyên đại số, nên mới dần phát triển nên lý thuyết vành ngày nay[^ring-theory-history]. Ở đây thảo luận loại số nguyên đại số đơn giản nhất, tức số nguyên bậc hai. Chứng minh của nhiều kết luận trong phần này cần dùng đến kiến thức lý thuyết số đại số phức tạp, do đó xin lược bỏ.

**Số nguyên bậc hai** (quadratic integer) là nghiệm phức của phương trình bậc hai hệ số nguyên có hệ số bậc hai bằng một $\alpha^2+b\alpha+c=0$. Mọi số nguyên bậc hai đều có thể và chỉ có thể có dạng

$$
\alpha=a+b\omega,~(a,b\in\mathbf Z)
$$

ở đây,

$$
\omega=\begin{cases}
\dfrac{1+\sqrt{D}}{2},& D\equiv 1\pmod 4,\\
\sqrt D,& D\equiv 2,3\pmod 4,
\end{cases}
$$

trong đó, $D$ không chứa nhân tử chính phương.

??? note "Phân tích"
    Theo công thức nghiệm phương trình bậc hai, có thể biết nghiệm của phương trình này nhất định viết được dưới dạng
    
    $$
    \alpha=\frac{-b\pm\sqrt{b^2-4c}}{2}.
    $$
    
    Khi $b=2k+1$ là số lẻ, nghiệm này có thể viết là
    
    $$
    \alpha=-k-\frac{1\pm\sqrt{4(k^2+k-c)+1}}{2}.
    $$
    
    Ngược lại, khi $b=2k$ là số chẵn, nghiệm này có thể viết là
    
    $$
    \alpha=-k\pm\sqrt{k^2-c}.
    $$
    
    Từ đó có thể quy nạp suy ra số nguyên bậc hai tất yếu có dạng nêu trên.

Dễ dàng kiểm tra rằng, đối với $\omega$ như vậy, tập hợp $\mathbf Z[\omega]=\{a+b\omega:a,b\in\mathbf Z\}$ lập thành một vành. Đây được gọi là **vành số nguyên bậc hai** (quadratic integer ring), trường các phân thức của nó chính là trường bậc hai $\mathbf Q(\sqrt D)$. Khi $D>0$, mọi số nguyên bậc hai đều là số thực, do đó còn được gọi là **vành số nguyên bậc hai thực**; khi $D<0$, các số nguyên bậc hai ngoài số nguyên đều là số phức, do đó còn được gọi là **vành số nguyên bậc hai ảo**.

Mọi vành số nguyên bậc hai $\mathbf Z[\omega]$ đều là miền nguyên. Trong đó, khi $D=-1$, $\mathbf Z[\sqrt{-1}]$ (hoặc ký hiệu là $\mathbf Z[\mathrm{i}]$) còn được gọi là vành số nguyên Gauss; khi $D=-3$, $\mathbf Z\left[\dfrac{1+\sqrt{-3}}{2}\right]$ được gọi là vành số nguyên Eisenstein.

Đối với số nguyên bậc hai $a+b\omega$, có thể định nghĩa **liên hợp** (conjugate) của nó là $a+b\bar\omega$, trong đó,

$$
\bar\omega=\begin{cases}
\dfrac{1-\sqrt{D}}{2},& D\equiv 1\pmod 4,\\
-\sqrt D,& D\equiv 2,3\pmod 4,
\end{cases}
$$

Lưu ý rằng vì khi $D>0$, số nguyên bậc hai là số thực nên khái niệm liên hợp ở đây không hoàn toàn trùng khớp với khái niệm liên hợp của số phức, nhưng chúng đều là trường hợp đặc biệt của khái niệm phần tử liên hợp của phần tử đại số trong lý thuyết trường. Các số nguyên bậc hai liên hợp là nghiệm của cùng một phương trình bậc hai hệ số nguyên.

Trên vành số nguyên bậc hai có thể định nghĩa **chuẩn**

$$
\begin{aligned}
N(a+b\omega)&=(a+b\omega)(a+b\bar\omega)\\
&=\begin{cases}
a^2+ab+\dfrac{1-D}{4}b^2,& D\equiv 1\pmod 4,\\
a^2-Db^2,& D\equiv 2,3\pmod 4.
\end{cases}
\end{aligned}
$$

Chuẩn của số nguyên bậc hai nhất định là số nguyên. Đặc biệt, khi $D<0$, chuẩn nhất định là số tự nhiên. Chuẩn bảo toàn cấu trúc nhân, tức là $N(ab)=N(a)N(b)$.

Các phần tử khả nghịch (đơn vị) trong vành số nguyên bậc hai có thể và chỉ có thể là những phần tử có chuẩn bằng $\pm1$. Đối với trường hợp $D>0$, điều này tương đương với việc xét nghiệm của [phương trình Pell](../number-theory/pell-equation.md) $x^2-Dy^2=\pm1$ hoặc $x^2-Dy^2=\pm4$. Đối với trường hợp $D<0$, dễ kiểm tra rằng ngoại trừ hai trường hợp đặc biệt là các phần tử khả nghịch trong vành số nguyên Gauss $\mathbf Z[\rm{i}]$ là $\{\pm1,\pm\rm{i}\}$ và các phần tử khả nghịch trong vành số nguyên Eisenstein $\mathbf Z[\omega]$ là $\{\pm1,\pm\omega,\pm\omega^2\}$, các trường hợp còn lại đều chỉ có $\{\pm1\}$.

Chuẩn $N(\alpha)$ định nghĩa trên vành số nguyên bậc hai có thể được dùng để chứng minh nó là miền Euclid. Đối với trường hợp $D>0$, cần sử dụng giá trị tuyệt đối $|N(\alpha)|$ của nó làm chuẩn trong định nghĩa miền Euclid. Sử dụng chuẩn thu được theo cách này, có thể chứng minh rằng khi $D<0$ với

$$
D=-1,-2,-3,-7,-11
$$

hoặc khi $D>0$ với

$$
D=2, 3, 5, 6, 7, 11, 13, 17, 19, 21, 29, 33, 37, 41, 57, 73
$$

thì các vành số nguyên bậc hai tương ứng với những số nguyên này đều là miền Euclid theo chuẩn $|N(\cdot)|$. Tuy nhiên, chuẩn trong định nghĩa miền Euclid chưa chắc phải là chuẩn được định nghĩa ở trên. Chẳng hạn khi $D=14,69$, vành số nguyên bậc hai tương ứng cũng là miền Euclid, nhưng cần phải dùng đến một chuẩn khác. Đối với trường hợp $D<0$, có thể chứng minh các trường hợp nêu trên chính là tất cả các miền Euclid trong số các vành số nguyên bậc hai.

Sử dụng các phương pháp phức tạp hơn, còn có thể xác định một vành số nguyên bậc hai nào đó có phải là miền i-đê-an chính hay không. Có thể chứng minh khi $D<0$, chỉ có

$$
D=-1,-2,-3,-7,-11,-19,-43,-67,-163
$$

tương ứng với các vành số nguyên bậc hai là miền i-đê-an chính. So sánh với kết quả trên, có thể thấy những trường hợp như $D=-19$ cung cấp ví dụ về miền i-đê-an chính nhưng không phải miền Euclid. Khi $D>0$, hiện nay vẫn chưa có kết quả trọn vẹn.

Tuy nhiên, có thể chứng minh rằng trong vành số nguyên bậc hai, miền phân tích duy nhất và miền i-đê-an chính là tương đương nhau. Kết quả trên cho thấy, chẳng hạn $\mathbf Z[\sqrt{-5}]$ không phải miền i-đê-an chính, do đó cũng không phải miền phân tích duy nhất. Trước đó ta đã chứng minh thực tế qua ví dụ rằng nó không thể phân tích duy nhất, tức là

$$
9=3\times3=(2+\sqrt{-5})\times(2-\sqrt{-5}).
$$

Sử dụng chính ví dụ này, có thể chỉ ra i-đê-an $(3,2+\sqrt{-5})$ cũng không phải i-đê-an chính. Ít nữa sẽ thấy, một ví dụ đơn giản về vành là miền phân tích duy nhất nhưng không phải miền i-đê-an chính là vành đa thức $\mathbf Z[x]$.

Mặc dù nhiều vành số nguyên bậc hai không phải là miền phân tích duy nhất, nhưng chúng đều là [miền Dedekind](https://en.wikipedia.org/wiki/Dedekind_domain). Điều này có nghĩa là mọi i-đê-an không tầm thường trong mọi vành số nguyên bậc hai đều có thể phân tích duy nhất thành tích của một dãy các i-đê-an nguyên tố. Nhưng nếu bản thân vành số nguyên bậc hai không phải miền i-đê-an chính, các nhân tử i-đê-an nguyên tố này không nhất thiết tương ứng với các phần tử nguyên tố, do đó định lý phân tích duy nhất (tức phân tích số thành tích các số nguyên tố) không còn đúng nữa: đây cũng là động lực ban đầu của việc nghiên cứu i-đê-an thay vì số.

## Vành đa thức

Đọc thêm: [Giới thiệu kỹ thuật đa thức](../poly/intro.md)

Trong lập trình thi đấu, ta thường xuyên gặp các phép toán khác nhau trên đa thức. Các phép toán như nhân đa thức, lấy nghịch đảo, chia lấy dư có thể được xem là sự mở rộng của các phép toán trên số sang vành đa thức. Sử dụng ngôn ngữ của đại số trừu tượng, ta có thể hiểu nhanh hơn tính chất của các phép toán liên quan trên vành đa thức.

???+ abstract "Đa thức"
    Đối với vành giao hoán khác không có đơn vị $R$, một **đa thức** (polynomial) trên $R$ là một tổng hình thức
    
    $$
    \sum_{k=0}^{n}a_kx^k = a_0+a_1x+\cdots+a_{n-1}x^{n-1}+a_nx^n,
    $$
    
    trong đó $n\in\mathbf N$, và với mỗi $k$, đều có $a_k\in R$. Các $a_k$ này được gọi là **hệ số** (coefficient) của đa thức, còn $a_kx^k$ tương ứng được gọi là **hạng tử** (term) của đa thức. Chỉ số $k$ trong hạng tử $a_kx^k$ được gọi là **bậc** (degree) của hạng tử đó.
    
    Đa thức có mọi hệ số đều bằng không (tức phần tử không) được gọi là **đa thức không** (zero polynomial), ký hiệu là $0$. Đối với các đa thức khác, giả sử $a_n\neq 0$, tức $a_nx^n$ là hạng tử có bậc cao nhất trong số các hạng tử có hệ số khác không. Khi đó, số tự nhiên $n$ được gọi là **bậc** (degree) của đa thức, còn hạng tử $a_nx^n$ chứa nó được gọi là **hạng tử bậc cao nhất** (leading term), $a_n$ cũng được gọi là **hệ số bậc cao nhất** (leading coefficient). Đa thức có hệ số bậc cao nhất bằng một (tức phần tử đơn vị) được gọi là đa thức **monic** (monic). Bậc của đa thức không không được chỉ định, hoặc quy ước là $-\infty$.

Ký hiệu $x$ xuất hiện trong ký hiệu đa thức được gọi là **biến hình thức** (indeterminate) của đa thức. Bản thân nó không mang ý nghĩa gì, cũng không có miền giá trị. Sự tồn tại của nó chỉ nhằm đánh dấu vị trí của hệ số thông qua số mũ của nó. Vì vậy, đa thức cũng có thể được viết dưới dạng dãy số trên $R$

$$
(a_0,a_1,...,a_{n-1},a_n,0,0,\cdots).
$$

Tuy nhiên, một dãy số như vậy chỉ được phép xuất hiện hữu hạn phần tử khác không. Nếu hai đa thức có dãy hệ số tương ứng giống nhau, thì hai đa thức đó được gọi là bằng nhau. Điều này tương đương với việc sau khi bổ sung đủ các hạng tử có hệ số bằng không, tổng hình thức của chúng hoàn toàn trùng khớp. Ở phần sau, sẽ không phân biệt ký hiệu tổng hình thức của các đa thức bằng nhau: nếu cần thiết, bạn đọc có thể tự bổ sung các số không bị thiếu trong hệ số.

Đôi khi cần thay phần tử trong vành vào biến hình thức của đa thức. Chẳng hạn giả sử $f(x)$ là đa thức của $R$ và $a\in R$, thì kết quả của việc thay $a$ vào đa thức $f(x)$ chính là $f(a)$. Ý nghĩa của nó là: trong tổng hình thức của đa thức, thay $x$ bằng $a$, sẽ thu được một biểu thức số học trong $R$, và $f(a)$ chính là kết quả thu được khi tính toán biểu thức này trong $R$.

??? info "«Đa thức» và «Hàm đa thức»"
    Bạn đọc không nên nhầm lẫn hai khái niệm này. Đa thức chỉ là một dãy hệ số dài hữu hạn, nó không tự động trở thành hàm số. Mặc dù thao tác thay phần tử trong vành vào biến hình thức thực sự ánh xạ đa thức thành hàm đa thức, nhưng ánh xạ như vậy chưa chắc là đơn ánh. Chẳng hạn, $f(x)=x^p-x$ xét như đa thức trên trường $\mathbf F_p$ hiển nhiên không bằng đa thức không; nhưng $f(x)$ xét như hàm đa thức $\mathbf F_p\rightarrow \mathbf F_p$ lại đồng nhất bằng không (chính là định lý nhỏ Fermat). Tuy hai khái niệm khác nhau, nhiều khái niệm của hàm đa thức đều có thể mở rộng sang trường hợp đa thức, ví dụ có thể mô phỏng vi phân, nguyên hàm, hợp hàm của hàm đa thức để định nghĩa [đạo hàm](../poly/intro.md#đạo-hàm), [nguyên hàm](../poly/intro.md#đạo-hàm), [hợp](../poly/intro.md#phép-hợp) (hình thức) của đa thức, v.v. Các phép toán hình thức này không phụ thuộc vào bất kỳ cấu trúc tôpô nào, nhưng vẫn thỏa mãn rất nhiều quy tắc tính toán.

Đối với các đa thức

$$
\begin{aligned}
f(x)&=a_0+a_1x+\cdots+a_{n-1}x^{n-1}+a_nx^n,\\
g(x)&=b_0+b_1x+\cdots+b_{n-1}x^{n-1}+b_nx^n,
\end{aligned}
$$

phép cộng đa thức được định nghĩa là

$$
f(x)+g(x) = (a_0+b_0)+(a_1+b_1)x+\cdots+(a_{n-1}+b_{n-1})x^{n-1}+(a_n+b_n)x^n,
$$

còn phép nhân đa thức được định nghĩa là

$$
f(x)g(x) = a_0b_0+(a_1b_0+a_0b_1)x+(a_2b_0+a_1b_1+a_0b_2)x^2+\cdots,
$$

trong đó, hệ số của hạng tử $x^k$ là $\sum_{i=0}^ka_{k-i}b_i$. Dưới phép cộng và phép nhân được định nghĩa như vậy, có thể chứng minh tất cả các đa thức trên $R$ lập thành một vành, ký hiệu là $R[x]$.

Bậc của đa thức $f(x)$ được ký hiệu là $\deg f(x)$. Những đa thức có bậc bằng không là đa thức hằng, chúng cùng với đa thức không tương ứng với phép nhúng $R$ vào $R[x]$. Hiển nhiên, $R$ có ước của không khi và chỉ khi $R[x]$ có ước của không.

???+ note "Định lý"
    Vành đa thức $R[x]$ là miền nguyên khi và chỉ khi $R$ là miền nguyên.

Trong vành đa thức $R[x]$ trên miền nguyên $R$, kết quả của phép cộng và phép nhân thỏa mãn

$$
\begin{aligned}
\deg(f(x)+g(x)) &\le \max\{\deg f(x),\deg g(x)\},\\
\deg(f(x)g(x)) &= \deg f(x) + \deg g(x).
\end{aligned}
$$

Ở đây quy ước $\deg 0 = -\infty$. Vì vậy, các phần tử khả nghịch trong vành đa thức cũng nhất định là những phần tử khả nghịch trong các đa thức hằng của nó. Mọi đa thức có bậc từ một trở lên đều không khả nghịch.

Các thảo luận ở phần sau sẽ chỉ giới hạn ở đa thức trên miền nguyên.

???+ info "Quy ước"
    Ở phần sau, sẽ sử dụng không phân biệt hai cách nói «đa thức trên vành $R$» và «đa thức trong vành đa thức $R[x]$». Chẳng hạn, đa thức bất khả quy trên vành $R$ có nghĩa là đa thức bất khả quy trong vành $R[x]$. Hơn nữa, nếu $R$ là vành con của $S$, thì đa thức trên $R$ tự động trở thành đa thức trên $S$; điều này cũng sẽ không giải thích thêm.

### Vành đa thức trên trường

Trong các vành đa thức trên miền nguyên, loại có tính chất đơn giản nhất đương nhiên là vành đa thức trên trường. Vành đa thức $F[x]$ trên trường $F$ vì hệ số có thể thực hiện phép chia nên có thể định nghĩa phép chia có dư. Đặt chuẩn của đa thức khác không $f(x)$ là $N(f(x))=\deg f(x)$. Khi đó, với đa thức $f(x)$ và đa thức khác không $g(x)$ trong $F[x]$, hiển nhiên có thể thực hiện phép chia có dư

$$
f(x)=g(x)q(x)+r(x),
$$

trong đó $q(x),r(x)\in F[x]$, và $r(x)=0$ hoặc $\deg r(x)<\deg g(x)$. Điều này cho thấy vành đa thức trên trường đều là miền Euclid.

???+ note "Định lý"
    Vành đa thức $F[x]$ trên trường $F$ là miền Euclid, cũng là miền i-đê-an chính, và cũng là miền phân tích duy nhất.

Trong lập trình thi đấu, do nguyên nhân độ chính xác tính toán, người ta thường xét vành đa thức $\mathbf F_p[x]=(\mathbf Z/p\mathbf Z)[x]$, khi đó modulo $p$ bắt buộc phải là số nguyên tố. Vành như vậy cho phép thực hiện các thao tác như thuật toán Euclid. Tuy nhiên, vành đa thức $(\mathbf Z/n\mathbf Z)[x]$ ứng với modulo $n$ tùy ý thậm chí còn không phải là miền nguyên.

Thỏa mãn phép chia có dư có nghĩa là nghiệm của đa thức luôn tương ứng với một nhân tử bậc nhất của nó.

???+ abstract "Nghiệm"
    **Nghiệm** (root) của đa thức $f(x)$ là phần tử $\xi\in F$ làm cho $f(\xi)=0$ đúng.

???+ note "Định lý"
    Đối với đa thức $f(x)$ trên trường $F$ và phần tử $\xi\in F$ trong trường, $\xi$ là nghiệm của $f(x)$ khi và chỉ khi $f(x)$ có nhân tử bậc nhất $(x-\xi)$.

??? note "Chứng minh"
    Phép chia có dư chỉ ra tồn tại $q(x),r(x)$ sao cho $f(x)=q(x)(x-\xi)+r(x)$ và $\deg r(x)<\deg(x-\xi)=1$. Do đó, $r(x)$ là đa thức hằng hoặc đa thức không; đặt $r(x)=c$, thì tất yếu có $f(x)=q(x)(x-\xi)+c$. Thay $x=\xi$, suy ra $0=f(\xi)=c$, tức là $f(x)=q(x)(x-\xi)$.

Khái niệm nghiệm có thể mở rộng sang trường hợp nghiệm bội.

???+ abstract "Nghiệm bội"
    Nếu đa thức $f(x)$ có nhân tử $(x-\xi)^k$, và $(x-\xi)^{k+1}$ không chia hết $f(x)$, thì $\xi$ được gọi là **nghiệm bội $k$** (root of multiplicity $k$) của $f(x)$. Nếu $k>1$, nghiệm $\xi$ được gọi là **nghiệm bội** (multiple root) của $f(x)$; nếu $k=1$, nghiệm $\xi$ được gọi là **nghiệm đơn** (simple root) của $f(x)$.

???+ note "Định lý"
    Nếu đa thức $f(x)$ trên trường $F$ có các nghiệm (có thể lặp lại) $\xi_1,\cdots,\xi_k$, thì nó tất yếu có nhân tử $(x-\xi_1)\cdots(x-\xi_k)$. Suy ra, nếu đa thức $f(x)$ trên trường $F$ có bậc $n$, thì nó có tối đa $n$ nghiệm (tính cả bội).

??? note "Chứng minh"
    Chỉ cần lưu ý $F[x]$ là miền phân tích duy nhất.

Mặc dù đa thức trên trường thỏa mãn định lý phân tích duy nhất, nhưng không có phương pháp tổng quát nào để xác định một đa thức cho trước có khả quy hay không. Các trường hợp bậc nhỏ tương đối dễ. Chẳng hạn, mọi đa thức bậc nhất đều là đa thức bất khả quy. Trên những trường đặc biệt, mọi đa thức bất khả quy đều là đa thức bậc nhất. Những trường như vậy được gọi là [trường đóng đại số](./field-theory.md#trường-đóng-đại-số). Trên các trường như vậy, mọi đa thức có bậc lớn hơn không đều có nghiệm, do đó bất kỳ đa thức nào có bậc lớn hơn một đều có thể phân tích tiếp. Một ví dụ như vậy là trường số phức $\mathbf C$. Còn trên trường số thực $\mathbf R$, tồn tại đa thức bất khả quy bậc hai; trên trường số hữu tỉ $\mathbf Q$, cấu trúc của đa thức bất khả quy lại càng phức tạp hơn. Trang [Lý thuyết trường](./field-theory.md) có nhiều thảo luận hơn về đa thức trên trường số hữu tỉ và trường hữu hạn.

Các kết luận trên đều nói về đa thức trên trường. Đa thức trên miền nguyên tổng quát hơn thường có thể quy về trường hợp này.

Dưới đây xét vành đa thức $R[x]$ trên miền nguyên phân tích duy nhất $R$. Thực hiện phép toán trực tiếp trong $R[x]$, do hệ số thường không thể thực hiện phép chia nên nhiều phép toán bị hạn chế. Có thể xét mở rộng $R$ lên trường các phân thức $F$ của nó, từ đó xét việc phân tích đa thức $f(x)$ trong $R[x]$ ở trong $F[x]$. Đã biết $F[x]$ là miền phân tích duy nhất, vậy có thể từ phép phân tích của $f(x)$ trong $F[x]$ suy ngược ra phép phân tích trong $R[x]$. May mắn là ý tưởng này luôn khả thi.

???+ note "Bổ đề Gauss"
    Đối với miền phân tích duy nhất $R$ và trường các phân thức $F$ của nó, nếu $f(x)\in R[x]$, thì nếu trong $F[x]$ có $f(x)=A(x)B(x)$, tất yếu tồn tại $s,t\in F$ sao cho $a(x)=sA(x)\in R[x]$, $b(x)=tB(x)\in R[x]$, và $f(x)=a(x)b(x)$. Do đó, nếu $f(x)$ có bậc lớn hơn không bất khả quy trong $R[x]$, thì nó cũng bất khả quy trong $F[x]$.

??? note "Chứng minh"
    Giả sử $f(x)\in R[x]$ khả quy trong $F[x]$, và $f(x)=A(x)B(x)$. Gọi $r_a$ và $r_b$ lần lượt là bội chung nhỏ nhất của mẫu số của tất cả các hệ số trong $A(x)$ và $B(x)$, khi đó $\tilde a(x)=r_aA(x)$ và $\tilde b(x)=r_bB(x)$ đều là đa thức trên $R$. Đặt $r=r_ar_b$, ta có $rf(x)=\tilde a(x)\tilde b(x)$. Nếu $r$ là phần tử khả nghịch trong $R$, thì có thể chọn phép phân tích $f(x)=(r^{-1}\tilde a(x))\tilde b(x)$, hiển nhiên thỏa mãn yêu cầu của bổ đề.
    
    Ngược lại, nếu trong $r$ tồn tại nhân tử bất khả quy $p$, ở đây cần chứng minh có thể giản ước nhân tử này ở cả hai vế của đẳng thức mà vẫn đảm bảo mọi hệ số vẫn nằm trong miền nguyên $R$. Lưu ý rằng $p$ tất yếu cũng là phần tử nguyên tố, do đó $(p)$ là i-đê-an nguyên tố. Lấy modulo $p$ cả hai vế trái và phải của đẳng thức, ta thu được đa thức $0=\bar a(x)\bar b(x)$ trên $(R/(p))[x]$, ở đây $\bar a$ và $\bar b$ là các đa thức sau khi lấy modulo. Vì $R/(p)$ là miền nguyên nên $(R/(p))[x]$ cũng là miền nguyên, do đó có thể giả sử $\bar a(x)=0$. Điều này cho thấy $p$ chia hết toàn bộ hệ số của $\tilde a(x)$. Do đó, có thể giản ước trực tiếp nhân tử $p$ ở cả hai vế.
    
    Theo định nghĩa miền phân tích duy nhất, $r$ có tối đa hữu hạn nhân tử bất khả quy như vậy, nên sau hữu hạn lần giản ước chúng sẽ chuyển về trường hợp $r$ là phần tử khả nghịch trong $R$. Bổ đề được chứng minh.

???+ note "Hệ quả"
    Đối với miền phân tích duy nhất $R$ và trường các phân thức $F$ của nó, nếu $f(x)\in R[x]$ và mọi hệ số của $f(x)$ nguyên tố cùng nhau (tức ước chung lớn nhất là phần tử đơn vị trong $R$), thì $f(x)$ bất khả quy trong $R[x]$ khi và chỉ khi $f(x)$ bất khả quy trong $F[x]$.

Nói cách khác, mọi phần tử bất khả quy trong vành đa thức hệ số nguyên $\mathbf Z[x]$ đều là phần tử bất khả quy trong $\mathbf Q[x]$. Một phương pháp hiệu quả để xác định đa thức hệ số nguyên có bất khả quy hay không là tiêu chuẩn Eisenstein. Theo bổ đề Gauss, nó cũng cung cấp phương pháp xác định đa thức hệ số hữu tỉ có bất khả quy hay không.

???+ note "Tiêu chuẩn Eisenstein"
    Giả sử đa thức hệ số nguyên bậc $n$ là $f(x)=a_0+a_1x+\cdots+a_{n-1}x^{n-1}+a_nx^n$, nếu tồn tại số nguyên tố $p$ thỏa mãn $p\mid a_i$ với mọi $i=0,1,\cdots,n-1$, đồng thời $p$ không chia hết $a_n$ và $p^2$ không chia hết $a_0$, thì đa thức $f(x)$ bất khả quy trên trường số hữu tỉ $\mathbf Q$. Nếu $\gcd(a_0,a_1,\cdots,a_n)=1$, thì đa thức $f(x)$ cũng bất khả quy trên vành số nguyên $\mathbf Z$.

??? note "Chứng minh"
    Sử dụng bổ đề Gauss ta biết rằng nếu đa thức $f(x)$ khả quy trên trường số hữu tỉ $\mathbf Q$, thì nó cũng khả quy trên vành số nguyên $\mathbf Z$. Giả sử $f(x)=b(x)c(x)$ là phép phân tích của nó trong $\mathbf Z[x]$. Lấy modulo số nguyên tố $p$ cả hai vế của đẳng thức, ta thu được phép phân tích trong $\mathbf F_p[x]$ là $\overline{f}(x)=\overline{b}(x)\overline{c}(x)$. Nhưng điều kiện của định lý chỉ ra rằng $\overline{f}(x)=x^n$, nên tất yếu tồn tại số nguyên $m$ sao cho $\overline b(x)=x^m$ và $\overline c(x)=x^{n-m}$, trong đó $0<m<n$. Do đó, các hệ số tự do $b_0$ và $c_0$ của các nhân tử $b(x)$ và $c(x)$ đều là bội của $p$. Vì vậy, hệ số tự do $a_0=b_0c_0$ của $f(x)$ tất yếu là bội của $p^2$. Điều này mâu thuẫn với điều kiện đã cho.

??? example "Ví dụ"
    1.  Đa thức $x^3-2$ bất khả quy trong $\mathbf Q[x]$. Chỉ cần áp dụng tiêu chuẩn Eisenstein với $p=2$.
    2.  Đa thức $x^4+1$ bất khả quy trong $\mathbf Q[x]$. Nếu không, $(x+1)^4+1=x^4+4x^3+6x^2+4x+2$ cũng khả quy. Tuy nhiên, áp dụng tiêu chuẩn Eisenstein với $p=2$ cho thấy đa thức sau bất khả quy.

Đối với miền phân tích duy nhất $R$, vì vành đa thức trên trường các phân thức $F$ tương ứng là miền phân tích duy nhất, còn bổ đề Gauss chỉ ra phép phân tích của đa thức trên trường các phân thức $F$ và đa thức trên miền nguyên $R$ ban đầu tương ứng qua lại với nhau, nên $R[x]$ cũng là miền phân tích duy nhất. Vì vậy, ta có định lý sau:

???+ note "Định lý"
    Vành đa thức $R[x]$ là miền phân tích duy nhất khi và chỉ khi $R$ là miền phân tích duy nhất.

Ở đây $\mathbf Z[x]$ cung cấp ví dụ về miền phân tích duy nhất nhưng không nhất thiết là miền i-đê-an chính. Chẳng hạn, trong $\mathbf Z[x]$, $(2,x)$ không phải là i-đê-an chính.

Có nhiều cách để mở rộng vành đa thức lên tập hợp lớn hơn. Ví dụ, đối với vành đa thức $R[x]$ trên miền nguyên, có thể mở rộng nó lên trường các phân thức của nó, ký hiệu là $R(x)$. Trường các phân thức này thường được gọi là **trường phân thức hữu tỉ** (field of rational fractions), dạng cơ bản của các phần tử trong đó là $\dfrac{f(x)}{g(x)}$, ở đây $f(x)$ và $g(x)$ đều là đa thức.

### Vành đa thức nhiều biến

Vành đa thức có thể được mở rộng sang trường hợp chứa nhiều biến hình thức. Đối với vành giao hoán có đơn vị $R$, có thể định nghĩa vành đa thức trên $R$, tức là vành đa thức một biến $R[x]$. Tiếp theo, có thể định nghĩa vành đa thức trên $R[x]$ là $R[x][y]$, nó có thể được xem là vành đa thức hai biến $R[x,y]$ trên $R$. Từ đó, có thể quy nạp định nghĩa vành đa thức $k$ biến $R[x_1,\cdots,x_k]$ trên $R$. Khi $R$ là miền nguyên, mọi vành đa thức nhiều biến trên nó đều là miền nguyên; tương tự, tính chất miền phân tích duy nhất cũng có thể truyền sang mọi vành đa thức nhiều biến.

### Vành chuỗi lũy thừa hình thức

Cũng có thể xét trường hợp trong tổng hình thức có thể có tùy ý nhiều hạng tử có hệ số khác không. **Chuỗi lũy thừa hình thức** (formal power series) trên vành giao hoán có đơn vị $R$ được định nghĩa là

$$
\sum_{k=0}^\infty a_kx^k=a_0+a_1x+a_2x^2+\cdots.
$$

Mô phỏng theo vành đa thức $R[x]$, có thể định nghĩa phép cộng và phép nhân giữa các chuỗi lũy thừa. Hơn nữa, chuỗi lũy thừa hình thức lúc này cũng lập thành một vành, ký hiệu là $R[[x]]$. Chuỗi lũy thừa hình thức ở đây không cần xét tính hội tụ hay phân kỳ của nó, vì thực tế mỗi chuỗi lũy thừa hình thức chỉ là dãy hệ số của nó, chứ không gán thêm cấu trúc tôpô nào.

Cấu trúc của vành chuỗi lũy thừa hình thức rất thú vị. Trong vành đa thức trên miền nguyên, phần tử khả nghịch chỉ có thể là hằng số. Nhưng trong vành chuỗi lũy thừa hình thức, lại có thể có

$$
(1-x)^{-1}=\sum_{k=0}^\infty x^k=1+x+x^2+\cdots.
$$

Hiện tượng này là phổ quát. Chỉ cần hệ số tự do $a_0$ của một chuỗi lũy thừa hình thức là phần tử khả nghịch trong $R$, thì nhất định $\sum_{k=0}^\infty a_kx^k$ cũng khả nghịch. Đó là vì nếu đặt

$$
\left(\sum_{k=0}^\infty a_kx^k\right)\left(\sum_{k=0}^\infty b_kx^k\right)=1,
$$

thì bằng cách lập hệ phương trình mà các hệ số cần thỏa mãn, có thể tính đệ quy ra biểu thức của $b_k$, trong đó chỉ liên quan đến nghịch đảo của $a_0$.

Trên vành chuỗi lũy thừa hình thức có thể định nghĩa nhiều phép toán khác nhau, chẳng hạn như lấy nghịch đảo, phép chia, nghịch đảo hợp, đạo hàm hình thức, hàm sơ cấp, v.v., xem chi tiết tại [Giới thiệu kỹ thuật đa thức](../poly/intro.md).

### Vành chuỗi Laurent hình thức

Vành chuỗi lũy thừa hình thức còn có thể tiếp tục mở rộng, sao cho nó cho phép các hạng tử bậc âm. **Chuỗi Laurent hình thức** (formal Laurent series) trên vành giao hoán có đơn vị $R$ được định nghĩa là

$$
\sum_{k=N}^\infty a_kx^k,
$$

ở đây $N\in\mathbf Z$. Do đó, chuỗi Laurent hình thức có thể có hữu hạn hạng tử bậc âm. Mở rộng phép cộng và phép nhân trước đó sang chuỗi Laurent hình thức, sẽ thu được vành chuỗi Laurent hình thức, ký hiệu là $R((x))$. Nếu $F$ là trường, thì $F((x))$ cũng là trường.

Vành chuỗi Laurent hình thức có ứng dụng trong [Nghịch đảo Lagrange](../poly/lagrange-inversion.md).

## Định lý thặng dư Trung Hoa

Đọc thêm: [Định lý thặng dư Trung Hoa](../number-theory/crt.md)

Trong số học, Định lý thặng dư Trung Hoa thường được dùng để giải hệ phương trình đồng dư số học. Đối với vành giao hoán có đơn vị tổng quát, cũng có thể thiết lập Định lý thặng dư Trung Hoa. Mỗi phương trình đồng dư tương đương với việc chỉ định ảnh của ẩn số trong một vành thương nào đó, khi đó Định lý thặng dư Trung Hoa trong vành giao hoán có đơn vị tương đương với việc xác định phần tử trong vành thông qua các ảnh trong những vành thương này.

Thảo luận này có thể chuyển sang ngôn ngữ hình thức. Đối với vành giao hoán khác không có đơn vị $R$ và các i-đê-an $I_1,\cdots,I_n$ của nó, xét đồng cấu vành $\varphi:R\rightarrow R/I_1\times \cdots\times R/I_n$, ánh xạ $r$ tới $(r+I_1,\cdots,r+I_n)$. Trong đó, $r+I_i$ là lớp kề, còn $\times$ biểu thị tích trực tiếp của vành:

???+ abstract "Tích trực tiếp"
    Đối với các vành $R_1$ và $R_2$, trên tích trực tiếp $R_1\times R_2$ của hai nhóm cộng có thể định nghĩa phép nhân là nhân từng thành phần tương ứng, khi đó $R_1\times R_2$ trở thành một vành, gọi là **tích trực tiếp** (direct product) của vành $R_1$ và $R_2$, vẫn ký hiệu là $R_1\times R_2$.

Hạt nhân của đồng cấu $\varphi$ là $\ker\varphi=I_1\cap\cdots\cap I_n$. Câu hỏi mà Định lý thặng dư Trung Hoa cần trả lời là trong điều kiện nào thì ánh xạ như vậy là toàn ánh.

Trong trường hợp số học, để định lý đúng thì các modulo cần phải nguyên tố cùng nhau. Điều kiện này có thể mở rộng sang trường hợp lý thuyết vành.

???+ abstract "Nguyên tố cùng nhau"
    Giả sử vành $R$ có các i-đê-an $I$ và $J$, nếu $I+J=R$, thì $I$ và $J$ được gọi là **nguyên tố cùng nhau** (comaximal).

Đối với trường hợp vành có đơn vị, nếu xét các i-đê-an chính $(a)$ và $(b)$, điều kiện này tương đương với việc tồn tại $x,y\in R$ sao cho $ax+by=1$, điều này tương tự như định lý Bézout khi các số nguyên nguyên tố cùng nhau. Sử dụng định nghĩa này, có thể mô phỏng hoàn toàn trường hợp vành số nguyên để thiết lập **Định lý thặng dư Trung Hoa** (Chinese remainder theorem) trên vành giao hoán có đơn vị.

???+ note "Định lý thặng dư Trung Hoa"
    Giả sử vành giao hoán khác không có đơn vị $R$ có các i-đê-an $I_1,\cdots,I_n$. Nếu chúng đôi một nguyên tố cùng nhau, thì đồng cấu vành $\varphi$ định nghĩa ở trên là toàn ánh, hạt nhân của nó bằng tích của các i-đê-an này $\ker\varphi=I_1\cap\cdots\cap I_n=I_1\cdots I_n$, do đó,
    
    $$
    R/(I_1\cdots I_n)=R/(I_1\cap\cdots\cap I_n)\cong R/I_1\times\cdots\times R/I_n.
    $$

??? note "Chứng minh"
    Nội dung định lý rất phong phú, nhưng kết luận thực sự cần chứng minh chỉ có hai điều, đó là $\varphi$ là toàn ánh và $I_1\cap\cdots\cap I_n=I_1\cdots I_n$. Điểm mấu chốt là tận dụng tốt điều kiện nguyên tố cùng nhau.
    
    Trước tiên chứng minh trường hợp $n=2$. Vì các i-đê-an $I_1$ và $I_2$ nguyên tố cùng nhau, tức $I_1+I_2=R$, nên phần tử đơn vị $1$ trong $R$ có thể viết dưới dạng $a_1+a_2$, trong đó $a_i\in I_i$. Vì $a_1\in I_1$ và $a_1=1-a_2\in 1+I_2$, nên $\varphi(a_1)=(I_1,1+I_2)$; tương tự, $\varphi(a_2)=(1+I_1,I_2)$. Do đó, $(\varphi(a_2),\varphi(a_1))$ đóng vai trò tương tự như «cơ sở» trong không gian vectơ. Vì vậy, với mọi ảnh $(r_1+I_1,r_2+I_2)$, đều có thể tìm được nghịch ảnh dưới đồng cấu $\varphi$ là $r_1a_2+r_2a_1$. Điều này chứng tỏ $\varphi$ là toàn ánh.
    
    Cần chứng minh thêm $I_1\cap I_2=I_1I_2$. Đối với vành tổng quát luôn có $I_1I_2\subseteq I_1\cap I_2$, mấu chốt nằm ở chiều ngược lại. Với mọi $r\in I_1\cap I_2$, đều có $r=r(a_1+a_2)=ra_1+ra_2\in I_1I_2$. Do đó cũng đúng là $I_1\cap I_2\subseteq I_1I_2$. Vậy điều phải chứng minh được hoàn tất.
    
    Đối với trường hợp $n>2$, cần sử dụng quy nạp toán học. Điểm mấu chốt của bước quy nạp là chứng minh rằng đối với các i-đê-an đôi một nguyên tố cùng nhau $I_1,\cdots,I_n$ thì luôn có i-đê-an $I_1$ và $I_2\cdots I_n$ nguyên tố cùng nhau. Vì $I_1$ nguyên tố cùng nhau với từng $I_2,\cdots,I_n$, nên với mỗi $i=2,\cdots,n$ đều tồn tại $a_i\in I_1$ và $b_i\in I_i$ sao cho $1=a_i+b_i$. Do đó, ta có $1=(a_2+b_2)\cdots(a_n+b_n)$. Vì vậy, $1\in (b_2\cdots b_n)+I_1\subseteq I_1+(I_2\cdots I_n)$. Điều này chứng tỏ các i-đê-an $I_1$ và $I_2\cdots I_n$ nguyên tố cùng nhau.

### Ứng dụng: Công thức nội suy Lagrange

Đọc thêm: [Nội suy Lagrange](../numerical/interp.md#phương-pháp-nội-suy-lagrange), [Nội suy đa thức nhanh](../poly/multipoint-eval-interpolation.md#nội-suy-nhanh-đa-thức)

Bài toán nội suy (interpolation) là: cho một dãy các cặp điểm giá trị $\{(x_i,y_i)\}_{i=1}^n$, tìm đa thức $f(x)$ trên trường $F$ sao cho $f(x_i)=y_i$ đúng với mọi $i=1,\cdots,n$. Đương nhiên giả sử mọi $x_i$ đôi một khác nhau. Công thức nội suy Lagrange đưa ra nghiệm tổng quát cho lớp bài toán này.

Đối với đa thức $f(x)$ trên trường $F$, điều kiện $f(x_i)=y_i$ tương đương với việc $x_i$ là một nghiệm của đa thức $f(x)-y_i$, do đó tương đương với $(x-x_i)\mid(f(x)-y_i)$, tức là $f(x)\equiv y_i\pmod{x-x_i}$. Vì vậy, bài toán nội suy tương đương với việc giải hệ phương trình đồng dư

$$
\begin{cases}
f(x)\equiv y_1&\pmod{x-x_1},\\
f(x)\equiv y_2&\pmod{x-x_2},\\
\cdots\\
f(x)\equiv y_n&\pmod{x-x_n}.
\end{cases}
$$

Các đa thức bậc nhất $\{x-x_i\}_{i=1}^n$ này đôi một nguyên tố cùng nhau. Theo Định lý thặng dư Trung Hoa, nghiệm của bài toán phải có dạng

$$
f(x)=\sum_{i=1}^ny_iM_i(x),
$$

ở đây $M_i(x)=m_i(x)\prod_{j\neq i}(x-x_j)$ và $M_i(x)\equiv 1\pmod{x-x_i}$. Theo tính tương đương suy ra ở trên, điều này tương đương với $M_i(x_i)=1$, tức là

$$
m_i(x_i)\prod_{j\neq i}(x_i-x_j) = 1.
$$

Có thể chọn $m_i(x)$ là đa thức hằng, tức là

$$
m_i(x) = \frac{1}{\prod_{j\neq i}(x_i-x_j)}.
$$

Từ đó, thu được công thức nội suy Lagrange

$$
f(x)=\sum_{i=1}^ny_i\frac{\prod_{j\neq i}(x-x_j)}{\prod_{j\neq i}(x_i-x_j)}.
$$

Tổng quát hơn, mở rộng phương pháp này còn có thể dẫn xuất ra [công thức nội suy Hermite](https://en.wikipedia.org/wiki/Hermite_interpolation), cho phép ràng buộc giá trị của một số đạo hàm của đa thức tại các điểm.

### Ứng dụng: Nhóm nhân các lớp đồng dư số nguyên

Đọc thêm: [Căn nguyên thủy](../number-theory/primitive-root.md), [Định lý cơ bản của nhóm Abel hữu hạn sinh](./group-theory.md#định-lý-phân-loại)

Như một ứng dụng của Định lý thặng dư Trung Hoa và các nội dung liên quan đến lý thuyết nhóm, ở đây thảo luận cấu trúc của nhóm nhân số nguyên modulo $n$. Mục này lược bỏ ký hiệu gạch ngang của lớp đồng dư.

**Nhóm nhân số nguyên modulo $n$** (multiplicative group of integers modulo $n$) chỉ $(\mathbf Z/n\mathbf Z)^\times$, tức là nhóm nhân của các phần tử khả nghịch trong vành thương $\mathbf Z/n\mathbf Z$ (còn gọi là nhóm đơn vị). Cấp của nhóm $(\mathbf Z/n\mathbf Z)^\times$ là $\varphi(n)$, vì điều kiện cần và đủ để tồn tại nghịch đảo chính là nguyên tố cùng nhau với $n$. Ở đây $\varphi(n)$ là [hàm Euler](../number-theory/euler-totient.md). Hơn nữa, nhóm $(\mathbf Z/n\mathbf Z)^\times$ luôn là nhóm Abel.

Theo Định lý cơ bản của số học, modulo $n$ có thể được phân tích thành tích lũy thừa của các số nguyên tố khác nhau:

$$
n=p_1^{\alpha_1}\cdots p_s^{\alpha_s}.
$$

Dễ kiểm tra rằng đối với các i-đê-an của vành số nguyên, điều kiện các i-đê-an nguyên tố cùng nhau tương đương với việc các phần tử sinh của i-đê-an nguyên tố cùng nhau. Vì vậy, áp dụng Định lý thặng dư Trung Hoa có thể thu được

$$
\mathbf Z/n\mathbf Z\cong\mathbf Z/p_1^{\alpha_1}\mathbf Z\times\cdots\times\mathbf Z/p_s^{\alpha_s}\mathbf Z.
$$

Đẳng cấu vành đồng nghĩa với việc cấu trúc nhân tương ứng cũng đẳng cấu, nên

$$
(\mathbf Z/n\mathbf Z)^\times\cong(\mathbf Z/p_1^{\alpha_1}\mathbf Z)^\times\times\cdots\times(\mathbf Z/p_s^{\alpha_s}\mathbf Z)^\times.
$$

Điều này cho thấy $\varphi(n)=\varphi(p_1^{\alpha_1})\cdots\varphi(p_s^{\alpha_s})$, tức là hàm Euler là hàm nhân tính.

Do đó, để nghiên cứu trường hợp modulo tổng quát, chỉ cần xét trường hợp lũy thừa số nguyên tố $p^k$ làm modulo là đủ. Đối với trường hợp lũy thừa số nguyên tố, cần xét riêng hai trường hợp là $p=2$ và $p$ là số nguyên tố lẻ:

-   Đối với trường hợp $p=2$, kiểm tra trực tiếp cho thấy $(\mathbf Z/2\mathbf Z)^\times\cong C_1$ và $(\mathbf Z/4\mathbf Z)^\times\cong C_2$. Đối với trường hợp $k\ge3$, ta có $(\mathbf Z/2^k\mathbf Z)^\times\cong C_2\times C_{2^{k-2}}$.

    ??? note "Chứng minh"
        Tính toán trực tiếp bằng định lý nhị thức ta biết được
        
        $$
        \begin{aligned}
        5^{2^{k-2}}=(1+2^2)^{2^{k-2}}&\equiv 1\pmod {2^k},\\
        5^{2^{k-3}}=(1+2^2)^{2^{k-3}}&\equiv 1+2^{k-1}\pmod {2^k}.
        \end{aligned}
        $$
        
        Vì vậy, $5$ là phần tử cấp $2^{k-2}$ trong $(\mathbf Z/2^k\mathbf Z)^\times$. Đồng thời, $-1$ và $5^{2^{k-3}}$ là hai phần tử cấp hai khác nhau, nên $-1\notin\langle 5\rangle$. Do đó, giao của $\langle-1\rangle$ và $\langle 5\rangle$ là tầm thường, nên theo đặc trưng tích trực tiếp của nhóm ta biết
        
        $$
        (\mathbf Z/2^k\mathbf Z)^\times\cong\langle-1\rangle\times\langle 5\rangle\cong C_2\times C_{2^{k-2}}.
        $$
-   Đối với trường hợp $p$ là số nguyên tố lẻ, có thể chứng minh $(\mathbf Z/p^k\mathbf Z)^\times$ đẳng cấu với nhóm cyclic $C_{\varphi(p^k)}$.

    ??? note "Chứng minh"
        Để chứng minh $(\mathbf Z/p^k\mathbf Z)^\times$ là nhóm cyclic, sử dụng Định lý cơ bản của nhóm Abel hữu hạn ta biết chỉ cần chứng minh mọi nhóm con Sylow $q$ của nó đều là nhóm cyclic. Trước hết, đối với nhóm con Sylow $p$, tính toán trực tiếp cho thấy
        
        $$
        \begin{aligned}
        (1+p)^{p^{k-1}} &\equiv 1\pmod{p^k},\\
        (1+p)^{p^{k-2}} &\equiv 1+p^{k-1}\pmod{p^k}.
        \end{aligned}
        $$
        
        Do đó, $(1+p)$ là phần tử cấp $p^{k-1}$. Nói cách khác, nhóm con Sylow $p$ duy nhất của $(\mathbf Z/p^k\mathbf Z)^\times$ là nhóm cyclic $\langle 1+p\rangle$.
        
        Đối với các nhóm con Sylow $q$ khác ($q\neq p$), có thể đưa về trường hợp $k=1$ thông qua đồng cấu nhóm. Xét đồng cấu nhóm $\varphi:(\mathbf Z/p^k\mathbf Z)^\times\rightarrow(\mathbf Z/p\mathbf Z)^\times$, ánh xạ lớp kề $r+p^k\mathbf Z$ tới lớp kề $r+p\mathbf Z$. Kích thước hạt nhân của ánh xạ này là $p^{k-1}$, nên khi hạn chế ánh xạ $\varphi$ lên nhóm con Sylow $q$ ($q\neq p$) của $(\mathbf Z/p^k\mathbf Z)^\times$, hạt nhân của ánh xạ sau khi hạn chế đều tầm thường, vì vậy nhóm con Sylow $q$ này đẳng cấu với ảnh của ánh xạ, tức nhóm con Sylow $q$ của $(\mathbf Z/p\mathbf Z)^\times$. Do đó, chỉ cần chứng minh mọi nhóm con Sylow $q$ của $(\mathbf Z/p\mathbf Z)^\times$ đều là nhóm cyclic là đủ.
        
        Cuối cùng, chứng minh mọi nhóm con Sylow $q$ của $(\mathbf Z/p\mathbf Z)^\times$ đều là nhóm cyclic. Vì $(\mathbf Z/p\mathbf Z)^\times$ là nhóm Abel hữu hạn, có thể phân tích nó theo các nhân tử bất biến thành
        
        $$
        C_{n_1}\times\cdots\times C_{n_r}.
        $$
        
        Ở đây, $n_1\mid n_2\mid \cdots \mid n_r$. Do đó, trong mỗi nhân tử tích trực tiếp đều có $n_1$ phần tử có cấp chia hết $n_1$. Nếu $r>1$, thì tất yếu có nhiều hơn hẳn $n_1$ phần tử thỏa mãn phương trình $x^{n_1}=1$. Tuy nhiên, $\mathbf Z/p\mathbf Z$ là trường, mà đa thức bậc $n_1$ trên trường có tối đa $n_1$ nghiệm, nên $r=1$. Nói cách khác, $(\mathbf Z/p\mathbf Z)^\times\cong C_{p-1}$.
        
        Như vậy đã chứng minh $(\mathbf Z/p^k\mathbf Z)^\times\cong C_{p^{k-1}}\times C_{p-1}\cong C_{\varphi(p^{k})}$.

Cấu trúc của nhóm nhân trong trường hợp modulo tổng quát cũng theo đó mà được xác định. Từ các kết quả hiện có có thể biết nhóm nhân số nguyên modulo $n$ là nhóm cyclic khi và chỉ khi modulo $n$ nhận các giá trị

$$
1,2,4,p^k,2p^k
$$

trong đó $p$ là số nguyên tố lẻ; nếu không, nhóm nhân số nguyên modulo $n$ nhất định có nhóm con $C_2\times C_2$, không thể là nhóm cyclic. Khi nhóm nhân là nhóm cyclic, phần tử sinh của nhóm nhân được gọi là **căn nguyên thủy** (primitive root) của modulo đó. Vì vậy, định lý ở đây chính là điều kiện cần và đủ để tồn tại căn nguyên thủy.

Tất nhiên, việc phân tích cấu trúc nhóm nhân hàm chứa nhiều thông tin hơn cả điều kiện tồn tại căn nguyên thủy. Nó phản ánh rõ ràng cấp của các phần tử khác nhau trong nhóm nhân. Trong nhóm $(\mathbf Z/n\mathbf Z)^\times$, phần tử $x$ thỏa mãn $x^k=1$, tức nghiệm của phương trình đồng dư $x^k\equiv 1\pmod n$, được gọi là **căn đơn vị bậc $k$ modulo $n$** ($k$-th root of unity modulo $n$); phần tử có cấp đúng bằng $k$ được gọi là **căn nguyên thủy đơn vị bậc $k$ modulo $n$** (primitive $k$-th root of unity modulo $n$). Sử dụng cấu trúc của nhóm nhân, sự tồn tại và số lượng của các căn đơn vị này đều có thể được tính toán chính xác. Cuối cùng, bội chung nhỏ nhất của cấp của tất cả các phần tử trong nhóm $(\mathbf Z/n\mathbf Z)^\times$, tức số nguyên dương $k$ nhỏ nhất thỏa mãn $x^k=1$ với mọi $x\in (\mathbf Z/n\mathbf Z)^\times$, biểu diễn dưới dạng hàm của $n$, chính là [hàm Carmichael](../number-theory/primitive-root.md#hàm-carmichael). Hàng loạt tính chất của nó đều có thể thu được từ cấu trúc của nhóm nhân.

## Tài liệu tham khảo và chú thích

-   Dummit, D.S. and Foote, R.M. (2004) Abstract Algebra. 3rd Edition, John Wiley & Sons, Inc.
-   [Quadratic integer - Wikipedia](https://en.wikipedia.org/wiki/Quadratic_integer)
-   [Formal power series - Wikipedia](https://en.wikipedia.org/wiki/Formal_power_series)
-   [Multiplicative group of integers modulo $n$- Wikipedia](https://en.wikipedia.org/wiki/Multiplicative_group_of_integers_modulo_n)

[^ideal-history]: <https://en.wikipedia.org/wiki/Ideal_(ring_theory)#History>

[^simple-ring]: Tương tự trường hợp của nhóm, vành như vậy được gọi là **vành đơn** (simple ring). Vành đơn giao hoán chỉ có thể là trường, còn trường hợp vành đơn không giao hoán phức tạp hơn nhiều.

[^gcd-domain]: Miền nguyên có tồn tại ước chung lớn nhất được gọi là [miền GCD](https://en.wikipedia.org/wiki/GCD_domain).

[^ring-theory-history]: Lịch sử tóm tắt của lý thuyết vành có thể xem tại [đây](https://mathshistory.st-andrews.ac.uk/HistTopics/Ring_theory/).
