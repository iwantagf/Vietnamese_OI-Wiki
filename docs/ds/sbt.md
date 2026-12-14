Size Balanced Tree (SBT) là một loại cây tìm kiếm nhị phân tự cân bằng (Self-Balanced Binary Search Tree, SBBST) do thí sinh OI Trung Quốc Trần Khải Phong (陈启峰) đề xuất vào năm 2007, duy trì sự cân bằng bằng cách kiểm tra số lượng nút của các cây con. So với các cây tìm kiếm nhị phân tự cân bằng phổ biến như Red-Black Tree hay AVL, Size Balanced Tree hỗ trợ truy vấn thứ hạng (rank) của một khóa (key) trong cây với độ phức tạp thời gian $O(\log n)$.

## Định nghĩa nút

So với cây tìm kiếm nhị phân thông thường, mỗi nút $N$ của SBT chỉ cần duy trì thêm một trường số nguyên `size`, dùng để lưu trữ số lượng nút trong cây con có gốc là $N$. Định nghĩa cụ thể của kiểu nút `Node` như sau:

| Identifier | Type    | Description                                     |
| ---------- | ------- | ----------------------------------------------- |
| `left`     | `Node*` | Tham chiếu nút con trái                         |
| `right`    | `Node*` | Tham chiếu nút con phải                         |
| `size`     | `int`   | Số lượng nút trong cây con có gốc tại nút này   |

## Tính chất

Mọi nút $N$ bất kỳ trong Size Balanced Tree đều thỏa mãn các tính chất sau:

```text
size(N.left) >= size(N.right.left)
size(N.left) >= size(N.right.right)
size(N.right) >= size(N.left.left)
size(N.right) >= size(N.left.right)
```

Diễn đạt bằng ngôn ngữ tự nhiên: `size` của một nút bất kỳ không nhỏ hơn `size` của tất cả các nút con (Nephew) của nút anh em (Sibling) của nó.

## Duy trì cân bằng

### Phép xoay

SBT chủ yếu thay đổi chiều cao của chính nó thông qua phép xoay để duy trì cân bằng. Thao tác xoay của nó tương tự như phần lớn các cây tìm kiếm nhị phân tự cân bằng khác, điểm khác biệt duy nhất là sau khi xoay cần cập nhật lại `size` cho các nút có nút con trái/phải bị thay đổi. Mã minh họa như sau:

```cpp
void updateSize() {
  USize leftSize = this->left != nullptr ? this->left->size : 0;
  USize rightSize = this->right != nullptr ? this->right->size : 0;
  this->size = leftSize + rightSize + 1;
}

static void rotateLeft(NodePtr& node) {
  assert(node != nullptr);
  // clang-format off
  //     |                       |
  //     N                       S
  //    / \     l-rotate(N)     / \
  //   L   S    ==========>    N   R
  //      / \                 / \
  //     M   R               L   M
  // clang-format on
  NodePtr successor = node->right;
  node->right = successor->left;
  successor->left = node;

  node->updateSize();
  successor->updateSize();

  node = successor;
}

static void rotateRight(NodePtr& node) {
  assert(node != nullptr);
  // clang-format off
  //       |                   |
  //       N                   S
  //      / \   r-rotate(N)   / \
  //     S   R  ==========>  L   N
  //    / \                     / \
  //   L   M                   M   R
  // clang-format on
  NodePtr successor = node->left;
  node->left = successor->right;
  successor->right = node;

  node->updateSize();
  successor->updateSize();

  node = successor;
}
```

### Duy trì

#### Case 1

`size(N.left) < size(N.right.left)`

```cpp
if (size(node->right->left) > size(node->left)) {
  // clang-format off
  //     |                     |                      |
  //     N                     N                     [M]
  //    / \    r-rotate(R)    / \     l-rotate(N)    / \
  //  <L>  R   ==========>  <L> [M]   ==========>   N   R
  //      /                       \                /
  //    [M]                        R             <L>
  // clang-format on
  rotateRight(node->right);
  rotateLeft(node);
  fixBalance(node->left);
  fixBalance(node->right);
  fixBalance(node);
  return;
}
```

#### Case 2

`size(N.left) < size(N.right.right)`

```cpp
if (size(node->right->right) > size(node->left)) {
  // clang-format off
  //     |                       |
  //     N                       R
  //    / \     l-rotate(N)     / \
  //  <L>  R    ==========>    N  [M]
  //        \                 /
  //        [M]             <L>
  // clang-format on
  rotateLeft(node);
  fixBalance(node->left);
  fixBalance(node);
  return;
}
```

#### Case 3

`size(N.right) < size(N.left.left)`

```cpp
if (size(node->left->left) > size(node->right)) {
  // clang-format off
  //       |                       |
  //       N                       L
  //      / \     r-rotate(N)     / \
  //     L  <R>   ==========>   [M]  N
  //    /                             \
  //  [M]                             <R>
  // clang-format on
  rotateRight(node);
  fixBalance(node->right);
  fixBalance(node);
  return;
}
```

#### Case 4

`size(N.right) < size(N.left.right)`

```cpp
if (size(node->left->right) > size(node->right)) {
  // clang-format off
  //     |                     |                      |
  //     N                     N                     [M]
  //    / \    l-rotate(L)    / \     r-rotate(N)    / \
  //   L  <R>  ==========>  [M] <R>   ==========>   L   N
  //    \                   /                            \
  //    [M]                L                             <R>
  // clang-format on
  rotateLeft(node->left);
  rotateRight(node);
  fixBalance(node->left);
  fixBalance(node->right);
  fixBalance(node);
  return;
}
```

## Các thao tác

### Chèn

Khi chèn vào SBT, trước tiên thực hiện thao tác chèn của cây tìm kiếm nhị phân thông thường, sau đó đệ quy cập nhật trường `size` và duy trì cân bằng cho các nút. Mã minh họa như sau:

```cpp
if (compare(key, node->key)) {
  /* key < node->key */
  if (node->left == nullptr) {
    node->left = Node::from(key, value);
    node->updateSize();
  } else {
    insert(node->left, key, value, replace);
    node->updateSize();
    fixBalance(node);
  }
} else {
  /* key > node->key */
  if (node->right == nullptr) {
    node->right = Node::from(key, value);
    node->updateSize();
  } else {
    insert(node->right, key, value, replace);
    node->updateSize();
    fixBalance(node);
  }
}
```

### Xóa

Theo mô tả của Trần Khải Phong — người đề xuất Size Balanced Tree — trong bài báo của mình về thao tác xóa:

> It can result in a destroyed SBT. But with the insertion above, a BST is still kept at the height of $O(\log n)$ where $n$ is the total number of insertions, not the current size.

Thao tác xóa tuy có thể phá vỡ tính chất của SBT, nhưng sẽ không làm tăng chiều cao của cây, do đó không ảnh hưởng đến hiệu quả của các thao tác tiếp theo. Tuy nhiên trong thực tế, nếu sau một đợt chèn hàng loạt chỉ thực hiện một lượng lớn các thao tác xóa và truy vấn, cây vẫn có thể mất cân bằng và ảnh hưởng đến hiệu suất tổng thể; vì vậy khi cài đặt thao tác xóa của SBT trong bài viết này, chúng ta vẫn chọn bổ sung bước duy trì cân bằng. Mã tham khảo như sau:

```cpp
bool remove(NodePtr& node, K key, NodeConsumer action) {
  assert(node != nullptr);

  if (key != node->key) {
    if (compare(key, node->key)) {
      /* key < node->key */
      NodePtr& left = node->left;
      if (left != nullptr && remove(left, key, action)) {
        node->updateSize();
        fixBalance(node);
        return true;
      } else {
        return false;
      }
    } else {
      /* key > node->key */
      NodePtr& right = node->right;
      if (right != nullptr && remove(right, key, action)) {
        node->updateSize();
        fixBalance(node);
        return true;
      } else {
        return false;
      }
    }
  }

  assert(key == node->key);
  action(node);

  if (node->isLeaf()) {
    // Case 1: no child
    node = nullptr;
  } else if (node->right == nullptr) {
    // Case 2: left child only
    // clang-format off
    //     P
    //     |  remove(N)  P
    //     N  ========>  |
    //    /              L
    //   L
    // clang-format on
    node = node->left;
  } else if (node->left == nullptr) {
    // Case 3: right child only
    // clang-format off
    //   P
    //   |    remove(N)  P
    //   N    ========>  |
    //    \              R
    //     R
    // clang-format on
    node = node->right;
  } else if (node->right->left == nullptr) {
    // Case 4: both left and right child, right child has no left child
    // clang-format off
    //    |                 |
    //    N    remove(N)    R
    //   / \   ========>   /
    //  L   R             L
    // clang-format on
    NodePtr right = node->right;
    swapNode(node, right);
    right->right = node->right;
    node = right;
    node->updateSize();
    fixBalance(node);
  } else {
    // Case 5: both left and right child, right child is not a leaf
    // clang-format off
    //   Step 1. find the node S with the smallest key
    //           and its parent P on the right subtree
    //   Step 2. swap S and N
    //   Step 3. remove node N like Case 1 or Case 3
    //   Step 4. update size for all nodes on the path
    //           from S to P
    //     |                  |
    //     N                  S                 |
    //    / \                / \                S
    //   L  ..  swap(N, S)  L  ..  remove(N)   / \
    //       |  =========>      |  ========>  L  ..
    //       P                  P                 |
    //      / \                / \                P
    //     S  ..              N  ..              / \
    //      \                  \                R  ..
    //       R                  R
    //
    // clang-format on

    std::stack<NodePtr> path;

    // Step 1
    NodePtr successor = node->right;
    NodePtr parent = node;
    path.push(node);

    while (successor->left != nullptr) {
      path.push(successor);
      parent = successor;
      successor = parent->left;
    }

    // Step 2
    swapNode(node, successor);

    // Step 3
    parent->left = node->right;
    // Restore node
    node = successor;

    // Step 4
    while (!path.empty()) {
      path.top()->updateSize();
      path.pop();
    }
  }

  return true;
}
```

Đáng chú ý là trong Case 5 của đoạn mã trên, sau khi dùng nút kế nhiệm $S$ (cũng có thể chọn nút tiền nhiệm) để thay thế nút cần xóa $N$ rồi xóa nút $N$ sau khi hoán đổi, ta cần cập nhật trường `size` cho tất cả các nút nằm trên đường đi từ nút cha $P$ của nút $S$ trước khi thay thế đến nút $S$ sau khi thay thế (như chú thích trong mã). Bài viết này dùng ngăn xếp (stack) để lần lượt lưu lại các nút trên đường đi, sau đó lấy ra theo thứ tự ngược lại với lúc duyệt để cập nhật.

### Truy vấn thứ hạng

Do trong mỗi nút của SBT đều lưu thông tin số lượng nút của cây con, nên có thể truy vấn thứ hạng của một `key` nào đó (hoặc số lượng nút lớn hơn/nhỏ hơn một `key` nào đó) với độ phức tạp thời gian $O(\log n)$. Mã minh họa như sau:

```cpp
USize countLess(ConstNodePtr node, K key, bool countEqual = false) const {
  if (node == nullptr) {
    return 0;
  } else if (key < node->key) {
    return countLess(node->left, key, countEqual);
  } else if (key > node->key) {
    return size(node->left) + 1 + countLess(node->right, key, countEqual);
  } else {
    return size(node->left) + (countEqual ? 1 : 0);
  }
}

USize countGreater(ConstNodePtr node, K key, bool countEqual = false) const {
  if (node == nullptr) {
    return 0;
  } else if (key < node->key) {
    return size(node->right) + 1 + countGreater(node->left, key, countEqual);
  } else if (key > node->key) {
    return countGreater(node->right, key, countEqual);
  } else {
    return size(node->right) + (countEqual ? 1 : 0);
  }
}
```

## Mã tham khảo

Đoạn mã dưới đây là `Map` được cài đặt bằng SBT, tức là ánh xạ có thứ tự không trùng lặp khóa:

??? note "Mã nguồn đầy đủ"
    ```cpp
    --8<-- "docs/ds/code/size-balanced-tree/SizeBalancedTreeMap.hpp"
    ```
