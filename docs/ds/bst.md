author: 2323122, aofall, AtomAlpaca, Bocity, CoelacanthusHex, countercurrent-time, Early0v0, Enter-tainer, fearlessxjdx, Great-designer, H-J-Granger, hsfzLZH1, iamtwz, Ir1d, ksyx, Marcythm, NachtgeistW, ouuan, Persdre, shuzhouliu, StudyingFather, SukkaW, Tiphereth-A, wsyhb, Yesphet, yuhuoji, lingkerio, bililateral, q-wind

## Định nghĩa

Cây tìm kiếm nhị phân (Binary Search Tree - BST) là một cấu trúc dữ liệu dạng cây nhị phân, được định nghĩa như sau:

1.  Cây rỗng là một cây tìm kiếm nhị phân.

2.  Nếu cây con trái của cây tìm kiếm nhị phân không rỗng, thì giá trị trọng số gắn kèm của tất cả các nút trên cây con trái đều nhỏ hơn giá trị của nút gốc.

3.  Nếu cây con phải của cây tìm kiếm nhị phân không rỗng, thì giá trị trọng số gắn kèm của tất cả các nút trên cây con phải đều lớn hơn giá trị của nút gốc.

4.  Cả cây con trái và cây con phải của cây tìm kiếm nhị phân đều là cây tìm kiếm nhị phân.

Thời gian thực hiện các thao tác cơ bản trên cây tìm kiếm nhị phân tỉ lệ thuận với chiều cao của cây. Đối với một cây tìm kiếm nhị phân có $n$ nút, độ phức tạp thời gian tối ưu của các thao tác này là $O(\log n)$, và trường hợp tệ nhất là $O(n)$. Chiều cao kỳ vọng của một cây tìm kiếm nhị phân được xây dựng ngẫu nhiên là $O(\log n)$.

## Quy trình

### Định nghĩa nút của cây tìm kiếm nhị phân

???+ note "Cài đặt"
    ```cpp
    struct TreeNode {
      int key;
      TreeNode* left;
      TreeNode* right;
      // Duy trì các thông tin khác, như chiều cao, số lượng nút, v.v.
      int size;   // Kích thước cây con có gốc là nút hiện tại
      int count;  // Số lần xuất hiện (trùng lặp) của nút hiện tại
    
      TreeNode(int value)
          : key(value), size(1), count(1), left(nullptr), right(nullptr) {}
    };
    ```

### Duyệt cây tìm kiếm nhị phân

Từ định nghĩa đệ quy của cây tìm kiếm nhị phân, ta thấy dãy giá trị thu được khi duyệt theo thứ tự giữa (inorder traversal) là một dãy không giảm. Độ phức tạp thời gian là $O(n)$.

Mã nguồn duyệt một cây tìm kiếm nhị phân như sau:

???+ note "Cài đặt"
    ```cpp
    void inorderTraversal(TreeNode* root) {
      if (root == nullptr) {
        return;
      }
      inorderTraversal(root->left);
      std::cout << root->key << " ";
      inorderTraversal(root->right);
    }
    ```

### Tìm giá trị nhỏ nhất / lớn nhất

Từ tính chất của cây tìm kiếm nhị phân, giá trị nhỏ nhất trên cây là đỉnh tận cùng bên trái, và giá trị lớn nhất là đỉnh tận cùng bên phải. Độ phức tạp thời gian là $O(h)$.

???+ note "Cài đặt"
    ```cpp
    int findMin(TreeNode* root) {
      if (root == nullptr) {
        return -1;
      }
      while (root->left != nullptr) {
        root = root->left;
      }
      return root->key;
    }
    
    int findMax(TreeNode* root) {
      if (root == nullptr) {
        return -1;
      }
      while (root->right != nullptr) {
        root = root->right;
      }
      return root->key;
    }
    ```

### Tìm kiếm phần tử

Tìm kiếm một nút có giá trị `value` trong cây tìm kiếm nhị phân có gốc là `root`.

Phân tích các trường hợp như sau:

-   Nếu `root` rỗng, trả về `false`.
-   Nếu trọng số của `root` bằng `value`, trả về `true`.
-   Nếu trọng số của `root` lớn hơn `value`, tiếp tục tìm kiếm trong cây con trái của `root`.
-   Nếu trọng số của `root` nhỏ hơn `value`, tiếp tục tìm kiếm trong cây con phải của `root`.

Độ phức tạp thời gian là $O(h)$.

???+ note "Cài đặt"
    ```cpp
    bool search(TreeNode* root, int target) {
      if (root == nullptr) {
        return false;
      }
      if (root->key == target) {
        return true;
      } else if (target < root->key) {
        return search(root->left, target);
      } else {
        return search(root->right, target);
      }
    }
    ```

Các thao tác chèn, xóa, sửa đều cần thực hiện tìm kiếm trong cây tìm kiếm nhị phân trước.

### Chèn một phần tử

Chèn một nút có giá trị `value` vào cây tìm kiếm nhị phân có gốc là `root`.

Phân tích các trường hợp như sau:

-   Nếu `root` rỗng, trả về trực tiếp một nút mới có giá trị `value`.

-   Nếu trọng số của `root` bằng `value`, tăng biến đếm số lần xuất hiện của giá trị đó ở nút hiện tại thêm $1$.

-   Nếu trọng số của `root` lớn hơn `value`, chèn nút có trọng số `value` vào cây con trái của `root`.

-   Nếu trọng số của `root` nhỏ hơn `value`, chèn nút có trọng số `value` vào cây con phải của `root`.

Độ phức tạp thời gian là $O(h)$.

???+ note "Cài đặt"
    ```cpp
    TreeNode* insert(TreeNode* root, int value) {
      if (root == nullptr) {
        return new TreeNode(value);
      }
      if (value < root->key) {
        root->left = insert(root->left, value);
      } else if (value > root->key) {
        root->right = insert(root->right, value);
      } else {
        root->count++;  // Giá trị nút bằng nhau, tăng số lượng trùng lặp
      }
      root->size = root->count + (root->left ? root->left->size : 0) +
                   (root->right ? root->right->size
                                : 0);  // Cập nhật kích thước cây con của nút
      return root;
    }
    ```

### Xóa một phần tử

Xóa một nút có giá trị `value` khỏi cây tìm kiếm nhị phân có gốc là `root`.

Trước tiên tìm kiếm nút có trọng số `value` trong cây tìm kiếm nhị phân, phân tích các trường hợp như sau:

-   Nếu trường `count` của nút đó lớn hơn $1$, chỉ cần giảm `count`.

-   Nếu trường `count` của nút đó bằng $1$:

    -   Nếu `root` là nút lá, xóa trực tiếp nút đó.

    -   Nếu `root` là nút chuỗi (tức là nút chỉ có một con), trả về nút con đó.

    -   Nếu `root` có hai nút con khác rỗng, thông thường ta thay thế nó bằng giá trị lớn nhất của cây con trái (nút tận cùng bên phải của cây con trái) hoặc giá trị nhỏ nhất của cây con phải (nút tận cùng bên trái của cây con phải), rồi xóa nút thay thế đó đi.

Độ phức tạp thời gian là $O(h)$.

???+ note "Cài đặt"
    Phương thức sử dụng `root = remove(root, 1)` để biểu thị việc xóa nút có giá trị 1 trong cây gốc `root` và trả về nút gốc mới.
    
    ```cpp
    // Giá trị trả về ở đây là root mới sau khi xóa value
    TreeNode* remove(TreeNode* root, int value) {
      if (root == nullptr) {
        return root;
      }
      if (value < root->key) {
        root->left = remove(root->left, value);
      } else if (value > root->key) {
        root->right = remove(root->right, value);
      } else {
        if (root->count > 1) {
          root->count--;  // Số lượng trùng lặp của nút lớn hơn 1, giảm số lượng
                          // trùng lặp
        } else {
          if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
          } else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
          } else {
            TreeNode* successor = findMinNode(root->right);
            root->key = successor->key;
            root->count = successor->count;  // Cập nhật số lượng trùng lặp
            // Khi successor->count > 1, vẫn phải xóa nút này, nếu không
            // lần xóa tiếp theo sẽ chỉ giảm số lượng trùng lặp
            successor->count = 1;
            root->right = remove(root->right, successor->key);
          }
        }
      }
      // Tiếp tục duy trì size, không viết --root->size;
      // vì value có thể không có trong cây, dẫn đến có thể chưa xảy ra việc xóa
      root->size = root->count + (root->left ? root->left->size : 0) +
                   (root->right ? root->right->size : 0);
      return root;
    }
    
    // Ở đây lấy ví dụ là giá trị nhỏ nhất của cây con phải
    TreeNode* findMinNode(TreeNode* root) {
      while (root->left != nullptr) {
        root = root->left;
      }
      return root;
    }
    ```

### Tìm thứ hạng của phần tử

Thứ hạng (rank) được định nghĩa là số lượng các số đứng trước phần tử giống nhau đầu tiên sau khi sắp xếp mảng theo thứ tự tăng dần, cộng thêm một.

Để tìm thứ hạng của một phần tử, trước tiên đi từ nút gốc xuống phần tử đó; nếu rẽ phải, cộng thêm số lượng nút ở cây con trái cộng với số lần lặp lại của nút hiện tại vào kết quả; cuối cùng cộng thêm kích thước cây con trái của nút đích cộng một.

Độ phức tạp thời gian là $O(h)$.

???+ note "Cài đặt"
    ```cpp
    int queryRank(TreeNode* root, int v) {
      if (root == nullptr) return 0;
      if (root->key == v) return (root->left ? root->left->size : 0) + 1;
      if (root->key > v) return queryRank(root->left, v);
      return queryRank(root->right, v) + (root->left ? root->left->size : 0) +
             root->count;
    }
    ```

### Tìm phần tử có thứ hạng k

Trong một cây con, thứ hạng của nút gốc phụ thuộc vào kích thước cây con trái của nó.

-   Nếu kích thước cây con trái lớn hơn hoặc bằng $k$, thì phần tử cần tìm nằm ở cây con trái;

-   Nếu kích thước cây con trái nằm trong đoạn $[k-\textit{count},k-1]$ (`count` là số lần xuất hiện giá trị của nút hiện tại), thì phần tử cần tìm chính là nút gốc của cây con này;

-   Nếu kích thước cây con trái nhỏ hơn $k-\textit{count}$, thì phần tử cần tìm nằm ở cây con phải.

Độ phức tạp thời gian là $O(h)$.

???+ note "Cài đặt"
    ```cpp
    int querykth(TreeNode* root, int k) {
      if (root == nullptr)
        return -1;  // Hoặc trả về giá trị phù hợp khác tùy theo yêu cầu
      if (root->left) {
        if (root->left->size >= k) return querykth(root->left, k);
        if (root->left->size + root->count >= k) return root->key;
      } else {
        if (k <= root->count) return root->key;
      }
      return querykth(root->right,
                      k - (root->left ? root->left->size : 0) - root->count);
    }
    ```

## Giới thiệu về cây cân bằng

Một trong những mục đích sử dụng cây tìm kiếm là rút ngắn thời gian chèn, xóa, sửa và tìm kiếm nút (các thao tác chèn, xóa, sửa đều bao gồm thao tác tìm kiếm).

Về hiệu suất tìm kiếm, nếu chiều cao của cây là $h$, trong trường hợp tệ nhất, việc tìm kiếm một khóa cần so sánh $h$ lần, độ phức tạp thời gian tìm kiếm (cũng là độ dài tìm kiếm trung bình ASL - Average Search Length) không vượt quá $O(h)$. Một cây tìm kiếm nhị phân lý tưởng có thể rút ngắn thời gian của mọi thao tác xuống $O(\log n)$ ($n$ là tổng số nút).

Tuy nhiên, độ phức tạp thời gian $O(\log n)$ chỉ là trường hợp lý tưởng. Trong trường hợp tệ nhất, cây tìm kiếm có thể suy biến thành danh sách liên kết. Hãy tưởng tượng một cây tìm kiếm nhị phân mà mỗi nút chỉ có con phải, khi đó tính chất của nó giống hệt danh sách liên kết, mọi thao tác (thêm, xóa, sửa, tìm kiếm) đều mất thời gian $O(n)$.

Có thể thấy độ phức tạp của các thao tác liên quan đến chiều cao $h$ của cây. Từ đó dẫn đến khái niệm cây cân bằng, thông qua một số thao tác nhất định để duy trì chiều cao (tính cân bằng) của cây nhằm giảm độ phức tạp của các thao tác.

### Định nghĩa tính cân bằng

Về việc một cây tìm kiếm có "**cân bằng**" hay không, các loại cây cân bằng khác nhau có những định nghĩa khác nhau về "**cân bằng**". Ví dụ, với cây tìm kiếm nhị phân có gốc là T, nếu chiều cao cây con trái và cây con phải chênh lệch rất lớn, hoặc số lượng nút ở cây con trái lớn hơn nhiều so với cây con phải, thì cây này rõ ràng không có tính cân bằng.

Định nghĩa tính cân bằng phổ biến cho cây tìm kiếm nhị phân là: với cây có gốc là T, hiệu chiều cao giữa cây con trái và cây con phải của mọi nút tối đa là 1.

-   Trong [Cây Splay](splay.md), đối với thao tác truy cập bất kỳ nút nào (tìm kiếm, chèn hay xóa), nút được truy cập sẽ được đưa lên vị trí gốc của cây.

-   [Cây AVL](avl.md) tại mỗi nút N duy trì thông tin chiều cao của cây có gốc là N. Định nghĩa tính cân bằng của cây AVL: T là một cây AVL khi và chỉ khi cả hai cây con trái và phải cũng là cây AVL, và $|height(T->left) - height(T->right)| \leq 1$.

-   [Size Balanced Tree](sbt.md) tại mỗi nút N duy trì số lượng nút `size` trong cây có gốc là N. Định nghĩa tính cân bằng: `size` của một nút bất kỳ không nhỏ hơn `size` của tất cả các nút con (Nephew) của nút anh em (Sibling) với nó.

Ngoài ra, đối với các cây tìm kiếm có cùng tập hợp giá trị phần tử, trạng thái cân bằng có thể không duy nhất. Nói cách khác, có thể tồn tại hai cây tìm kiếm khác nhau, chứa cùng một tập hợp giá trị phần tử và đều cân bằng.

### Quá trình điều chỉnh cân bằng

Bằng cách điều chỉnh cây tìm kiếm không thỏa mãn điều kiện cân bằng, ta có thể khôi phục tính cân bằng của nó.

Đối với cây tìm kiếm nhị phân cân bằng, thao tác điều chỉnh cân bằng được chia thành hai loại: **Xoay trái (Left Rotate hoặc zag)** và **Xoay phải (Right Rotate hoặc zig)**. Vì cây nhị phân cân bằng cần đảm bảo thứ tự duyệt giữa không đổi khi điều chỉnh, cả hai thao tác này đều không làm thay đổi thứ tự duyệt giữa.

Ở đây ta giới thiệu xoay phải trước, xoay phải còn gọi là "xoay đơn phải" hoặc "xoay cân bằng LL". Thao tác xoay phải đối với nút $A$ là: xoay con trái $B$ của $A$ lên trên sang phải để thay thế $A$ làm nút gốc, xoay nút $A$ xuống dưới sang phải để trở thành nút gốc của cây con phải của $B$, và cây con phải ban đầu của $B$ trở thành cây con trái của $A$.

![bst-rotate](images/bst-rotate.svg)

Thao tác xoay phải chỉ thay đổi ba cặp liên kết nút, tương đương với hoán vị vòng ba nhóm cạnh, do đó cần lưu tạm một nút rồi cập nhật xoay vòng.

Thứ tự cập nhật chung của thao tác xoay phải là: lưu tạm nút $B$ (nút gốc mới), cho con trái của $A$ trỏ tới cây con phải $T2$ của $B$, sau đó cho con trỏ con phải của $B$ trỏ tới $A$, cuối cùng cho nút cha của $A$ trỏ tới $B$ đã lưu tạm.

Hoàn toàn tương tự, ta có thao tác xoay trái tương ứng, còn gọi là "xoay đơn trái" hoặc "xoay cân bằng RR". Thao tác xoay trái và thao tác xoay phải là hình ảnh phản chiếu (đối xứng) của nhau.

Dưới đây là mã nguồn cho xoay trái và xoay phải.

???+ note "Cài đặt"
    ```cpp
    TreeNode* rotateLeft(TreeNode* root) {
      TreeNode* newRoot = root->right;
      root->right = newRoot->left;
      newRoot->left = root;
      // Cập nhật thông tin các nút liên quan
      updateHeight(root);
      updateHeight(newRoot);
      return newRoot;  // Trả về nút gốc mới
    }
    
    TreeNode* rotateRight(TreeNode* root) {
      TreeNode* newRoot = root->left;
      root->left = newRoot->right;
      newRoot->right = root;
      updateHeight(root);
      updateHeight(newRoot);
      return newRoot;
    }
    ```

Khi gọi đoạn mã ví dụ này, cần lưu lại nút cha `pre` của `root`. Phương thức trả về con trỏ trỏ tới nút gốc mới, chỉ cần cho `pre` trỏ tới nút gốc mới này là được.

#### Bốn trường hợp mất cân bằng

Mặc dù định nghĩa của các cây tìm kiếm nhị phân cân bằng khác nhau có sự khác biệt, nhưng sự khác biệt chỉ nằm ở thông tin mà mỗi nút duy trì và thông tin cần cập nhật sau khi xoay điều chỉnh. Chỉ có bốn trường hợp mất cân bằng sau đây đối với cây tìm kiếm nhị phân cân bằng. Việc điều chỉnh cân bằng chỉ bao gồm xoay trái và xoay phải. Dưới đây sẽ giới thiệu bốn trường hợp trước, sau đó so sánh các loại cây nhị phân cân bằng khác nhau.

Dạng LL: Cây con trái của con trái của T quá dài dẫn đến mất cân bằng.

Cách điều chỉnh: Xoay phải nút T.

![bst-LL](images/bst-LL.svg)

Dạng RR: Tương tự dạng LL, cây con phải của con phải của T quá dài dẫn đến mất cân bằng.

Cách điều chỉnh: Xoay trái nút T.

![bst-RR](images/bst-RR.svg)

Dạng LR: Cây con phải của con trái của T quá dài dẫn đến mất cân bằng.

Cách điều chỉnh: Trước tiên xoay trái nút L để đưa về dạng LL, sau đó xoay phải nút T.

![bst-LR](images/bst-LR.svg)

Dạng RL: Tương tự dạng LR, cây con trái của con phải của T quá dài dẫn đến mất cân bằng.

Cách điều chỉnh: Trước tiên xoay phải nút R để đưa về dạng RR, sau đó xoay trái nút T.

![bst-RL](images/bst-RL.svg)
