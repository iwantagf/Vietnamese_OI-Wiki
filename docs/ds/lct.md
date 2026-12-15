## Giới thiệu

Link/Cut Tree là một cấu trúc dữ liệu được sử dụng để giải quyết **bài toán cây động** (Dynamic Tree problem).

Link/Cut Tree còn được viết là Link-Cut Tree, viết tắt là LCT. Lưu ý rằng bản thân cấu trúc này không được gọi là "cây động", mà "cây động" dùng để chỉ một lớp các bài toán.

Splay Tree là nền tảng của LCT, tuy nhiên Splay Tree dùng trong LCT có một số điểm khác biệt ở chi tiết cài đặt so với Splay thông thường (đã được mở rộng thêm).

## Đặt vấn đề

Duy trì một cây, hỗ trợ các thao tác sau:

-   Sửa đổi trọng số trên đường đi giữa hai đỉnh.
-   Truy vấn tổng trọng số trên đường đi giữa hai đỉnh.
-   Sửa đổi trọng số cây con của một đỉnh.
-   Truy vấn tổng trọng số cây con của một đỉnh.

Đây là một bài toán mẫu kinh điển của Heavy-Light Decomposition (HLD).

Nhưng nếu thêm vào một thao tác nữa:

-   Cắt và nối một số cạnh, đảm bảo đồ thị vẫn là một cây.

Yêu cầu trả lời các truy vấn trên trực tuyến (online).

Khi đó bài toán trở thành bài toán cây động và có thể giải quyết bằng LCT.

## Bài toán cây động

Duy trì một **rừng** (forest), hỗ trợ xóa một cạnh nào đó, thêm một cạnh nào đó, đồng thời đảm bảo sau khi thêm hoặc xóa cạnh đồ thị vẫn là một rừng. Chúng ta cần duy trì một số thông tin của rừng này.

Các thao tác phổ biến bao gồm kiểm tra tính liên thông giữa hai đỉnh, tính tổng trọng số đường đi giữa hai đỉnh, nối hai đỉnh, cắt một cạnh, sửa đổi thông tin, v.v.

### Nhìn lại Heavy-Light Decomposition từ góc độ của LCT

-   Phân rã toàn bộ cây dựa theo kích thước cây con và đánh số lại các đỉnh.
-   Ta thấy sau khi đánh số lại, trên cây hình thành các đoạn liên tiếp ứng với từng chuỗi, và có thể dùng Segment Tree để thực hiện các thao tác trên đoạn.

### Chuyển sang bài toán cây động

Cách phân rã nêu trên lấy kích thước cây con làm điều kiện phân chia. Liệu có thể định nghĩa lại một cách phân rã phù hợp hơn với bài toán cây động hay không?

Hãy xem bài toán cây động cần loại chuỗi nào.

Để duy trì rừng một cách động, ta hy vọng có thể tự chỉ định các chuỗi nhằm thuận tiện cho việc tính toán.

## Phân rã chuỗi thực

Đối với các cạnh nối từ một đỉnh xuống tất cả các con của nó, ta tự chọn một cạnh để phân rã; ta gọi cạnh được chọn là **cạnh thực** (solid edge / preferred edge), các cạnh còn lại là **cạnh ảo** (dashed edge). Với cạnh thực, đỉnh con mà nó nối tới được gọi là **con thực**. Một chuỗi gồm các cạnh thực cũng được gọi là **chuỗi thực** (preferred path). Hãy ghi nhớ lý do quan trọng nhất khiến ta chọn phân rã chuỗi thực: nó do ta tự chọn, linh hoạt và có thể thay đổi. Chính vì tính linh hoạt và khả biến này, ta sử dụng Splay Tree để duy trì các chuỗi thực đó.

## LCT

Ta có thể hiểu đơn giản LCT là việc sử dụng các Splay Tree để duy trì phân rã cây động, nhằm thực hiện các thao tác trên đoạn trên cây động. Với mỗi chuỗi thực, ta xây dựng một Splay Tree để duy trì thông tin của toàn bộ đoạn chuỗi đó.

## Cây phụ trợ

Trước tiên hãy xem qua một số tính chất của cây phụ trợ (Auxiliary Tree), sau đó quan sát một hình minh họa để hiểu rõ cấu trúc cụ thể của cây phụ trợ.

Trong bài viết này, bạn có thể coi một số Splay Tree hợp thành một cây phụ trợ, mỗi cây phụ trợ duy trì một cây, và tập hợp các cây phụ trợ tạo thành LCT để duy trì toàn bộ rừng.

1.  Cây phụ trợ gồm nhiều Splay Tree, mỗi Splay Tree duy trì một đường đi trong cây ban đầu, và dãy các đỉnh thu được khi duyệt theo thứ tự giữa (inorder traversal) Splay Tree đó từ trước ra sau tương ứng với một đường đi "từ trên xuống dưới" trong cây ban đầu.
2.  Mỗi đỉnh trong cây ban đầu tương ứng một-một với một nút Splay trong cây phụ trợ.
3.  Các Splay Tree trong cây phụ trợ không độc lập với nhau. Đáng lẽ nút cha của gốc mỗi Splay Tree phải là rỗng, nhưng trong LCT nút cha của gốc mỗi Splay Tree trỏ tới nút cha của **chuỗi này** trong cây ban đầu (tức là nút cha của đỉnh cao nhất trên chuỗi). Kiểu liên kết cha này khác với liên kết cha thông thường trong Splay ở chỗ con nhận cha, nhưng cha không nhận con, tương ứng với một **cạnh ảo** trong cây ban đầu. Do đó, mỗi thành phần liên thông có đúng một đỉnh có nút cha là rỗng.
4.  Từ các tính chất trên, cây phụ trợ trong mọi trường hợp đều xác định duy nhất cây ban đầu, vì vậy mọi thao tác chỉ cần duy trì trên cây phụ trợ.

Giả sử ta có một cây ban đầu như hình dưới đây. (Cạnh in đậm là cạnh thực, cạnh nét đứt là cạnh ảo.)

![tree](images/lct-atree-1.svg)

Theo định nghĩa vừa nêu, cấu trúc của cây phụ trợ được minh họa như sau.

![auxtree](images/lct-atree-2.svg)

### Xét mối quan hệ cấu trúc giữa cây ban đầu và cây phụ trợ

-   Chuỗi thực trong cây ban đầu: các đỉnh đều nằm trong cùng một Splay Tree ở cây phụ trợ.
-   Chuỗi ảo trong cây ban đầu: trong cây phụ trợ, `Father` của gốc Splay chứa đỉnh con trỏ tới đỉnh cha, nhưng cả hai con của đỉnh cha đều không trỏ tới đỉnh con đó.
-   Lưu ý: gốc của cây ban đầu không nhất thiết là gốc của cây phụ trợ.
-   Con trỏ `Father` của cây ban đầu không giống con trỏ `Father` của cây phụ trợ.
-   Cây phụ trợ có thể đổi gốc tùy ý miễn là vẫn thỏa mãn các tính chất của cây phụ trợ và Splay Tree.
-   Việc biến đổi giữa chuỗi ảo và chuỗi thực có thể thực hiện dễ dàng trên cây phụ trợ, đó chính là cách duy trì phân rã chuỗi trên cây một cách động.

### Khai báo các biến sẽ sử dụng

-   `ch[N][2]` con trái và con phải
-   `f[N]` con trỏ cha
-   `sum[N]` tổng trọng số đường đi
-   `val[N]` trọng số đỉnh
-   `tag[N]` nhãn lật ngược (reverse tag)
-   `laz[N]` nhãn trọng số (lazy tag)
-   `siz[N]` kích thước cây con trên cây phụ trợ
-   Other\_Vars

### Khai báo các hàm

#### Hàm cấu trúc dữ liệu thông thường (đúng như tên gọi)

1.  `PushUp(x)`
2.  `PushDown(x)`

#### Hàm của Splay Tree

Dưới đây là các hàm dùng trong Splay Tree, chi tiết có thể xem thêm tại [Splay Tree](./splay.md).

1.  `Get(x)` xác định $x$ là con nào của cha nó.
2.  `Splay(x)` kết hợp với thao tác Rotate để xoay $x$ lên làm **gốc của Splay hiện tại**.
3.  `Rotate(x)` thao tác xoay $x$ lên một tầng.

#### Các thao tác mới

1.  `Access(x)` đưa toàn bộ các đỉnh từ gốc đến $x$ vào cùng một chuỗi thực, khiến đường đi từ gốc đến $x$ trở thành một đường đi thực và nằm trong cùng một Splay Tree. **Chỉ có thao tác này là bắt buộc phải cài đặt, các thao tác khác cài đặt tùy theo đề bài.**
2.  `IsRoot(x)` kiểm tra xem $x$ có phải là gốc của Splay Tree hiện tại hay không.
3.  `Update(x)` trước khi thực hiện thao tác trên `Splay`, đệ quy `PushDown` từ trên xuống dưới để cập nhật thông tin.
4.  `MakeRoot(x)` biến đỉnh $x$ thành gốc của cây chứa nó.
5.  `Link(x, y)` nối một cạnh giữa hai đỉnh $x, y$.
6.  `Cut(x, y)` xóa cạnh giữa hai đỉnh $x, y$.
7.  `Find(x)` tìm chỉ số của đỉnh gốc của cây chứa $x$.
8.  `Fix(x, v)` sửa trọng số đỉnh $x$ thành $v$.
9.  `Split(x, y)` tách riêng đường đi giữa $x$ và $y$ để thuận tiện thực hiện các thao tác trên đoạn.

### Định nghĩa macro

-   `#define ls ch[p][0]`
-   `#define rs ch[p][1]`

## Giải thích các hàm

### `PushUp()`

```cpp
void PushUp(int p) {
  // maintain other variables
  siz[p] = siz[ls] + siz[rs] + 1;
}
```

### `PushDown()`

```cpp
void PushDown(int p) {
  if (tag[p] != std_tag) {
    // pushdown the tag
    tag[p] = std_tag;
  }
}
```

### `Splay() && Rotate()`

Ở đây `Splay()` và `Rotate()` có một số điểm khác biệt so với cài đặt của Splay Tree thông thường.

```cpp
#define Get(x) (ch[f[x]][1] == x)

void Rotate(int x) {
  int y = f[x], z = f[y], k = Get(x);
  if (!isRoot(y)) ch[z][ch[z][1] == y] = x;
  // Dòng trên nhất định phải viết trước, Splay thường không cần vì không có
  // isRoot (sẽ giải thích sau)
  ch[y][k] = ch[x][!k], f[ch[x][!k]] = y;
  ch[x][!k] = y, f[y] = x, f[x] = z;
  PushUp(y), PushUp(x);
}

void Splay(int x) {
  Update(x);  // Sắp thấy ngay bên dưới. Trước khi Splay cần PushDown toàn bộ
              // các đỉnh trên đường đi mà phép xoay sẽ đi qua
  for (int fa; fa = f[x], !isRoot(x); Rotate(x)) {
    if (!isRoot(fa)) Rotate(Get(fa) == Get(x) ? fa : x);
  }
}
```

Các hàm trên có thể tham khảo thêm tại [Splay Tree](./splay.md).

Dưới đây là các hàm đặc trưng riêng của LCT.

### `isRoot()`

```cpp
// Như đã nói ở trên, LCT có tính chất là nếu một con không phải con thực thì
// cha của nó sẽ không trỏ tới nó Vì vậy khi một đỉnh vừa không phải con trái
// của cha nó, vừa không phải con phải của cha nó, thì nó chính là gốc của Splay
// hiện tại
#define isRoot(x) (ch[f[x]][0] != x && ch[f[x]][1] != x)
```

### `Access()`

```cpp
// Access là thao tác cốt lõi của LCT,
// giả sử ta muốn tính toán trên một đường đi, và đường đi đó vừa đúng là một
// Splay hiện tại, thì có thể lấy trực tiếp thông tin của nó. Hãy xem qua đoạn
// code trước, rồi kết hợp hình vẽ để theo dõi quá trình
int Access(int x) {
  int p;
  for (p = 0; x; p = x, x = f[x]) {
    Splay(x), ch[x][1] = p, PushUp(x);
  }
  return p;
}
```

-   Ta có một cây như sau, nét liền là cạnh thực, nét đứt là cạnh ảo.

    ![initial tree](images/lct-access-1.svg)

-   Cây phụ trợ của nó có thể trông như thế này (tùy cách xây dựng mà cấu trúc LCT có thể khác nhau).

    ![initial auxtree](images/lct-access-2.svg)

-   Bây giờ ta cần gọi `Access(N)` để biến tất cả các cạnh trên đường đi từ $A$ đến $N$ thành cạnh thực, kéo thành một Splay Tree.

    ![access tree](images/lct-access-3.svg)

-   Cách thực hiện là cập nhật dần các Splay Tree từ dưới lên trên.

-   Trước tiên ta cần xoay $N$ lên làm gốc của Splay hiện tại.

-   Để đảm bảo tính chất của AuxTree (cây phụ trợ), cạnh thực từ $N$ đến $O$ ban đầu phải đổi thành cạnh ảo.

-   Nhờ tính chất con nhận cha nhưng cha không nhận con, ta có thể đơn phương đổi con phải của $N$ thành `NULL`.

-   Khi đó AuxTree ban đầu sẽ biến đổi từ hình trên thành hình dưới đây.

    ![step 1 auxtree](images/lct-access-4.svg)

-   Bước tiếp theo, ta cũng xoay đỉnh `Father` mà $N$ đang trỏ tới là $I$ lên làm gốc Splay Tree của $I$.

-   Cạnh thực $I$—$K$ ban đầu phải bỏ đi, lúc này ta cho con phải của $I$ trỏ tới $N$, từ đó thu được một Splay Tree gồm $I$—$L$.

    ![step 2 auxtree](images/lct-access-5.svg)

-   Tiếp tục theo các bước vừa rồi, vì `Father` của $I$ trỏ tới $H$, ta xoay $H$ lên làm gốc của Splay Tree chứa nó, rồi gán `rs` của $H$ bằng $I$.

-   Cây sau khi thực hiện sẽ như thế này.

    ![step 3 auxtree](images/lct-access-6.svg)

-   Tương tự, ta thực hiện `Splay(A)`, và cho con phải của $A$ trỏ tới $H$.

-   Thế là ta thu được AuxTree như sau. Và nhận thấy toàn bộ đường đi $A$—$N$ đã nằm trong cùng một Splay Tree.

    ![step final auxtree](images/lct-access-7.svg)

```cpp
// Nhìn lại đoạn code
int Access(int x) {
  int p;
  for (p = 0; x; p = x, x = f[x]) {
    Splay(x), ch[x][1] = p, PushUp(x);
  }
  return p;
}
```

Ta thấy `Access()` thực chất rất đơn giản, chỉ gồm bốn bước thao tác sau:

1.  Xoay đỉnh hiện tại lên gốc.
2.  Đổi con phải thành đỉnh ở bước trước đó.
3.  Cập nhật thông tin của đỉnh hiện tại.
4.  Đổi đỉnh hiện tại thành cha của nó, rồi tiếp tục lặp lại.

Hàm `Access` được cung cấp ở đây còn có một giá trị trả về. Giá trị trả về này tương ứng với chỉ số của đỉnh cha qua cạnh ảo ở lần biến đổi chuỗi thực-ảo cuối cùng. Giá trị này có hai ý nghĩa:

-   Khi thực hiện `Access` liên tiếp hai lần, giá trị trả về của lần `Access` thứ hai chính là LCA của hai đỉnh đó.
-   Biểu thị gốc của Splay Tree chứa chuỗi từ $x$ đến gốc. Đỉnh này chắc chắn đã được xoay lên làm nút gốc và cha của nó chắc chắn là rỗng.

### `Update()`

```cpp
// Chỉ cần pushDown từng tầng từ trên xuống dưới là được
void Update(int p) {
  if (!isRoot(p)) Update(f[p]);
  pushDown(p);
}
```

### `makeRoot()`

-   Tầm quan trọng của `Make_Root()` không hề thua kém `Access()`. Khi duy trì thông tin đường đi, chắc chắn sẽ gặp trường hợp độ sâu trên đường đi không tăng ngặt, mà theo tính chất của AuxTree, một đường đi như vậy không thể nằm trong cùng một Splay Tree.
-   Lúc này ta cần sử dụng đến `Make_Root()`.
-   Tác dụng của `Make_Root()` là biến đỉnh được chỉ định thành gốc của cây ban đầu; hãy xét cách cài đặt thao tác này.
-   Giả sử giá trị trả về của `Access(x)` là $y$, khi đó đường đi từ $x$ đến gốc hiện tại vừa vặn tạo thành một Splay, và gốc của Splay đó là $y$.
-   Hãy hình dung biểu diễn cây bằng đồ thị có hướng, gán cho mỗi cạnh một chiều từ con đến cha. Dễ thấy việc đổi gốc tương đương với việc đảo ngược chiều toàn bộ các cạnh trên đường đi từ $x$ đến gốc (hãy suy nghĩ kỹ về điều này).
-   Do đó chỉ cần lật ngược đoạn đường đi từ $x$ đến gốc hiện tại là được.
-   Vì $y$ là gốc của Splay đại diện cho đường đi từ $x$ đến gốc hiện tại, nên ta chỉ cần lật ngược đoạn trên Splay Tree có gốc là $y$.

```cpp
void makeRoot(int p) {
  p = Access(p);
  swap(ch[p][0], ch[p][1]);
  tag[p] ^= 1;
}
```

### `Link()`

-   Việc Link hai đỉnh thực chất rất đơn giản: trước tiên gọi `Make_Root(x)`, sau đó cho cha của $x$ trỏ tới $y$ là xong. Hiển nhiên thao tác này không thể thực hiện khi hai đỉnh nằm trong cùng một cây, nên nhớ kiểm tra trước.

```cpp
void Link(int x, int p) {
  makeRoot(x);
  splay(x);
  f[x] = p;
}
```

### `Split()`

-   Ý nghĩa của thao tác `Split` rất đơn giản, đó là tách ra một Splay Tree duy trì đường đi từ $x$ đến $y$.
-   Trước tiên gọi `MakeRoot(x)`, sau đó `Access(y)`. Nếu muốn $y$ làm gốc thì gọi thêm `Splay(y)`.
-   Ngoài ra ba thao tác của Split có thể trực tiếp đưa đường đi cần thiết lên cây con tại $y$, giúp thực hiện các thao tác khác.

### `Cut()`

-   `Cut` có hai trường hợp: đảm bảo hợp lệ và không nhất thiết đảm bảo hợp lệ.
-   Nếu đảm bảo hợp lệ, chỉ cần gọi `Split(x, y)`, lúc này $y$ là gốc và $x$ chắc chắn là con trái của nó, chỉ cần ngắt liên kết hai chiều là xong. Như thế này:

```cpp
void Cut(int x, int p) { makeRoot(x), Access(p), Splay(p), ls = f[x] = 0; }
```

Nếu không đảm bảo hợp lệ, ta cần kiểm tra xem cạnh có tồn tại hay không; ở đây có thể chọn dùng `map` để lưu, nhưng cũng có một cách tận dụng tính chất của cây:

Muốn xóa cạnh thì phải thỏa mãn đồng thời ba điều kiện sau:

1.  $x,y$ liên thông.
2.  Trên đường đi giữa $x,y$ không có đỉnh nào khác.
3.  $x$ không có con phải.

Tóm lại, ba câu trên chỉ mang một ý nghĩa: giữa $x$ và $y$ có cạnh nối trực tiếp.

Phần cài đặt cụ thể xin dành làm bài tập suy nghĩ cho các bạn. Kiểm tra liên thông cần dùng hàm `Find` ở phần sau, hai điều kiện còn lại chỉ cần suy nghĩ phân tích cấu trúc một chút là biết cách kiểm tra.

### `Find()`

-   `Find()` tìm gốc của **cây ban đầu** chứa $x$, xin đừng nhầm lẫn giữa gốc của cây ban đầu và gốc của cây phụ trợ. Sau khi gọi `Access(p)`, gọi tiếp `Splay(p)`. Khi đó gốc sẽ là đỉnh có độ sâu nhỏ nhất trong cây, chỉ cần đi mãi sang con trái, đồng thời `PushDown` dọc đường đi là được.
-   Đi mãi cho đến khi không còn `ls`, rất đơn giản.
-   Lưu ý, sau mỗi lần truy vấn cần `Splay` nút tương ứng với kết quả tìm được lên gốc để đảm bảo độ phức tạp.

```cpp
int Find(int p) {
  Access(p);
  Splay(p);
  pushDown(p);
  while (ls) p = ls, pushDown(p);
  Splay(p);
  return p;
}
```

### Lưu ý

-   Trước khi thao tác nhất định phải nghĩ xem có cần `PushUp` hay `PushDown` không; vì LCT rất linh hoạt nên chỉ cần thiếu một lần `PushDown` hoặc `PushUp` là có thể sửa nhầm vào những đỉnh không liên quan!
-   `Rotate` của LCT hơi khác so với Splay thường, `if (!isRoot(y))` nhất định phải đặt lên trước.
-   Thao tác `Splay` trong LCT là xoay lên làm gốc của Splay hiện tại, không có thao tác xoay lên làm con của một đỉnh nào đó vì không cần thiết.

## Độ phức tạp thời gian

Phần lớn các thao tác trong LCT đều dựa trên `Access`, các thao tác còn lại đều có độ phức tạp hằng số, do đó ta chỉ cần phân tích độ phức tạp thời gian của thao tác `Access`.

Trong đó, độ phức tạp thời gian của `Access` chủ yếu đến từ nhiều lần thực hiện `splay` và việc duyệt qua các cạnh ảo trên đường đi; tiếp theo ta sẽ phân tích riêng độ phức tạp của hai phần này.

1.  splay

    -   Định nghĩa $w(x) = \log size(x)$, trong đó $size(x)$ biểu thị tổng số cạnh ảo và cạnh thực trong cây con có gốc là $x$.

    -   Định nghĩa hàm thế năng $\Phi = \sum_{x \in T} w(x)$, trong đó $T$ biểu thị tập hợp tất cả các đỉnh.

    Từ phần phân tích [Độ phức tạp thời gian của Splay](./splay.md#độ-phức-tạp-thời-gian), dễ thấy độ phức tạp thời gian khấu hao của thao tác `splay` là $O(\log n)$.

2.  Duyệt cạnh ảo

    Tham khảo [Heavy-Light Decomposition](../graph/hld.md#heavy-light-decomposition-phân-rã-chuỗi-nặng), định nghĩa hai loại cạnh ảo:

    -   **Cạnh ảo nặng**: cạnh ảo từ đỉnh $v$ lên đỉnh cha của nó, thỏa mãn $size(v) > \frac{1}{2} size(parent(v))$.

    -   **Cạnh ảo nhẹ**: cạnh ảo từ đỉnh $v$ lên đỉnh cha của nó, thỏa mãn $size(v) \leq \frac{1}{2} size(parent(v))$.

    Để xử lý các cạnh ảo, ta có thể dùng phân tích thế năng, định nghĩa hàm thế năng $\Phi$ là tổng số cạnh ảo nặng, và chi phí khấu hao $c_i = t_i + \Delta \Phi_i$, trong đó $t_i$ là chi phí thực tế của thao tác, $\Delta \Phi_i$ là độ biến thiên thế năng.

    -   Sau khi đi qua một cạnh ảo nặng, ta sẽ chuyển cạnh ảo nặng đó thành cạnh thực; thao tác này làm giảm $1$ đơn vị thế năng vì nó tối ưu hóa cấu trúc cây bằng cách củng cố liên kết quan trọng. Và do chi phí thao tác thực tế là $O(1)$ triệt tiêu với độ giảm thế năng nên không làm tăng chi phí khấu hao; toàn bộ chi phí khấu hao tập trung vào việc xử lý các cạnh ảo nhẹ.

    -   Mỗi lần thao tác `Access` đi qua tối đa $O(\log n)$ cạnh ảo nhẹ, do đó tiêu tốn tối đa $O(\log n)$ chi phí thao tác thực tế, và chuyển hóa tạo ra tối đa $O(\log n)$ cạnh ảo nặng, tức thế năng tăng thêm tối đa $O(\log n)$.

    Từ đó, độ phức tạp khấu hao cuối cùng của việc duyệt cạnh ảo bằng tổng chi phí thao tác thực tế và độ biến thiên thế năng, tức là $O(\log n)$.

Tóm lại, độ phức tạp thời gian của thao tác `Access` trong LCT bằng tổng độ phức tạp của `splay` và việc duyệt cạnh ảo, nên độ phức tạp khấu hao cuối cùng là $O(\log n)$. Nghĩa là với LCT có $n$ đỉnh, thực hiện $m$ thao tác `Access` mất thời gian $O(n \log n + m \log n)$, và kéo theo các thao tác dựa trên `Access` như `Cut`, `Link`, `Findroot`, v.v. cũng có độ phức tạp khấu hao là $O(\log n)$.

## Bài tập

-   [「BZOJ 3282」Tree](https://hydro.ac/p/bzoj-P3282)
-   [「HNOI2010」Đàn phi miên dương (Cừu bật nhảy)](https://www.luogu.com.cn/problem/P3203)

## Duy trì thông tin chuỗi trên cây

Thông qua thao tác `Split(x,y)`, LCT có thể tách đường đi từ đỉnh $x$ đến đỉnh $y$ trên cây vào một Splay có gốc tại $y$, biến việc sửa đổi và thống kê thông tin chuỗi trên cây thành thao tác trên cây cân bằng, giúp LCT có lợi thế lớn trong việc duy trì thông tin chuỗi. Ngoài ra, tìm kiếm nhị phân trên chuỗi cây bằng LCT có độ phức tạp ít hơn một thừa số $O(\log n)$ so với Heavy-Light Decomposition.

???+ note "Bài tập ví dụ [「Đội tuyển Quốc gia」Tree II](https://www.luogu.com.cn/problem/P1501)"
    Cho một cây có $n$ đỉnh, trọng số ban đầu của mỗi đỉnh là $1$. Có $q$ thao tác, mỗi thao tác thuộc một trong bốn loại sau:
    
    1.  `- u1 v1 u2 v2`: xóa cạnh giữa hai đỉnh $u_1,v_1$ trên cây và nối cạnh giữa hai đỉnh $u_2,v_2$, đảm bảo thao tác hợp lệ và sau khi nối vẫn là một cây.
    2.  `+ u v c`: cộng thêm $c$ vào trọng số của tất cả các đỉnh trên đường đi giữa $u,v$.
    3.  `* u v c`: nhân $c$ vào trọng số của tất cả các đỉnh trên đường đi giữa $u,v$.
    4.  `/ u v`: in ra tổng trọng số các đỉnh trên đường đi giữa $u,v$ sau khi lấy modulo $51061$.
    
        $1\le n,q\le 10^5,0\le c\le 10^4$
    
        Thao tác `-` có thể thực hiện trực tiếp bằng `Cut(u1,v1),Link(u2,v2)`.

Khi sửa đổi đường đi giữa hai đỉnh $u,v$ trên cây, trước tiên gọi `Split(u,v)`.

Bài toán này yêu cầu thực hiện các thao tác cộng trên cây con, nhân trên cây con và tính tổng trên cây con trong cây phụ trợ, nên ngoài nhãn lật ngược cây con cần duy trì như LCT thông thường, ta còn phải duy trì nhãn cộng và nhãn nhân cho cây con. Cách xử lý nhãn giống hệt như trên Splay.

Khi đánh dấu và đẩy nhãn cộng xuống, lượng thay đổi của tổng trọng số cây con phụ thuộc vào số đỉnh trong cây con, vì vậy ta cần duy trì thêm kích thước cây con `siz`.

Khi đẩy nhãn xuống, cần chú ý thứ tự: đẩy nhãn nhân xuống trước rồi mới đẩy nhãn cộng. Nhãn lật ngược cây con không xung đột với hai nhãn cộng và nhân.

??? note "Mã nguồn tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    using namespace std;
    constexpr long long MAXN = 100010;
    constexpr long long mod = 51061;
    long long n, q, u, v, c;
    char op;
    
    struct Splay {
      long long ch[MAXN][2], fa[MAXN], siz[MAXN], val[MAXN], sum[MAXN], rev[MAXN],
          add[MAXN], mul[MAXN];
    
      void clear(long long x) {
        ch[x][0] = ch[x][1] = fa[x] = siz[x] = val[x] = sum[x] = rev[x] = add[x] =
            0;
        mul[x] = 1;
      }
    
      long long getch(long long x) { return (ch[fa[x]][1] == x); }
    
      long long isroot(long long x) {
        clear(0);
        return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
      }
    
      void maintain(long long x) {
        clear(0);
        siz[x] = (siz[ch[x][0]] + 1 + siz[ch[x][1]]) % mod;
        sum[x] = (sum[ch[x][0]] + val[x] + sum[ch[x][1]]) % mod;
      }
    
      void pushdown(long long x) {
        clear(0);
        if (mul[x] != 1) {
          if (ch[x][0])
            mul[ch[x][0]] = (mul[x] * mul[ch[x][0]]) % mod,
            val[ch[x][0]] = (val[ch[x][0]] * mul[x]) % mod,
            sum[ch[x][0]] = (sum[ch[x][0]] * mul[x]) % mod,
            add[ch[x][0]] = (add[ch[x][0]] * mul[x]) % mod;
          if (ch[x][1])
            mul[ch[x][1]] = (mul[x] * mul[ch[x][1]]) % mod,
            val[ch[x][1]] = (val[ch[x][1]] * mul[x]) % mod,
            sum[ch[x][1]] = (sum[ch[x][1]] * mul[x]) % mod,
            add[ch[x][1]] = (add[ch[x][1]] * mul[x]) % mod;
          mul[x] = 1;
        }
        if (add[x]) {
          if (ch[x][0])
            add[ch[x][0]] = (add[ch[x][0]] + add[x]) % mod,
            val[ch[x][0]] = (val[ch[x][0]] + add[x]) % mod,
            sum[ch[x][0]] = (sum[ch[x][0]] + add[x] * siz[ch[x][0]] % mod) % mod;
          if (ch[x][1])
            add[ch[x][1]] = (add[ch[x][1]] + add[x]) % mod,
            val[ch[x][1]] = (val[ch[x][1]] + add[x]) % mod,
            sum[ch[x][1]] = (sum[ch[x][1]] + add[x] * siz[ch[x][1]] % mod) % mod;
          add[x] = 0;
        }
        if (rev[x]) {
          if (ch[x][0]) rev[ch[x][0]] ^= 1, swap(ch[ch[x][0]][0], ch[ch[x][0]][1]);
          if (ch[x][1]) rev[ch[x][1]] ^= 1, swap(ch[ch[x][1]][0], ch[ch[x][1]][1]);
          rev[x] = 0;
        }
      }
    
      void update(long long x) {
        if (!isroot(x)) update(fa[x]);
        pushdown(x);
      }
    
      void print(long long x) {
        if (!x) return;
        pushdown(x);
        print(ch[x][0]);
        printf("%lld ", x);
        print(ch[x][1]);
      }
    
      void rotate(long long x) {
        long long y = fa[x], z = fa[y], chx = getch(x), chy = getch(y);
        fa[x] = z;
        if (!isroot(y)) ch[z][chy] = x;
        ch[y][chx] = ch[x][chx ^ 1];
        fa[ch[x][chx ^ 1]] = y;
        ch[x][chx ^ 1] = y;
        fa[y] = x;
        maintain(y);
        maintain(x);
        maintain(z);
      }
    
      void splay(long long x) {
        update(x);
        for (long long f = fa[x]; f = fa[x], !isroot(x); rotate(x))
          if (!isroot(f)) rotate(getch(x) == getch(f) ? f : x);
      }
    
      void access(long long x) {
        for (long long f = 0; x; f = x, x = fa[x])
          splay(x), ch[x][1] = f, maintain(x);
      }
    
      void makeroot(long long x) {
        access(x);
        splay(x);
        swap(ch[x][0], ch[x][1]);
        rev[x] ^= 1;
      }
    
      long long find(long long x) {
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);
        return x;
      }
    } st;
    
    main() {
      scanf("%lld%lld", &n, &q);
      for (long long i = 1; i <= n; i++) st.val[i] = 1, st.maintain(i);
      for (long long i = 1; i < n; i++) {
        scanf("%lld%lld", &u, &v);
        if (st.find(u) != st.find(v)) st.makeroot(u), st.fa[u] = v;
      }
      while (q--) {
        scanf(" %c%lld%lld", &op, &u, &v);
        if (op == '+') {
          scanf("%lld", &c);
          st.makeroot(u), st.access(v), st.splay(v);
          st.val[v] = (st.val[v] + c) % mod;
          st.sum[v] = (st.sum[v] + st.siz[v] * c % mod) % mod;
          st.add[v] = (st.add[v] + c) % mod;
        }
        if (op == '-') {
          st.makeroot(u);
          st.access(v);
          st.splay(v);
          if (st.ch[v][0] == u && !st.ch[u][1]) st.ch[v][0] = st.fa[u] = 0;
          scanf("%lld%lld", &u, &v);
          if (st.find(u) != st.find(v)) st.makeroot(u), st.fa[u] = v;
        }
        if (op == '*') {
          scanf("%lld", &c);
          st.makeroot(u), st.access(v), st.splay(v);
          st.val[v] = st.val[v] * c % mod;
          st.sum[v] = st.sum[v] * c % mod;
          st.mul[v] = st.mul[v] * c % mod;
        }
        if (op == '/')
          st.makeroot(u), st.access(v), st.splay(v), printf("%lld\n", st.sum[v]);
      }
      return 0;
    }
    ```

### Bài tập

-   [luogu P3690【Mẫu】Link Cut Tree (Cây động)](https://www.luogu.com.cn/problem/P3690)
-   [「SDOI2011」Tô màu](https://www.luogu.com.cn/problem/P2486)
-   [「SHOI2014」Cây thần kinh tam phân](https://loj.ac/problem/2187)

## Duy trì tính chất liên thông

### Kiểm tra tính liên thông

Nhờ hàm `Find()` của LCT, ta có thể kiểm tra xem hai đỉnh trên rừng động có liên thông với nhau hay không. Nếu `Find(x)==Find(y)` thì chứng tỏ hai đỉnh $x,y$ nằm trên cùng một cây và liên thông với nhau.

???+ note "Bài tập ví dụ [「SDOI2008」Khảo sát hang động](https://www.luogu.com.cn/problem/P2147)"
    Ban đầu có $n$ đỉnh độc lập, thực hiện $m$ thao tác. Mỗi thao tác là một trong các loại sau:
    
    1.  `Connect u v`: nối một cạnh giữa hai đỉnh $u,v$.
    2.  `Destroy u v`: xóa cạnh giữa hai đỉnh $u,v$, đảm bảo trước đó có tồn tại cạnh này.
    3.  `Query u v`: hỏi hai đỉnh $u,v$ có liên thông với nhau hay không.
    
    Đảm bảo tại mọi thời điểm đồ thị luôn có dạng một rừng.
    
    $n\le 10^4, m\le 2\times 10^5$

??? note "Mã nguồn tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    using namespace std;
    constexpr int MAXN = 10010;
    
    struct Splay {
      int ch[MAXN][2], fa[MAXN], tag[MAXN];
    
      void clear(int x) { ch[x][0] = ch[x][1] = fa[x] = tag[x] = 0; }
    
      int getch(int x) { return ch[fa[x]][1] == x; }
    
      int isroot(int x) { return ch[fa[x]][0] != x && ch[fa[x]][1] != x; }
    
      void pushdown(int x) {
        if (tag[x]) {
          if (ch[x][0]) swap(ch[ch[x][0]][0], ch[ch[x][0]][1]), tag[ch[x][0]] ^= 1;
          if (ch[x][1]) swap(ch[ch[x][1]][0], ch[ch[x][1]][1]), tag[ch[x][1]] ^= 1;
          tag[x] = 0;
        }
      }
    
      void update(int x) {
        if (!isroot(x)) update(fa[x]);
        pushdown(x);
      }
    
      void rotate(int x) {
        int y = fa[x], z = fa[y], chx = getch(x), chy = getch(y);
        fa[x] = z;
        if (!isroot(y)) ch[z][chy] = x;
        ch[y][chx] = ch[x][chx ^ 1];
        fa[ch[x][chx ^ 1]] = y;
        ch[x][chx ^ 1] = y;
        fa[y] = x;
      }
    
      void splay(int x) {
        update(x);
        for (int f = fa[x]; f = fa[x], !isroot(x); rotate(x))
          if (!isroot(f)) rotate(getch(x) == getch(f) ? f : x);
      }
    
      void access(int x) {
        for (int f = 0; x; f = x, x = fa[x]) splay(x), ch[x][1] = f;
      }
    
      void makeroot(int x) {
        access(x);
        splay(x);
        swap(ch[x][0], ch[x][1]);
        tag[x] ^= 1;
      }
    
      int find(int x) {
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);
        return x;
      }
    } st;
    
    int n, q, x, y;
    char op[MAXN];
    
    int main() {
      scanf("%d%d", &n, &q);
      while (q--) {
        scanf("%s%d%d", op, &x, &y);
        if (op[0] == 'Q') {
          if (st.find(x) == st.find(y))
            printf("Yes\n");
          else
            printf("No\n");
        }
        if (op[0] == 'C')
          if (st.find(x) != st.find(y)) st.makeroot(x), st.fa[x] = y;
        if (op[0] == 'D') {
          st.makeroot(x);
          st.access(y);
          st.splay(y);
          if (st.ch[y][0] == x && !st.ch[x][1]) st.ch[y][0] = st.fa[x] = 0;
        }
      }
      return 0;
    }
    ```

### Duy trì thành phần song liên thông cạnh

Nếu cần nén các thành phần song liên thông cạnh (Edge-BCC) thành một đỉnh, mỗi khi thêm một cạnh, nếu hai đỉnh được nối trên cây đã liên thông với nhau, thì toàn bộ các đỉnh trên đường đi đó đều sẽ bị nén thành một đỉnh duy nhất.

???+ note "Bài tập ví dụ [「AHOI2005」Quy hoạch tuyến bay](https://www.luogu.com.cn/problem/P2542)"
    Cho $n$ đỉnh, ban đầu có $m$ cạnh vô hướng, và $q$ thao tác, mỗi thao tác là một trong các loại sau:
    
    1.  `0 u v`: xóa cạnh nối giữa $u,v$, đảm bảo tại thời điểm đó có tồn tại cạnh này.
    2.  `1 u v`: truy vấn số lượng cạnh bắt buộc phải đi qua trên mọi đường đi có thể giữa hai đỉnh $u,v$ tại thời điểm hiện tại.
    
    Đảm bảo đồ thị luôn liên thông tại mọi thời điểm.
    
    $1<n<3\times 10^4,1<m<10^5,0\le q\le 4\times 10^4$

Có thể nhận thấy số lượng cạnh bắt buộc phải đi qua trên mọi đường đi có thể giữa hai đỉnh $u,v$ bằng số đỉnh trên đường đi giữa đỉnh chứa $u$ và đỉnh chứa $v$ sau khi nén tất cả các thành phần song liên thông cạnh thành một đỉnh, trừ đi $1$.

Do thao tác xóa cạnh trong đề bài khó xử lý trực tiếp, ta xử lý ngoại tuyến (offline) theo thứ tự ngược lại, biến xóa cạnh thành thêm cạnh.

Khi thêm một cạnh, nếu hai đỉnh ban đầu chưa liên thông, ta nối hai đỉnh đó trên LCT; ngược lại, ta tách đường đi giữa hai đỉnh này trên LCT trước khi thêm cạnh, duyệt qua cây con tương ứng trên cây phụ trợ (tương đương duyệt toàn bộ đường đi), gộp các đỉnh này lại và dùng DSU (Disjoint Set Union) để duy trì thông tin sau khi gộp.

Sử dụng phần tử đại diện trong DSU sau khi gộp để thay thế cho đường đi ban đầu trên cây. Lưu ý rằng sau đó mọi thao tác đều phải tìm phần tử đại diện của đỉnh thao tác trong DSU trước rồi mới thực hiện trên phần tử đại diện đó.

??? note "Mã nguồn tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <map>
    using namespace std;
    constexpr int MAXN = 200010;
    int f[MAXN];
    
    int findp(int x) { return f[x] ? f[x] = findp(f[x]) : x; }
    
    void merge(int x, int y) {
      x = findp(x);
      y = findp(y);
      if (x != y) f[x] = y;
    }
    
    struct Splay {
      int ch[MAXN][2], fa[MAXN], tag[MAXN], siz[MAXN];
    
      void clear(int x) { ch[x][0] = ch[x][1] = fa[x] = tag[x] = siz[x] = 0; }
    
      int getch(int x) { return ch[findp(fa[x])][1] == x; }
    
      int isroot(int x) {
        return ch[findp(fa[x])][0] != x && ch[findp(fa[x])][1] != x;
      }
    
      void maintain(int x) {
        clear(0);
        if (x) siz[x] = siz[ch[x][0]] + 1 + siz[ch[x][1]];
      }
    
      void pushdown(int x) {
        if (tag[x]) {
          if (ch[x][0]) tag[ch[x][0]] ^= 1, swap(ch[ch[x][0]][0], ch[ch[x][0]][1]);
          if (ch[x][1]) tag[ch[x][1]] ^= 1, swap(ch[ch[x][1]][0], ch[ch[x][1]][1]);
          tag[x] = 0;
        }
      }
    
      void print(int x) {
        if (!x) return;
        pushdown(x);
        print(ch[x][0]);
        printf("%d ", x);
        print(ch[x][1]);
      }
    
      void update(int x) {
        if (!isroot(x)) update(findp(fa[x]));
        pushdown(x);
      }
    
      void rotate(int x) {
        x = findp(x);
        int y = findp(fa[x]), z = findp(fa[y]), chx = getch(x), chy = getch(y);
        fa[x] = z;
        if (!isroot(y)) ch[z][chy] = x;
        ch[y][chx] = ch[x][chx ^ 1];
        fa[ch[x][chx ^ 1]] = y;
        ch[x][chx ^ 1] = y;
        fa[y] = x;
        maintain(y);
        maintain(x);
        if (z) maintain(z);
      }
    
      void splay(int x) {
        x = findp(x);
        update(x);
        for (int f = findp(fa[x]); f = findp(fa[x]), !isroot(x); rotate(x))
          if (!isroot(f)) rotate(getch(x) == getch(f) ? f : x);
      }
    
      void access(int x) {
        for (int f = 0; x; f = x, x = findp(fa[x]))
          splay(x), ch[x][1] = f, maintain(x);
      }
    
      void makeroot(int x) {
        x = findp(x);
        access(x);
        splay(x);
        tag[x] ^= 1;
        swap(ch[x][0], ch[x][1]);
      }
    
      int find(int x) {
        x = findp(x);
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);
        return x;
      }
    
      void dfs(int x) {
        pushdown(x);
        if (ch[x][0]) dfs(ch[x][0]), merge(ch[x][0], x);
        if (ch[x][1]) dfs(ch[x][1]), merge(ch[x][1], x);
      }
    } st;
    
    int n, m, q, x, y, cur, ans[MAXN];
    
    struct oper {
      int op, a, b;
    } s[MAXN];
    
    map<pair<int, int>, int> mp;
    
    int main() {
      scanf("%d%d", &n, &m);
      for (int i = 1; i <= n; i++) st.maintain(i);
      for (int i = 1; i <= m; i++)
        scanf("%d%d", &x, &y), mp[{x, y}] = mp[{y, x}] = 1;
      while (scanf("%d", &s[++q].op)) {
        if (s[q].op == -1) {
          q--;
          break;
        }
        scanf("%d%d", &s[q].a, &s[q].b);
        if (!s[q].op) mp[{s[q].a, s[q].b}] = mp[{s[q].b, s[q].a}] = 0;
      }
      reverse(s + 1, s + q + 1);
      for (map<pair<int, int>, int>::iterator it = mp.begin(); it != mp.end(); it++)
        if (it->second) {
          mp[{it->first.second, it->first.first}] = 0;
          x = findp(it->first.first);
          y = findp(it->first.second);
          if (st.find(x) != st.find(y))
            st.makeroot(x), st.fa[x] = y;
          else {
            if (x == y) continue;
            st.makeroot(x);
            st.access(y);
            st.splay(y);
            st.dfs(y);
            int t = findp(y);
            st.fa[t] = findp(st.fa[y]);
            st.ch[t][0] = st.ch[t][1] = 0;
            st.maintain(t);
          }
        }
      for (int i = 1; i <= q; i++) {
        if (s[i].op == 0) {
          x = findp(s[i].a);
          y = findp(s[i].b);
          st.makeroot(x);
          st.access(y);
          st.splay(y);
          st.dfs(y);
          int t = findp(y);
          st.fa[t] = st.fa[y];
          st.ch[t][0] = st.ch[t][1] = 0;
          st.maintain(t);
        }
        if (s[i].op == 1) {
          x = findp(s[i].a);
          y = findp(s[i].b);
          st.makeroot(x);
          st.access(y);
          st.splay(y);
          ans[++cur] = st.siz[y] - 1;
        }
      }
      for (int i = cur; i >= 1; i--) printf("%d\n", ans[i]);
      return 0;
    }
    ```

### Bài tập

-   [Luogu P3950 Xung đột bộ lạc](https://www.luogu.com.cn/problem/P3950)
-   [BZOJ 4998 Liên minh hành tinh](https://hydro.ac/p/bzoj-P4998)
-   [BZOJ 2959 Chạy đường dài](https://hydro.ac/p/bzoj-P2959)

## Duy trì trọng số cạnh

LCT không thể xử lý trực tiếp trọng số cạnh; khi đó ta cần tạo thêm một đỉnh tương ứng cho mỗi cạnh để thuận tiện truy vấn thông tin cạnh trên chuỗi. Tận dụng kỹ thuật này có thể duy trì cây khung một cách động.

???+ note "Bài tập ví dụ [luogu P4234 Cây khung có độ chênh lệch nhỏ nhất](https://www.luogu.com.cn/problem/P4234)"
    Cho một đồ thị vô hướng có trọng số gồm $n$ đỉnh và $m$ cạnh, hãy tìm cây khung có hiệu giữa trọng số cạnh lớn nhất và trọng số cạnh nhỏ nhất là nhỏ nhất, và in ra hiệu đó.
    
    Dữ liệu đảm bảo tồn tại ít nhất một cây khung.
    
    $1\le n\le 5\times 10^4,1\le m\le 2\times 10^5,1\le w_i\le 10^4$

Sắp xếp các cạnh theo trọng số tăng dần; khi duyệt chọn cạnh lớn nhất (bên phải nhất), để đạt kết quả tối ưu, ta cần làm cho trọng số của cạnh nhỏ nhất lớn nhất có thể.

Mỗi lần thêm cạnh theo thứ tự, nếu hai đỉnh chuẩn bị nối đã liên thông với nhau thì xóa đi cạnh có trọng số nhỏ nhất trên đường đi giữa hai đỉnh đó. Nếu toàn bộ đồ thị đã liên thông thành một cây, ta dùng trọng số cạnh hiện tại trừ đi trọng số cạnh nhỏ nhất để cập nhật đáp án. Trọng số cạnh nhỏ nhất có thể cập nhật bằng kỹ thuật hai con trỏ (Two Pointers).

Trên LCT không có quan hệ cha-con cố định, nên không thể lưu trọng số cạnh vào trọng số đỉnh.

Để lưu thông tin cạnh trên chuỗi cây, ta có thể dùng kỹ thuật **tách cạnh** (edge splitting). Tạo một đỉnh tương ứng cho mỗi cạnh, nối một cạnh từ đỉnh mới này tới hai đầu mút của cạnh đó; các thao tác nối cạnh và xóa cạnh ban đầu đều trở thành hai thao tác.

??? note "Mã nguồn tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <set>
    using namespace std;
    constexpr int MAXN = 5000010;
    
    struct Splay {
      int ch[MAXN][2], fa[MAXN], tag[MAXN], val[MAXN], minn[MAXN];
    
      void clear(int x) {
        ch[x][0] = ch[x][1] = fa[x] = tag[x] = val[x] = minn[x] = 0;
      }
    
      int getch(int x) { return ch[fa[x]][1] == x; }
    
      int isroot(int x) { return ch[fa[x]][0] != x && ch[fa[x]][1] != x; }
    
      void maintain(int x) {
        if (!x) return;
        minn[x] = x;
        if (ch[x][0]) {
          if (val[minn[ch[x][0]]] < val[minn[x]]) minn[x] = minn[ch[x][0]];
        }
        if (ch[x][1]) {
          if (val[minn[ch[x][1]]] < val[minn[x]]) minn[x] = minn[ch[x][1]];
        }
      }
    
      void pushdown(int x) {
        if (tag[x]) {
          if (ch[x][0]) tag[ch[x][0]] ^= 1, swap(ch[ch[x][0]][0], ch[ch[x][0]][1]);
          if (ch[x][1]) tag[ch[x][1]] ^= 1, swap(ch[ch[x][1]][0], ch[ch[x][1]][1]);
          tag[x] = 0;
        }
      }
    
      void update(int x) {
        if (!isroot(x)) update(fa[x]);
        pushdown(x);
      }
    
      void print(int x) {
        if (!x) return;
        pushdown(x);
        print(ch[x][0]);
        printf("%d ", x);
        print(ch[x][1]);
      }
    
      void rotate(int x) {
        int y = fa[x], z = fa[y], chx = getch(x), chy = getch(y);
        fa[x] = z;
        if (!isroot(y)) ch[z][chy] = x;
        ch[y][chx] = ch[x][chx ^ 1];
        fa[ch[x][chx ^ 1]] = y;
        ch[x][chx ^ 1] = y;
        fa[y] = x;
        maintain(y);
        maintain(x);
        if (z) maintain(z);
      }
    
      void splay(int x) {
        update(x);
        for (int f = fa[x]; f = fa[x], !isroot(x); rotate(x))
          if (!isroot(f)) rotate(getch(x) == getch(f) ? f : x);
      }
    
      void access(int x) {
        for (int f = 0; x; f = x, x = fa[x]) splay(x), ch[x][1] = f, maintain(x);
      }
    
      void makeroot(int x) {
        access(x);
        splay(x);
        tag[x] ^= 1;
        swap(ch[x][0], ch[x][1]);
      }
    
      int find(int x) {
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);
        return x;
      }
    
      void link(int x, int y) {
        makeroot(x);
        fa[x] = y;
      }
    
      void cut(int x, int y) {
        makeroot(x);
        access(y);
        splay(y);
        ch[y][0] = fa[x] = 0;
        maintain(y);
      }
    } st;
    
    constexpr int inf = 2e9 + 1;
    int n, m, ans, nww, x, y;
    
    struct Edge {
      int u, v, w;
    
      bool operator<(Edge x) const { return w < x.w; };
    } s[MAXN];
    
    multiset<int> mp;
    
    int main() {
      scanf("%d%d", &n, &m);
      for (int i = 1; i <= n; i++) st.val[i] = inf, st.maintain(i);
      for (int i = 1; i <= m; i++) scanf("%d%d%d", &s[i].u, &s[i].v, &s[i].w);
      sort(s + 1, s + m + 1);
      for (int i = 1; i <= m; i++) st.val[n + i] = s[i].w, st.maintain(n + i);
      for (int i = 1; i <= m; i++) {
        x = s[i].u;
        y = s[i].v;
        if (x == y) continue;
        if (st.find(x) != st.find(y)) {
          nww++;
          st.link(x, n + i);
          st.link(n + i, y);
          mp.insert(s[i].w);
          if (nww == n - 1) ans = s[i].w - (*(mp.begin()++));
        } else {
          st.makeroot(x);
          st.access(y);
          st.splay(y);
          int t = st.minn[y] - n;
          st.cut(s[t].u, t + n);
          st.cut(t + n, s[t].v);
          mp.erase(mp.find(s[t].w));
          st.link(x, n + i);
          st.link(n + i, y);
          mp.insert(s[i].w);
          if (nww == n - 1) ans = min(ans, s[i].w - (*(mp.begin()++)));
        }
      }
      printf("%d\n", ans);
      return 0;
    }
    ```

### Bài tập

-   [「WC2006」Cục trưởng Thủy lợi](https://www.luogu.com.cn/problem/P4172)
-   [「BJWC2010」Cây khung nhỏ thứ hai nghiêm ngặt](https://www.luogu.com.cn/problem/P4180)
-   [「NOI2014」Khu rừng ma thuật](https://uoj.ac/problem/3)

## Duy trì thông tin cây con

LCT không mạnh về việc duy trì thông tin cây con. Bằng cách thống kê thông tin tất cả các cây con ảo của một đỉnh, ta có thể tính được thông tin của cả cây.

???+ note "Bài tập ví dụ [「BJOI2014」Đại dung hợp](https://loj.ac/problem/2230)"
    Cho $n$ đỉnh và $q$ thao tác, mỗi thao tác có một trong các dạng sau:
    
    1.  `A x y` nối một cạnh giữa hai đỉnh $x$ và $y$.
    2.  `Q x y` cho một cạnh $(x,y)$ đã tồn tại, hỏi có bao nhiêu đường đi đơn chứa cạnh $(x,y)$.
    
    Đảm bảo tại mọi thời điểm, đồ thị luôn có dạng một rừng.
    
    $1\le n,q,x,y\le 10^5$

Hãy xét một cách diễn đạt khác cho truy vấn `Q`: ta thấy đáp án bằng tích của số đỉnh ở phía $x$ và số đỉnh ở phía $y$ của cạnh $(x,y)$, tức là số đỉnh của hai cây chứa $x$ và $y$ sau khi cắt cạnh $(x,y)$. Để loại bỏ ảnh hưởng của việc cắt cạnh, sau khi truy vấn ta nối lại cạnh $(x,y)$.

Các thao tác trong bài toán vừa có nối cạnh, vừa có xóa cạnh, lại đảm bảo tại mọi thời điểm đồ thị là một rừng, khiến ta nghĩ ngay đến việc dùng LCT để duy trì. Tuy nhiên bài này LCT phải duy trì kích thước cây con chứ không phải thông tin trên một chuỗi như thường lệ, mà cấu trúc của LCT lại **con nhận cha, cha không nhận con**, không tiện thống kê trực tiếp thông tin cây con. Vậy phải làm sao?

Cách giải quyết là thống kê đóng góp của tất cả các cây con tương ứng với các con ảo của đỉnh $x$ (tức là các đỉnh có cha là $x$, nhưng không nằm trong con trái hay con phải của $x$ trên Splay).

Định nghĩa $siz2[x]$ là tổng số đỉnh thuộc các cây con của mọi con ảo của đỉnh $x$, và $siz[x]$ là tổng số đỉnh trong cây con của đỉnh $x$.

Khác với cách duy trì số nút trong cây con trên Splay thông thường, khi tính số đỉnh trong cây con của $x$, ta cần cộng thêm $siz2[x]$, tức là:

```cpp
void maintain(int x) {
  clear(0);
  if (x) siz[x] = siz[ch[x][0]] + 1 + siz[ch[x][1]] + siz2[x];
}
```

Hơn nữa, mỗi khi **thay đổi hình thái của Splay** (tức là thay đổi con trỏ con trái hoặc con phải của một đỉnh trên Splay), ta cần cập nhật kịp thời giá trị $siz2[x]$.

Trong các thao tác `Rotate(),Splay()`, ta chỉ thay đổi vị trí tương đối giữa các nút trong Splay chứ không làm thay đổi tính thực-ảo của bất kỳ cạnh nào, nên không cần sửa $siz2[x]$.

Trong thao tác `access`, sau mỗi lần `splay` xong, con phải của đỉnh vừa `splay` sẽ bị thay đổi, tức là tính thực-ảo của cạnh nối với con phải cũ và cạnh nối với con phải mới đã thay đổi; ta cần cộng thêm đóng góp của cây con vừa trở thành cạnh ảo, và trừ đi đóng góp của cây con vừa trở thành cạnh thực. Code như sau:

```cpp
void access(int x) {
  for (int f = 0; x; f = x, x = fa[x])
    splay(x), siz2[x] += siz[ch[x][1]] - siz[f], ch[x][1] = f, maintain(x);
}
```

Trong các thao tác `MakeRoot(),Find()`, ta chỉ gọi các hàm trước đó hoặc di chuyển theo cạnh trên Splay, nên không cần sửa đổi gì.

Khi nối hai đỉnh, ta sửa đổi cha của một đỉnh. Ta cần cộng thêm đóng góp kích thước cây con của đỉnh con mới vào giá trị $siz2$ của đỉnh cha.

```cpp
st.makeroot(x);
st.makeroot(y);
st.fa[x] = y;
st.siz2[y] += st.siz[x];
```

Khi cắt một cạnh, ta chỉ xóa một cạnh thực trên Splay, thao tác `Maintain` sẽ tự cập nhật thông tin này nên không cần sửa đổi gì thêm.

Trên đây là các chi tiết cần chỉnh sửa trong code; cuối cùng xin tóm tắt yêu cầu và phương pháp duy trì thông tin cây con bằng LCT:

1.  Thông tin cần duy trì phải có **tính trừ được** (invertibility), chẳng hạn như số đỉnh cây con, tổng trọng số cây con; không thể duy trì trực tiếp giá trị lớn nhất/nhỏ nhất của cây con vì khi chuyển một cạnh ảo thành cạnh thực cần loại bỏ đóng góp của cạnh ảo cũ.
2.  Tạo thêm một biến phụ lưu đóng góp của các cây con ảo, cộng vào đáp án của đỉnh hiện tại khi thống kê, và cập nhật kịp thời khi thay đổi tính thực-ảo của cạnh.
3.  Phần còn lại giống LCT thông thường, khi thống kê thông tin cây con nhất định phải đưa đỉnh đó lên làm gốc.
4.  Nếu thông tin cần duy trì không có tính trừ được, chẳng hạn như duy trì cực trị trên đoạn, có thể mở thêm một cây cân bằng tại mỗi đỉnh để duy trì cực trị trong các cây con ảo của đỉnh đó.

??? note "Mã nguồn tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    using namespace std;
    constexpr int MAXN = 100010;
    using ll = long long;
    
    struct Splay {
      int ch[MAXN][2], fa[MAXN], siz[MAXN], siz2[MAXN], tag[MAXN];
    
      void clear(int x) {
        ch[x][0] = ch[x][1] = fa[x] = siz[x] = siz2[x] = tag[x] = 0;
      }
    
      int getch(int x) { return ch[fa[x]][1] == x; }
    
      int isroot(int x) { return ch[fa[x]][0] != x && ch[fa[x]][1] != x; }
    
      void maintain(int x) {
        clear(0);
        if (x) siz[x] = siz[ch[x][0]] + 1 + siz[ch[x][1]] + siz2[x];
      }
    
      void pushdown(int x) {
        if (tag[x]) {
          if (ch[x][0]) swap(ch[ch[x][0]][0], ch[ch[x][0]][1]), tag[ch[x][0]] ^= 1;
          if (ch[x][1]) swap(ch[ch[x][1]][0], ch[ch[x][1]][1]), tag[ch[x][1]] ^= 1;
          tag[x] = 0;
        }
      }
    
      void update(int x) {
        if (!isroot(x)) update(fa[x]);
        pushdown(x);
      }
    
      void rotate(int x) {
        int y = fa[x], z = fa[y], chx = getch(x), chy = getch(y);
        fa[x] = z;
        if (!isroot(y)) ch[z][chy] = x;
        ch[y][chx] = ch[x][chx ^ 1];
        fa[ch[x][chx ^ 1]] = y;
        ch[x][chx ^ 1] = y;
        fa[y] = x;
        maintain(y);
        maintain(x);
        maintain(z);
      }
    
      void splay(int x) {
        update(x);
        for (int f = fa[x]; f = fa[x], !isroot(x); rotate(x))
          if (!isroot(f)) rotate(getch(x) == getch(f) ? f : x);
      }
    
      void access(int x) {
        for (int f = 0; x; f = x, x = fa[x])
          splay(x), siz2[x] += siz[ch[x][1]] - siz[f], ch[x][1] = f, maintain(x);
      }
    
      void makeroot(int x) {
        access(x);
        splay(x);
        swap(ch[x][0], ch[x][1]);
        tag[x] ^= 1;
      }
    
      int find(int x) {
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);
        return x;
      }
    } st;
    
    int n, q, x, y;
    char op;
    
    int main() {
      scanf("%d%d", &n, &q);
      while (q--) {
        scanf(" %c%d%d", &op, &x, &y);
        if (op == 'A') {
          st.makeroot(x);
          st.makeroot(y);
          st.fa[x] = y;
          st.siz2[y] += st.siz[x];
        }
        if (op == 'Q') {
          st.makeroot(x);
          st.access(y);
          st.splay(y);
          st.ch[y][0] = st.fa[x] = 0;
          st.maintain(x);
          st.makeroot(x);
          st.makeroot(y);
          printf("%lld\n", (ll)(st.siz[x] * st.siz[y]));
          st.makeroot(x);
          st.makeroot(y);
          st.fa[x] = y;
          st.siz2[y] += st.siz[x];
        }
      }
      return 0;
    }
    ```

### Bài tập

-   [luogu P4299 Thủ đô](https://www.luogu.com.cn/problem/P4299)
-   [SPOJ QTREE5 - Query on a tree V](https://www.spoj.com/problems/QTREE5)
