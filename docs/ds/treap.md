author: Dev-XYS, ttzytt, Sora233, qwqAutomaton

Kiến thức tiền đề: [Cây tìm kiếm nhị phân thông thường](./bst.md), [Cơ bản về Heap](./heap.md).

## Giới thiệu

Treap (Tree + Heap) là một **cây tìm kiếm nhị phân** **cân bằng yếu**.

Ngoài **giá trị khóa** ($\textit{val}$) cần duy trì, mỗi nút của Treap còn được gán thêm một **độ ưu tiên** ($\textit{priority}$) ngẫu nhiên. Trong đó, giá trị khóa thỏa mãn tính chất cây tìm kiếm nhị phân, còn độ ưu tiên thỏa mãn tính chất Heap (Min-Heap hoặc Max-Heap).

Trong đó, tính chất của cây tìm kiếm nhị phân là:

-   Giá trị ($\textit{val}$) của tất cả các nút trong cây con trái nhỏ hơn nút cha.
-   Giá trị ($\textit{val}$) của tất cả các nút trong cây con phải lớn hơn nút cha.

Tính chất của Heap là:

-   Độ ưu tiên ($\textit{priority}$) của nút con lớn hơn hoặc nhỏ hơn nút cha (tùy thuộc vào việc đó là Min-Heap hay Max-Heap).

Không khó để nhận ra rằng, nếu dùng cùng một giá trị, hai cấu trúc dữ liệu này khi kết hợp lại sẽ biến thành một đường thẳng (chain), vì vậy trên nền tảng cây tìm kiếm, chúng ta đưa thêm một giá trị $\textit{priority}$ dành cho Heap. Đối với giá trị $\textit{val}$, ta duy trì tính chất cây tìm kiếm; đối với giá trị $\textit{priority}$, ta duy trì tính chất Heap. Trong đó, giá trị $\textit{priority}$ này được sinh ngẫu nhiên.

Hình dưới đây là một ví dụ về Treap (ở đây sử dụng Min-Heap, tức là độ ưu tiên của nút gốc là nhỏ nhất).

![Một ví dụ về Treap](./images/treap-treap-example.svg)

Vậy tại sao chúng ta phải mất công làm cho cấu trúc dữ liệu này vừa thỏa mãn tính chất cây vừa thỏa mãn tính chất Heap, lại còn gán giá trị Heap một cách ngẫu nhiên?

Để hiểu điều này, trước tiên cần hiểu vấn đề của cây tìm kiếm nhị phân thông thường. Khi chèn một nút mới vào cây tìm kiếm thông thường, ta cần đệ quy từ nút gốc của cây: nếu nút mới nhỏ hơn nút hiện tại thì đệ quy sang trái, và ngược lại.

Cuối cùng, khi thấy nút hiện tại không có nút con nào ở hướng cần đi, ta dựa vào độ lớn giá trị của nút mới để đặt nó làm con trái hoặc con phải của nút hiện tại.

Nếu khóa của các nút được chèn là ngẫu nhiên (nói cách khác, được chèn theo thứ tự ngẫu nhiên), thì chiều cao của cây tìm kiếm thông thường này sẽ khá nhỏ (gần với $\log n$, với $n$ là số nút), còn số nút ở mỗi tầng sẽ nhiều hơn, tức là hình dạng của nó sẽ rất "béo". Treap trong hình trên là một ví dụ. Do đó, độ phức tạp của mọi thao tác lúc này đều sẽ vào khoảng $O(\log n)$.

Tuy nhiên, đó chỉ là độ phức tạp trong trường hợp ngẫu nhiên. Nếu chúng ta chèn các nút vào cây tìm kiếm thông thường theo một thứ tự rất có trật tự như sau:

```plain
1 2 3 4 5
```

Thì cây này sẽ bị suy biến thành một đường thẳng, tức là trở nên rất "thon dài" (mỗi nút được chèn đều lớn hơn các nút trước đó nên đều bị xếp vào con phải):

![Ví dụ suy biến thành đường thẳng](./images/treap-search-tree-chain.svg)

Không khó để nhận ra độ phức tạp truy vấn cũng từ $O(\log n)$ biến thành $O(n)$.

Còn Treap, để giải quyết vấn đề này và đạt được trạng thái tương đối "cân bằng", thông qua việc duy trì độ ưu tiên ngẫu nhiên thỏa mãn tính chất Heap, đã "xáo trộn" thứ tự chèn của các nút, từ đó giúp cây tìm kiếm nhị phân đạt được độ phức tạp lý tưởng và tránh được vấn đề suy biến thành đường thẳng.

## Chứng minh độ phức tạp của Treap

Do độ phức tạp của các thao tác trên Treap đều liên quan đến độ sâu của nút được thao tác, trước tiên chúng ta chứng minh rằng độ sâu kỳ vọng của mọi nút đều là $O(\log n)$.

### Quy ước ký hiệu

Để thuận tiện cho việc trình bày, ta quy ước:

-   $n$ là số lượng nút.
-   Trong các nút của Treap, giá trị thỏa mãn tính chất cây tìm kiếm nhị phân gọi là **giá trị khóa** (hay trọng số), giá trị thỏa mãn tính chất Heap (tức giá trị ngẫu nhiên) gọi là **độ ưu tiên**. Không mất tính tổng quát, giả sử độ ưu tiên thỏa mãn tính chất Min-Heap.
-   $x_k$ biểu thị nút có giá trị khóa nhỏ thứ $k$.
-   $X_{i,j}$ biểu thị tập hợp $\{x_i,x_{i+1},\cdots,x_{j-1},x_j\}$, tức là tập các nút từ thứ $i$ đến thứ $j$ sau khi sắp xếp tăng dần theo giá trị khóa.
-   $\operatorname{dep}(x)$ biểu thị độ sâu của nút $x$. Quy ước độ sâu của nút gốc là $0$.
-   $Y_{i,j}$ là một biến ngẫu nhiên chỉ thị (indicator random variable), có giá trị bằng $1$ khi $x_i$ là tổ tiên của $x_j$, ngược lại bằng $0$. Đặc biệt, $Y_{i,i}=0$.
-   $\Pr(A)$ biểu thị xác suất xảy ra biến cố $A$.

### Chứng minh độ sâu kỳ vọng của nút

Do độ sâu của nút $x_i$ bằng số lượng tổ tiên của nó, nên ta có:

$$
\operatorname{dep}(x_i)=\sum_{k=1}^nY_{k,i}.
$$

Theo tính tuyến tính của kỳ vọng, ta có:

$$
E(\operatorname{dep}(x_i))=E\left(\sum_{k=1}^nY_{k,i}\right)=\sum_{k=1}^nE(Y_{k,i}).
$$

Do $Y_{k,i}$ là biến ngẫu nhiên chỉ thị, kỳ vọng của nó chính bằng xác suất nó nhận giá trị $1$, vì vậy:

$$
E(\operatorname{dep}(x_i))=\sum_{k=1}^n\Pr(Y_{k,i}=1).
$$

Trước tiên ta chứng minh bổ đề: $Y_{i,j}=1$ khi và chỉ khi độ ưu tiên của $x_i$ là nhỏ nhất trong $X_{i,j}$.

??? note "Chứng minh bổ đề"
    Xét chia trường hợp đối với $x_i$ và $x_j$.
    
    1.  Nếu $x_i$ là nút gốc: Do độ ưu tiên thỏa mãn tính chất Min-Heap, độ ưu tiên của $x_i$ là nhỏ nhất, và với mọi $x_j$, $x_i$ đều là tổ tiên của $x_j$.
    2.  Nếu $x_j$ là nút gốc: Tương tự, độ ưu tiên của $x_j$ là nhỏ nhất, do đó $x_i$ không phải là nút có độ ưu tiên nhỏ nhất trong $X_{i,j}$; đồng thời $x_i$ cũng không phải là tổ tiên của $x_j$.
    3.  Nếu $x_i$ và $x_j$ nằm ở hai cây con khác nhau của nút gốc (một trái một phải), thì nút gốc $r\in X_{i,j}$. Do đó độ ưu tiên của $x_i$ không thể nhỏ nhất trong $X_{i,j}$ (vì nút gốc nhỏ hơn nó). Đồng thời, do $x_i$ và $x_j$ thuộc hai cây con khác nhau nên $x_i$ cũng không phải là tổ tiên của $x_j$.
    4.  Nếu $x_i$ và $x_j$ nằm trong cùng một cây con của nút gốc, lúc này có thể tách riêng cây con đó ra như một Treap mới và thực hiện đệ quy chứng minh như trên.

Theo bổ đề, kỳ vọng độ sâu có thể biến đổi thành:

$$
E(\operatorname{dep}(x_i))=\sum_{k=1}^n\Pr(x_k=\min X_{i,k}\land k\neq i).
$$

Lại có độ ưu tiên của các nút là ngẫu nhiên, ta giả định xác suất để bất kỳ nút nào trong tập $X_{i,j}$ có độ ưu tiên nhỏ nhất là như nhau, khi đó:

$$
\begin{aligned}
E(\operatorname{dep}(x_i))&=\sum_{k=1}^n\Pr(x_k=\min X_{i,k}\land k\neq i)\\
&=\sum_{k=1}^{n}\Pr(x_k=\min X_{i,k})-1\\
&=\sum_{k=1}^n\dfrac{1}{|i-k|+1}-1\\
&=\sum_{k=1}^{i-1}\dfrac{1}{i-k+1}+\sum_{k=i+1}^n\dfrac{1}{k-i+1}\\
&=\sum_{j=2}^i\dfrac 1j+\sum_{j=2}^{n-i+1}\dfrac 1j\\
&\le 2\sum_{j=2}^n\dfrac 1j < 2\sum_{j=2}^n\int_{j-1}^j\dfrac 1x\mathrm dx\\
&=2\int_1^n\dfrac 1x\mathrm dx=2\ln n=O(\log n).
\end{aligned}
$$

Do đó độ sâu kỳ vọng của mỗi nút đều là $O(\log n)$.

Mà độ phức tạp các thao tác trên cây tìm kiếm nhị phân thông thường đều là $O(h)$, đồng thời độ phức tạp duy trì tính chất Heap của Treap cũng là $O(h)$, vì vậy độ phức tạp kỳ vọng của mọi thao tác trên Treap đều là $O(\log n)$.

???+ note "Hiểu trực quan về độ phức tạp kỳ vọng"
    Trước hết, chúng ta cần nhận thức rằng thuộc tính $\textit{priority}$ của một nút có liên hệ trực tiếp đến tầng mà nó đang nằm. Hãy nhớ lại tính chất Heap:
    
    -   Giá trị của nút con ($\textit{priority}$) lớn hơn hoặc nhỏ hơn nút cha (tùy thuộc vào Min-Heap hay Max-Heap).
    
    Ta thấy các nút ở tầng thấp, chẳng hạn nút gốc của cả cây, sẽ có thuộc tính $\textit{priority}$ nhỏ hơn (trong Min-Heap). Hơn nữa, trong cây tìm kiếm thông thường, các nút được chèn trước cũng có khả năng cao hơn nằm ở tầng nhỏ. Ta có thể liên hệ thuộc tính $\textit{priority}$ này với thứ tự chèn để hiểu, từ đó hiểu được tại sao Treap có thể xáo trộn thứ tự chèn nút thông qua $\textit{priority}$.

Khi chèn nút mới vào Treap, ta cần đồng thời duy trì tính chất cây và Heap. Trong đó, tính chất cây tìm kiếm có thể duy trì ngay khi chèn, còn việc duy trì tính chất Heap có hai phương pháp xử lý là xoay (rotate) và tách, gộp (split, merge). Treap sử dụng hai phương pháp này lần lượt được gọi là **Treap xoay** và **Treap không xoay**.

## Treap xoay

**Treap xoay** duy trì sự cân bằng bằng phép xoay, tương tự như thao tác xoay của cây AVL, được chia thành **xoay trái** và **xoay phải**. Tức là dưới điều kiện thỏa mãn cây tìm kiếm nhị phân, ta thực hiện thao tác cân bằng Treap dựa theo độ ưu tiên của Heap.

Treap xoay khi làm các bài toán cây cân bằng thông thường có hằng số thời gian thuộc hàng nhỏ nhất trong tất cả các loại cây cân bằng.

Mã nguồn trong phần giải thích dưới đây dùng con trỏ để cài đặt Treap xoay; cuối bài có đính kèm bản cài đặt đầy đủ dạng mảng.

???+ info "Info"
    `rank` trong mã nguồn đại diện cho độ ưu tiên ($\textit{priority}$) đã nói ở trên, thuộc tính này thỏa mãn tính chất Min-Heap.

### Cấu trúc nút

```cpp
struct Node {
  Node *ch[2];  // Địa chỉ hai nút con
  int val, rank;
  int rep_cnt;  // Số lần xuất hiện lặp lại của giá trị (val) hiện tại
  int siz;  // Kích thước cây con có gốc là nút hiện tại

  Node(int val) : val(val), rep_cnt(1), siz(1) {
    ch[0] = ch[1] = nullptr;
    rank = rand();
    // Lưu ý khi khởi tạo, rank được sinh ngẫu nhiên
  }

  void upd_siz() {
    // Dùng để tính lại giá trị siz sau khi xoay và xóa
    siz = rep_cnt;
    if (ch[0] != nullptr) siz += ch[0]->siz;
    if (ch[1] != nullptr) siz += ch[1]->siz;
  }
};
```

### Xoay (Rotate)

Thao tác xoay là một thao tác rất quan trọng của Treap, chủ yếu dùng để điều chỉnh tầng của các nút khác nhau trong khi vẫn giữ nguyên tính chất cây của Treap, nhằm mục đích duy trì tính chất Heap.

Xoay trái và xoay phải của thao tác xoay có thể không dễ phân biệt ngay, dưới đây là hai đặc điểm khá rõ ràng:

Ý nghĩa của thao tác xoay:

-   Với tiền đề không làm ảnh hưởng đến tính chất cây tìm kiếm, đưa cây con ở hướng ngược với hướng xoay lên làm nút gốc (ví dụ: xoay trái là đưa cây con phải lên làm nút gốc).
-   Không ảnh hưởng tính chất, và sau khi xoay, nút con ở cùng hướng với hướng xoay trở thành nút gốc ban đầu (ví dụ: xoay trái, nút con trái sau khi xoay chính là nút gốc trước khi xoay).

Thao tác xoay trái và xoay phải là đối nghịch nhau, như hình dưới đây.

![Thao tác xoay](./images/treap-rotate.svg)

```cpp
enum rot_type { LF = 1, RT = 0 };

void _rotate(Node *&cur,
             rot_type dir) {  // Tham số dir đại diện hướng xoay: 0 là xoay
                              // phải, 1 là xoay trái
  // Lưu ý cur truyền vào là tham chiếu tới con trỏ, tức là khi sửa cur này
  // thì biến bên ngoài cũng đổi theo; nếu cur này là nút con của cây khác,
  // khi tìm theo ch cũng sẽ trỏ tới đây

  // Các chú thích dưới đây giải thích cho trường hợp xoay trái
  Node *tmp = cur->ch[dir];  // Cho C trở thành nút gốc,
                             // tmp ở đây là một con trỏ nút tạm thời,
                             // trỏ tới nút sẽ trở thành nút gốc mới

  /* Xoay trái: tức là đưa nút con phải lên làm nút gốc
   *         A                 C
   *        / \               / \
   *       B  C    ---->     A   E
   *         / \            / \
   *        D   E          B   D
   */
  cur->ch[dir] = tmp->ch[!dir];    // Cho con phải của A thành D
  tmp->ch[!dir] = cur;             // Cho con trái của C thành A
  cur->upd_siz(), tmp->upd_siz();  // Cập nhật thông tin kích thước
  cur = tmp;  // Cuối cùng gán biến lưu tạm cây C vào nút gốc hiện tại (lưu ý
              // cur là tham chiếu)
}
```

### Chèn (Insert)

Tương tự như thao tác chèn của cây tìm kiếm nhị phân thông thường, nhưng trong quá trình chèn cần xoay để duy trì tính chất Heap của độ ưu tiên.

```cpp
void _insert(Node *&cur, int val) {
  if (cur == nullptr) {
    // Chưa có nút này thì tạo mới trực tiếp
    cur = new Node(val);
    return;
  } else if (val == cur->val) {
    // Nếu đã có nút có giá trị giống nhau, tăng số lượng lặp lên 1
    cur->rep_cnt++;
    cur->siz++;
  } else if (val < cur->val) {
    // Duy trì tính chất cây tìm kiếm: val nhỏ hơn nút hiện tại thì chèn sang
    // trái, và ngược lại
    _insert(cur->ch[0], val);
    if (cur->ch[0]->rank < cur->rank) {
      // Trong Min-Heap, độ ưu tiên của nút phía trên chắc chắn phải nhỏ hơn
      // Vì nút con trái mới chèn nhỏ hơn nút cha, giờ cần đưa nút con trái lên
      // làm nút cha
      _rotate(cur, RT);  // Lưu ý tính chất xoay ở trên: muốn xoay nút con trái
                         // lên thì cần xoay phải
    }
    cur->upd_siz();  // Sau khi chèn kích thước sẽ thay đổi, cần cập nhật
  } else {
    _insert(cur->ch[1], val);
    if (cur->ch[1]->rank < cur->rank) {
      _rotate(cur, LF);
    }
    cur->upd_siz();
  }
}
```

### Xóa (Delete)

Khi xóa cần chia trường hợp, sau khi xóa kích thước cây sẽ thay đổi nên chú ý cập nhật. Hơn nữa, nếu nút cần xóa có cả cây con trái và cây con phải, ta phải xem xét sau khi xóa sẽ cho ai lên làm nút cha (duy trì nút có `rank` nhỏ ở phía trên).

```cpp
void _del(Node *&cur, int val) {
  if (val > cur->val) {
    _del(cur->ch[1], val);
    // Giá trị lớn hơn thì nằm ở cây con phải, và ngược lại
    cur->upd_siz();
  } else if (val < cur->val) {
    _del(cur->ch[0], val);
    cur->upd_siz();
  } else {
    if (cur->rep_cnt > 1) {
      // Nếu nút cần xóa bị lặp, có thể giảm trực tiếp số lần lặp
      cur->rep_cnt--, cur->siz--;
      return;
    }
    uint8_t state = 0;
    state |= (cur->ch[0] != nullptr);
    state |= ((cur->ch[1] != nullptr) << 1);
    // 00 không có con nào, 01 có trái không phải, 10 không trái có phải, 11 có
    // cả hai
    Node *tmp = cur;
    switch (state) {
      case 0:
        delete cur;
        cur = nullptr;
        // Không có nút con nào thì xóa thẳng nút này
        break;
      case 1:  // Có trái không phải
        cur = tmp->ch[0];
        // Đổi gốc thành con trái, sau đó xóa nút gốc cũ; lưu ý tmp ở đây được
        // sao chép từ cur, còn cur là tham chiếu
        delete tmp;
        break;
      case 2:  // Có phải không trái
        cur = tmp->ch[1];
        delete tmp;
        break;
      case 3:
        rot_type dir = cur->ch[0]->rank < cur->ch[1]->rank
                           ? RT
                           : LF;  // dir là nút con có rank nhỏ hơn
        _rotate(cur, dir);  // Phép xoay ở đây có thể đưa con có độ ưu tiên nhỏ
                            // hơn lên trên, RT là 0 còn LF là 1, vừa khít ngược
                            // lại với chỉ số cây con thực tế
        _del(cur->ch[!dir],
             val);  // Sau khi xoay xong nút gốc cũ nằm ở phía hướng xoay, vì
                    // vậy cần tiếp tục xóa nút gốc cũ này. Nếu nút cần xóa nằm
                    // ở "tầng trên" của cả cây, ta sẽ liên tục dùng thao tác
                    // xoay ở đây để đẩy nó xuống tới khi không còn cây con
                    // (hoặc chỉ có một), rồi mới xóa nó.
        cur->upd_siz();
        // Xóa sẽ làm thay đổi kích thước
        break;
    }
  }
}
```

### Truy vấn thứ hạng theo giá trị

Ý nghĩa thao tác: truy vấn thứ hạng của giá trị `val` trong cây con có gốc là `cur` (số lượng nút trong cây con đó nhỏ hơn `val` $+ 1$).

```cpp
int _query_rank(Node *cur, int val) {
  int less_siz = cur->ch[0] == nullptr ? 0 : cur->ch[0]->siz;
  // Số lượng nút nhỏ hơn val trong cây này
  if (val == cur->val)
    // Nếu nút này chính là nút cần tìm
    return less_siz + 1;
  else if (val < cur->val) {
    if (cur->ch[0] != nullptr)
      return _query_rank(cur->ch[0], val);
    else
      return 1;  // Nếu cây con trái rỗng, chứng tỏ nhỏ hơn cả nút nhỏ nhất, vậy
                 // số này là nhỏ nhất
  } else {
    if (cur->ch[1] != nullptr)
      // Nếu giá trị cần tìm lớn hơn nút này, thì cây con trái và bản thân nút
      // này chắc chắn đều nhỏ hơn giá trị cần tìm Vì vậy phải cộng hai giá trị
      // này, rồi cộng thêm kết quả tìm sang bên phải (thứ hạng của giá trị val
      // trong cây con có gốc là cây con phải)
      return less_siz + cur->rep_cnt + _query_rank(cur->ch[1], val);
    else
      return cur->siz + 1;
    // Nếu không có cây con phải thì trả về kích thước cả cây + 1, tương đương
    // less_siz + cur->rep_cnt + 1
  }
}
```

### Truy vấn giá trị theo thứ hạng

Để truy vấn giá trị theo thứ hạng, trước tiên ta cần biết cách xác định nút cần tìm nằm ở phần nào của cây:

Dưới đây là bảng phương pháp phán đoán:

| Cây con trái               | Nút gốc / Nút hiện tại                                                    | Cây con phải                                        |
| -------------------------- | ------------------------------------------------------------------------- | --------------------------------------------------- |
| Thứ hạng ≤ kích thước trái | Thứ hạng > kích thước trái, và ≤ kích thước trái + số lần lặp của nút gốc | Thứ hạng > kích thước trái + số lần lặp của nút gốc |

Lưu ý, khi đệ quy sang cây con phải cần điều chỉnh lại `rank` ban đầu. Khi đệ quy, việc đó tương đương với đi tìm giá trị có thứ hạng này trong cây con phải; để chuyển đổi thứ hạng sang dựa trên cây con phải, ta cần lấy `rank` ban đầu trừ đi kích thước cây con trái và số lần lặp của nút gốc.

Có thể tưởng tượng tất cả các nút như một mảng đã sắp xếp, hoặc một trục số (như sau):

    1 -> |Các nút cây con trái|Nút gốc|Các nút cây con phải| -> n
                                         ^
                                         Thứ hạng cần tìm
                                   ⬇ Chuyển đổi sang thứ hạng trên cây con phải
    1 -> |Các nút cây con phải| -> n
             ^
             Thứ hạng cần tìm

Phương pháp chuyển đổi ở đây chính là lấy thứ hạng trừ đi kích thước cây con trái và số lượng lặp lại của nút gốc.

```cpp
int _query_val(Node *cur, int rank) {
  // Truy vấn giá trị của nút nhỏ thứ rank trong cây
  int less_siz = cur->ch[0] == nullptr ? 0 : cur->ch[0]->siz;
  // less_siz là kích thước cây con trái
  if (rank <= less_siz)
    return _query_val(cur->ch[0], rank);
  else if (rank <= less_siz + cur->rep_cnt)
    return cur->val;
  else
    return _query_val(cur->ch[1],
                      rank - less_siz - cur->rep_cnt);  // Xem giải thích ở trên
}
```

### Truy vấn nút đầu tiên nhỏ hơn val (tiền nhiệm)

Lưu ý ở đây sử dụng một biến toàn cục trong lớp là `q_prev_tmp`.

Chỉ khi `val` lớn hơn giá trị của nút hiện tại thì mới cập nhật biến này, vì vậy giá trị trả về của biến này chính là lần cuối cùng `val` lớn hơn giá trị nút hiện tại, sau đó toàn là nhỏ hơn (hoặc bằng).

```cpp
int _query_prev(Node *cur, int val) {
  if (val <= cur->val) {
    // Vẫn lớn hơn hoặc bằng val, nên tìm sang cây con trái
    if (cur->ch[0] != nullptr) return _query_prev(cur->ch[0], val);
  } else {
    // Chỉ khi vào được nhánh else này mới cập nhật giá trị q_prev_tmp
    q_prev_tmp = cur->val;
    // Nút hiện tại đã nhỏ hơn val, nhưng chưa chắc có phải lớn nhất không, nên
    // phải sang cây con phải tìm tiếp
    if (cur->ch[1] != nullptr) _query_prev(cur->ch[1], val);
    // Các lần đệ quy tiếp theo có thể không làm thay đổi q_prev_tmp nữa,
    // vậy cứ trả về giá trị này; tóm lại giá trị trả về chính là cur->val ở lần
    // cuối cùng vào nhánh else này
    return q_prev_tmp;
  }
  return NIL;
}
```

### Truy vấn nút đầu tiên lớn hơn val (kế nhiệm)

Rất giống với hàm trước, chỉ đổi ngược lại dấu lớn hơn và nhỏ hơn.

```cpp
int _query_nex(Node *cur, int val) {
  if (val >= cur->val) {
    if (cur->ch[1] != nullptr) return _query_nex(cur->ch[1], val);
  } else {
    q_nex_tmp = cur->val;
    if (cur->ch[0] != nullptr) _query_nex(cur->ch[0], val);
    return q_nex_tmp;
  }
  return NIL;
}
```

## Treap không xoay

Cách thức thao tác của Treap không xoay giúp nó hỗ trợ tự nhiên các đặc tính như duy trì dãy số, tính persistent, v.v.

**Treap không xoay** còn gọi là Treap tách-gộp (split-merge Treap). Nó chỉ có hai thao tác cốt lõi, đó là **tách (split)** và **gộp (merge)**. Thông qua hai thao tác này, trong nhiều trường hợp ta có thể cài đặt các thao tác khác thuận tiện hơn so với Treap xoay. Dưới đây sẽ giới thiệu lần lượt hai thao tác này.

???+ note "Chú thích"
    Khi giảng về Treap không xoay, cần nhắc đến **FHQ-Treap** (bởi Phạm Hạo Cường - Fan Haoqiang), tức là Treap không xoay có thể persistent và hỗ trợ thao tác đoạn. Để biết thêm nội dung, vui lòng tham khảo slide *"Phạm Hạo Cường bàn về cấu trúc dữ liệu"*.

### Tách (split)

#### Tách theo giá trị

Quá trình tách nhận hai tham số: con trỏ gốc $\textit{cur}$ và giá trị khóa $\textit{key}$. Kết quả là tách Treap được trỏ bởi con trỏ gốc thành hai Treap: Treap thứ nhất chứa tất cả các nút có giá trị ($\textit{val}$) nhỏ hơn hoặc bằng $\textit{key}$, Treap thứ hai chứa tất cả các nút có giá trị lớn hơn $\textit{key}$.

Quá trình này trước tiên kiểm tra xem $\textit{key}$ có nhỏ hơn giá trị của $\textit{cur}$ không. Nếu nhỏ hơn, điều đó có nghĩa là $\textit{cur}$ và toàn bộ cây con phải của nó đều lớn hơn $\textit{key}$, thuộc về Treap thứ hai. Tất nhiên, cũng có thể có một phần của cây con trái có giá trị lớn hơn $\textit{key}$, vì vậy cần tiếp tục đệ quy tách sang cây con trái. Đối với phần cây con trái lớn hơn $\textit{key}$ đó, ta đặt nó làm cây con trái của $\textit{cur}$; như vậy, toàn bộ các nút trên $\textit{cur}$ đều lớn hơn $\textit{key}$.

Tương ứng, nếu $\textit{key}$ lớn hơn hoặc bằng giá trị của $\textit{cur}$, nghĩa là toàn bộ cây con trái của $\textit{cur}$ cùng bản thân nó đều nhỏ hơn hoặc bằng $\textit{key}$, thuộc về Treap thứ nhất sau khi tách. Ngoài ra, cây con phải của $\textit{cur}$ cũng có thể có một phần nhỏ hơn hoặc bằng $\textit{key}$, do đó ta cần tiếp tục đệ quy tách cây con phải. Lấy phần nhỏ hơn hoặc bằng $\textit{key}$ đó làm cây con phải của $\textit{cur}$; như vậy, toàn bộ các nút trên $\textit{cur}$ đều nhỏ hơn hoặc bằng $\textit{key}$.

Hình dưới đây minh họa trường hợp tách theo giá trị khi giá trị của $\textit{cur}$ nhỏ hơn hoặc bằng $\textit{key}$.[^ref1]

![Tách theo giá trị](./images/treap-none-rot-split-by-val.svg)

```cpp
pair<Node *, Node *> split(Node *cur, int key) {
  if (cur == nullptr) return {nullptr, nullptr};
  if (cur->val <= key) {
    // cur và cây con trái của nó chắc chắn thuộc về cây thứ nhất sau khi tách
    auto temp = split(cur->ch[1], key);
    // Nhưng nó có thể có một phần cây con phải cũng nhỏ hơn hoặc bằng key
    cur->ch[1] = temp.first;
    // Ta lấy phần nhỏ hơn hoặc bằng key đó ra làm cây con phải của cur, như vậy
    // toàn bộ cur đều <= key Phần cây con phải còn lại trở thành Treap thứ hai
    // sau khi tách
    cur->upd_siz();
    // Sau khi tách kích thước cây sẽ thay đổi, cần cập nhật
    return {cur, temp.second};
  } else {
    // Tương tự như trên
    auto temp = split(cur->ch[0], key);
    cur->ch[0] = temp.second;
    cur->upd_siz();
    return {temp.first, cur};
  }
}
```

#### Tách theo thứ hạng

So với tách theo giá trị, thao tác này giống với việc truy vấn giá trị theo thứ hạng trong Treap xoay hơn (thứ hạng của một nút là số lượng nút trong cây có giá trị nhỏ hơn giá trị nút này $+ 1$):

Hàm này nhận hai tham số là con trỏ nút $\textit{cur}$ và thứ hạng $\textit{rk}$, trả về ba Treap sau khi tách.

Trong đó, thứ hạng của mỗi nút trong Treap thứ nhất đều nhỏ hơn $\textit{rk}$, Treap thứ hai có thứ hạng bằng $\textit{rk}$ và Treap thứ hai chỉ có một nút (không thể có nhiều nút bằng nhau, nếu có thì sẽ tăng `cnt` trong struct `Node`), còn Treap thứ ba thì lớn hơn.

Trọng tâm của thao tác này nằm ở việc xác định nút có thứ hạng bằng $\textit{rk}$ nằm ở phần nào của cây; đây cũng là phần quan trọng khi truy vấn giá trị theo thứ hạng của Treap xoay, đã được giải thích rất chi tiết ở phần trước nên không nhắc lại nhiều ở đây.

Hơn nữa, phần đệ quy của thao tác này cũng rất giống với tách theo giá trị, xin không trình bày rườm rà.

```cpp
tuple<Node *, Node *, Node *> split_by_rk(Node *cur, int rk) {
  if (cur == nullptr) return {nullptr, nullptr, nullptr};
  int ls_siz = cur->ch[0] == nullptr ? 0 : cur->ch[0]->siz;
  if (rk <= ls_siz) {
    // Nút có thứ hạng bằng rk nằm ở cây con trái
    Node *l, *mid, *r;
    tie(l, mid, r) = split_by_rk(cur->ch[0], rk);
    cur->ch[0] =
        r;  // Các nút trong Treap thứ ba trả về đều có thứ hạng lớn hơn rk
    // Sau khi cây con trái của cur được gán bằng r, mọi nút trong cur đều có
    // thứ hạng lớn hơn rk
    cur->upd_siz();
    return {l, mid, cur};
  } else if (rk <= ls_siz + cur->cnt) {
    // Nút có thứ hạng bằng rk chính là nút hiện tại
    Node *lt = cur->ch[0];
    Node *rt = cur->ch[1];
    cur->ch[0] = cur->ch[1] = nullptr;
    // Sau khi tách, Treap thứ hai chỉ có một nút, nên phải đặt các cây con của
    // nó về rỗng
    return {lt, cur, rt};
  } else {
    // Nút có thứ hạng bằng rk nằm ở cây con phải
    // Quá trình đệ quy tương tự như trên
    Node *l, *mid, *r;
    tie(l, mid, r) = split_by_rk(cur->ch[1], rk - ls_siz - cur->cnt);
    cur->ch[1] = l;
    cur->upd_siz();
    return {cur, mid, r};
  }
}
```

### Gộp (merge)

Quá trình gộp nhận hai tham số: con trỏ gốc của Treap trái $\textit{u}$ và con trỏ gốc của Treap phải $\textit{v}$. Bắt buộc phải thỏa mãn mọi giá trị nút trong $\textit{u}$ đều nhỏ hơn hoặc bằng mọi giá trị nút trong $\textit{v}$. Thông thường, hai Treap ta gộp đều là được tách ra từ cùng một Treap trước đó, nên không khó để thỏa mãn mọi nút trong $\textit{u}$ đều nhỏ hơn $\textit{v}$.

Trong Treap xoay, ta nhờ vào thao tác xoay để duy trì $\textit{priority}$ thỏa mãn tính chất Heap, đồng thời khi xoay không được làm thay đổi tính chất cây. Trong Treap không xoay, ta dùng thao tác gộp để đạt được hiệu quả tương tự.

Vì hai Treap đã có thứ tự, nên khi gộp ta chỉ cần xem xét đặt cây nào "lên trên", đặt cây nào "xuống dưới", tức là cần xác định xem chọn cây nào làm cây con. Rõ ràng, theo tính chất Heap, ta cần đặt nút có $\textit{priority}$ nhỏ hơn lên trên (ở đây dùng Min-Heap).

Đồng thời, ta vẫn cần thỏa mãn tính chất cây tìm kiếm, vì vậy nếu $\textit{priority}$ của nút gốc $\textit{u}$ nhỏ hơn của $\textit{v}$, thì $\textit{u}$ sẽ làm nút gốc mới, và $\textit{v}$ do có giá trị lớn hơn $\textit{u}$ nên phải gộp với cây con phải của $\textit{u}$; ngược lại, $\textit{v}$ làm nút gốc mới, rồi vì giá trị của $u$ nhỏ hơn $\textit{v}$ nên gộp với cây con trái của $v$.

```cpp
Node *merge(Node *u, Node *v) {
  // Bên trong hai cây truyền vào đã thỏa mãn tính chất cây tìm kiếm
  // Và giá trị mọi nút trong u < giá trị mọi nút trong v
  // Vì vậy khi gộp cần duy trì tính chất Heap
  // Ở đây dùng Min-Heap
  if (u == nullptr && v == nullptr) return nullptr;
  if (u != nullptr && v == nullptr) return u;
  if (v != nullptr && u == nullptr) return v;

  if (u->prio < v->prio) {
    // prio của u nhỏ hơn, u nên làm nút cha
    u->ch[1] = merge(u->ch[1], v);
    // Vì v lớn hơn u, nên gộp v vào cây con phải của u
    u->upd_siz();
    return u;
  } else {
    // v nhỏ hơn, v nên làm nút cha
    v->ch[0] = merge(u, v->ch[0]);
    // u nhỏ hơn v, nên tham số khi đệ quy như thế này
    v->upd_siz();
    return v;
  }
}
```

### Chèn (Insert)

Trong Treap không xoay, các thao tác cơ bản như chèn, xóa, truy vấn thứ hạng theo giá trị vừa có thể cài đặt bằng phương pháp cây tìm kiếm nhị phân thông thường, vừa có thể cài đặt bằng tách và gộp. Thông thường, dùng tách và gộp để cài đặt sẽ ngắn gọn hơn, nhưng tốc độ sẽ chậm hơn một chút[^ref2]. Để giúp hiểu rõ hơn về Treap không xoay, các thao tác dưới đây đều được cài đặt bằng tách và gộp.

Khi cài đặt thao tác chèn, ta tận dụng một số tính chất của thao tác tách. Tức là các nút có giá trị nhỏ hơn hoặc bằng $\textit{val}$ sẽ được chia vào Treap thứ nhất.

Do đó, giả sử ta tách Treap hiện tại theo $\textit{val}$. Ta sẽ có hai cây dưới đây, thỏa mãn điều kiện sau:

$$
\begin{aligned}
T_1 &\le val\\
T_2 &> val
\end{aligned}
$$

Trong đó $T_1$ biểu thị tập hợp tất cả các nút được chia vào Treap thứ nhất sau khi tách, còn $T_2$ là Treap thứ hai.

Nếu ta tiếp tục tách $T_1$ theo $\textit{val} - 1$, thì sẽ sinh ra hai cây dưới đây, thỏa mãn điều kiện sau:

$$
\begin{gathered}
T_{1\ \text{left}} \le val - 1\\
T_{1\ \text{right}} > val - 1 \ \And \ T_{1\ \text{right}} \le val
\end{gathered}
$$

Trong đó $T_{1\ \text{left}}$ biểu thị tập các nút được chia vào Treap thứ nhất sau khi tách $T_1$, còn $T_{1\ \text{right}}$ là thứ hai. Và trong biểu thức trên, phần sau $\And \ T_{1\ \text{right}} \le val$ xuất phát từ điều kiện $T_1 \le val$ mà $T_1$ thỏa mãn.

Không khó để nhận ra, chỉ cần $\textit{val}$ và giá trị của nút là số nguyên (trong đa số trường hợp sử dụng đều là số nguyên) thì nút thỏa mãn điều kiện $T_{1\ \text{right}}$ chỉ có một, tức là nút có giá trị bằng $\textit{val}$.

Khi chèn, nếu phát hiện nút thỏa mãn $T_{1\ \text{right}}$ đã tồn tại, ta có thể trực tiếp tăng số lần lặp; ngược lại, ta tạo mới một nút.

Chú ý sau khi tách cây xong vẫn cần dùng thao tác gộp để "dán" nó lại, như vậy lần sau mới có thể tiếp tục sử dụng. Hơn nữa, cũng cần lưu ý thứ tự tham số của thao tác gộp có yêu cầu: mọi nút của cây thứ nhất đều phải nhỏ hơn cây thứ hai.

```cpp
void insert(int val) {
  auto temp = split(root, val);
  // Tách cả cây thành hai phần dựa theo giá trị val
  // Lưu ý cách cài đặt split: cây con bằng val nằm ở cây con trái
  auto l_tr = split(temp.first, val - 1);
  // Cây con trái của l_tr <= val - 1; nếu có nút = val thì chắc chắn nằm ở cây
  // con phải
  Node *new_node;
  if (l_tr.second == nullptr) {
    // Chưa có nút này thì tạo mới, ngược lại tăng trực tiếp số lần lặp.
    new_node = new Node(val);
  } else {
    l_tr.second->cnt++;
    l_tr.second->upd_siz();
  }
  Node *l_tr_combined =
      merge(l_tr.first, l_tr.second == nullptr ? new_node : l_tr.second);
  // Gộp T_1 left và T_1 right
  root = merge(l_tr_combined, temp.second);
  // Gộp T_1 và T_2
}
```

### Xóa (Delete)

Thao tác xóa cũng sử dụng phương pháp tương tự thao tác chèn: tìm nút có giá trị bằng $\textit{val}$ và xóa nó đi.

```cpp
void del(int val) {
  auto temp = split(root, val);
  auto l_tr = split(temp.first, val - 1);
  if (l_tr.second->cnt > 1) {
    // Nếu số lần lặp của nút này lớn hơn 1, chỉ cần giảm đi
    l_tr.second->cnt--;
    l_tr.second->upd_siz();
    l_tr.first = merge(l_tr.first, l_tr.second);
  } else {
    if (temp.first == l_tr.second) {
      // Có khả năng cả T_1 chỉ có mỗi nút này, nên cũng cần đặt điểm này thành
      // null để đánh dấu đã xóa
      temp.first = nullptr;
    }
    delete l_tr.second;
    l_tr.second = nullptr;
  }
  root = merge(l_tr.first, temp.second);
}
```

### Truy vấn thứ hạng theo giá trị

Thứ hạng là số lượng nút nhỏ hơn giá trị này $+ 1$, vì vậy ta tách cây hiện tại theo $\textit{val} - 1$, khi đó cây thứ nhất sau khi tách sẽ thỏa mãn:

$$
T_1 \le val - 1
$$

Nếu giá trị trên cây và $\textit{val}$ là số nguyên, thì $T_1$ bao gồm tất cả các nút có giá trị nhỏ hơn $\textit{val}$.

```cpp
int qrank_by_val(Node* cur, int val) {
  auto temp = split(cur, val - 1);
  int ret =
      (temp.first == nullptr ? 0 : temp.first->siz) + 1;  // Theo định nghĩa + 1
  root = merge(temp.first, temp.second);  // Tách xong lại dán lại
  return ret;
}
```

### Truy vấn giá trị theo thứ hạng

Sau khi gọi hàm `split_by_rk()`, nó sẽ trả về ba Treap đã tách, trong đó Treap thứ hai chỉ chứa một nút có thứ hạng bằng $\textit{rk}$, vì vậy ta trực tiếp trả về $\textit{val}$ của nút này.

```cpp
int qval_by_rank(Node *cur, int rk) {
  Node *l, *mid, *r;
  tie(l, mid, r) = split_by_rk(cur, rk);
  int ret = mid->val;
  root = merge(merge(l, mid), r);
  return ret;
}
```

### Truy vấn nút đầu tiên nhỏ hơn val (tiền nhiệm)

Có thể chuyển bài toán này thành: trong tất cả các nút nhỏ hơn $\textit{val}$, tìm nút có thứ hạng lớn nhất. Ta tách Treap này theo $\textit{val}-1$, giá trị các nút trong Treap thứ nhất trả về sẽ toàn bộ nhỏ hơn $\textit{val}$, sau đó ta gọi `qval_by_rank()` để tìm nút có giá trị lớn nhất trong cây này.

```cpp
int qprev(int val) {
  auto temp = split(root, val - 1);
  // temp.first chính là cây con có giá trị nhỏ hơn val
  int ret = qval_by_rank(temp.first, temp.first->siz);
  // Ở đây truy vấn giá trị lớn nhất trong số tất cả các nút nhỏ hơn val
  root = merge(temp.first, temp.second);
  return ret;
}
```

### Truy vấn nút đầu tiên lớn hơn val (kế nhiệm)

Tương tự thao tác trên, có thể chuyển bài toán này thành: trong tất cả các nút lớn hơn $\textit{val}$, tìm nút có thứ hạng nhỏ nhất. Vậy sau khi tách theo $\textit{val}$, giá trị của tất cả các nút trong Treap thứ hai trả về đều lớn hơn $\textit{val}$.

Sau đó ta đi truy vấn giá trị của nút có thứ hạng $1$ (tức nút có giá trị nhỏ nhất) trong cây này, là có thể tìm được thành công nút đầu tiên lớn hơn $\textit{val}$.

```cpp
int qnex(int val) {
  auto temp = split(root, val);
  int ret = qval_by_rank(temp.second, 1);
  // Truy vấn giá trị nhỏ nhất trong cây con gồm các nút lớn hơn val
  root = merge(temp.first, temp.second);
  return ret;
}
```

### Dựng cây (build)

Chuyển đổi một dãy gồm $n$ nút $\{a_n\}$ thành một cây Treap.

Có thể lần lượt chèn trực tiếp $n$ nút này: mỗi lần chèn một nút có trọng số $v$, tách toàn bộ Treap theo trọng số thành hai phần nhỏ hơn hoặc bằng $v$ và lớn hơn $v$, sau đó tạo mới một nút có trọng số $v$, rồi lần lượt gộp hai phần và nút mới theo thứ tự từ nhỏ đến lớn. Độ phức tạp mỗi lần chèn là $O(\log n)$, tổng độ phức tạp thời gian là $O(n\log n)$.

Trong một số bài toán, có thể có thao tác chèn một đoạn dãy có thứ tự nhiều lần, lúc này cần hoàn thành thao tác dựng cây trong độ phức tạp thời gian $O(n)$.

Cách 1: Trong quá trình đệ quy dựng cây, mỗi lần chọn trung điểm của đoạn hiện tại làm gốc cây cho đoạn đó, và ấn định độ ưu tiên phù hợp cho mỗi nút sao cho cây mới thỏa mãn tính chất Heap. Như vậy có thể đảm bảo chiều cao cây là $O(\log n)$.

Cách 2: Trong quá trình đệ quy dựng cây, mỗi lần chọn trung điểm của đoạn hiện tại làm gốc cây cho đoạn đó, rồi gán cho mỗi nút một độ ưu tiên ngẫu nhiên. Như vậy có thể đảm bảo chiều cao cây là $O(\log n)$, nhưng không đảm bảo thỏa mãn tính chất Heap. Làm như vậy vẫn đúng, vì độ ưu tiên của Treap không xoay được dùng để làm cho thao tác `merge` ngẫu nhiên hơn một chút, chứ không phải dùng để đảm bảo chiều cao cây.

Cách 3: Nhận thấy Treap là một Cartesian Tree, chỉ cần tận dụng phương pháp dựng cây $O(n)$ của Cartesian Tree, dùng ngăn xếp đơn điệu (monotonic stack) để duy trì chuỗi phải (right spine) là được.

### Thao tác đoạn trên Treap không xoay

#### Dựng cây

Một lợi thế lớn của Treap không xoay so với Treap xoay là có thể thực hiện nhiều loại thao tác đoạn khác nhau. Dưới đây chúng ta lấy [bài toán mẫu](https://loj.ac/problem/105) của Cây cân bằng Văn nghệ (Literary Balanced Tree) làm ví dụ để giới thiệu thao tác đoạn của Treap.

> Bạn cần viết một cấu trúc dữ liệu (có thể tham khảo tiêu đề bài toán) để duy trì một dãy số có thứ tự.
>
> Trong đó cần cung cấp thao tác sau: đảo ngược một đoạn, ví dụ dãy ban đầu là $5\ 4\ 3\ 2\ 1$, nếu đảo ngược đoạn $[2,4]$ thì kết quả là $5\ 2\ 3\ 4\ 1$.
> Với $100\%$ bộ test, $1 \le n$ (độ dài dãy ban đầu), $m$ (số lần đảo ngược) $\le 10^5$.

Bài toán này yêu cầu cài đặt đảo ngược đoạn; trước tiên xét cách dựng cây, cây dựng ra cần biểu diễn được dãy ban đầu.

Ta chỉ cần lần lượt chèn các chỉ số của dãy vào Treap, như vậy khi duyệt trung thứ tự (duyệt cây con trái trước, rồi nút hiện tại, cuối cùng là cây con phải), ta có thể thu được dãy này[^ref3].

Ta biết rằng trong cây tìm kiếm nhị phân thông thường, khi chèn các nút theo thứ tự tăng dần, cây dựng ra là một đường thẳng dài; khi duyệt trung thứ tự, tự nhiên sẽ thu được dãy này.

<div align=center>
  <img style="width: 50%; " src="../images/treap-search-tree-chain.svg" >
</div>

Như hình trên, chèn các nút vào cây tìm kiếm thông thường theo thứ tự $1\ 2\ 3\ 4\ 5$, khi duyệt trung thứ tự cũng thu được $1\ 2\ 3\ 4\ 5$.

Nhưng trong Treap, sau khi chèn các nút theo thứ tự tăng dần, lúc thực hiện thao tác gộp còn điều chỉnh cấu trúc cây dựa theo $\textit{priority}$. Trong trường hợp như vậy, làm thế nào để đảm bảo việc duyệt trung thứ tự chắc chắn xuất ra kết quả chính xác?

Có thể tham khảo [phương pháp dựng Cartesian Tree bằng ngăn xếp đơn điệu](./cartesian-tree.md) để hiểu vấn đề này.

Đặt nút mới được chèn là $\textit{u}$.

Đầu tiên, vì các nút được chèn tăng dần, mỗi nút mới được chèn chắc chắn sẽ được nối vào chuỗi phải (tức đường đi từ nút gốc luôn rẽ sang cây con phải) của Treap.

Bắt đầu từ nút gốc, $\textit{priority}$ của các nút trên chuỗi phải là tăng dần (Min-Heap). Vậy ta có thể tìm nút đầu tiên trên chuỗi phải có $\textit{priority}$ lớn hơn $\textit{u}$, gọi nút này là $\textit{v}$, và thay thế nút này bằng $\textit{u}$.

Vì $\textit{u}$ chắc chắn lớn hơn tất cả các nút khác trên cây này, ta cần đặt $\textit{v}$ và cây con của nó làm cây con trái của $\textit{u}$. Và lúc này $\textit{u}$ không có cây con phải.

Có thể thấy, khi duyệt trung thứ tự, $\textit{u}$ chắc chắn là nút được duyệt cuối cùng (vì $\textit{u}$ là nút cuối cùng trong chuỗi phải, mà trong duyệt trung thứ tự thì cây con phải được duyệt cuối cùng).

Hình dưới đây là sự thay đổi khi chèn nút số $5$ trong quá trình chèn tăng dần các nút từ $1 \sim 5$ vào Treap; có thể dùng hình này để hiểu rõ hơn quá trình chèn theo thứ tự tăng dần.

![Chèn nút](./images/treap-none-rot-seg-build.svg)

#### Đảo ngược đoạn

Khi đảo ngược đoạn $[l, r]$, ý tưởng cơ bản là tách cây thành ba đoạn $[1, l - 1],\ [l, r],\ [r + 1, n]$, sau đó thực hiện đảo ngược trên đoạn $[l, r]$ ở giữa[^ref3].

Thao tác đảo ngược cụ thể là hoán đổi vị trí hai nút con trái và phải của mọi nút trong cây con của đoạn đó. Như hình dưới đây minh họa Treap sau khi đảo ngược đoạn $[3, 4]$ và $[3, 5]$ của Treap ở hình trên.

![Đảo ngược đoạn](./images/treap-none-rot-seg-flip-ex.svg)

Lưu ý nếu đảo ngược theo cách này, thì mỗi lần đảo ngược đoạn $[l, r]$ sẽ cần hoán đổi vị trí của $r - l$ nút. Thao tác tốn kém thường xuyên như vậy rõ ràng không thể đáp ứng giới hạn dữ liệu $10^5$, độ phức tạp $O(n \times \log_2 n)$ cho một lần đảo ngược thậm chí còn tệ hơn cả vét cạn (vì ngoài việc mất thời gian tuyến tính để hoán đổi các nút, ta còn mất $O(\log_2 n)$ thời gian trên cây để tìm các nút cần hoán đổi).

Quan sát lại yêu cầu đề bài, có thể thấy vì chỉ cần xuất ra dãy sau khi thực hiện hết các thao tác ở bước cuối cùng, nên không cần mỗi lần đều thực sự đi hoán đổi. Nhờ vậy, ta có thể sử dụng lazy tag thường dùng trong Segment Tree để tối ưu độ phức tạp. Khi hoán đổi, chỉ cần đánh dấu lên nút cha, đại diện cho việc mọi nút con trái phải dưới cây con này đều cần phải hoán đổi.

Trong Segment Tree, ta thường đẩy lazy tag xuống (pushdown) khi cập nhật và truy vấn. Đó là vì khi cập nhật và truy vấn, phạm vi ta muốn cập nhật/truy vấn không nhất thiết trùng khớp với phạm vi mà lazy tag đại diện, nên phải đẩy nhãn xuống trước để đảm bảo giá trị tìm được và cập nhật là chính xác.

Trong Treap không xoay cũng vậy. Khi thao tác cụ thể, ta sẽ tách Treap thành ba cây như đã nói ở trên, rồi gắn lazy tag cho cây ở giữa rồi gộp ba cây lại. Vì đoạn ta muốn đảo ngược và đoạn mà lazy tag đại diện không nhất thiết trùng nhau, nên cần đẩy nhãn xuống khi tách. Hơn nữa, thao tác tách và gộp sẽ làm thay đổi các nút và phạm vi mà lazy tag của chúng đại diện, nên cũng cần đẩy lazy tag xuống trước khi gộp.

Nói cách khác, khi thao tác tách hoặc gộp làm thay đổi cấu trúc cây, cần đẩy nhãn xuống trước rồi mới sửa thông tin con trái phải của nút. Vì lazy tag cần được đẩy xuống cho các nút con, nếu sửa thông tin con trái phải trước thì sẽ làm mất đối tượng để đẩy nhãn xuống.[^ref4]

<!-- TODO: 可以加一张图解释为什么需要在分裂和合并时下传标记 -->

Dưới đây là phần giải thích mã nguồn, mã nguồn có tham khảo[^ref3].

Vì phần lớn các thao tác trong thao tác đoạn đều giống với Treap không xoay thông thường, nên ở đây chỉ giải thích những chỗ khác biệt.

#### Đẩy nhãn xuống (pushdown)

Lưu ý, lazy tag ở đây biểu thị cần hoán đổi hai nút con trái và phải của mọi nút trong cây này. Vì vậy nếu nút con của nút hiện tại cũng có lazy tag, thì hai lần đảo ngược sẽ triệt tiêu lẫn nhau. Nếu nút con không cần đảo ngược, thì cần tiếp tục đẩy lazy tag này xuống nút con.

```cpp
// pushdown ở đây là hàm thành viên của lớp Node, trong đó to_rev là nhãn lười
void pushdown() {
  swap(ch[0], ch[1]);
  if (ch[0] != nullptr) ch[0]->to_rev ^= 1;
  if (ch[1] != nullptr) ch[1]->to_rev ^= 1;
  to_rev = false;
}

void check_tag() {
  if (to_rev) pushdown();
}
```

#### Tách (split)

Lưu ý trong bài toán này, do có thao tác đảo ngược, $\textit{val}$ trong Treap sẽ không thỏa mãn tính chất cây tìm kiếm nhị phân (xem hình ở phần đảo ngược đoạn), vì vậy ta không thể dựa vào $\textit{val}$ để quyết định nên đệ quy sang cây con trái hay cây con phải.

Do đó việc tách ở đây giống với tách theo thứ hạng trong Treap không xoay thông thường hơn: ta dựa vào kích thước cây hiện tại để quyết định đệ quy sang cây con trái hay phải; nói cách khác, ta phán đoán dựa theo vị trí của nút hiện tại trong cây.

Trong Treap thứ nhất trả về, thứ hạng của các nút đều nhỏ hơn hoặc bằng $\textit{sz}$, còn trong Treap thứ hai thì thứ hạng của các nút đều lớn hơn $\textit{sz}$.

```cpp
#define siz(_) (_ == nullptr ? 0 : _->siz)

pair<Node*, Node*> split(Node* cur, int sz) {
  // Phán đoán theo kích thước cây
  if (cur == nullptr) return {nullptr, nullptr};
  cur->check_tag();
  // Đẩy nhãn xuống trước khi tách
  if (sz <= siz(cur->ch[0])) {
    auto temp = split(cur->ch[0], sz);
    cur->ch[0] = temp.second;
    cur->upd_siz();
    return {temp.first, cur};
  } else {
    auto temp =
        split(cur->ch[1],
              sz - siz(cur->ch[0]) -
                  1);  // Phép chuyển đổi ở đây đã được giảng trong phần "Truy
                       // vấn giá trị theo thứ hạng" của Treap xoay
    cur->ch[1] = temp.first;
    cur->upd_siz();
    return {cur, temp.second};
  }
}
```

#### Gộp (merge)

Điểm duy nhất cần lưu ý là đẩy lazy tag xuống trước khi gộp.

```cpp
Node *merge(Node *sm, Node *bg) {
  // small, big
  if (sm == nullptr && bg == nullptr) return nullptr;
  if (sm != nullptr && bg == nullptr) return sm;
  if (sm == nullptr && bg != nullptr) return bg;
  sm->check_tag(), bg->check_tag();
  if (sm->prio < bg->prio) {
    sm->ch[1] = merge(sm->ch[1], bg);
    sm->upd_siz();
    return sm;
  } else {
    bg->ch[0] = merge(sm, bg->ch[0]);
    bg->upd_siz();
    return bg;
  }
}
```

#### Đảo ngược đoạn

Giống như đã giới thiệu ở trên, tách ra ba đoạn $[1, l - 1],\ [l, r],\ [r + 1, n]$, sau đó gắn nhãn cho đoạn ở giữa rồi gộp lại.

```cpp
void seg_rev(int l, int r) {
  // less và more ở đây là xét tương đối so với l
  auto less = split(root, l - 1);
  // Mọi phần tử nhỏ hơn hoặc bằng l - 1 sẽ nằm ở cây con trái của less
  auto more = split(less.second, r - l + 1);
  // Đoạn gồm r - l + 1 phần tử đầu tiên bắt đầu từ l
  more.first->to_rev = true;
  root = merge(less.first, merge(more.first, more.second));
}
```

#### Duyệt trung thứ tự để in kết quả

Cần lưu ý đẩy nhãn xuống khi in.

```cpp
void print(Node* cur) {
  if (cur == nullptr) return;
  cur->check_tag();
  // Duyệt trung thứ tự -> trái trước, rồi chính mình, cuối cùng là phải
  print(cur->ch[0]);
  cout << cur->val << " ";
  print(cur->ch[1]);
}
```

## Mã nguồn đầy đủ

### Treap xoay

#### Cài đặt bằng con trỏ

??? note "Mã nguồn đầy đủ"
    Dưới đây là phiên bản đầy đủ của mã nguồn đã giải thích ở trên, là mã mẫu cho bài toán cây cân bằng thông thường.
    
    ```cpp
    // author: (ttzytt)[ttzytt.com]
    #include <cstdint>
    #include <cstdio>
    #include <cstdlib>
    using namespace std;
    
    struct Node {
      Node *ch[2];
      int val, rank;
      int rep_cnt;
      int siz;
    
      Node(int val) : val(val), rep_cnt(1), siz(1) {
        ch[0] = ch[1] = nullptr;
        rank = rand();
      }
    
      void upd_siz() {
        siz = rep_cnt;
        if (ch[0] != nullptr) siz += ch[0]->siz;
        if (ch[1] != nullptr) siz += ch[1]->siz;
      }
    };
    
    class Treap {
     private:
      Node *root;
    
      constexpr static int NIL =
          -1;  // Dùng để biểu thị giá trị truy vấn không tồn tại
    
      enum rot_type { LF = 1, RT = 0 };
    
      int q_prev_tmp = 0, q_nex_tmp = 0;
    
      void _rotate(Node *&cur, rot_type dir) {  // 0 là xoay phải, 1 là xoay trái
        Node *tmp = cur->ch[dir];
        cur->ch[dir] = tmp->ch[!dir];
        tmp->ch[!dir] = cur;
        cur->upd_siz(), tmp->upd_siz();
        cur = tmp;
      }
    
      void _insert(Node *&cur, int val) {
        if (cur == nullptr) {
          cur = new Node(val);
          return;
        } else if (val == cur->val) {
          cur->rep_cnt++;
          cur->siz++;
        } else if (val < cur->val) {
          _insert(cur->ch[0], val);
          if (cur->ch[0]->rank < cur->rank) {
            _rotate(cur, RT);
          }
          cur->upd_siz();
        } else {
          _insert(cur->ch[1], val);
          if (cur->ch[1]->rank < cur->rank) {
            _rotate(cur, LF);
          }
          cur->upd_siz();
        }
      }
    
      void _del(Node *&cur, int val) {
        if (val > cur->val) {
          _del(cur->ch[1], val);
          cur->upd_siz();
        } else if (val < cur->val) {
          _del(cur->ch[0], val);
          cur->upd_siz();
        } else {
          if (cur->rep_cnt > 1) {
            cur->rep_cnt--, cur->siz--;
            return;
          }
          uint8_t state = 0;
          state |= (cur->ch[0] != nullptr);
          state |= ((cur->ch[1] != nullptr) << 1);
          // 00 không có con nào, 01 có trái không phải, 10 không trái có phải, 11
          // có cả hai
          Node *tmp = cur;
          switch (state) {
            case 0:
              delete cur;
              cur = nullptr;
              break;
            case 1:  // Có trái không phải
              cur = tmp->ch[0];
              delete tmp;
              break;
            case 2:  // Có phải không trái
              cur = tmp->ch[1];
              delete tmp;
              break;
            case 3:
              rot_type dir = cur->ch[0]->rank < cur->ch[1]->rank ? RT : LF;
              _rotate(cur, dir);
              _del(cur->ch[!dir], val);
              cur->upd_siz();
              break;
          }
        }
      }
    
      int _query_rank(Node *cur, int val) {
        int less_siz = cur->ch[0] == nullptr ? 0 : cur->ch[0]->siz;
        if (val == cur->val)
          return less_siz + 1;
        else if (val < cur->val) {
          if (cur->ch[0] != nullptr)
            return _query_rank(cur->ch[0], val);
          else
            return 1;
        } else {
          if (cur->ch[1] != nullptr)
            return less_siz + cur->rep_cnt + _query_rank(cur->ch[1], val);
          else
            return cur->siz + 1;
        }
      }
    
      int _query_val(Node *cur, int rank) {
        int less_siz = cur->ch[0] == nullptr ? 0 : cur->ch[0]->siz;
        if (rank <= less_siz)
          return _query_val(cur->ch[0], rank);
        else if (rank <= less_siz + cur->rep_cnt)
          return cur->val;
        else
          return _query_val(cur->ch[1], rank - less_siz - cur->rep_cnt);
      }
    
      int _query_prev(Node *cur, int val) {
        if (val <= cur->val) {
          if (cur->ch[0] != nullptr) return _query_prev(cur->ch[0], val);
        } else {
          q_prev_tmp = cur->val;
          if (cur->ch[1] != nullptr) _query_prev(cur->ch[1], val);
          return q_prev_tmp;
        }
        return NIL;
      }
    
      int _query_nex(Node *cur, int val) {
        if (val >= cur->val) {
          if (cur->ch[1] != nullptr) return _query_nex(cur->ch[1], val);
        } else {
          q_nex_tmp = cur->val;
          if (cur->ch[0] != nullptr) _query_nex(cur->ch[0], val);
          return q_nex_tmp;
        }
        return NIL;
      }
    
     public:
      void insert(int val) { _insert(root, val); }
    
      void del(int val) { _del(root, val); }
    
      int query_rank(int val) { return _query_rank(root, val); }
    
      int query_val(int rank) { return _query_val(root, rank); }
    
      int query_prev(int val) { return _query_prev(root, val); }
    
      int query_nex(int val) { return _query_nex(root, val); }
    };
    
    Treap tr;
    
    int main() {
      srand(0);
      int t;
      scanf("%d", &t);
      while (t--) {
        int mode;
        int num;
        scanf("%d%d", &mode, &num);
        switch (mode) {
          case 1:
            tr.insert(num);
            break;
          case 2:
            tr.del(num);
            break;
          case 3:
            printf("%d\n", tr.query_rank(num));
            break;
          case 4:
            printf("%d\n", tr.query_val(num));
            break;
          case 5:
            printf("%d\n", tr.query_prev(num));
            break;
          case 6:
            printf("%d\n", tr.query_nex(num));
            break;
        }
      }
    }
    ```

#### Cài đặt bằng mảng

Dưới đây là mã mẫu cây cân bằng thông thường trên bzoj, cài đặt bằng mảng.

??? note "Mã nguồn đầy đủ"
    ```cpp
    --8<-- "docs/ds/code/treap/treap_1.cpp"
    ```

### Treap không xoay

#### Cài đặt bằng con trỏ

??? note "Mã nguồn đầy đủ"
    Dưới đây là phiên bản đầy đủ của mã nguồn đã giải thích ở trên, là mã mẫu cho bài toán cây cân bằng thông thường.
    
    ```cpp
    
    // author: (ttzytt)[ttzytt.com]
    #include <cstdio>
    #include <cstdlib>
    #include <ctime>
    #include <tuple>
    using namespace std;
    
    struct Node {
      Node *ch[2];
      int val, prio;
      int cnt;
      int siz;
    
      Node(int _val) : val(_val), cnt(1), siz(1) {
        ch[0] = ch[1] = nullptr;
        prio = rand();
      }
    
      Node(Node *_node) {
        val = _node->val, prio = _node->prio, cnt = _node->cnt, siz = _node->siz;
      }
    
      void upd_siz() {
        siz = cnt;
        if (ch[0] != nullptr) siz += ch[0]->siz;
        if (ch[1] != nullptr) siz += ch[1]->siz;
      }
    };
    
    struct none_rot_treap {
    #define _3 second.second
    #define _2 second.first
      Node *root;
    
      pair<Node *, Node *> split(Node *cur, int key) {
        if (cur == nullptr) return {nullptr, nullptr};
        if (cur->val <= key) {
          auto temp = split(cur->ch[1], key);
          cur->ch[1] = temp.first;
          cur->upd_siz();
          return {cur, temp.second};
        } else {
          auto temp = split(cur->ch[0], key);
          cur->ch[0] = temp.second;
          cur->upd_siz();
          return {temp.first, cur};
        }
      }
    
      tuple<Node *, Node *, Node *> split_by_rk(Node *cur, int rk) {
        if (cur == nullptr) return {nullptr, nullptr, nullptr};
        int ls_siz = cur->ch[0] == nullptr ? 0 : cur->ch[0]->siz;
        if (rk <= ls_siz) {
          Node *l, *mid, *r;
          tie(l, mid, r) = split_by_rk(cur->ch[0], rk);
          cur->ch[0] = r;
          cur->upd_siz();
          return {l, mid, cur};
        } else if (rk <= ls_siz + cur->cnt) {
          Node *lt = cur->ch[0];
          Node *rt = cur->ch[1];
          cur->ch[0] = cur->ch[1] = nullptr;
          return {lt, cur, rt};
        } else {
          Node *l, *mid, *r;
          tie(l, mid, r) = split_by_rk(cur->ch[1], rk - ls_siz - cur->cnt);
          cur->ch[1] = l;
          cur->upd_siz();
          return {cur, mid, r};
        }
      }
    
      Node *merge(Node *u, Node *v) {
        if (u == nullptr && v == nullptr) return nullptr;
        if (u != nullptr && v == nullptr) return u;
        if (v != nullptr && u == nullptr) return v;
        if (u->prio < v->prio) {
          u->ch[1] = merge(u->ch[1], v);
          u->upd_siz();
          return u;
        } else {
          v->ch[0] = merge(u, v->ch[0]);
          v->upd_siz();
          return v;
        }
      }
    
      void insert(int val) {
        auto temp = split(root, val);
        auto l_tr = split(temp.first, val - 1);
        Node *new_node;
        if (l_tr.second == nullptr) {
          new_node = new Node(val);
        } else {
          l_tr.second->cnt++;
          l_tr.second->upd_siz();
        }
        Node *l_tr_combined =
            merge(l_tr.first, l_tr.second == nullptr ? new_node : l_tr.second);
        root = merge(l_tr_combined, temp.second);
      }
    
      void del(int val) {
        auto temp = split(root, val);
        auto l_tr = split(temp.first, val - 1);
        if (l_tr.second->cnt > 1) {
          l_tr.second->cnt--;
          l_tr.second->upd_siz();
          l_tr.first = merge(l_tr.first, l_tr.second);
        } else {
          if (temp.first == l_tr.second) {
            temp.first = nullptr;
          }
          delete l_tr.second;
          l_tr.second = nullptr;
        }
        root = merge(l_tr.first, temp.second);
      }
    
      int qrank_by_val(Node *cur, int val) {
        auto temp = split(cur, val - 1);
        int ret = (temp.first == nullptr ? 0 : temp.first->siz) + 1;
        root = merge(temp.first, temp.second);
        return ret;
      }
    
      int qval_by_rank(Node *cur, int rk) {
        Node *l, *mid, *r;
        tie(l, mid, r) = split_by_rk(cur, rk);
        int ret = mid->val;
        root = merge(merge(l, mid), r);
        return ret;
      }
    
      int qprev(int val) {
        auto temp = split(root, val - 1);
        int ret = qval_by_rank(temp.first, temp.first->siz);
        root = merge(temp.first, temp.second);
        return ret;
      }
    
      int qnex(int val) {
        auto temp = split(root, val);
        int ret = qval_by_rank(temp.second, 1);
        root = merge(temp.first, temp.second);
        return ret;
      }
    };
    
    none_rot_treap tr;
    
    int main() {
      srand(time(nullptr));
      int t;
      scanf("%d", &t);
      while (t--) {
        int mode;
        int num;
        scanf("%d%d", &mode, &num);
        switch (mode) {
          case 1:
            tr.insert(num);
            break;
          case 2:
            tr.del(num);
            break;
          case 3:
            printf("%d\n", tr.qrank_by_val(tr.root, num));
            break;
          case 4:
            printf("%d\n", tr.qval_by_rank(tr.root, num));
            break;
          case 5:
            printf("%d\n", tr.qprev(num));
            break;
          case 6:
            printf("%d\n", tr.qnex(num));
            break;
        }
      }
    }
    ```

### Thao tác đoạn trên Treap không xoay

#### Cài đặt bằng con trỏ

??? note "Mã nguồn đầy đủ"
    Dưới đây là phiên bản đầy đủ của mã nguồn đã giải thích ở trên, là mã mẫu cho bài toán Cây cân bằng Văn nghệ.
    
    ```cpp
    
    // author: (ttzytt)[ttzytt.com]
    #include <cstdlib>
    #include <ctime>
    #include <iostream>
    using namespace std;
    
    // Tham khảo: https://www.cnblogs.com/Equinox-Flower/p/10785292.html
    struct Node {
      Node* ch[2];
      int val, prio;
      int cnt;
      int siz;
      bool to_rev = false;  // Cần đảo ngược mọi nút dưới cây con này
    
      Node(int _val) : val(_val), cnt(1), siz(1) {
        ch[0] = ch[1] = nullptr;
        prio = rand();
      }
    
      int upd_siz() {
        siz = cnt;
        if (ch[0] != nullptr) siz += ch[0]->siz;
        if (ch[1] != nullptr) siz += ch[1]->siz;
        return siz;
      }
    
      void pushdown() {
        swap(ch[0], ch[1]);
        if (ch[0] != nullptr) ch[0]->to_rev ^= 1;
        // Nếu ban đầu nút con cũng cần đảo ngược, thì hai lần đảo ngược triệt tiêu
        // nhau; nếu nút con không đảo ngược, thì tag này cần tiếp tục được push
        // xuống nút con
        if (ch[1] != nullptr) ch[1]->to_rev ^= 1;
        to_rev = false;
      }
    
      void check_tag() {
        if (to_rev) pushdown();
      }
    };
    
    struct Seg_treap {
      Node* root;
    #define siz(_) (_ == nullptr ? 0 : _->siz)
    
      pair<Node*, Node*> split(Node* cur, int sz) {
        // Chia theo kích thước cây
        if (cur == nullptr) return {nullptr, nullptr};
        cur->check_tag();
        if (sz <= siz(cur->ch[0])) {
          // Cây con bên trái đã đủ
          auto temp = split(cur->ch[0], sz);
          // Cây con bên trái không nhất thiết lấy hết, temp.second là phần không
          // cần
          cur->ch[0] = temp.second;
          cur->upd_siz();
          return {temp.first, cur};
        } else {
          // Phần bên trái cộng thêm một phần bên phải (tất nhiên gồm cả bản thân
          // nút này)
          auto temp = split(cur->ch[1], sz - siz(cur->ch[0]) - 1);
          cur->ch[1] = temp.first;
          cur->upd_siz();
          return {cur, temp.second};
        }
      }
    
      Node* merge(Node* sm, Node* bg) {
        // small, big
        if (sm == nullptr && bg == nullptr) return nullptr;
        if (sm != nullptr && bg == nullptr) return sm;
        if (sm == nullptr && bg != nullptr) return bg;
        sm->check_tag(), bg->check_tag();
        if (sm->prio < bg->prio) {
          sm->ch[1] = merge(sm->ch[1], bg);
          sm->upd_siz();
          return sm;
        } else {
          bg->ch[0] = merge(sm, bg->ch[0]);
          bg->upd_siz();
          return bg;
        }
      }
    
      void insert(int val) {
        auto temp = split(root, val);
        auto l_tr = split(temp.first, val - 1);
        Node* new_node;
        if (l_tr.second == nullptr) new_node = new Node(val);
        Node* l_tr_combined =
            merge(l_tr.first, l_tr.second == nullptr ? new_node : l_tr.second);
        root = merge(l_tr_combined, temp.second);
      }
    
      void seg_rev(int l, int r) {
        // less và more ở đây là xét tương đối so với l
        auto less = split(root, l - 1);
        // Mọi phần tử nhỏ hơn hoặc bằng l - 1 sẽ nằm bên trái của less
        auto more = split(less.second, r - l + 1);
        // Lấy ra r - l + 1 phần tử đầu tiên bắt đầu từ l
        more.first->to_rev = true;
        root = merge(less.first, merge(more.first, more.second));
      }
    
      void print(Node* cur) {
        if (cur == nullptr) return;
        cur->check_tag();
        print(cur->ch[0]);
        cout << cur->val << " ";
        print(cur->ch[1]);
      }
    };
    
    Seg_treap tr;
    
    int main() {
      srand(time(nullptr));
      int n, m;
      cin >> n >> m;
      for (int i = 1; i <= n; i++) tr.insert(i);
      while (m--) {
        int l, r;
        cin >> l >> r;
        tr.seg_rev(l, r);
      }
      tr.print(tr.root);
    }
    ```

## Bài tập ví dụ

[Cây cân bằng thông thường](https://loj.ac/problem/104)

[Cây cân bằng Văn nghệ (Splay)](https://loj.ac/problem/105)

[「ZJOI2006」Giá sách](https://www.luogu.com.cn/problem/P2596)

[「NOI2005」Duy trì dãy số](https://www.luogu.com.cn/problem/P2042)

[CF 702F T-Shirts](http://codeforces.com/problemset/problem/702/F)

## Tài liệu tham khảo và chú thích

[^ref1]: Thiết kế của hình này tham khảo từ [hình minh họa mục từ treap trên Wikipedia](https://en.wikipedia.org/wiki/Treap)

[^ref2]: <https://charleswu.site/archives/1051>

[^ref3]: <https://www.cnblogs.com/Equinox-Flower/p/10785292.html>

[^ref4]: <https://www.luogu.com.cn/blog/85514/fhq-treap-xue-xi-bi-ji>
