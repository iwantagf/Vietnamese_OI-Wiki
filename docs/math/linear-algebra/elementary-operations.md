## Ma trận sơ cấp

Ba loại ma trận vuông sau đây được gọi là ma trận sơ cấp.

### Ma trận nhân

Ma trận nhân là một loại ma trận đường chéo đặc biệt.

$$
D_i(k)=\operatorname{diag}\{1,\cdots,1,k,1,\cdots,1\}
$$

biểu thị một ma trận đường chéo có phần tử thứ $i$ trên đường chéo chính là $k$, với quy định $k$ không thể bằng $0$, và tất cả các phần tử còn lại đều bằng $1$.

Đặc biệt, khi $k$ bằng $1$, $D_i(1)$ chính là ma trận đơn vị $I$.

### Ma trận đổi chỗ

Ma trận đổi chỗ là một loại ma trận đối xứng đặc biệt.

$$
P_{ij}=\begin{pmatrix}
I_{i-1} &  &  &  & \\
 & 0 &  & 1 & \\
 &  & I_{j-i-1} &  & \\
 & 1 &  & 0 & \\
 &  &  &  & I_{n-j}\\
\end{pmatrix}
$$

Các phần tử của ma trận đổi chỗ chỉ gồm $1$ và $0$. Trên đường chéo chính, các phần tử còn lại đều bằng $1$, chỉ có phần tử thứ $i$ và phần tử thứ $j$ bằng $0$, còn hai phần tử ở hàng $i$ cột $j$ và hàng $j$ cột $i$ bằng $1$.

Ma trận đổi chỗ yêu cầu $i$ và $j$ không được bằng nhau.

### Ma trận cộng bội

Ma trận cộng bội được tạo ra từ ma trận đơn vị $I$ bằng cách đặt phần tử ở hàng $i$ cột $j$ bằng $k$.

$$
T_{ij}(k)=\begin{pmatrix}
1 &  &  &  &  &  & \\
 & \ddots &  &  &  &  & \\
 &  & 1 & \cdots & k &  & \\
 &  &  & \ddots & \vdots &  & \\
 &  &  &  & 1 &  & \\
 &  &  &  &  & \ddots & \\
 &  &  &  &  &  & 1\\
\end{pmatrix}
$$

Ma trận cộng bội yêu cầu $i$ và $j$ không được bằng nhau. Nếu $k$ bằng $0$, thì $T_{ij}(0)$ suy biến thành ma trận đơn vị $I$.

Ma trận cộng bội là một loại ma trận tam giác trên hoặc ma trận tam giác dưới.

### Định thức của ma trận sơ cấp

Ba loại ma trận sơ cấp có định thức là:

$$
|D_i(k)|=k
$$

$$
|P_{ij}|=-1
$$

$$
|T_{ij}(k)|=1
$$

Vì định thức của tích các ma trận vuông bằng tích các định thức, nên nhờ tính tương đương giữa phép biến đổi sơ cấp và phép nhân ma trận được trình bày dưới đây, tính chất này của ma trận sơ cấp có thể được dùng để tính định thức.

## Phép biến đổi sơ cấp

Không chỉ giới hạn ở ma trận vuông, đối với một ma trận $A$ tổng quát, ta có thể thực hiện các phép biến đổi sơ cấp theo hàng và phép biến đổi sơ cấp theo cột, gọi chung là phép biến đổi sơ cấp.

Phép biến đổi sơ cấp theo hàng cũng giống như phép biến đổi sơ cấp theo cột, đều có 3 loại: nhân (multiplication), đổi chỗ (switching), cộng bội (addition). Dưới đây giới thiệu trước phép biến đổi sơ cấp theo hàng:

-   Nhân hàng thứ $i$ với số khác không $k$: $B\mapsto D_i(k)B$.
-   Đổi chỗ hàng thứ $i$ và hàng thứ $j$: $B\mapsto P_{ij}B$.
-   Nhân hàng thứ $j$ với $k$ rồi cộng vào hàng thứ $i$: $B\mapsto T_{ij}(k)B$.

Thay "hàng" trong các thao tác trên thành "cột", ta thu được phép biến đổi sơ cấp theo cột.

Trong các phép biến đổi sơ cấp, phép đổi chỗ có thể được thực hiện thông qua phép nhân và phép cộng bội. Hiển nhiên, phép cộng bội không thể được thực hiện thông qua phép nhân và phép đổi chỗ. Nhờ kiến thức về định thức, cũng như tính tương đương giữa phép biến đổi sơ cấp và phép nhân ma trận ở phần sau, ta cũng có thể chứng minh phép nhân không thể được thực hiện thông qua phép cộng bội và phép đổi chỗ.

Do đó, so với phép đổi chỗ, phép nhân và phép cộng bội là những thao tác bản chất hơn. Phép đổi chỗ là thao tác phụ trợ được đưa vào để đảm bảo thứ tự khử trong phương pháp khử.

## Phép biến đổi sơ cấp và phép nhân ma trận

Có thể thấy, cả ba loại ma trận sơ cấp đều là kết quả của việc thực hiện một phép biến đổi tương ứng lên ma trận đơn vị $I$. Trong phần biến đổi tuyến tính ở sau sẽ chỉ ra rằng giữa biến đổi tuyến tính và ma trận có mối quan hệ tương ứng, tương tự như mối quan hệ ở đây.

Bất kể ma trận $A$ có phải là ma trận vuông hay không, việc thực hiện phép biến đổi sơ cấp theo hàng lên ma trận $A$ tương đương với việc nhân bên trái ma trận $A$ với một ma trận sơ cấp. Việc thực hiện phép biến đổi sơ cấp theo cột lên ma trận $A$ tương đương với việc nhân bên phải ma trận $A$ với một ma trận sơ cấp.

### Thao tác nhân

Nhân bên trái với một ma trận nhân $D_i(k)$ tương đương với việc nhân hàng thứ $i$ lên $k$ lần. Nhân bên phải với một ma trận nhân $D_i(k)$ tương đương với việc nhân cột thứ $i$ lên $k$ lần.

Ma trận đường chéo nhân với ma trận đường chéo vẫn cho ra ma trận đường chéo; đối với phép nhân ma trận đường chéo, ta nhân các phần tử tương ứng trên đường chéo chính với nhau. Vì ma trận đơn vị là trường hợp đặc biệt của ma trận nhân, và ma trận nhân yêu cầu $k$ khác $0$, có thể thấy rằng chỉ cần mọi phần tử trên đường chéo chính của ma trận đường chéo đều khác $0$, thì nó có thể được tách thành tích của các ma trận nhân.

Đối với ma trận đường chéo tổng quát, bất kể phần tử có bằng $0$ hay không, cũng có kết luận tương ứng. Nhân bên trái với ma trận đường chéo tương đương với việc nhân các hàng tương ứng lên một số lần, hệ số nhân chính là phần tử tương ứng trên đường chéo chính của ma trận đường chéo đó. Nhân bên phải với ma trận đường chéo sẽ thực hiện thao tác tương tự lên các cột tương ứng.

Vì định thức của ma trận nhân $D_i(k)$ là $k$, sau khi thực hiện thao tác nhân lên hàng hoặc cột của một ma trận vuông, định thức của nó trở thành $k$ lần định thức ban đầu. Định thức của ma trận đường chéo bằng tích các phần tử trên đường chéo chính.

Phép nhân các ma trận nhân có tính giao hoán, phép nhân các ma trận đường chéo cũng có tính giao hoán; khi phép nhân chỉ gồm các ma trận đường chéo, thứ tự có thể sắp xếp tùy ý.

Thao tác nhân tương ứng với ma trận đơn vị là giữ nguyên ma trận $A$ không đổi, trong ứng dụng thực tế không thực hiện thao tác như vậy.

### Thao tác đổi chỗ

Nhân bên trái với một ma trận đổi chỗ $P_{ij}$ tương đương với việc đổi chỗ hàng thứ $i$ và hàng thứ $j$. Nhân bên phải với một ma trận đổi chỗ $P_{ij}$ tương đương với việc đổi chỗ cột thứ $i$ và cột thứ $j$.

Tương tự như mối quan hệ giữa ma trận nhân và ma trận đường chéo, ở đây ta đưa vào khái niệm ma trận hoán vị. Ma trận hoán vị là một ma trận vuông mà mỗi hàng và mỗi cột đều có đúng một phần tử $1$, các vị trí còn lại đều là $0$. Ma trận đơn vị $I$ cũng là một ma trận hoán vị đặc biệt.

Ma trận hoán vị có thể thu được bằng cách hoán vị các hàng của ma trận đơn vị $I$, hoặc cũng có thể thu được bằng cách hoán vị các cột của ma trận đơn vị $I$. Bản thân ma trận đơn vị $I$ tương ứng với phép biến đổi đồng nhất.

Nhân bên trái với ma trận hoán vị tương đương với việc hoán vị các hàng của ma trận ban đầu, còn nhân bên phải tương đương với việc hoán vị các cột; cách hoán vị trùng khớp với phép hoán vị đã thực hiện trên các hàng hoặc cột của ma trận đơn vị $I$.

Ma trận hoán vị tương ứng hoàn toàn với phép hoán vị, và nhóm nhân tạo bởi các ma trận hoán vị đẳng cấu với nhóm hoán vị. Theo định lý, trong trường hợp phép biến đổi đồng nhất được coi là tích của không phép đổi chỗ, mọi phép hoán vị đều có thể tách thành tích của các phép đổi chỗ, do đó mọi ma trận hoán vị cũng có thể tách thành tích của các ma trận đổi chỗ.

Vì định thức của ma trận đổi chỗ là $-1$, sau khi đổi chỗ hai hàng hoặc hai cột của một ma trận vuông, định thức của nó trở thành $-1$ lần định thức ban đầu.

Phép nhân các ma trận đổi chỗ không có tính giao hoán, phép nhân các ma trận hoán vị cũng không có tính giao hoán.

Định thức của ma trận hoán vị là ${(-1)}^p$, trong đó $p$ là số nghịch thế của phép hoán vị tương ứng với ma trận hoán vị đó, tức là số lượng phép đổi chỗ khi tách phép hoán vị thành tích các phép đổi chỗ.

### Thao tác cộng bội

Nhân bên trái với ma trận cộng bội $T_{ij}(k)$ tương đương với việc nhân hàng thứ $j$ với $k$ rồi cộng vào hàng thứ $i$. Nhân bên phải với ma trận cộng bội $T_{ij}(k)$ tương đương với việc nhân cột thứ $i$ với $k$ rồi cộng vào cột thứ $j$.

Nếu khó nhớ, bạn có thể quan sát xem ma trận cộng bội $T_{ij}(k)$ đã thực hiện thao tác gì lên ma trận đơn vị $I$: hai điều này tương ứng với nhau, nhân bên trái là thao tác lên hàng, nhân bên phải là thao tác lên cột, đúng theo quy tắc "trái hàng phải cột".

Vì định thức của ma trận cộng bội là $1$, sau khi thực hiện thao tác cộng bội lên một ma trận vuông, định thức của nó không đổi.

Phép nhân các ma trận cộng bội không có tính giao hoán.

Thao tác cộng bội tương ứng với ma trận đơn vị là giữ nguyên ma trận $A$ không đổi, trong ứng dụng thực tế không thực hiện thao tác như vậy.

#### Ma trận tam giác trên

Ma trận cộng bội là một loại ma trận tam giác trên hoặc ma trận tam giác dưới. Vì hai loại ma trận này đối xứng nhau qua đường chéo chính, ở đây ta xét ma trận tam giác trên. Thực tế trong ví dụ này, ta chỉ cần thực hiện phép biến đổi sơ cấp theo hàng mà không cần phép biến đổi theo cột.

Nếu một ma trận tam giác trên có đường chéo chính toàn là $1$, thì nó có thể tách thành tích của một chuỗi các ma trận cộng bội. Thứ tự tách là: đầu tiên thực hiện cộng bội lên hàng thứ nhất của ma trận đơn vị $I$, sau đó thực hiện cộng bội lên hàng thứ hai của ma trận đơn vị $I$, cứ tiếp tục như vậy cho đến khi xử lý xong mọi hàng.

Vì phép nhân các ma trận cộng bội không có tính giao hoán, không thể đảo ngược thứ tự các thao tác trên.

Nếu một ma trận tam giác trên có đường chéo chính toàn các phần tử khác $0$, thì nó có thể tách thành tích của một chuỗi các ma trận cộng bội và ma trận nhân. Khi thao tác trên từng hàng của ma trận đơn vị $I$, ta có thể nhân hàng đó trước để phần tử trên đường chéo chính trở thành giá trị khác không chỉ định.

Nếu một ma trận tam giác trên có phần tử $0$ trên đường chéo chính, thì nó không thể tách thành tích của một chuỗi các ma trận sơ cấp.

Bất kể trên đường chéo chính của ma trận tam giác trên có số $0$ hay không, định thức của ma trận tam giác trên luôn bằng tích các phần tử trên đường chéo chính, giống như ma trận đường chéo.

#### Thao tác cộng bội đưa ma trận vuông về ma trận đường chéo

Chỉ sử dụng thao tác cộng bội có thể biến đổi một ma trận vuông bất kỳ thành ma trận đường chéo; ví dụ này cần dùng cả phép biến đổi sơ cấp theo hàng và phép biến đổi sơ cấp theo cột.

Nếu hàng thứ nhất và cột thứ nhất của ma trận vuông có phần tử khác không, ta có thể dùng cách cộng bội để biến phần tử ở góc trên bên trái thành khác không, từ đó nhờ phép biến đổi sơ cấp theo hàng và theo cột, biến tất cả các phần tử trên hàng thứ nhất và cột thứ nhất (ngoại trừ phần tử ở góc trên bên trái) thành $0$.

Nếu hàng thứ nhất và cột thứ nhất của ma trận vuông đã đều bằng $0$, thì chỉ cần xét tiếp hàng thứ hai và cột thứ hai.

Nhờ cách này, thậm chí có thể quy định các phần tử khác không của ma trận đường chéo đều nằm ở góc trên bên trái.

Nếu hàng thứ nhất và cột thứ nhất của ma trận vuông đã đều bằng $0$, ta kiểm tra xem các hàng và cột còn lại có phần tử khác không nào không; chỉ cần có phần tử khác không, ta có thể thông qua thao tác cộng bội để biến một phần tử nào đó ở hàng thứ nhất và cột thứ nhất thành khác $0$, từ đó quy về trường hợp ban đầu, làm cho phần tử ở góc trên bên trái khác $0$.

Chỉ khi các hàng và cột còn lại cũng đều không có phần tử khác không, góc trên bên trái mới không thể biến thành phần tử khác không, lúc này phần ma trận vuông còn lại đã là ma trận không.

#### Ma trận dạng chính tắc

Nhờ các phép biến đổi sơ cấp, ta có thể đưa một ma trận bất kỳ, bất kể kích thước, về ma trận dạng chính tắc.

Ma trận dạng chính tắc có một ma trận đơn vị $I$ đóng vai trò là ma trận con nằm ở góc trên bên trái, phần còn lại đều bằng $0$. Cách quy về dạng này tương tự như thao tác biến đổi ma trận vuông thành ma trận đường chéo, đồng thời cần nhờ thêm thao tác nhân để biến các phần tử khác không ở góc trên bên trái thành $1$.

Sau khi ma trận được biến đổi về ma trận dạng chính tắc, số lượng phần tử $1$ trong đó chính bằng hạng của ma trận.

## Ma trận khả nghịch

Giả sử $A$ là một ma trận vuông cấp $n$. Nếu tồn tại một ma trận vuông cấp $n$ là $B$ sao cho $AB=BA=I$, thì $A$ được gọi là ma trận khả nghịch hoặc ma trận không suy biến, $B$ được gọi là ma trận nghịch đảo của $A$, và được ký hiệu là $A^{-1}$.

Nếu ma trận $A$ khả nghịch, thì ma trận nghịch đảo của $A$ được xác định duy nhất bởi $A$.

Nghịch đảo $A^{-1}$ của ma trận khả nghịch $A$ cũng khả nghịch, và nghịch đảo của $A^{-1}$ chính là $A$.

Tích $AB$ của hai ma trận khả nghịch $A$ và $B$ cũng khả nghịch, và nghịch đảo của nó là $B^{-1}A^{-1}$.

Chuyển vị $A^T$ của ma trận khả nghịch $A$ cũng khả nghịch, và nghịch đảo của chuyển vị bằng chuyển vị của nghịch đảo.

### Nghịch đảo của ma trận sơ cấp

Mọi ma trận sơ cấp đều khả nghịch, và nghịch đảo của chúng là ma trận sơ cấp cùng loại:

$$
{D_i(k)}^{-1}=D_i\left(\frac{1}{k}\right)
$$

$$
P_{ij}^{-1}=P_{ij}
$$

$$
T_{ij}(k)^{-1}=T_{ij}(-k)
$$

Hiển nhiên ma trận đơn vị $I$ khả nghịch, ma trận nghịch đảo vẫn là $I$.

Phép biến đổi sơ cấp bảo toàn tính khả nghịch của ma trận: trước và sau khi biến đổi, ma trận hoặc cùng khả nghịch, hoặc cùng không khả nghịch.

Ma trận $A$ khả nghịch khi và chỉ khi ma trận $A$ có thể viết dưới dạng tích của các ma trận sơ cấp, tức là có thể thông qua các phép biến đổi sơ cấp để biến đổi thành ma trận đơn vị $I$.

Sau khi đưa vào khái niệm định thức, ta có thể biết thêm rằng:

Ma trận $A$ khả nghịch khi và chỉ khi hạng của ma trận $A$ bằng $n$, khi và chỉ khi định thức của ma trận $A$ khác $0$.

Một cách ký hiệu đơn giản là: ký hiệu $E_{ij}$ là ma trận cấp $n\times n$ có phần tử ở hàng $i$ cột $j$ bằng $1$ và các phần tử còn lại bằng $0$, khi đó

-   $D_i(k)=I_n+(k-1)E_{ii}$
-   $P_{ij}=I_n-E_{ii}-E_{jj}+E_{ij}+E_{ji}$
-   $T_{ij}(k)=I_n+kE_{ij}$

Cách ký hiệu này cũng có thể áp dụng cho ma trận nghịch đảo của chúng.

## Ứng dụng

### Giải hệ phương trình tuyến tính

Đối với một hệ phương trình tuyến tính, các hệ số đứng trước ẩn số tạo thành ma trận hệ số; nếu bổ sung thêm các hằng số tự do của hệ phương trình tuyến tính vào bên phải ma trận hệ số thì tạo thành ma trận mở rộng.

Áp dụng các phép biến đổi sơ cấp theo hàng, ta có thể biến đổi ma trận mở rộng tương ứng với hệ phương trình tuyến tính thành ma trận bậc thang theo hàng trước, rồi thành ma trận bậc thang rút gọn theo hàng, từ đó giải ra hệ phương trình tuyến tính. Phương pháp này gọi là phương pháp khử để giải hệ phương trình tuyến tính; thuật toán khử Gauss–Jordan ở phần sau là thuật toán khử được thực hiện theo một thứ tự nhất định.

### Tính định thức

Vì định thức của tích các ma trận vuông bằng tích các định thức của các ma trận vuông đó, định thức của ma trận sơ cấp dễ tính, và phép biến đổi sơ cấp tương đương với phép nhân ma trận sơ cấp, nên trong việc tính định thức người ta cũng sử dụng phép biến đổi sơ cấp.

Vì việc thực hiện các phép biến đổi sơ cấp theo một thứ tự nhất định thuận tiện hơn cho việc viết chương trình, việc tính định thức cũng có thể sử dụng thuật toán khử Gauss–Jordan ở phần sau.
