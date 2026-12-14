author: F7487

## Self-Adjusting Top Tree

### Giới thiệu

Self-Adjusting Top Tree, gọi tắt là SATT, là một cấu trúc dữ liệu dựa trên lý thuyết Top Tree để duy trì rừng động hoàn toàn (fully dynamic forest), được Tarjan và Werneck đề xuất vào năm 2005 trong bài báo *Self-Adjusting Top Trees*.

Self-Adjusting Top Tree có thể thực hiện các thao tác trên bất kỳ cây nào trong rừng như cập nhật/truy vấn trên đường đi (chain), cập nhật/truy vấn trên cây con (subtree), cũng như tìm kiếm phi cục bộ (non-local search), v.v.

Splay Tree là nền tảng của SATT, tuy nhiên Splay Tree được dùng trong SATT có một số khác biệt nhỏ so với Splay thông thường ở các chi tiết (được mở rộng thêm một số phần).

### Đặt vấn đề

Duy trì một rừng, hỗ trợ các thao tác sau:

-   Xóa hoặc thêm một cạnh, đảm bảo trước và sau khi thao tác vẫn là một rừng.

-   Cập nhật trọng số của một đường đi đơn trên một cây nào đó.

-   Cập nhật trọng số của cây con có gốc tại một đỉnh nào đó.

-   Truy vấn tổng trọng số của một đường đi đơn trên một cây nào đó.

-   Truy vấn tổng trọng số của cây con có gốc tại một đỉnh nào đó.

### Thu gọn cây (Tree Contraction)

Đối với bất kỳ một cây nào, ta đều có thể áp dụng lý thuyết **Thu gọn cây (Tree Contraction)** để thu gọn nó thành một cạnh duy nhất.

Cụ thể, thu gọn cây có hai thao tác cơ bản: **Compress** và **Rake**. Thao tác Compress chọn một đỉnh $x$ có bậc là $2$, ký hiệu hai đỉnh kề với $x$ là $y$ và $z$; ta nối một cạnh mới $yz$, đưa thông tin của đỉnh $x$, cạnh $xz$, cạnh $xy$ vào lưu trữ trong $yz$, rồi xóa chúng đi. Như minh họa ở hình dưới.

![](./images/top-tree-1.svg)

Thao tác Rake chọn một đỉnh $x$ có bậc là $1$, đồng thời đỉnh $y$ kề với $x$ phải có bậc lớn hơn $1$, đặt một đỉnh kề khác của $y$ là $z$; ta đưa thông tin của đỉnh $x$ và cạnh $xy$ vào lưu trữ trong cạnh $yz$, rồi xóa chúng đi. Như minh họa ở hình dưới.

![](./images/top-tree-2.svg)

Không khó để chứng minh rằng, bất kỳ cây nào cũng có thể chỉ dùng thao tác Compress và thao tác Rake để thu gọn thành một cạnh duy nhất, như minh họa ở hình dưới.

![](./images/top-tree-3.svg)

### Cụm (Cluster)

Để tiện diễn đạt, ta ký hiệu cây ban đầu trước khi thực hiện bất kỳ thao tác nào là $T$. Cây thu được sau khi thực hiện một số thao tác thu gọn cây trên $T$ (có thể không thực hiện thao tác nào) được ký hiệu là $T_x$.

Ta xét tình huống thông tin được chứa trong một cạnh nào đó thuộc $T_x$.

Cạnh này ngoài thông tin của chính nó (tất nhiên, nếu cạnh này không tồn tại trong $T$ thì nó không có thông tin của riêng nó), còn có thể chứa thông tin của các đỉnh, cạnh khác đã được gộp vào nó thông qua thao tác Compress/Rake. Ta thử chọn một cạnh từ quá trình thu gọn cây ở hình dưới, xem thông tin mà nó chứa đại diện cho những đỉnh, cạnh nào trong $T$.

![](./images/top-tree-4.svg)

Như hình vẽ, cạnh được chọn và đồ thị tương ứng đã được khoanh tròn bằng đường màu đỏ.

Có thể thấy, các đỉnh và cạnh trong $T$ mà thông tin của cạnh này đại diện tạo thành một đồ thị liên thông. Suy rộng ra, với bất kỳ cạnh nào trong bất kỳ $T_x$ nào, thông tin được lưu trữ trên đó luôn thể hiện dưới dạng một đồ thị con liên thông trong $T$. Ta gọi đồ thị con liên thông như vậy là một **Cụm (Cluster)**.

Tuy nhiên, cụm là một **đồ thị con không hoàn chỉnh**, đầu mút của một số cạnh mà nó chứa lại không nằm bên trong cụm. Do đó, ta gọi các đầu mút này là **Đầu mút (Endpoint)** của cụm, các đỉnh thuộc đồ thị con liên thông mà nó chứa gọi là **Đỉnh trong (Internal Node)**, và các cạnh của đồ thị con liên thông gọi là **Cạnh trong (Internal Edge)**.

Đối với bất kỳ cụm nào, đều có các tính chất sau:

1.  Cụm chỉ lưu trữ và duy trì thông tin của các đỉnh trong và cạnh trong.

2.  Cụm có hai đầu mút. Hai đầu mút này chính là hai đỉnh được nối bởi cạnh đại diện cho cụm đó trong $T_x$. Đường đi giữa hai đầu mút được gọi là **Đường đi cụm (Cluster Path)**; ký hiệu hai đầu mút của một cụm lần lượt là $x$ và $y$, bên dưới ta dùng $C(x,y)$ để biểu diễn cụm này.

3.  Đỉnh trong chỉ nối với đầu mút hoặc đỉnh trong.

Đặc biệt, đối với mỗi cạnh trong $T$, mỗi cạnh đều đứng độc lập thành một cụm (chỉ chứa thông tin của chính cạnh đó), loại cụm này được gọi là **Cụm cơ sở (Base Cluster)**. Đối với $T_x$ cuối cùng khi $T$ đã thu gọn chỉ còn một cạnh, cụm mà cạnh đó đại diện chứa thông tin của toàn bộ cây $T$ ngoại trừ hai đầu mút, cụm này được gọi là **Cụm gốc (Root Cluster)**.

![](./images/top-tree-5.svg)

Như hình vẽ, các cụm cơ sở được nhắc đến ở trên đã được đánh dấu bằng đường màu đỏ.

Nhìn nhận thao tác Compress/Rake từ góc độ cụm, ta thấy hai thao tác này sẽ «gộp hai cụm thành một», để lại một cụm mới, vì vậy quá trình thu gọn cây cũng chính là quá trình gộp tất cả các cụm cơ sở thành một cụm duy nhất.

Do đó ta cũng có thể thu được hình dưới đây, là một cách biểu diễn khác cho một chuỗi các thao tác thu gọn cây.

![](./images/top-tree-6.svg)

### Top Tree

Bây giờ ta cần biểu diễn toàn bộ quá trình thu gọn của một cây.

Ta có thể dùng hai phương pháp ở trên để biểu diễn quá trình này, nhưng làm vậy rất rườm rà; nếu quá trình thu gọn cây diễn ra $n$ bước, ta phải dùng $n$ cây để biểu diễn toàn bộ quá trình thu gọn.

Để biểu diễn quá trình thu gọn cây một cách gọn nhẹ hơn, ta đưa vào khái niệm **Top Tree**.

![](./images/top-tree-7.svg)

Như hình vẽ, đây là một Top Tree dựa trên phương pháp thu gọn và cây ban đầu ở trên.

Top Tree có các tính chất sau:

1.  Một Top Tree tương ứng với một cây ban đầu và một phương pháp thu gọn cây áp dụng lên nó; mỗi nút của Top Tree đều biểu diễn một cạnh nào đó trong một $T_x$ nào đó, tức là một cụm nào đó được tạo thành trong quá trình thu gọn cây. Các nút có dạng $N_x$ trong hình biểu diễn cụm được tạo thành bởi thao tác `compress(x)`.

2.  Một nút trong Top Tree có hai nút con (mỗi nút con đều đại diện cho một cụm); cụm mà nút này đại diện là cụm mới thu được bằng cách gộp hai cụm con đó thông qua thao tác Compress hoặc Rake.

3.  Các nút lá của Top Tree là các cụm cơ sở, nút gốc của nó là cụm gốc. Do đó, nếu ta phân tầng theo thứ tự Topo của một Top Tree, thì mỗi tầng của nó chính là đại diện cho một cây $T_x$.

### Thực hiện duy trì thông tin bằng Self-Adjusting Top Tree tam phân hóa

#### Nguyên lý

Việc Top Tree đơn giản hóa đáng kể quá trình thu gọn cây cho phép ta thấy được khả năng duy trì thông tin trên cây thông qua việc duy trì quá trình thu gọn cây; SATT chính là dựa trên nguyên lý này để duy trì thông tin trên cây.

Lưu ý rằng quá trình thu gọn cây cũng là quá trình thông tin trên cây liên tục được đưa vào: khi ta thực hiện một lần `compress(x)`, thông tin của đỉnh $x$ kể từ thời điểm đó bắt đầu xuất hiện trong một cụm nào đó và ảnh hưởng đến kết quả thống kê của chúng ta.

Giả sử hiện tại ta dùng Top Tree để duy trì một cây $T$, mỗi đỉnh và mỗi cạnh trên cây đều có trọng số, và ta cần duy trì tổng trọng số của $T$.

Nếu trong quá trình duy trì ta muốn sửa đổi trọng số của một đỉnh $x$ nào đó trong $T$, hiển nhiên ta sẽ cần cập nhật thông tin của tất cả các nút trong Top Tree mà thông tin cụm của chúng có chứa $x$; làm như vậy thì độ phức tạp thời gian cho mỗi lần thao tác sẽ ở mức $O(n)$.

Tuy nhiên, nếu đỉnh ta chọn có rất ít nút trong Top Tree chứa thông tin của $x$ trong cụm của chúng — tức là làm cho thông tin của nó được đưa vào cụm càng muộn càng tốt — thì độ phức tạp thời gian cho mỗi thao tác của chúng ta sẽ được cải thiện rất nhiều. Như hình vẽ.

![](./images/top-tree-8.svg)

SATT điều chỉnh **thứ tự trước sau mà thông tin của một đỉnh / một đường đi được đưa vào cụm trong quá trình thu gọn cây** để duy trì thông tin trên cây, từ đó giảm độ phức tạp thời gian mỗi lần cập nhật đỉnh hoặc đường đi đó.

### Cấu trúc thực tế

Trước tiên ta phân tầng và định gốc cho cây ban đầu $T$, sau đó xét cụm gốc của Top Tree ứng với một thứ tự thu gọn cây nào đó; cụm gốc có hai đầu mút, ta chọn một trong hai đầu mút đó chính là gốc của cây ban đầu, đầu mút còn lại chọn tùy ý.

![](./images/top-tree-9.svg)

Như hình vẽ, chọn $d$ làm gốc của cây ban đầu, $k$ làm đầu mút còn lại của cụm gốc, mũi tên hướng từ nút con lên nút cha. Ở đây khi đánh dấu cụm ta đã khoanh cả hai đầu mút vào trong.

Từ các thao tác cơ bản của thu gọn cây, có thể thấy thông tin của các đỉnh, cạnh trên đường đi cụm $(j,h,c,jh,hc)$ cuối cùng được đưa vào $C(k,d)$ thông qua thao tác Compress, còn các đỉnh, cạnh không nằm trên đường đi cụm $(a,b,i,f,g,e,jg,\cdots)$ được đưa vào $C(k,d)$ thông qua thao tác Rake.

Ta tách riêng đường đi cụm ra: đây là một cây có hình dạng đặc biệt (dạng dây chuyền/đường thẳng), ta dựng một Top Tree cho cây này (thứ tự thu gọn cây mà nó đại diện là tùy ý).

![](./images/top-tree-10.svg)

Ta gọi cấu trúc này là **Compress Tree**, bởi vì trong Top Tree này hai nút con của bất kỳ nút nào đều được gộp thành nút cha của chúng thông qua thao tác Compress.

Các nút trong Compress Tree được gọi là **Compress Node**. Chỉ xét riêng đường đi cụm hiện tại, một Compress Node không phải nút lá đại diện cho một quá trình compress, biểu thị việc gộp thông tin của nút con trái và nút con phải lại, rồi đưa thêm thông tin của chính đỉnh $x$ mà `compress(x)` này lưu trữ vào. Compress Tree này chính là cấu trúc duy trì thông tin của đường đi cụm $C(k,d)$.

Ngoài ra, trong Compress Tree, thực tế ta còn đặt thêm một số ràng buộc đối với Top Tree được sử dụng. Lưu ý rằng Compress Tree duy trì một dây chuyền gồm các đỉnh có độ sâu đôi một khác nhau trong $T$; ta quy định rằng thứ tự duyệt trung thứ tự (in-order traversal) của các cụm cơ sở trong Compress Tree phải nhất quán với độ sâu của các cạnh tương ứng trong $T$, sao cho thứ tự duyệt trung thứ tự càng nhỏ thì độ sâu càng nông. Tương tự, quy định này cũng áp dụng cho mối quan hệ của `compress(x)` tương ứng với mỗi đỉnh $x$.

Bây giờ để duy trì thông tin của các phần không nằm trên đường đi cụm, ta giả sử các đỉnh và cạnh không nằm trên đường đi cụm này đã tạo thành từng cụm cực đại, và các cụm cực đại này được tạo thành bằng cách Rake lẫn nhau giữa các cụm nhỏ hơn được khoanh bằng đường màu vàng. Đối với quá trình gộp một số cụm nhỏ hơn thành một cụm cực đại, ta dùng một cây tam phân để biểu diễn; tương tự, ta gọi cấu trúc này là **Rake Tree**, và tương ứng các nút trong Rake Tree là **Rake Node**. Mỗi Rake Node đều đại diện cho một cụm, được tạo thành bằng cách Rake nút con trái và nút con phải của nó vào cụm nhỏ hơn mà nút con giữa của nó đại diện. Cụ thể có thể xem hình dưới, dễ thấy mỗi nút trong Rake Tree đều đại diện cho các cụm nhỏ hơn có cùng đầu mút trong $T$.

![](./images/top-tree-11.svg)

Như hình vẽ, các đường màu xanh lam khoanh các cụm cực đại, còn các đường màu vàng khoanh các cụm nhỏ hơn.

Đối với các cụm nhỏ hơn đó, ta xử lý tương tự: chọn đường đi cụm cho chúng, dựng Compress Tree, ... Cứ đệ quy như vậy, ta sẽ dựng được nhiều Compress Tree và Rake Tree biểu diễn quá trình thu gọn cây.

![](./images/top-tree-12.svg)

Hình trên là Rake-Compress Tree của cây ban đầu (vì mỗi Rake Node đều nối với một Compress Tree, nên nó thể hiện dưới dạng một Rake Tree nối với nhiều Compress Tree) và Compress Tree đại diện cho đường đi của cụm gốc.

Xét việc ghép các cây này lại với nhau theo một cách nào đó để chúng tạo thành một chỉnh thể có thứ tự. Ký hiệu đầu mút chung của tập hợp các cụm nhỏ nhất mà một Rake Tree đại diện là đỉnh $x$. Ta thêm đầu mút còn lại khác $x$ vào nút con giữa (một tập hợp Compress Tree) của các Rake Node này, nhưng vẫn giữ nguyên thứ tự duyệt trung thứ tự và các tính chất cơ bản của Top Tree, như hình dưới.

![](./images/top-tree-13.svg)

Bước này tương đương với việc để thao tác đưa một đỉnh trong $T$ vào bằng Rake diễn ra trực tiếp trong Compress Tree; điều này không chỉ giúp ta duy trì đúng thông tin của Rake Node (chỉ cần gộp thông tin của ba nút con là được), mà còn làm cho cấu trúc Compress Tree của chúng ta hoàn chỉnh hơn. Bước tiếp theo, ta chuyển Compress Tree thành cây tam phân: nếu đầu mút chung của một Rake Tree nào đó là đỉnh $x$, ta treo Rake Tree đó vào vị trí nút con giữa của `compress(x)`, như hình dưới.

![](./images/top-tree-14.svg)

Lúc này, ý nghĩa của nút `compress(x)` sau khi tam phân hóa trở thành: trước tiên Rake nút con giữa của nó lên đường đi cụm, sau đó mới thống kê thông tin của nút con trái, nút con phải và đỉnh $x$.

Cuối cùng, ta xử lý thêm Compress Tree của đường đi cụm gốc: nhất quán với tất cả các Compress Tree khác, ta đưa hai đầu mút của nó vào theo thứ tự duyệt trung thứ tự, sao cho nút gốc của nó lưu trữ thông tin của toàn bộ cây $T$.

Vậy là ta đã thực hiện được việc duy trì thông tin của một cây bằng Self-Adjusting Top Tree tam phân hóa.

![](./images/top-tree-15.svg)

Tóm tắt lại, SATT có các tính chất sau:

1.  SATT bao gồm Compress Tree và Rake Tree; Compress Tree là một Top Tree đặc biệt, còn Rake Tree là một cây tam phân; cả hai đều tương ứng với quá trình thu gọn cây của một cây.

2.  Các nút trong Compress Tree có tối đa ba nút con. Compress Tree có thể thực hiện thao tác xoay tương tự cây Splay (chỉ cần đảm bảo thứ tự duyệt trung thứ tự của nó không đổi, khi xoay một nút thì giữ nguyên nút con giữa của nó bất động).

3.  Các nút trong Rake Tree nhất định phải có một nút con giữa. Rake Tree có thể thực hiện thao tác xoay tương tự cây Splay (chỉ cần đảm bảo thứ tự duyệt trung thứ tự của nó không đổi, khi xoay một nút thì giữ nguyên nút con giữa của nó bất động).

4.  Thứ tự Topo của SATT phản ánh thứ tự thu gọn cây của cây ban đầu $T$.

Vậy việc «điều chỉnh thứ tự trước sau mà thông tin của một đỉnh / một đường đi được đưa vào cụm trong quá trình thu gọn cây» mà ta đã nhắc ở trên liệu SATT có làm được không? Câu trả lời là có.

Trong SATT, có một thao tác `access(x)`, tác dụng của nó là làm cho một đỉnh $x$ trở thành đầu mút không phải gốc của cụm gốc, đồng thời trong SATT làm cho `compress(x)` trở thành gốc của SATT.

Ta có thể thông qua thao tác `access(x)` với độ phức tạp khấu hao (amortized) $O(\log n)$ để xoay nút đại diện cho `compress(x)` trong SATT lên thành gốc của toàn bộ SATT; theo tính chất thứ tư của SATT, ta đã thay đổi thứ tự thực hiện của `compress(x)`, khiến nó được thực hiện muộn nhất, thông tin của đỉnh $x$ cũng được đưa vào muộn nhất; như vậy khi ta cần cập nhật thông tin của đỉnh $x$, ta chỉ cần cập nhật `compress(x)`.

### Cài đặt mã nguồn

#### Nhóm hàm Push

Trước tiên xét việc đẩy thông tin lên (pushup), tức hàm `Pushup(x)`. Khi xét việc duy trì thông tin cho một nút nào đó của SATT, trước hết cần phân biệt xem nút này nằm trong Compress Tree hay trong Rake Tree (lý do đã nêu ở trên, không nhắc lại nữa). Dưới đây lấy ví dụ duy trì kích thước cây con của một đỉnh:

```cpp
// ls(x) nút con trái của x
// rs(x) nút con phải của x
// ms(x) nút con giữa của x
// type==0 là Compress Node
// type==1 là Rake Node
void pushup(int x, int type) {
  if (type == 0)
    size[x] = size[rs(x)] + size[ms(x)] + 1;
  else
    size[x] = size[rs(x)] + size[ms(x)] + size[ls(x)];
  return;
}
```

Để truy vấn kích thước cây con của đỉnh $x$, ta chỉ cần Access nó lên gốc SATT, đáp án là size của nút con giữa của nó $+1$; bởi vì theo phần trên, sau khi Access, nút con giữa của nó mới chính là cây con thực sự của nó.

Tiếp theo xét việc truyền thông tin xuống (pushdown), tức hàm `Pushdown(x)`. Nếu ta muốn cập nhật đồng loạt trên một cây con nào đó trong cây ban đầu, một ý tưởng rất tự nhiên là: Access trực tiếp nút này lên nút gốc SATT, rồi gắn một nhãn (lazy tag) vào nút con giữa của nó. Tương tự, để truy vấn cây con thì chỉ cần Access xong rồi truy vấn nút con giữa.

Nếu ta muốn cập nhật đồng loạt trên một đường đi nào đó trong cây ban đầu, ta sẽ expose hai đầu mút của đường đi, trong đó `expose(x, y)` là làm cho đỉnh $x$ trở thành nút gốc của $T$ và đỉnh $y$ trở thành đầu mút còn lại của cụm gốc. Tương ứng trên SATT, lúc này Compress Tree của cụm gốc chính là đường đi từ $x$ đến $y$. Do đó ta chỉ cần gắn trực tiếp một nhãn lên Compress Tree của cụm gốc. Tương tự, để truy vấn dây chuyền (đường đi) thì expose xong rồi truy vấn nút gốc.

Như vậy ta đã biết cách giải quyết bài toán đã đặt ra ở phần mở đầu.

```cpp
void pushdown(int x, int type) {
  if (type == 0) {
    // Xử lý đường đi (chain)
    chain[ls(x)] += chain[x] chain[rs(x)] += chain[x];
    val[ls(x)] += chain[x];
    val[rs(x)] += chain[x];
    // Xử lý cây con (subtree)
    subtree[ls(x)] += subtree[x];
    subtree[rs(x)] += subtree[x];
    subtree[ms(x)] += subtree[x];
    val[ls(x)] += subtree[x];
    val[rs(x)] += subtree[x];
    val[ms(x)] += subtree[x];
    subtree[x] = 0;
  } else {
    subtree[ls(x)] += subtree[x];
    subtree[rs(x)] += subtree[x];
    subtree[ms(x)] += subtree[x];
    val[ls(x)] += subtree[x];
    val[rs(x)] += subtree[x];
    val[ms(x)] += subtree[x];
    subtree[x] = 0;
  }
  return;
}

// Đẩy nhãn xuống dưới
void pushall(int x, int type) {
  if (!isroot(x)) pushall(father[x], type);
  pushdown(x, type);
  return;
}
```

#### Nhóm hàm Splay

Cả Rake Tree và Compress Tree trong SATT đều có thể xoay được, do đó có thể dùng Splay để duy trì, mã nguồn như sau:

```cpp
// Là nút con giữa của một nút hoặc không có nút cha
// ls nút con trái của một nút SATT
// rs nút con phải của một nút SATT
// ms nút con giữa của một nút SATT
// type==1 nằm trong Rake Tree
// type==0 nằm trong Compress Tree
bool isroot(int x) { return rs(father[x]) != x && ls(father[x]) != x; }

bool direction(int x) { return rs(father[x]) == x; }

void rotate(int x, int type) {
  int y = father[x], z = father[y], d = direction(x), w = son[x][d ^ 1];
  if (z) son[z][ms(z) == y ? 2 : direction(y)] = x;
  son[x][d ^ 1] = y;
  son[y][d] = w;
  if (w) father[w] = y;
  father[y] = x;
  father[x] = z;
  pushup(y, type);
  pushup(x, type);
  return;
}

void splay(int x, int type, int goal = 0) {
  pushall(x, type);  // Đẩy nhãn xuống dưới
  for (int y; y = father[x], (!isroot(x)) && y != goal; rotate(x, type)) {
    if (father[y] != goal && (!isroot(y))) {
      rotate(direction(x) ^ direction(y) ? x : y, type);
    }
  }
  return;
}
```

Đáng chú ý là hàm `direction` và `isroot` khác với Splay thông thường. Bởi vì dù nút này có xoay thế nào đi nữa, nút con giữa của nó cũng sẽ không thay đổi.

#### Nhóm hàm Access

Ý nghĩa của `access(x)` là: xoay đỉnh $x$ lên vị trí gốc của toàn bộ SATT, làm cho đỉnh $x$ trở thành một trong hai đầu mút của cụm gốc (đầu mút còn lại chính là nút gốc của $T$), đồng thời không được làm thay đổi cấu trúc cây ban đầu và gốc của cây ban đầu.

Để cài đặt `access(x)`, trước tiên ta xoay nó lên gốc của Compress Tree chứa nó, sau đó cắt bỏ nút con phải của đỉnh $x$, làm cho đỉnh $x$ trở thành đầu mút của cụm tương ứng với Compress Tree chứa nó.

```cpp
if (rs(x)) {
  int y = new_node();
  setfather(ms(x), y, 0);
  setfather(rs(x), y, 2);
  rs(x) = 0;
  setfather(y, x, 2);
  pushup(y, 1);
  pushup(x, 0);
}
```

Nếu lúc này đỉnh $x$ đã lên tới gốc thì thoát; nếu chưa, ta thực hiện các bước sau để đưa nó vượt qua Rake Tree phía trên nó:

1.  Splay nút cha của nó (chắc chắn là một Rake Node) lên gốc của Rake Tree chứa nó;

2.  Splay nút ông của $x$ (chắc chắn là một Compress Node) lên gốc của Compress Tree chứa nó.

3.  Nếu nút ông của $x$ có nút con phải, thì hoán đổi đỉnh $x$ và nút con phải của nút ông, cập nhật thông tin, rồi thoát.

4.  Nếu nút ông không có nút con phải, trước tiên cho đỉnh $x$ trở thành nút con phải của nút ông; lúc này nút cha ban đầu của đỉnh $x$ không có nút con giữa, theo tính chất của Rake Node ở trên, nó không thể tồn tại. Do đó gọi hàm `Delete` để xóa nó đi, rồi thoát.

Hai bước 1, 2 hợp lại gọi là **Local Splay**. Hai bước 3, 4 hợp lại gọi là **Splice**. Nhưng để tiện, ta viết tất cả chúng vào trong hàm `Splice(x)`.

Hàm `Delete(x)` được nhắc đến ở trên hoạt động như sau:

1.  Kiểm tra nút $x$ sắp xóa có nút con trái hay không; nếu có, xoay nút nằm ngoài cùng bên phải của cây con trái lên ngay dưới nút $x$ (trở thành nút con trái mới), sau đó biến nút con phải (nếu có) thành nút con phải của nút con trái đó; lúc này nút con trái của nút $x$ sẽ thay thế nút $x$. Thao tác này tương đương với thao tác gộp (merge) của Splay.

2.  Nếu không có nút con trái, thì cho trực tiếp nút con phải của nó thay thế nút $x$.

Không khó để nhận ra `Splice(x)` đã thay đổi việc chọn đầu mút cho một số cụm của cây ban đầu. Sau khi hoàn thành một lần splice, ta coi nút cha của đỉnh $x$ là đỉnh $x$ mới và tiến hành lần splice tiếp theo.

Cuối cùng ta sẽ thấy đỉnh $x$ mà ta bắt đầu thao tác chắc chắn nằm ở ngoài cùng bên phải của Compress Tree thuộc cụm gốc. Ta chỉ cần thực hiện một lần **Global Splay** cuối cùng để xoay nó lên gốc SATT là xong.

```cpp
// ls nút con trái của một nút SATT
// rs nút con phải của một nút SATT
// ms nút con giữa của một nút SATT
// son[x][0] ls
// son[x][1] rs
// son[x][2] ms
// type==1 nằm trong Rake Tree
// type==0 nằm trong Compress Tree
int new_node() {
  if (top) {
    top--;
    return Stack[top + 1];
  }
  return ++tot;
}

void setfather(int x, int fa, int type) {
  if (x) father[x] = fa;
  son[fa][type] = x;
}

void Delete(int x) {
  setfather(ms(x), father[x], 1);
  if (ls(x)) {
    int p = ls(x);
    pushdown(p, 1);
    while (rs(p)) p = rs(p), pushdown(p, 1);
    splay(p, 1, x);
    setfather(rs(x), p, 1);
    setfather(p, father[x], 2);
    pushup(p, 1);
    pushup(father[x], 0);
  } else
    setfather(rs(x), father[x], 2);
  Clear(x);
}

void splice(int x) {
  // local splay
  splay(x, 1);
  int y = father[x];
  splay(y, 0);
  pushdown(x, 1);
  // splice
  if (rs(y)) {
    swap(father[ms(x)], father[rs(y)]);
    swap(ms(x), rs(y));
  } else
    Delete(x);
  pushup(x, 1);
  pushup(y, 0);
}

void access(int x) {
  splay(x, 0);
  if (rs(x)) {
    int y = new_node();
    setfather(ms(x), y, 0);
    setfather(rs(x), y, 2);
    rs(x) = 0;
    setfather(y, x, 2);
    pushup(y, 1);
    pushup(x, 0);
  }
  while (father[x]) {
    splice(father[x]);
    x = father[x];
    pushup(x, 0);
  }
  splay(x, 0)  // global splay
}
```

Nếu muốn một đỉnh trở thành gốc của cây ban đầu, ta chỉ cần Access đỉnh $x$ lên nút gốc của SATT; khi đó đỉnh $x$ đã là một đầu mút của cụm ở trạng thái cuối cùng. Theo tính chất duyệt trung thứ tự của Compress Tree, đảo ngược trái phải của Compress Tree chứa đỉnh $x$ (hoán đổi nút con trái và nút con phải của mọi nút) sẽ làm cho đỉnh $x$ trở thành gốc của cây ban đầu. Khi cài đặt, chỉ cần gắn nhãn đảo ngược lên đỉnh $x$, rồi truyền xuống là được.

```cpp
void makeroot(int x) {
  access(x);
  push_rev(x);
}
```

Từ đó `expose(x, y)` trở nên hết sức rõ ràng:

```cpp
void expose(int x, int y) {
  makeroot(x);
  access(y);
}
```

### Link & Cut

Bây giờ ta cần nối một cạnh giữa hai đỉnh không liên thông trong cây ban đầu: trước tiên ta cho một trong hai đỉnh là $x$ trở thành gốc của cây ban đầu, rồi xoay đỉnh còn lại là $y$ lên gốc; dễ thấy lúc này cần làm cho đỉnh $y$ trở thành nút con phải của đỉnh $x$. Sau đó treo cạnh này lên nút con phải của đỉnh $y$ (trong SATT chỉ cần duy trì đỉnh thì bước này có thể bỏ qua).

```cpp
void Link(int x, int y, int z) {
  // z đại diện cho cạnh nối x, y
  access(x);
  makeroot(y);
  setfather(y, x, 1);
  setfather(z, y, 0);
  pushup(x, 0);
  pushup(y, 0);
}
```

Nguyên lý của `Cut` cũng tương tự `Link`:

```cpp
void cut(int x, int y) {
  expose(x, y);
  clear(rs(x));  // Xóa cụm cơ sở xy
  father[x] = ls(y) = rs(x);
  pushup(y, 0);
}
```

### Mã nguồn đầy đủ

??? note "[Luogu P3690【Mẫu】Link-Cut Tree](https://www.luogu.com.cn/problem/P3690)"
    ```cpp
    --8<-- "docs/ds/code/top-tree/top-tree_1.cpp"
    ```

### Chứng minh độ phức tạp thời gian của SATT

Giả sử trong một SATT (có số đỉnh là $n$), hàm thế năng ở trạng thái hiện tại $x$ của nó là

$$
\varphi(x)= \sum_{i=1}^{n} r(i)
$$

trong đó $r(i) = \lceil \log_2 \text{siz}(i) \rceil$, $\text{siz}(i)$ là kích thước cây con có gốc tại $i$.

Khi đó, độ phức tạp khấu hao của phép splay trên SATT hiển nhiên vẫn là $3\log n + 1$, ngay cả khi SATT là một cây tam phân.

Do đó, đối với SATT, ta chỉ cần chứng minh được độ phức tạp của hàm Access là đúng, thì cũng chứng minh được độ phức tạp thời gian của SATT.

Ta phân tích từng bước độ phức tạp khấu hao của Access.

Trước tiên ta cần xoay đỉnh $x$ lên gốc của Compress Tree chứa nó, độ phức tạp khấu hao của bước này là

$$
a \leq  3\log n +1
$$

Tiếp theo ta cần làm cho đỉnh $x$ không có nút con phải, độ phức tạp khấu hao của bước này là

$$
a = 1 + r'(\gamma)- 0 \leq \log n +1
$$

![](./images/top-tree-16.svg)

Hình trên minh họa quá trình loại bỏ nút con phải của đỉnh $x$.

Sau đó thực hiện xen kẽ Local Splay và Splice; qua một số lần Splice, đỉnh $x$ được xoay lên gốc của SATT. Ta phân tích một cặp Local Splay và Splice:

![](./images/top-tree-17.svg)

![](./images/top-tree-18.svg)

![](./images/top-tree-19.svg)

Như hình vẽ, minh họa quá trình thực hiện một lần Splice đối với đỉnh $x$, chưa bao gồm phần xoay trái đỉnh $x$ ở cuối cùng.

Để tiện diễn đạt, đặt $r_x(i)$ là giá trị $r$ của nút $i$ ở trạng thái $x$.

Từ hình vẽ, dễ thấy độ phức tạp khấu hao của thao tác từ trạng thái 1 sang trạng thái 2 (thao tác Local Splay xoay nút cha của đỉnh $x$ lên gốc của Rake Tree chứa nó) là

$$
a \leq  3(r_2(\gamma)- r_1(\gamma))+1
$$

Từ hình vẽ, dễ thấy độ phức tạp khấu hao của thao tác từ trạng thái 2 sang trạng thái 3 (thao tác Local Splay xoay nút ông của đỉnh $x$ lên gốc của Compress Tree chứa nó) là

$$
a \leq  3(r_3(B)- r_2(B))+1
$$

Tập trung phân tích thao tác từ trạng thái 3 sang trạng thái 4 (Splice):

$$
a = r_4(\gamma) -r_3(\gamma) +1
$$

Không khó để nhận thấy $r_4(\gamma) \leq r_3(B)$.

Do đó độ phức tạp khấu hao của thao tác lần này là

$$
\begin{aligned}
a &\leq r_3(B)- r_3(\gamma)+1\\
&\leq 3(r_3(B)- r_3(\gamma))+1\\
\end{aligned}
$$

Tổng hợp các quá trình trên, độ phức tạp của một lần Splice là

$$
a\leq 3r_3(B)+3r_3(B)+3r_2(\gamma)-3r_3(\gamma)-3r_2(B)-3r_1(\gamma)+3
$$

Ký hiệu giá trị $r$ của đỉnh $X$ ở lần Splice tiếp theo (tức đỉnh $B$ ở trạng thái 4) là $r'(X)$, và lưu ý rằng $r_3(\gamma),r_1(\gamma) \ge r_1(X)$, $r_3(B),r_2(\gamma) \leq r'(X)$ và $r_3(B)=r_2(B)$, nên

$$
a\leq  9(r'(X)-r(X))+3
$$

Ngoài độ phức tạp ở trên, trong Splice có thể còn phát sinh thêm độ phức tạp khấu hao do `delete(x)` gây ra, ký hiệu phần này là $a' \leq 3\log n +1$.

Tạm thời bỏ qua phần $a'$, vì $r'(X)$ của mỗi lần Splice bằng với $r(X)$ của lần tiếp theo, và $r(X)$ của lần Splice đầu tiên bằng với $r(X)$ lúc ta mới bắt đầu xoay đỉnh $x$ lên gốc Compress Tree của nó, nên đối với độ phức tạp của một lần `access(x)` không tính `delete(x)`, ta có:

$$
a \leq 9(r'(x)-r(x))+ 3k + 1
$$

trong đó $k$ là số lần Splice.

Có vẻ như $a$ sẽ mang theo một số hạng $3k+1$ khiến không thể phân tích độ phức tạp khấu hao, nhưng ta có cách để xử lý nó: lưu ý rằng phép xoay zig-zig/zig-zag có thể được khấu hao như sau

$$
\begin{aligned}
a &\leq 3(r'(X)-r(X)) + q\\
&\leq 3(q-1)(r'(X)-r(X))
\end{aligned}
$$

Nếu ta tìm được đủ nhiều thao tác zig-zig, zig-zag, ta có thể dàn đều $3k+1$ này vào các thao tác đó, từ đó triệt tiêu được $3k+1$.

Ta nhận thấy ngay trong Global Splay có rất nhiều zig-zig, zig-zag để sử dụng, bởi vì số đỉnh trong Global Splay chắc chắn lớn hơn $k$, mà số đỉnh trên đường đi từ đỉnh $x$ đến gốc của Global Splay chắc chắn không ít hơn $k$, nghĩa là trong một lần `access(x)` chắc chắn sẽ có ít nhất $\dfrac k2$ thao tác zig-zag; tính thêm độ phức tạp khấu hao $a \leq 3\log n +1$ của Global Splay, độ phức tạp khấu hao của một lần `access(x)` không tính `delete(x)` là

$$
\begin{aligned}
a&\leq 9(r'(X)-r(X)) + 3k + 1 + 18(r''(X)-r'(X)) -S+1 +3 \log n +1,S \ge 3k\\
a&\leq 18(r''(X)-r(X)) +2 +3\log n+1\\
a&\leq 21(r''(X)-r(X)) +3
\end{aligned}
$$

Bây giờ tính cả $a'$, lập tổng biểu thức cho $m$ lần thao tác `access(x)`:

$$
\sum_{i=1}^m a_i' + \sum_{i=1}^m a_i = \sum_{i=1}^m c_i + \varphi(x_n) -\varphi(x_0)
$$

Đại lượng ta cần tìm là độ phức tạp thực tế:

$$
\begin{aligned}
\sum_{i=1}^m c_i &= \sum_{i=1}^m a_i +\sum_{i=1}^m a_i' - \varphi(x_n) +\varphi(x_0)\\
&\le \sum_{i=1}^m a_i' + 21m\log n +n\log n +3m
\end{aligned}
$$

Lưu ý rằng bản chất của thao tác `delete(x)` là xóa đi một Rake Node, nhưng trong $m$ lần thao tác ta chỉ có thể thêm vào tối đa $m$ Rake Node, và theo định nghĩa Rake Node, ban đầu ta có tối đa $n$ Rake Node; tức là tổng cộng ta chỉ thực hiện tối đa $m+n$ lần thao tác `delete(x)`. Từ $a' \leq 3\log n +1$ suy ra

$$
\sum_{i=1}^m c_i \leq 3(m+n)\log n + 21m\log n +n\log n +4m +n
$$

Trên đây đã chứng minh xong độ phức tạp của Access. Các hàm khác hoặc là dựa trên Access, hoặc có độ phức tạp thời gian mỗi lần là hằng số, từ đó cũng chứng minh xong độ phức tạp của SATT.

Nhân tiện nói thêm, nếu giống như LCT bỏ qua quá trình Global Splay, thay vào đó mỗi lần Splice lại xoay trực tiếp đỉnh cần Access một lần, thì độ phức tạp thời gian làm như vậy cũng đúng (đo đạc thực tế phiên bản bỏ Global Splay chạy nhanh hơn nhiều, tốc độ ngang ngửa LCT trên bài Luogu P3690).

### Bài tập ví dụ

#### Bài tập ví dụ 1

???+ note "[CEOI 2019 Dynamic Diameter](https://loj.ac/p/3163)"
    Cho một cây gồm $n$ đỉnh, mỗi cạnh có trọng số, có $q$ lần cập nhật; mỗi lần sửa trọng số của một cạnh và hỏi đường kính của cây. Bắt buộc online.

Để duy trì đường kính động, sau khi dựng SATT, ta chỉ cần duy trì đáp án của mỗi nút bên trong `Pushup(x)`, cuối cùng truy vấn đáp án tại nút gốc (tức đường kính của cả cây) là được.

```cpp
void pushup(int x, int op) {
  if (op == 0) {
    // Là Compress Node
    len[x] = len[ls(x)] + len[rs(x)];
    diam[x] = maxs[ls(x)][1] + maxs[rs(x)][0];
    diam[x] =
        max(diam[x], max(maxs[ls(x)][1], maxs[rs(x)][0]) + maxs[ms(x)][0]);
    diam[x] = max(diam[x], max(max(diam[ls(x)], diam[rs(x)]), diam[ms(x)]));
    maxs[x][0] =
        max(maxs[ls(x)][0], len[ls(x)] + max(maxs[ms(x)][0], maxs[rs(x)][0]));
    maxs[x][1] =
        max(maxs[rs(x)][1], len[rs(x)] + max(maxs[ms(x)][0], maxs[ls(x)][1]));
  } else {
    // Là Rake Node
    diam[x] = maxs[ls(x)][0] + maxs[rs(x)][0];
    diam[x] =
        max(diam[x], maxs[ms(x)][0] + max(maxs[ls(x)][0], maxs[rs(x)][0]));
    diam[x] = max(max(diam[x], diam[ms(x)]), max(diam[ls(x)], diam[rs(x)]));
    maxs[x][0] = max(maxs[ms(x)][0], max(maxs[ls(x)][0], maxs[rs(x)][0]));
  }
  return;
}
```

Trong đó $diam$ là đáp án của nút hiện tại (đường kính của cụm mà nút này đại diện). $len$ biểu thị độ dài đường đi cụm nơi Compress Node hiện tại đang nằm, $maxs_{0/1}$ biểu thị khoảng cách lớn nhất từ Compress Node đến các đỉnh trong và đầu mút của cụm khi không chọn nhánh con đường đi cụm / không chọn nhánh cha (nếu là Rake Node thì chỉ lưu $maxs_0$ là khoảng cách lớn nhất từ đầu mút trên của cụm hiện tại đến các đỉnh trong và đầu mút của cụm). Mỗi lần chỉ cần truy vấn diam tại nút gốc của SATT, tính đúng đắn là hiển nhiên.

Lưu ý cần sửa đổi một chút ở `Pushrev(x)`:

```cpp
void pushrev(int x) {
  if (!x) return;
  r[x] ^= 1;
  swap(ls(x), rs(x));
  swap(maxs[x][0], maxs[x][1]);
}
```

#### Bài tập ví dụ 2

???+ note "[「CSP-S 2019」Trọng tâm của cây](https://loj.ac/p/3213)"
    Cho một cây, tính tổng các chỉ số trọng tâm của hai cây con được tách ra sau khi xóa riêng lẻ từng cạnh của cây.

Nếu ta có thể duy trì động trọng tâm của cây trong $O(\log n)$, ta sẽ giải được bài toán này.

SATT hỗ trợ duy trì động trọng tâm của cây trong $O(\log n)$; để làm được điều này cần đến **Tìm kiếm phi cục bộ (Non-local Search)**.

Đối với một tính chất trên cây, nếu một đỉnh / một cạnh có tính chất này trên toàn bộ cây, và cũng có tính chất này trong mọi cây con chứa nó, ta gọi tính chất này là **Cục bộ (Local)**; ngược lại gọi nó là **Phi cục bộ (Non-local)**. Thông tin cục bộ nhìn chung có thể duy trì thông qua `pushup(x)`.

Ví dụ, giá trị trọng số nhỏ nhất là cục bộ, bởi vì nếu một đỉnh / một cạnh có trọng số nhỏ nhất trên toàn bộ cây, thì trong mọi cây con chứa nó, nó cũng có trọng số nhỏ nhất; còn giá trị trọng số nhỏ thứ hai hiển nhiên là phi cục bộ.

Giá trị $diam$ mà ta duy trì ở trên cũng là thông tin cục bộ.

Quay lại chủ đề chính, trọng tâm hiển nhiên là một thông tin phi cục bộ, không thể duy trì chỉ bằng `pushup(x)` đơn giản. Ta xét việc tìm kiếm trên SATT:

Việc tìm kiếm của chúng ta bắt đầu từ nút gốc của SATT, tức cụm gốc. Lưu ý rằng trọng tâm có một tính chất rất tốt: nếu số đỉnh ở một phía của một cạnh lớn hơn hoặc bằng số đỉnh ở phía còn lại, thì phía này của cạnh chắc chắn chứa ít nhất một trọng tâm (có thể có tối đa hai trọng tâm).

Ký hiệu $sum$ là số lượng đỉnh của một cụm nào đó, $maxs$ là giá trị $sum$ lớn nhất của nút con trong số tất cả các Rake Node của một Rake Tree.

```cpp
void pushup(int x, int op) {
  if (op == 0) {
    // Là Compress Node
    sum[x] = sum[ls(x)] + sum[rs(x)] + sum[ms(x)] + 1;
  } else {
    // Là Rake Node
    maxs[x] = max(maxs[ls(x)], max(maxs[rs(x)], sum[ms(x)]));
    sum[x] = sum[ls(x)] + sum[rs(x)] + sum[ms(x)];
  }
}
```

![](./images/top-tree-20.svg)

Hình trên là SATT và cây ban đầu $T$ tương ứng khi thực hiện Non-local Search.

Ta thực hiện so sánh như sau:

1.  So sánh giá trị $sum$ của cụm $compress(Y)$ với giá trị $sum$ của hợp giữa cụm $compress(Z)$, cụm $A$ và đỉnh $X$ (tạm gọi là cụm $\alpha$). Nếu giá trị $sum$ của $compress(Y)$ lớn hơn hoặc bằng vế sau, chứng tỏ có ít nhất một trọng tâm nằm trong cây con của $compress(Y)$, ta đệ quy xuống $compress(Y)$ để tìm kiếm. (Nếu xảy ra dấu bằng ở đây, đỉnh $X$ cũng là một trọng tâm, cần ghi nhận lại)

2.  So sánh giá trị $sum$ của cụm $compress(Z)$ với giá trị $sum$ của hợp giữa cụm $compress(Y)$, cụm $A$ và đỉnh $X$ (tạm gọi là cụm $\beta$). Nếu giá trị $sum$ của $compress(Z)$ lớn hơn hoặc bằng vế sau, chứng tỏ có ít nhất một trọng tâm nằm trong cây con của $compress(Z)$, ta đệ quy xuống $compress(Z)$ để tìm kiếm. (Nếu xảy ra dấu bằng ở đây, đỉnh $X$ cũng là một trọng tâm, cần ghi nhận lại)

3.  So sánh giá trị $sum$ của cụm nhỏ hơn có $sum$ lớn nhất trong Rake tree nút con giữa của đỉnh $x$ với giá trị $sum$ của hợp giữa cụm $compress(Y)$, cụm $A$, đỉnh $X$ và các cụm nhỏ hơn khác (tạm gọi là cụm $Y$). Nếu giá trị $sum$ của cụm nhỏ hơn đó lớn hơn hoặc bằng vế sau, chứng tỏ có ít nhất một trọng tâm nằm trong cây con của cụm nhỏ hơn đó, ta đệ quy xuống nó để tìm kiếm. Nếu xảy ra dấu bằng ở đây, đỉnh $X$ cũng là một trọng tâm, cần ghi nhận lại.

4.  Nếu tất cả các phép so sánh trên đều không đệ quy, thì đỉnh $X$ chắc chắn là một trọng tâm, ghi nhận lại và thoát.

Bước tìm kiếm đầu tiên hiển nhiên là đúng, vậy tiếp theo nên tìm kiếm như thế nào?

Giả sử ta đệ quy xuống $Y$, lúc này thông tin được lưu trữ tại $Y$ không đầy đủ, vì bên trong $compress(Y)$ chỉ lưu thông tin của riêng cụm của nó, trong khi cái ta cần tìm là trọng tâm của cả cây. Cách giải quyết là ghi lại thông tin của các cụm trước đó, rồi khi tính toán so sánh tại đỉnh $Y$ thì gộp thông tin của cụm trước đó với thông tin của chính đỉnh $Y$ để xử lý. Cài đặt cụ thể như sau:

```cpp
void non_local_search(int x, int lv, int rv, int op) {
  // lv và rv đều là thông tin của cụm trước đó trong quá trình tìm kiếm
  if (!x) return;
  psd(x, 0);
  if (op == 0) {
    if (maxs[ms(x)] >=
        sum[ms(x)] - maxs[ms(x)] + sum[rs(x)] + sum[ls(x)] + lv + 1 + rv) {
      if (maxs[ms(x)] ==
          sum[ms(x)] - maxs[ms(x)] + sum[rs(x)] + sum[ls(x)] + lv + 1 + rv) {
        if (ans1)
          ans2 = x;
        else
          ans1 = x;
      }
      non_local_search(
          ms(x),
          sum[ms(x)] - maxs[ms(x)] + sum[rs(x)] + sum[ls(x)] + 1 + lv + rv, 0,
          1);
      return;
    }
    if (ss[rs(x)] + rv >= ss[ms(x)] + ss[ls(x)] + lv + 1) {
      if (ss[rs(x)] + rv == ss[ms(x)] + ss[ls(x)] + lv + 1) {
        if (ans1)
          ans2 = x;
        else
          ans1 = x;
      }
      non_local_search(rs(x), sum[ms(x)] + 1 + sum[ls(x)] + lv, rv, 0);
      return;
    }
    if (sum[ls(x)] + lv >= sum[ms(x)] + sum[rs(x)] + 1 + rv) {
      if (sum[ls(x)] + lv == sum[ms(x)] + sum[rs(x)] + 1 + rv) {
        if (ans1)
          ans2 = x;
        else
          ans1 = x;
      }
      non_local_search(ls(x), lv, rv + sum[ms(x)] + 1 + sum[rs(x)], 0);
      return;
    }
  } else {
    if (maxs[ls(x)] == maxs[x]) {
      non_local_search(ls(x), lv, rv, 1);
      return;
    }
    if (maxs[rs(x)] == maxs[x]) {
      non_local_search(rs(x), lv, rv, 1);
      return;
    }
    non_local_search(ms(x), lv, rv, 0);
    return;
  }
  if (ans1)
    ans2 = x;
  else
    ans1 = x;
}
```

??? note "Mã nguồn minh họa"
    ```cpp
    --8<-- "docs/ds/code/top-tree/top-tree_2.cpp"
    ```

### Tài liệu tham khảo

1.  Robert E. Tarjan and Renato F. Werneck. 2005. Self-adjusting top trees. In Proceedings of the sixteenth annual ACM-SIAM symposium on Discrete algorithms (SODA '05). Society for Industrial and Applied Mathematics, USA, 813–822. DOI 10.5555/1070432.1070547

2.  [Blog của negiizhao](https://negiizhao.blog.uoj.ac/blog/4912)
