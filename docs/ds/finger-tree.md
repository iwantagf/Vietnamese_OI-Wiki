author: isdanni

???+ warning "Lưu ý"
    Chương này là nội dung đọc thêm; trước khi đọc, hãy chắc chắn rằng bạn đã có hiểu biết nhất định về Lập trình hàm (Functional Programming).

## Giới thiệu

**Cây ngón tay** (Finger Tree) là một cấu trúc dữ liệu **thuần hàm** (purely functional), được đề xuất bởi Ralf Hinze và Ross Paterson.

## Tại sao cần Finger Tree

Trong lập trình hàm, danh sách (list) là kiểu dữ liệu rất phổ biến. Đối với các thao tác trên dãy, bao gồm thêm và xóa phần tử ở hai đầu (thao tác hàng đợi hai đầu), chèn, nối, xóa tại nút bất kỳ, tìm một phần tử thỏa mãn yêu cầu, hay tách dãy thành các dãy con, hầu như mọi ngôn ngữ lập trình hàm đều hỗ trợ. Tuy nhiên, để thực hiện hiệu quả nhiều thao tác hơn thế, các ngôn ngữ này rất khó làm được. Ngay cả khi có cách cài đặt tương ứng, chúng thường rất phức tạp và khó sử dụng trong thực tế.

Trong khi đó, Finger Tree cung cấp một cấu trúc dữ liệu dãy thuần hàm, có thể thực hiện việc truy cập, thêm vào đầu và cuối dãy trong thời gian hằng số khấu hao (amortized constant time), cũng như nối và truy cập ngẫu nhiên trong thời gian logarit (logarithmic time). Bên cạnh cận thời gian chạy tiệm cận tốt, Finger Tree còn rất linh hoạt: khi kết hợp với nhãn monoid ([monoidal tag](https://en.wikipedia.org/wiki/Monoidal_category)) trên các phần tử, Finger Tree có thể dùng để cài đặt hiệu quả dãy truy cập ngẫu nhiên, dãy có thứ tự, cây khoảng (interval tree) và hàng đợi ưu tiên.

## Cấu trúc cơ bản

Finger Tree lưu trữ dữ liệu tại các «ngón tay» (lá) của cây, với thời gian truy cập là hằng số khấu hao. Ngón tay là một điểm cho phép truy cập một phần của cấu trúc dữ liệu. Trong ngôn ngữ mệnh lệnh (imperative language), khái niệm này được gọi là con trỏ. Trong Finger Tree, «ngón tay» là cấu trúc trỏ tới hai đầu của dãy hoặc các nút lá. Finger Tree cũng lưu trong mỗi nút trong (internal node) kết quả của việc áp dụng một số phép toán kết hợp lên các nút con cháu của nó. Dữ liệu lưu trong nút trong có thể được dùng để cung cấp các chức năng vượt ra ngoài cấu trúc dữ liệu dạng cây thông thường.

1.  Độ sâu của Finger Tree được tính từ dưới lên trên.
2.  Tầng đầu tiên của Finger Tree, tức các nút lá của cây, chỉ chứa giá trị và có độ sâu bằng $0$. Tầng thứ hai có độ sâu $1$. Tầng thứ ba có độ sâu $2$, v.v.
3.  Càng gần gốc, cây con của cây ban đầu (cây trước khi trở thành Finger Tree) mà nút đó trỏ tới càng sâu. Nhờ vậy, đi xuống dọc theo cây thực chất là đi từ lá về gốc của cây, ngược lại với cấu trúc dữ liệu cây điển hình. Để có được cấu trúc này, ta phải đảm bảo cây ban đầu có độ sâu đồng nhất. Khi khai báo đối tượng nút, phải tham số hóa bằng kiểu của nút con. Các nút trên trục sống (spine) ở độ sâu từ $1$ trở lên trỏ tới cây; thông qua cách tham số hóa này, chúng có thể được biểu diễn bằng các nút lồng nhau.

### Biến một cây thành Finger Tree

???+ note "Chú thích"
    **Cây 2-3** là một cấu trúc dữ liệu dạng cây, trong đó mỗi nút có nút con (nút trong) sẽ có hai nút con (nút $2$) và một phần tử dữ liệu, hoặc ba nút con (nút $3$) và hai phần tử dữ liệu. Cây 2-3 là B-tree bậc $3$. Các nút bên ngoài cây (nút lá) không có nút con và có một hoặc hai phần tử dữ liệu.

Chúng ta sẽ bắt đầu quá trình này từ một cây 2-3 cân bằng. Để Finger Tree hoạt động bình thường, tất cả các nút lá cần nằm ngang hàng nhau. Như minh họa trong hình dưới đây (hình lấy từ bài báo về Finger Tree):

![](./images/finger-tree-1.svg)

Ngón tay là «một cấu trúc cho phép truy cập hiệu quả các nút của cây ở gần một vị trí cụ thể.» Để tạo Finger Tree, ta cần đặt các ngón tay ở hai đầu trái và phải của cây, nắm lấy nút trong ngoài cùng bên trái và ngoài cùng bên phải của cây rồi kéo chúng lên, để phần còn lại của cây treo lơ lửng giữa chúng; điều này mang lại cho ta thời gian truy cập hằng số khấu hao ở hai đầu dãy.

![](./images/finger-tree-2.svg)

Cấu trúc dữ liệu mới này được gọi là Finger Tree. Finger Tree gồm nhiều tầng (các khung màu xanh bên dưới) phân bố dọc theo trục sống của cây (đường màu nâu):

![](./images/finger-tree-3.svg)

```haskell
data FingerTree a = Empty
                  | Single a
                  | Deep (Digit a) (FingerTree (Node a)) (Digit a)

data Digit a = One a | Two a a | Three a a a | Four a a a a
data Node a = Node2 a a | Node3 a a a
```

Các chữ số (Digit) trong ví dụ là những nút có chữ cái. Mỗi danh sách được phân chia bởi tiền tố hoặc hậu tố của mỗi nút trên trục sống. Trong cây 2-3 sau khi chuyển đổi, danh sách Digit ở tầng trên cùng dường như có thể có độ dài hai hoặc ba, còn ở các tầng thấp hơn chỉ có độ dài một hoặc hai. Để một số ứng dụng của Finger Tree có thể chạy hiệu quả như vậy, Finger Tree cho phép mỗi tầng có từ $1$ đến $4$ cây con. Digit của Finger Tree có thể được chuyển thành một danh sách, như sau:

```haskell
type Digit a = One a | Two a a | Three a a a | Four a a a a
```

Tầng trên cùng có các phần tử kiểu $a$, tầng kế tiếp có các phần tử kiểu Node $a$, vì các nút nằm giữa trục sống và lá; điều này thường có nghĩa là tầng thứ $n$ của cây có kiểu phần tử là $Node^{n}$ $a$, hay các cây 2-3 có độ sâu $n$. Điều đó có nghĩa một dãy gồm $n$ phần tử được biểu diễn bởi một cây có độ sâu `Θ(log n)`. Phần tử cách đầu gần nhất một khoảng $d$ được lưu ở độ sâu `Θ(log d)` trong cây.

### Thao tác hàng đợi hai đầu (Deque)

Finger Tree cũng có thể dùng để tạo hàng đợi hai đầu (deque) hiệu quả. Dù cấu trúc có bền bỉ (persistent) hay không, mọi thao tác đều chỉ mất thời gian khấu hao `Θ(1)`. Nó có thể được xem như một sự mở rộng của hàng đợi hai đầu ngầm định (implicit deque)[^okasaki1999purely]:

1.  Thay thế các cặp (pair) bằng nút 2-3 mang lại đủ sự linh hoạt để hỗ trợ nối (concatenation) hiệu quả. (Để duy trì các thao tác deque trong thời gian hằng số, phải mở rộng Digit lên tối đa bốn phần tử.)
2.  Chú thích các nút trong bằng monoid cho phép thực hiện phép tách (split) hiệu quả.

```haskell
data ImplicitDeque a = Empty
                     | Single a
                     | Deep (Digit a) (ImplicitDeque (a, a)) (Digit a)

data Digit a = One a | Two a a | Three a a a
```

## Độ phức tạp thời gian

Finger Tree cung cấp khả năng truy cập vào các «ngón tay» (lá) của cây — nơi lưu trữ dữ liệu — trong thời gian hằng số khấu hao, cùng với thời gian logarit theo kích thước phần nhỏ hơn cho thao tác nối và tách. Nó cũng lưu trong mỗi nút trong kết quả của việc áp dụng một số phép toán kết hợp lên các nút con cháu của nó. Dữ liệu «tóm tắt» lưu trong nút trong có thể được dùng để cung cấp chức năng cho các cấu trúc dữ liệu khác ngoài cây.

| Thao tác                      | Finger Tree            | Cây 2-3 có chú thích (annotated 2-3 tree) | Danh sách (list)     | Vector         |
| ----------------------------- | ---------------------- | ----------------------------------------- | -------------------- | -------------- |
| `cons`,`snoc`                 | $O(1)$                 | $O(\log n)$                               | $O(1)$/$O(n)$        | $O(n)$         |
| `viewl`,`viewr`               | $O(1)$                 | $O(\log n)$                               | $O(1)$/$O(n)$        | $O(1)$         |
| `measure`/`length`            | $O(1)$                 | $O(1)$                                    | $O(n)$               | $O(1)$         |
| `append`                      | $O(\log \min(l1, l2))$ | $O(\log n)$                               | $O(n)$               | $O(m+n)$       |
| `split`                       | $O(\log \min(n, l-n))$ | $O(\log n)$                               | $O(n)$               | $O(1)$         |
| `replicate`                   | $O(\log n)$            | $O(\log n)$                               | $O(n)$               | $O(n)$         |
| `fromList`,`toList`,`reverse` | $O(l)$/$O(l)$/$O(l)$   | $O(l)$                                    | $O(1)$/$O(1)$/$O(n)$ | $O(n)$         |
| `index`                       | $O(\log \min(n, l-n))$ | $O(\log n)$                               | $O(n)$               | $O(1)$         |

## Ứng dụng

Finger Tree có thể được dùng để xây dựng các loại cây khác. Ví dụ, gắn nhãn nút trong bằng độ ưu tiên nhỏ nhất của các nút con sẽ tạo ra hàng đợi ưu tiên; gắn nhãn nút bằng số lượng lá trong các nút con sẽ tạo ra danh sách/mảng đánh chỉ số. Các ứng dụng khác bao gồm dãy truy cập ngẫu nhiên (như đã nêu trên), dãy có thứ tự và cây khoảng (interval tree).

Finger Tree có thể cung cấp các thao tác đẩy (push), đảo ngược (reverse), lấy ra (pop) trong thời gian trung bình $O(1)$, nối (append) và tách (split) trong $O(\log n)$; đồng thời có thể thích ứng cho dãy đánh chỉ số hoặc dãy đã sắp xếp. Cũng như mọi cấu trúc dữ liệu hàm, về bản chất nó là cấu trúc bền bỉ (persistent); nghĩa là các phiên bản cũ của cây luôn được giữ lại.

Về mặt cài đặt, `Seq` cho dãy hữu hạn trong thư viện chuẩn của Haskell sử dụng Finger Tree 2-3 ([Data.Sequence](https://hackage.haskell.org/package/containers-0.6.5.1/docs/Data-Sequence.html)), và mô-đun `BatFingerTree` trong OCaml ([cài đặt](https://ocaml-batteries-team.github.io/batteries-included/hdoc2/BatFingerTree.html)) cũng sử dụng cấu trúc dữ liệu Finger Tree tổng quát. Finger Tree có thể được cài đặt có hoặc không có đánh giá lười (lazy evaluation), nhưng đánh giá lười cho phép cài đặt đơn giản hơn.

## Tài liệu tham khảo và đọc thêm

1.  Ralf Hinze and Ross Paterson, "[Finger trees: a simple general-purpose data structure](http://www.staff.city.ac.uk/~ross/papers/FingerTree.html)", Journal of Functional Programming 16:2 (2006) pp 197-217.
2.  [Finger Tree - Wikipedia](https://en.wikipedia.org/wiki/Finger_tree)

[^okasaki1999purely]: [Purely Functional Data Structures](https://www.cambridge.org/us/academic/subjects/computer-science/programming-languages-and-applied-logic/purely-functional-data-structures), Chris Okasaki (1999)
