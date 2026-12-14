Trang này sẽ giới thiệu ngắn gọn về danh sách liên kết.

## Giới thiệu

Danh sách liên kết là một cấu trúc dùng để lưu trữ dữ liệu, sử dụng con trỏ để nối các phần tử thành một chuỗi. Đặc điểm của nó là việc chèn và xóa dữ liệu rất thuận tiện, nhưng hiệu năng tìm kiếm và đọc dữ liệu lại kém hơn.

## Sự khác biệt với mảng

Cả danh sách liên kết và mảng đều có thể dùng để lưu trữ dữ liệu. Khác với danh sách liên kết, mảng lưu trữ tất cả các phần tử một cách liên tiếp. Mỗi cấu trúc lưu trữ có ưu điểm riêng:

Danh sách liên kết nhờ cấu trúc dạng chuỗi nên có thể xóa, chèn dữ liệu một cách dễ dàng với số lần thao tác là $O(1)$. Tuy nhiên cũng vì vậy mà hiệu suất tìm kiếm, đọc dữ liệu không cao bằng mảng, số lần thao tác truy cập ngẫu nhiên dữ liệu là $O(n)$.

Mảng có thể tìm kiếm và đọc dữ liệu một cách thuận tiện, trong truy cập ngẫu nhiên số lần thao tác là $O(1)$. Nhưng số lần thao tác xóa, chèn là $O(n)$.

## Xây dựng danh sách liên kết

???+ tip "Tip"
    Khi xây dựng danh sách liên kết, phần sử dụng con trỏ khá trừu tượng, chỉ dựa vào mô tả bằng chữ và code có thể khó hiểu, nên kết hợp vẽ hình để dễ nắm bắt.

### Danh sách liên kết đơn

Danh sách liên kết đơn bao gồm trường dữ liệu và trường con trỏ, trong đó trường dữ liệu dùng để lưu trữ dữ liệu, trường con trỏ dùng để nối nút hiện tại với nút tiếp theo.

![](images/list.svg)

???+ note "Cài đặt"
    === "C++"
        ```cpp
        struct Node {
          int value;
          Node *next;
        };
        ```
    
    === "Python"
        ```python
        class Node:
            def __init__(self, value=None, next=None):
                self.value = value
                self.next = next
        ```

### Danh sách liên kết đôi

Danh sách liên kết đôi cũng có trường dữ liệu và trường con trỏ. Điểm khác biệt là trường con trỏ được chia thành trái và phải (hoặc nút trước và nút sau), dùng để kết nối nút trước, nút hiện tại và nút tiếp theo.

![](images/double-list.svg)

???+ note "Cài đặt"
    === "C++"
        ```cpp
        struct Node {
          int value;
          Node *left;
          Node *right;
        };
        ```
    
    === "Python"
        ```python
        class Node:
            def __init__(self, value=None, left=None, right=None):
                self.value = value
                self.left = left
                self.right = right
        ```

## Chèn (ghi) dữ liệu vào danh sách liên kết

### Danh sách liên kết đơn

Quy trình đại khái như sau:

1.  Khởi tạo dữ liệu cần chèn `node`;
2.  Cho con trỏ `next` của `node` trỏ tới nút tiếp theo của `p`;
3.  Cho con trỏ `next` của `p` trỏ tới `node`.

Quá trình cụ thể có thể tham khảo các hình dưới đây:

1.  ![](./images/list-insert-1.svg)
2.  ![](./images/list-insert-2.svg)
3.  ![](./images/list-insert-3.svg)

Code cài đặt như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void insertNode(int i, Node *p) {
          Node *node = new Node;
          node->value = i;
          node->next = p->next;
          p->next = node;
        }
        ```
    
    === "Python"
        ```python
        def insertNode(i, p):
            node = Node()
            node.value = i
            node.next = p.next
            p.next = node
        ```

### Danh sách liên kết vòng đơn

Khi nối đầu và cuối của danh sách liên kết lại với nhau, danh sách liên kết sẽ trở thành danh sách liên kết vòng. Do đầu và cuối nối liền nhau, khi chèn dữ liệu cần kiểm tra xem danh sách liên kết ban đầu có rỗng không: nếu rỗng thì tự tạo vòng với chính nó, nếu không rỗng thì chèn dữ liệu như bình thường.

Quy trình đại khái như sau:

1.  Khởi tạo dữ liệu cần chèn `node`;
2.  Kiểm tra xem danh sách liên kết `p` đã cho có rỗng không;
3.  Nếu rỗng, cho cả con trỏ `next` của `node` và `p` cùng trỏ tới chính `node`;
4.  Ngược lại, cho con trỏ `next` của `node` trỏ tới nút tiếp theo của `p`;
5.  Cho con trỏ `next` của `p` trỏ tới `node`.

Quá trình cụ thể có thể tham khảo các hình dưới đây:

1.  ![](./images/list-insert-cyclic-1.svg)
2.  ![](./images/list-insert-cyclic-2.svg)
3.  ![](./images/list-insert-cyclic-3.svg)

Code cài đặt như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void insertNode(int i, Node *p) {
          Node *node = new Node;
          node->value = i;
          node->next = NULL;
          if (p == NULL) {
            p = node;
            node->next = node;
          } else {
            node->next = p->next;
            p->next = node;
          }
        }
        ```
    
    === "Python"
        ```python
        def insertNode(i, p):
            node = Node()
            node.value = i
            node.next = None
            if p == None:
                p = node
                node.next = node
            else:
                node.next = p.next
                p.next = node
        ```

### Danh sách liên kết vòng đôi

Khi chèn dữ liệu vào danh sách liên kết vòng đôi, ngoài việc kiểm tra xem danh sách liên kết đã cho có rỗng hay không, ta còn phải đồng thời sửa đổi cả hai con trỏ trái và phải.

Quy trình đại khái như sau:

1.  Khởi tạo dữ liệu cần chèn `node`;
2.  Kiểm tra xem danh sách liên kết `p` đã cho có rỗng không;
3.  Nếu rỗng, cho cả con trỏ `left`, `right` của `node` và `p` cùng trỏ tới chính `node`;
4.  Ngược lại, cho con trỏ `left` của `node` trỏ tới `p`;
5.  Cho con trỏ `right` của `node` trỏ tới nút bên phải của `p`;
6.  Cho con trỏ `left` của nút bên phải của `p` trỏ tới `node`;
7.  Cho con trỏ `right` của `p` trỏ tới `node`.

Code cài đặt như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void insertNode(int i, Node *p) {
          Node *node = new Node;
          node->value = i;
          if (p == NULL) {
            p = node;
            node->left = node;
            node->right = node;
          } else {
            node->left = p;
            node->right = p->right;
            p->right->left = node;
            p->right = node;
          }
        }
        ```
    
    === "Python"
        ```python
        def insertNode(i, p):
            node = Node()
            node.value = i
            if p == None:
                p = node
                node.left = node
                node.right = node
            else:
                node.left = p
                node.right = p.right
                p.right.left = node
                p.right = node
        ```

## Xóa dữ liệu khỏi danh sách liên kết

### Danh sách liên kết đơn (vòng)

Giả sử nút cần xóa là `p`, khi xóa nó khỏi danh sách liên kết, ta chỉ cần lấy giá trị của nút tiếp theo `p->next` ghi đè lên `p`, đồng thời cập nhật con trỏ kế tiếp của `p`.

Quy trình đại khái như sau:

1.  Gán giá trị nút tiếp theo của `p` cho `p`, nhằm xóa bỏ `p->value`;
2.  Tạo một con trỏ tạm `t` lưu địa chỉ của `p->next`;
3.  Cho con trỏ `next` của `p` trỏ tới nút kế tiếp của nút kế tiếp của `p`, nhằm xóa bỏ `p->next`;
4.  Xóa `t`. Lúc này tuy địa chỉ nút `p` ban đầu vẫn đang được sử dụng và địa chỉ bị xóa là của nút `p->next` ban đầu, nhưng dữ liệu của `p` đã bị ghi đè bởi `p->next`, nên `p` coi như không còn tồn tại nữa.

Quá trình cụ thể có thể tham khảo các hình dưới đây:

1.  ![](./images/list-delete-1.svg)
2.  ![](./images/list-delete-2.svg)
3.  ![](./images/list-delete-3.svg)

Code cài đặt như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void deleteNode(Node *p) {
          p->value = p->next->value;
          Node *t = p->next;
          p->next = p->next->next;
          delete t;
        }
        ```
    
    === "Python"
        ```python
        def deleteNode(p):
            p.value = p.next.value
            p.next = p.next.next
        ```

### Danh sách liên kết vòng đôi

Quy trình đại khái như sau:

1.  Cho con trỏ phải của nút bên trái `p` trỏ tới nút bên phải của `p`;
2.  Cho con trỏ trái của nút bên phải `p` trỏ tới nút bên trái của `p`;
3.  Tạo một con trỏ tạm `t` lưu địa chỉ của `p`;
4.  Gán địa chỉ nút bên phải của `p` cho `p`, nhằm tránh việc `p` trở thành con trỏ treo;
5.  Xóa `t`.

Code cài đặt như sau:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void deleteNode(Node *&p) {
          p->left->right = p->right;
          p->right->left = p->left;
          Node *t = p;
          p = p->right;
          delete t;
        }
        ```
    
    === "Python"
        ```python
        def deleteNode(p):
            p.left.right = p.right
            p.right.left = p.left
            p = p.right
        ```

## Thủ thuật

### Danh sách liên kết XOR

Danh sách liên kết XOR (XOR Linked List) về bản chất vẫn là **danh sách liên kết đôi**, nhưng nó tận dụng giá trị phép XOR theo bit để chỉ cần dùng kích thước bộ nhớ của một con trỏ mà vẫn thực hiện được chức năng của danh sách liên kết đôi.

Ta định nghĩa `lr = left ^ right` trong cấu trúc `Node`, tức là **giá trị XOR theo bit** của địa chỉ hai phần tử trước và sau. Khi duyệt xuôi, lấy địa chỉ của phần tử trước XOR với `lr` của nút hiện tại sẽ thu được địa chỉ của phần tử sau; khi duyệt ngược, lấy địa chỉ của phần tử sau XOR với `lr` của nút hiện tại sẽ thu được địa chỉ của phần tử trước. Nhờ đó, có thể thực hiện chức năng tương tự danh sách liên kết đôi chỉ với một nửa lượng bộ nhớ.
