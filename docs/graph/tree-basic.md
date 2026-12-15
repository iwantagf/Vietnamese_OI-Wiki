## Giới thiệu

Cây trong lý thuyết đồ thị trông giống như cây trong đời thực, chỉ khác là khi xử lý bài toán, chúng ta thường quen đặt gốc cây ở phía trên để xem xét. Cấu trúc dữ liệu này trông giống như một cái cây lộn ngược, do đó có tên gọi như vậy.

## Định nghĩa

Một cây không có nút gốc cố định được gọi là **cây không gốc** (unrooted tree). Cây không gốc có một số định nghĩa hình thức tương đương nhau:

-   Đồ thị vô hướng liên thông có $n$ nút và $n-1$ cạnh.

-   Đồ thị vô hướng liên thông không có chu trình.

-   Đồ thị vô hướng mà giữa hai nút bất kỳ có duy nhất một đường đi đơn.

-   Đồ thị liên thông mà mọi cạnh đều là cầu.

-   Đồ thị không có chu trình, và sau khi thêm một cạnh giữa hai điểm khác nhau bất kỳ thì đồ thị thu được chứa duy nhất một chu trình.

Trên cơ sở cây không gốc, chỉ định một nút làm **gốc** (root), ta sẽ tạo thành một **cây có gốc** (rooted tree). Trong nhiều trường hợp, cây có gốc vẫn được biểu diễn dưới dạng đồ thị vô hướng, chỉ quy định thêm quan hệ trên dưới giữa các nút, chi tiết xem ở phần sau.

## Các định nghĩa liên quan đến cây

### Áp dụng cho cả cây không gốc và cây có gốc

-   **Rừng (forest)**: Đồ thị mà mỗi thành phần liên thông (khối liên thông) đều là một cây. Theo định nghĩa, một cây cũng là một rừng.

-   **Cây khung (spanning tree)**: Một đồ thị con bao trùm của đồ thị vô hướng liên thông, đồng thời yêu cầu phải là cây. Tức là chọn $n - 1$ cạnh trong tập cạnh của đồ thị để nối thông tất cả các đỉnh.

-   **Nút lá của cây không gốc (leaf node)**: Nút có bậc không vượt quá $1$.

    ???+ question "Tại sao không phải là bậc đúng bằng $1$?"
        Xét trường hợp $n = 1$.

-   **Nút lá của cây có gốc (leaf node)**: Nút không có nút con nào.

### Chỉ áp dụng cho cây có gốc

-   **Nút cha (parent node)**: Đối với mọi nút ngoại trừ gốc, được định nghĩa là nút thứ hai trên đường đi từ nút đó đến gốc.  
    Nút gốc không có nút cha.
-   **Tổ tiên (ancestor)**: Các nút nằm trên đường đi từ một nút đến nút gốc, ngoại trừ chính nút đó.  
    Tập hợp tổ tiên của nút gốc là rỗng.
-   **Nút con (child node)**: Nếu $u$ là cha của $v$, thì $v$ là nút con của $u$.  
    Thứ tự của các nút con thường không được phân biệt, ngoại trừ cây nhị phân.
-   **Độ sâu của nút (depth)**: Số cạnh trên đường đi đến nút gốc.
-   **Chiều cao của cây (height)**: Giá trị lớn nhất của độ sâu tất cả các nút.
-   **Anh em (sibling)**: Nhiều nút con có cùng một nút cha được gọi là anh em của nhau.
-   **Hậu duệ (descendant)**: Nút con và hậu duệ của nút con đó.  
    Hoặc hiểu theo cách khác: nếu $u$ là tổ tiên của $v$, thì $v$ là hậu duệ của $u$.

![tree-definition.svg](images/tree-definition.svg)

-   **Cây con (subtree)**: Đồ thị con chứa nút đó sau khi xóa cạnh nối với nút cha của nó.

    ![tree-definition-subtree.svg](images/tree-definition-subtree.svg)

## Các loại cây đặc biệt

-   **Đường thẳng / Chuỗi (chain/path graph)**: Cây thỏa mãn số cạnh nối với bất kỳ nút nào không vượt quá $2$ được gọi là chuỗi.

-   **Đồ thị sao (star)**: Cây thỏa mãn tồn tại nút $u$ sao cho mọi nút khác ngoài $u$ đều nối trực tiếp với $u$ được gọi là đồ thị sao.

-   **Cây nhị phân có gốc (rooted binary tree)**: Cây có gốc mà mỗi nút có tối đa hai nút con được gọi là cây nhị phân. Thứ tự của hai nút con thường được phân biệt, lần lượt gọi là nút con trái và nút con phải.  
    Trong đa số trường hợp, thuật ngữ **cây nhị phân** đều chỉ cây nhị phân có gốc.

-   **Cây nhị phân đầy đủ (full/proper binary tree)**: Cây nhị phân mà số nút con của mỗi nút đều là 0 hoặc 2. Nói cách khác, mỗi nút hoặc là nút lá, hoặc cả cây con trái và cây con phải đều khác rỗng.

    ![](images/tree-binary-proper.svg)

-   **Cây nhị phân hoàn chỉnh (complete binary tree)**: Chỉ có các nút ở hai tầng cuối cùng mới có thể có bậc nhỏ hơn 2, và các nút ở tầng cuối cùng đều tập trung liên tiếp ở phía bên trái nhất của tầng đó.

    ![](images/tree-binary-complete.svg)

-   **Cây nhị phân hoàn hảo (perfect binary tree)**: Cây nhị phân mà tất cả các nút lá có cùng độ sâu và tất cả các nút không phải lá đều có số nút con là 2 được gọi là cây nhị phân hoàn hảo.

    ![](images/tree-binary-perfect.svg)

???+ warning "Warning"
    Tên dịch tiếng Trung của Proper binary tree không cố định, và định nghĩa về cây nhị phân hoàn chỉnh (complete binary tree) và cây nhị phân đầy đủ (full binary tree) cũng khác nhau trong các giáo trình khác nhau; khi gặp cần phán đoán dựa trên ngữ cảnh.

Cái mà các OIer thường gọi là 「cây nhị phân đầy đủ」 (满二叉树) đa số chỉ cây nhị phân hoàn hảo (perfect binary tree).

## Lưu trữ

### Chỉ lưu nút cha

Dùng một mảng `parent[N]` để lưu nút cha của mỗi nút.

Cách này thu được khá ít thông tin, không thuận tiện cho việc duyệt từ trên xuống dưới. Thường được dùng trong các bài toán quy hoạch/đệ quy từ dưới lên trên.

### Danh sách kề

-   Đối với cây không gốc: Khởi tạo một danh sách tuyến tính cho mỗi nút để lưu tất cả các nút nối trực tiếp với nó.
    ```cpp
    std::vector<int> adj[N];
    ```
-   Đối với cây có gốc:
    -   Cách 1: Nếu dữ liệu cho dưới dạng đồ thị vô hướng, vẫn có thể lưu theo dạng trên. Phần sau sẽ giới thiệu cách phân biệt quan hệ trên dưới giữa các nút.
    -   Cách 2: Nếu dữ liệu đầu vào đảm bảo được quan hệ trên dưới giữa các nút, ta có thể tận dụng thông tin này. Khởi tạo một danh sách tuyến tính cho mỗi nút để lưu tất cả các nút con của nó; nếu cần, có thể dùng thêm một mảng khác để lưu nút cha.
        ```cpp
        std::vector<int> children[N];
        int parent[N];
        ```
        Tất nhiên cũng có thể dùng cách khác (như danh sách liên kết) để thay thế `std::vector`.

### Biểu diễn con trái - anh em phải

#### Quá trình

Đối với cây có gốc, tồn tại một phương pháp biểu diễn đơn giản.

Trước tiên, quy định một thứ tự tùy ý cho tất cả các nút con của mỗi nút.

Sau đó lưu hai giá trị cho mỗi nút: **nút con đầu tiên** `child[u]` và **nút anh em tiếp theo** `sib[u]`. Nếu không có nút con nào thì `child[u]` rỗng; nếu nút đó là nút con cuối cùng của nút cha thì `sib[u]` rỗng.

#### Cài đặt

Việc duyệt tất cả các nút con của một nút có thể thực hiện như sau.

```cpp
int v = child[u];  // Bắt đầu từ nút con đầu tiên
while (v != EMPTY_NODE) {
  // ...
  // Xử lý nút con v
  // ...
  v = sib[v];  // Chuyển sang nút con tiếp theo, tức là một người anh em của v
}
```

Cũng có thể viết gọn lại dưới dạng sau.

```cpp
for (int v = child[u]; v != EMPTY_NODE; v = sib[v]) {
  // ...
  // Xử lý nút con v
  // ...
}
```

### Cây nhị phân

Cần lưu nút con trái và nút con phải của mỗi nút.

???+ note "Cài đặt"
    ```cpp
    int parent[N];
    int lch[N], rch[N];
    // -- or --
    int child[N][2];
    ```

## Duyệt cây

### DFS trên cây

DFS trên cây là quá trình như sau: trước tiên thăm nút gốc, sau đó lần lượt thăm cây con của từng nút con của nút gốc.

Có thể dùng để tính độ sâu, nút cha và các thông tin khác của mỗi nút.

### Duyệt DFS trên cây nhị phân

#### Duyệt tiền thứ tự (Preorder)

![preorder](images/tree-basic-preorder.svg)

Duyệt cây nhị phân theo thứ tự **Gốc, Trái, Phải**.

???+ note "Cài đặt"
    ```cpp
    void preorder(BiTree* root) {
      if (root) {
        cout << root->key << " ";
        preorder(root->left);
        preorder(root->right);
      }
    }
    ```

#### Duyệt trung thứ tự (Inorder)

![inorder](images/tree-basic-inorder.svg)

Duyệt cây nhị phân theo thứ tự **Trái, Gốc, Phải**.

???+ note "Cài đặt"
    ```cpp
    void inorder(BiTree* root) {
      if (root) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
      }
    }
    ```

#### Duyệt hậu thứ tự (Postorder)

![postorder](images/tree-basic-postorder.svg)

Duyệt cây nhị phân theo thứ tự **Trái, Phải, Gốc**.

???+ note "Cài đặt"
    ```cpp
    void postorder(BiTree* root) {
      if (root) {
        postorder(root->left);
        postorder(root->right);
        cout << root->key << " ";
      }
    }
    ```

#### Suy ngược

Biết dãy duyệt trung thứ tự và một dãy duyệt khác có thể tìm được dãy duyệt thứ ba.

![reverse](images/tree-basic-reverse.svg)

1.  Phần tử đầu tiên của tiền thứ tự là `root`, phần tử cuối cùng của hậu thứ tự là `root`.
2.  Xác định nút gốc trước, sau đó dựa vào duyệt trung thứ tự, phần nằm bên trái gốc là cây con trái, phần nằm bên phải gốc là cây con phải.
3.  Mỗi cây con đều có thể coi là một cây hoàn toàn mới và vẫn tuân theo quy luật trên.

### BFS trên cây

Bắt đầu từ gốc cây, thăm các nút nghiêm ngặt theo từng tầng.

Trong quá trình BFS cũng có thể tiện thể tính được độ sâu và nút cha của từng nút.

#### Duyệt cây theo tầng

Duyệt cây theo tầng là việc thăm ngang các nút hết tầng này đến tầng khác theo quan hệ phân tầng từ nút gốc đến các nút lá. Theo định nghĩa của BFS, thứ tự duyệt thu được từ BFS chính là một kiểu duyệt theo tầng. Tuy nhiên, duyệt theo tầng yêu cầu phân tách các tầng khác nhau ra, nên kết quả thường được biểu diễn dưới dạng mảng hai chiều.

Ví dụ, kết quả duyệt theo tầng của cây trong hình dưới là `[[1], [2, 3, 4], [5, 6]]` (mỗi tầng từ trái sang phải).

![tree-basic-levelOrder](images/tree-basic-levelOrder.svg)

???+ note "Cài đặt"
    ```cpp
    vector<vector<int>> levelOrder(Node* root) {
      if (!root) {
        return {};
      }
      vector<vector<int>> res;
      queue<Node*> q;
      q.push(root);
      while (!q.empty()) {
        int currentLevelSize = q.size();  // Số lượng nút ở tầng hiện tại
        res.push_back(vector<int>());
        for (int i = 0; i < currentLevelSize; ++i) {
          Node* cur = q.front();
          q.pop();
          res.back().push_back(cur->val);
          for (Node* child :
               cur->children) {  // Thêm tất cả các nút con vào hàng đợi
            q.push(child);
          }
        }
      }
      return res;
    }
    ```

### Duyệt Morris trên cây nhị phân

Vấn đề cốt lõi của việc duyệt cây nhị phân là sau khi duyệt xong các nút con của nút hiện tại, làm thế nào để quay lại nút hiện tại và tiếp tục duyệt. Cả phương pháp đệ quy và không đệ quy để duyệt cây nhị phân đều sử dụng cấu trúc ngăn xếp (stack) để ghi lại đường quay lui, nhằm thực hiện việc di chuyển từ tầng dưới lên tầng trên. Độ phức tạp không gian của chúng tốt nhất là $O(\log n)$ và tệ nhất là $O(n)$ (khi cây nhị phân suy biến thành đường thẳng).

Bản chất của duyệt Morris là tránh sử dụng ngăn xếp, tận dụng con trỏ `right` còn trống của nút ở tầng dưới để trỏ ngược về một nút nào đó ở tầng trên, từ đó hoàn thành việc di chuyển từ tầng dưới lên tầng trên.

#### Quá trình duyệt Morris

Giả sử đang đứng ở nút hiện tại `cur`, khi bắt đầu sẽ đứng ở vị trí nút gốc.

1.  Nếu `cur` rỗng thì dừng duyệt, ngược lại thực hiện quá trình sau.
2.  Nếu `cur` không có cây con trái, `cur` di chuyển sang phải (`cur = cur->right`).
3.  Nếu `cur` có cây con trái, tìm nút ở ngoài cùng bên phải trên cây con trái, ký hiệu là `mostRight`.
    -   Nếu con trỏ `right` của `mostRight` trỏ vào rỗng, cho nó trỏ vào `cur`, sau đó `cur` di chuyển sang trái (`cur = cur->left`).
    -   Nếu con trỏ `right` của `mostRight` trỏ vào `cur`, sửa lại nó thành `null`, sau đó `cur` di chuyển sang phải (`cur = cur->right`).

Ví dụ, `cur` bắt đầu thăm từ nút 1.

![tree-basic-morris-1](images/tree-basic-morris-1.svg)

Khi `cur` thăm nút 2 lần đầu tiên, tìm nút ngoài cùng bên phải trên cây con trái là 4, cho con trỏ `right` của 4 trỏ vào `cur` (nút 2).

![tree-basic-morris-2](images/tree-basic-morris-2.svg)

`cur` thông qua con trỏ `right` của 4 để quay trở lại tầng trên, khi thăm nút 2 lần thứ hai, tìm nút ngoài cùng bên phải trên cây con trái là 4, sửa con trỏ `right` của 4 thành `null`, sau đó tiếp tục thăm cây con phải. Quá trình sau đó được lược bỏ.

![tree-basic-morris-1](images/tree-basic-morris-1.svg)

Thứ tự thăm toàn bộ cây là `1242513637`. Có thể thấy các nút có cây con trái được thăm hai lần, các nút không có cây con trái chỉ được thăm một lần.

???+ note "Cài đặt"
    ```cpp
    void morris(TreeNode* root) {
      TreeNode* cur = root;
      while (cur) {
        if (!cur->left) {
          // Nếu nút hiện tại không có nút con trái, xuất giá trị nút hiện tại và đi
          // vào cây con phải
          std::cout << cur->val << " ";
          cur = cur->right;
          continue;
        }
        // Tìm nút ngoài cùng bên phải của cây con trái thuộc nút hiện tại
        TreeNode* mostRight = cur->left;
        while (mostRight->right && mostRight->right != cur) {
          mostRight = mostRight->right;
        }
        if (!mostRight->right) {
          // Nếu con trỏ right của nút ngoài cùng bên phải là rỗng, trỏ nó về nút
          // hiện tại và đi vào cây con trái
          mostRight->right = cur;
          cur = cur->left;
        } else {
          // Nếu con trỏ right của nút ngoài cùng bên phải trỏ về nút hiện tại, tức
          // là cây con trái đã duyệt xong, xuất giá trị nút hiện tại và đi vào cây
          // con phải
          mostRight->right = nullptr;
          std::cout << cur->val << " ";
          cur = cur->right;
        }
      }
    }
    ```

### Cây không gốc

#### Quá trình

Việc duyệt cây thường là duyệt theo chiều sâu (DFS), điều cần lưu ý nhất trong quá trình này là tránh thăm lặp lại các nút.

Vì cây là đồ thị không có chu trình, nên chỉ cần ghi lại nút hiện tại được đi tới từ nút nào, sau đó đi vào tất cả các nút kề ngoại trừ nút đó, là có thể tránh được việc thăm lặp lại.

???+ note "Cài đặt"
    ```cpp
    void dfs(int u, int from) {
      // Đệ quy đi vào tất cả các nút con ngoại trừ from
      // Với nút xuất phát, from là rỗng, nên sẽ thăm tất cả các nút kề, điều này
      // đúng như mong muốn
      for (int v : adj[u])
        if (v != from) {
          dfs(v, u);
        }
    }
    
    // Khi bắt đầu duyệt
    int EMPTY_NODE = -1;  // Một chỉ số không tồn tại
    int root = 0;         // Chọn tùy ý một nút làm điểm xuất phát
    dfs(root, EMPTY_NODE);
    ```

### Cây có gốc

Đối với cây có gốc, cần phân biệt quan hệ trên dưới giữa các nút.

Xét quá trình duyệt ở trên, nếu bắt đầu duyệt từ gốc, thì khi thăm một nút, giá trị của `from` chính là chỉ số nút cha của nó.

Bằng phương pháp này, ta có thể dựa vào dữ liệu đầu vào vô hướng để tìm ra nút cha và danh sách nút con của tất cả các nút.

**Một phần nội dung trang này được trích dẫn từ bài viết [二叉树：前序遍历、中序遍历、后续遍历](https://blog.csdn.net/weixin_43357638/article/details/99730284), tuân theo giấy phép bản quyền CC 4.0 BY-SA.**
