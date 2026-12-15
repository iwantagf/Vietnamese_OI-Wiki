## Giới thiệu

Pairing Heap (đống ghép cặp) là một cấu trúc dữ liệu hỗ trợ các thao tác như chèn, truy vấn/xóa phần tử nhỏ nhất, hợp nhất, thay đổi giá trị phần tử, v.v., thuộc loại đống có thể hợp nhất (mergeable heap). Cấu trúc này có ưu điểm là tốc độ nhanh và cấu trúc đơn giản, nhưng do độ phức tạp của nó là độ phức tạp khấu hao (amortized complexity) dựa trên phân tích thế năng nên không thể làm persistent.

## Định nghĩa

Pairing Heap là một cây đa phân có trọng số thỏa mãn tính chất đống (như hình dưới), tức là trọng số của mỗi nút đều nhỏ hơn hoặc bằng trọng số của tất cả các nút con của nó (lấy min-heap làm ví dụ, dưới đây cũng vậy).  
![](./images/pairing-heap-1.svg)

Thông thường, ta sử dụng biểu diễn con - anh em (child-sibling representation) để lưu trữ một Pairing Heap (như hình dưới), trong đó tất cả các nút con của một nút tạo thành một danh sách liên kết đơn. Mỗi nút lưu con trỏ tới nút con đầu tiên (tức nút đầu của danh sách liên kết) và con trỏ tới nút anh em bên phải của nó.

Cách làm này giúp việc cài đặt Pairing Heap dễ dàng hơn và cũng thuận tiện cho việc phân tích độ phức tạp.

![](./images/pairing-heap-2.svg)

```cpp
struct Node {
  T v;  // T là kiểu dữ liệu của trọng số
  Node *child, *sibling;
  // child trỏ tới nút con đầu tiên của nút này, sibling trỏ tới anh em tiếp
  // theo của nút này. Nếu nút này không có con/anh em tiếp theo thì con trỏ trỏ
  // tới nullptr.
};
```

Từ định nghĩa có thể thấy, so với các cấu trúc đống phổ biến khác, Pairing Heap không duy trì bất kỳ thông tin bổ sung nào như kích thước cây, độ sâu, hạng (rank), v.v. (Binary Heap cũng không duy trì thông tin bổ sung, nhưng nó đảm bảo độ phức tạp thao tác bằng cách duy trì cấu trúc cây nhị phân đầy đủ nghiêm ngặt), và bất kỳ cây nào thỏa mãn tính chất đống đều là một Pairing Heap hợp lệ. Cấu trúc dữ liệu đơn giản nhưng cực kỳ linh hoạt như vậy đặt nền tảng cho hiệu suất xuất sắc của Pairing Heap trong thực tế; để so sánh, hằng số tệ của Fibonacci Heap chính là do nó phải duy trì rất nhiều thông tin bổ sung.

Pairing Heap đảm bảo tổng độ phức tạp thông qua một trình tự thao tác được thiết kế khéo léo; bài báo gốc[^ref1] gọi nó là "một loại đống tự điều chỉnh (Self Adjusting Heap)". Về mặt này, nó khá giống với cây Splay (trong bài báo gốc được gọi là "Self-Adjusting Binary Tree").

## Quy trình

### Truy vấn giá trị nhỏ nhất

Từ định nghĩa của Pairing Heap có thể thấy, trọng số của nút gốc Pairing Heap chắc chắn là nhỏ nhất, chỉ cần trả về trực tiếp nút gốc là được.

### Hợp nhất

Thao tác hợp nhất hai Pairing Heap rất đơn giản: trước tiên chọn nút có giá trị nhỏ hơn trong hai nút gốc làm nút gốc mới, sau đó chèn nút gốc lớn hơn làm nút con của nó. (Xem hình dưới)

![](./images/pairing-heap-3.svg)

Lưu ý rằng danh sách liên kết các nút con của một nút được sắp xếp theo thời gian chèn, tức là nút ngoài cùng bên phải trở thành con của nút cha sớm nhất, còn nút ngoài cùng bên trái trở thành con của nút cha gần đây nhất.

???+ note "Cài đặt"
    ```cpp
    Node* meld(Node* x, Node* y) {
      // Nếu có một nút rỗng thì trả về trực tiếp nút còn lại
      if (x == nullptr) return y;
      if (y == nullptr) return x;
      if (x->v > y->v)
        std::swap(x, y);  // Sau khi swap, x là đống có trọng số nhỏ, y là đống có
                          // trọng số lớn
      // Đặt y làm con của x
      y->sibling = x->child;
      x->child = y;
      return x;  // Nút gốc mới là x
    }
    ```

### Chèn

Khi đã có thao tác hợp nhất, việc chèn chỉ cần coi phần tử mới như một Pairing Heap mới rồi hợp nhất với đống ban đầu là xong.

### Xóa giá trị nhỏ nhất

Các thao tác ở trên đều không duy trì cấu trúc dữ liệu, do đó cần thiết kế cẩn thận thao tác xóa giá trị nhỏ nhất để đảm bảo tổng độ phức tạp.

Nút gốc chính là phần tử nhỏ nhất, nên nút cần xóa là nút gốc. Sau khi xóa, tất cả các nút con ban đầu tạo thành một khu rừng; trong khi đó Pairing Heap phải là một cây, nên cần hợp nhất toàn bộ các nút con này theo một thứ tự nhất định.

Một ý tưởng rất tự nhiên là dùng hàm `meld` để hợp nhất các nút con lần lượt từ trái sang phải; làm như vậy thì tính đúng đắn là hiển nhiên, nhưng sẽ khiến độ phức tạp của một thao tác đơn lẻ suy biến thành $O(n)$.

Để đảm bảo tổng độ phức tạp khấu hao, cần sử dụng phương pháp hợp nhất "hai bước":

1.  Ghép các nút con thành từng cặp hai một, dùng thao tác `meld` để hợp nhất hai nút con trong cùng một cặp lại với nhau (xem hình 1 bên dưới),
2.  Hợp nhất lần lượt các đống mới tạo thành **từ phải sang trái** (tức theo chiều từ nút con cũ đến nút con mới) lại với nhau (xem hình 2 bên dưới).

![](./images/pairing-heap-4.svg)

![](./images/pairing-heap-5.svg)

Trước tiên cài đặt một hàm phụ trợ `merges`, có tác dụng hợp nhất tất cả các anh em của một nút.

???+ note "Cài đặt"
    ```cpp
    Node* merges(Node* x) {
      if (x == nullptr || x->sibling == nullptr)
        return x;  // Nếu cây rỗng hoặc không có anh em tiếp theo thì không cần hợp
                   // nhất nữa, return.
      Node* y = x->sibling;                // y là anh em tiếp theo của x
      Node* c = y->sibling;                // c là anh em kế tiếp nữa
      x->sibling = y->sibling = nullptr;   // Tách rời
      return meld(merges(c), meld(x, y));  // Phần cốt lõi
    }
    ```

Câu lệnh cuối cùng là phần cốt lõi của hàm này, câu lệnh này chia làm ba phần:

1.  `meld(x,y)` "ghép cặp" x và y.
2.  `merges(c)` đệ quy hợp nhất c và các anh em của nó.
3.  Hợp nhất 2 cây mới được tạo ra từ 2 thao tác trên.

Lưu ý rằng bước thứ hai của phương pháp "hai bước" nêu trên yêu cầu hợp nhất từ phải sang trái, và cài đặt đệ quy này đã đảm bảo thứ tự đó. Khi tự cài đặt phiên bản lặp, cũng bắt buộc phải giữ nguyên thứ tự này, nếu không độ phức tạp sẽ không còn được đảm bảo.

Khi đã có hàm `merges`, thao tác `delete-min` trở nên hiển nhiên.

???+ note "Cài đặt"
    ```cpp
    Node* delete_min(Node* x) {
      Node* t = merges(x->child);
      delete x;  // Nếu cần thu hồi bộ nhớ
      return t;
    }
    ```

### Giảm giá trị của một phần tử

Để cài đặt thao tác này, cần thêm cho mỗi nút một con trỏ "cha" (`father`): khi nút có anh em bên trái, con trỏ này trỏ tới anh em bên trái thay vì nút cha thực sự; ngược lại, nó trỏ tới nút cha thực sự của nút đó.

Trước tiên định nghĩa của nút được sửa thành:

???+ note "Cài đặt"
    ```cpp
    struct Node {
      LL v;
      int id;
      Node *child, *sibling;
      Node *father;  // Thêm mới: con trỏ cha, nếu nút là gốc thì trỏ tới nút rỗng
                     // nullptr
    };
    ```

Thao tác `meld` được sửa thành:

???+ note "Cài đặt"
    ```cpp
    Node* meld(Node* x, Node* y) {
      if (x == nullptr) return y;
      if (y == nullptr) return x;
      if (x->v > y->v) std::swap(x, y);
      if (x->child != nullptr) {  // Thêm mới: duy trì con trỏ cha
        x->child->father = y;
      }
      y->sibling = x->child;
      y->father = x;  // Thêm mới: duy trì con trỏ cha
      x->child = y;
      return x;
    }
    ```

Thao tác `merges` được sửa thành:

???+ note "Cài đặt"
    ```cpp
    Node *merges(Node *x) {
      if (x == nullptr) return nullptr;
      x->father = nullptr;  // Thêm mới: duy trì con trỏ cha
      if (x->sibling == nullptr) return x;
      Node *y = x->sibling, *c = y->sibling;
      y->father = nullptr;  // Thêm mới: duy trì con trỏ cha
      x->sibling = y->sibling = nullptr;
      return meld(merges(c), meld(x, y));
    }
    ```

Bây giờ ta xét cách cài đặt thao tác `decrease-key`.  
Trước hết ta nhận thấy, sau khi giảm trọng số của nút `x`, cây con gốc `x` vẫn thỏa mãn tính chất Pairing Heap, nhưng giữa cha của `x` và `x` có thể không còn thỏa mãn tính chất đống nữa.  
Do đó ta tách toàn bộ cây con gốc `x` ra; lúc này cả hai cây đều thỏa mãn tính chất Pairing Heap, sau đó hợp nhất chúng lại là hoàn thành toàn bộ thao tác.

???+ note "Cài đặt"
    ```cpp
    // root là gốc của đống, x là nút cần thao tác, v là trọng số mới, khi gọi cần
    // đảm bảo v <= x->v Giá trị trả về là nút gốc mới
    Node *decrease_key(Node *root, Node *x, LL v) {
      x->v = v;                 // Cập nhật trọng số
      if (x == root) return x;  // Nếu x là gốc thì trả về trực tiếp
      // Tách x ra khỏi danh sách con của fa, ở đây cần xét theo vị trí của x.
      if (x->father->child == x) {
        x->father->child = x->sibling;
      } else {
        x->father->sibling = x->sibling;
      }
      if (x->sibling != nullptr) {
        x->sibling->father = x->father;
      }
      x->sibling = nullptr;
      x->father = nullptr;
      return meld(root, x);  // Hợp nhất lại x và nút gốc
    }
    ```

## Phân tích độ phức tạp

Cấu trúc và cài đặt của Pairing Heap đơn giản, nhưng việc phân tích độ phức tạp thời gian lại không hề dễ dàng.

Bài báo gốc[^ref1] mới chỉ phân tích được độ phức tạp của hai thao tác `meld` và `delete-min` đều là $O(\log n)$ khấu hao, nhưng đưa ra giả thuyết rằng các thao tác của nó đều có cùng độ phức tạp với Fibonacci Heap.

Đáng tiếc là về sau người ta phát hiện rằng, với Pairing Heap không duy trì thông tin bổ sung, dưới một chuỗi thao tác đặc biệt, cận dưới độ phức tạp khấu hao của thao tác `decrease-key` ít nhất là $\Omega (\log \log n)$[^ref2].

Hiện nay các ước lượng tốt hơn cho cận trên độ phức tạp gồm có: kết quả của Iacono với `meld` $O(1)$ và `decrease-key` $O(\log n)$[^ref3]; kết quả của Pettie với `meld` và `decrease-key` đạt $O(2^{2 \sqrt{\log \log n}})$[^ref4]. Lưu ý rằng các độ phức tạp nêu trên đều là độ phức tạp khấu hao, do đó không thể lấy giá trị nhỏ nhất riêng lẻ cho từng kết quả.

## Tài liệu tham khảo

[^ref1]: [The pairing heap: a new form of self-adjusting heap](http://www.cs.cmu.edu/~sleator/papers/pairing-heaps.pdf)

[^ref2]: [On the efficiency of pairing heaps and related data structures](https://dl.acm.org/doi/10.1145/320211.320214)

[^ref3]: [Improved upper bounds for pairing heaps](https://arxiv.org/abs/1110.4428)

[^ref4]: [Towards a Final Analysis of Pairing Heaps](http://web.eecs.umich.edu/~pettie/papers/focs05.pdf)

-   <https://en.wikipedia.org/wiki/Pairing_heap>
-   <https://brilliant.org/wiki/pairing-heap/>
