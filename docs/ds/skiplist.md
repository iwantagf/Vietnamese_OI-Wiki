Danh sách nhảy (Skip List) là một cấu trúc dữ liệu tìm kiếm do William Pugh phát minh, hỗ trợ tìm kiếm, chèn và xóa dữ liệu một cách nhanh chóng.

Độ phức tạp không gian kỳ vọng của Skip List là $O(n)$, và độ phức tạp thời gian kỳ vọng của các thao tác truy vấn, chèn và xóa đều là $O(\log n)$.

## Ý tưởng cơ bản

Đúng như tên gọi, Skip List là một cấu trúc dữ liệu tương tự như danh sách liên kết. Chính xác hơn, Skip List là một cải tiến của danh sách liên kết có thứ tự.

Để thuận tiện cho việc thảo luận, tất cả các danh sách liên kết có thứ tự sau đây mặc định được sắp xếp **tăng dần**.

Thao tác tìm kiếm trên một danh sách liên kết có thứ tự là bắt đầu từ đầu danh sách và so sánh lần lượt từng nút cho đến khi giá trị của nút hiện tại lớn hơn hoặc bằng giá trị của nút mục tiêu. Rõ ràng, độ phức tạp của thao tác này là $O(n)$.

Dựa trên danh sách liên kết có thứ tự, Skip List đưa vào khái niệm **phân tầng**. Trước hết, mỗi tầng của Skip List đều là một danh sách liên kết có thứ tự; đặc biệt, tầng thấp nhất chính là danh sách liên kết có thứ tự ban đầu. Mỗi nút nằm ở tầng thứ $i$ có xác suất $p$ xuất hiện ở tầng thứ $i+1$, với $p$ là hằng số.

Ký hiệu tầng kỳ vọng chứa $\frac{1}{p}$ phần tử trong Skip List gồm $n$ nút là tầng thứ $L(n)$, dễ dàng suy ra $L(n) = \log_{\frac{1}{p}}n$.

Việc tìm kiếm trong Skip List bắt đầu từ tầng thứ $L(n)$, so sánh lần lượt theo chiều ngang cho đến khi nút kế tiếp của nút hiện tại lớn hơn hoặc bằng nút mục tiêu, sau đó di chuyển xuống tầng tiếp theo. Lặp lại quá trình này cho đến khi xuống đến tầng đầu tiên và không thể tiếp tục thao tác được nữa. Lúc này, nếu nút kế tiếp là nút mục tiêu thì tìm kiếm thành công; ngược lại, phần tử đó không tồn tại. Bằng cách này, quá trình tìm kiếm sẽ bỏ qua một số phép so sánh không cần thiết, do đó so với truy vấn trên danh sách liên kết có thứ tự, truy vấn trên Skip List nhanh hơn. Có thể chứng minh được độ phức tạp trung bình của truy vấn trên Skip List là $O(\log n)$.

## Chứng minh độ phức tạp

### Độ phức tạp không gian

Đối với một nút bất kỳ, xác suất để số tầng cao nhất của nút đó là $i$ bằng $p^{i-1}(1 - p)$. Do đó, số tầng kỳ vọng của Skip List là $\sum_{i\ge 1} ip^{i - 1}(1-p) = \frac{1}{1 - p}$, và vì $p$ là hằng số nên **độ phức tạp không gian kỳ vọng** của Skip List là $O(n)$.

Trong trường hợp tệ nhất, mỗi tầng danh sách liên kết có thứ tự đều bằng với danh sách liên kết có thứ tự ban đầu, tức là **độ phức tạp không gian tệ nhất** của Skip List là $O(n \log n)$.

### Độ phức tạp thời gian

Phân tích đường đi tìm kiếm theo chiều ngược lại (từ sau ra trước), quá trình này có thể chia thành hai phần: leo từ tầng thấp nhất lên tầng thứ $L(n)$ và các thao tác tiếp theo. Khi phân tích, giả sử thông tin cụ thể của một nút là chưa biết trước khi nó được truy cập.

Giả sử hiện tại chúng ta đang ở một nút $x$ tại tầng thứ $i$, chúng ta không biết số tầng tối đa của $x$ và số tầng tối đa của các nút bên trái $x$, mà chỉ biết số tầng tối đa của $x$ ít nhất là $i$. Nếu số tầng tối đa của $x$ lớn hơn $i$, bước tiếp theo sẽ là đi lên trên, xác suất của trường hợp này là $p$; nếu số tầng tối đa của $x$ bằng $i$, bước tiếp theo sẽ là đi sang trái, xác suất của trường hợp này là $1-p$.

Gọi $C(i)$ là chi phí kỳ vọng để leo lên $i$ tầng trong một Skip List có độ dài vô hạn, khi đó ta có:

$$
\begin{aligned}
C(0) & = 0 \\
C(i) & = (1-p)(1+C(i)) + p(1+C(i-1))
\end{aligned}
$$

Giải ra được $C(i)=\frac{i}{p}$.

Từ đó có thể suy ra: trong Skip List có độ dài $n$, số bước kỳ vọng để leo từ tầng thấp nhất lên tầng thứ $L(n)$ có cận trên là $\frac{L(n) - 1}{p}$.

Bây giờ chỉ cần phân tích xem sau khi leo lên đến tầng thứ $L(n)$ thì cần đi thêm bao nhiêu bước nữa. Dễ thấy, sau khi đến tầng thứ $L(n)$, số bước đi sang trái sẽ không vượt quá tổng số nút ở tầng thứ $L(n)$ và các tầng cao hơn, mà kỳ vọng của tổng này là $\frac{1}{p}$. Vì vậy số bước kỳ vọng đi sang trái sau khi lên đến tầng thứ $L(n)$ có cận trên là $\frac{1}{p}$. Tương tự, số bước kỳ vọng đi lên trên sau khi đến tầng thứ $L(n)$ có cận trên là $\frac{1}{p}$.

Do đó, số bước tìm kiếm kỳ vọng của truy vấn trên Skip List là $\frac{L(n) - 1}{p} + \frac{2}{p}$, lại vì $L(n)=\log_{\frac{1}{p}}n$, nên **độ phức tạp thời gian kỳ vọng** của truy vấn trên Skip List là $O(\log n)$.

Trong trường hợp tệ nhất, mỗi tầng danh sách liên kết có thứ tự đều bằng với danh sách liên kết có thứ tự ban đầu, quá trình tìm kiếm tương đương với việc truy vấn trên danh sách liên kết có thứ tự ở tầng cao nhất, tức là **độ phức tạp thời gian tệ nhất** của thao tác truy vấn trên Skip List là $O(n)$.

Cả chèn và xóa đều thực hiện truy vấn một lượt trước, trên đường đi ghi lại các nút cần sửa đổi, cuối cùng hoàn tất việc sửa đổi. Dễ thấy mỗi tầng chỉ cần sửa đổi tối đa một nút, và vì số tầng kỳ vọng của Skip List là $\log_{\frac{1}{p}}n$, nên **độ phức tạp thời gian kỳ vọng** của việc chèn và xóa cũng là $O(\log n)$.

## Cài đặt chi tiết

### Lấy số tầng tối đa của nút

Mô phỏng việc tăng thêm một tầng với xác suất $p$, cuối cùng lấy giá trị nhỏ hơn với giới hạn trên.

```cpp
int randomLevel() {
  int lv = 1;
  // MAXL = 32, S = 0xFFFF, PS = S * P, P = 1 / 4
  while ((rand() & S) < PS) ++lv;
  return min(MAXL, lv);
}
```

### Truy vấn

Truy vấn xem trong Skip List có tồn tại nút có khóa là `key` hay không. Khi cài đặt cụ thể, có thể đặt hai nút lính canh (sentinel) để giảm bớt việc xét các điều kiện biên.

```cpp
V& find(const K& key) {
  SkipListNode<K, V>* p = head;

  // Tìm nút cuối cùng ở tầng này có khóa nhỏ hơn key, sau đó đi xuống tầng tiếp
  // theo
  for (int i = level; i >= 0; --i) {
    while (p->forward[i]->key < key) {
      p = p->forward[i];
    }
  }
  // Hiện tại đang nhỏ hơn, nên cần đi thêm một bước về phía sau
  p = p->forward[0];

  // Tìm thấy nút thành công
  if (p->key == key) return p->value;

  // Nút không tồn tại, trả về INVALID
  return tail->value;
}
```

### Chèn

Chèn nút `(key, value)`. Trước tiên truy vấn một lượt, trên đường đi ghi lại nút mới nên được chèn vào sau những nút nào, cuối cùng thực hiện chèn. Nút cuối cùng ở mỗi tầng có khóa nhỏ hơn `key` chính là nút cần được sửa đổi.

```cpp
void insert(const K &key, const V &value) {
  // Dùng để ghi lại các nút cần sửa đổi
  SkipListNode<K, V> *update[MAXL + 1];

  SkipListNode<K, V> *p = head;
  for (int i = level; i >= 0; --i) {
    while (p->forward[i]->key < key) {
      p = p->forward[i];
    }
    // Nút cần sửa đổi ở tầng thứ i là p
    update[i] = p;
  }
  p = p->forward[0];

  // Nếu đã tồn tại thì sửa đổi giá trị
  if (p->key == key) {
    p->value = value;
    return;
  }

  // Lấy số tầng tối đa của nút mới
  int lv = randomLevel();
  if (lv > level) {
    lv = ++level;
    update[lv] = head;
  }

  // Tạo nút mới
  SkipListNode<K, V> *newNode = new SkipListNode<K, V>(key, value, lv);
  // Chèn nút mới ở các tầng từ 0 đến lv
  for (int i = lv; i >= 0; --i) {
    p = update[i];
    newNode->forward[i] = p->forward[i];
    p->forward[i] = newNode;
  }

  ++length;
}
```

### Xóa

Xóa nút có khóa là `key`. Trước tiên truy vấn một lượt, trên đường đi ghi lại nút cần xóa nằm sau những nút nào, cuối cùng thực hiện xóa. Nút cuối cùng ở mỗi tầng có khóa nhỏ hơn `key` chính là nút cần được sửa đổi.

```cpp
bool erase(const K &key) {
  // Dùng để ghi lại các nút cần sửa đổi
  SkipListNode<K, V> *update[MAXL + 1];

  SkipListNode<K, V> *p = head;
  for (int i = level; i >= 0; --i) {
    while (p->forward[i]->key < key) {
      p = p->forward[i];
    }
    // Nút cần sửa đổi ở tầng thứ i là p
    update[i] = p;
  }
  p = p->forward[0];

  // Nút không tồn tại
  if (p->key != key) return false;

  // Bắt đầu xóa từ tầng thấp nhất
  for (int i = 0; i <= level; ++i) {
    // Nếu tầng này không có p thì việc xóa đã hoàn tất
    if (update[i]->forward[i] != p) {
      break;
    }
    // Ngắt kết nối của p
    update[i]->forward[i] = p->forward[i];
  }

  // Giải phóng bộ nhớ
  delete p;

  // Việc xóa nút có thể làm giảm số tầng tối đa
  while (level > 0 && head->forward[level] == tail) --level;

  // Độ dài Skip List
  --length;
  return true;
}
```

### Code hoàn chỉnh

Đoạn code dưới đây là `map` được cài đặt bằng Skip List. Chưa qua kiểm thử chính thức, chỉ mang tính tham khảo.

??? note "Code tham khảo"
    ```cpp
    #include <cassert>
    #include <climits>
    #include <ctime>
    #include <iostream>
    #include <map>
    using namespace std;
    
    template <typename K, typename V>
    struct SkipListNode {
      int level;
      K key;
      V value;
      SkipListNode **forward;
    
      SkipListNode() {}
    
      SkipListNode(K k, V v, int l, SkipListNode *nxt = NULL) {
        key = k;
        value = v;
        level = l;
        forward = new SkipListNode *[l + 1];
        for (int i = 0; i <= l; ++i) forward[i] = nxt;
      }
    
      ~SkipListNode() {
        if (forward != NULL) delete[] forward;
      }
    };
    
    template <typename K, typename V>
    struct SkipList {
      static constexpr int MAXL = 32;
      static constexpr int P = 4;
      static constexpr int S = 0xFFFF;
      static constexpr int PS = S / P;
      static constexpr int INVALID = INT_MAX;
    
      SkipListNode<K, V> *head, *tail;
      int length;
      int level;
    
      SkipList() {
        srand(time(nullptr));
    
        level = length = 0;
        tail = new SkipListNode<K, V>(INVALID, 0, 0);
        head = new SkipListNode<K, V>(INVALID, 0, MAXL, tail);
      }
    
      ~SkipList() {
        delete head;
        delete tail;
      }
    
      int randomLevel() {
        int lv = 1;
        while ((rand() & S) < PS) ++lv;
        return MAXL > lv ? lv : MAXL;
      }
    
      void insert(const K &key, const V &value) {
        SkipListNode<K, V> *update[MAXL + 1];
    
        SkipListNode<K, V> *p = head;
        for (int i = level; i >= 0; --i) {
          while (p->forward[i]->key < key) {
            p = p->forward[i];
          }
          update[i] = p;
        }
        p = p->forward[0];
    
        if (p->key == key) {
          p->value = value;
          return;
        }
    
        int lv = randomLevel();
        if (lv > level) {
          lv = ++level;
          update[lv] = head;
        }
    
        SkipListNode<K, V> *newNode = new SkipListNode<K, V>(key, value, lv);
        for (int i = lv; i >= 0; --i) {
          p = update[i];
          newNode->forward[i] = p->forward[i];
          p->forward[i] = newNode;
        }
    
        ++length;
      }
    
      bool erase(const K &key) {
        SkipListNode<K, V> *update[MAXL + 1];
        SkipListNode<K, V> *p = head;
    
        for (int i = level; i >= 0; --i) {
          while (p->forward[i]->key < key) {
            p = p->forward[i];
          }
          update[i] = p;
        }
        p = p->forward[0];
    
        if (p->key != key) return false;
    
        for (int i = 0; i <= level; ++i) {
          if (update[i]->forward[i] != p) {
            break;
          }
          update[i]->forward[i] = p->forward[i];
        }
    
        delete p;
    
        while (level > 0 && head->forward[level] == tail) --level;
        --length;
        return true;
      }
    
      V &operator[](const K &key) {
        V v = find(key);
        if (v == tail->value) insert(key, 0);
        return find(key);
      }
    
      V &find(const K &key) {
        SkipListNode<K, V> *p = head;
        for (int i = level; i >= 0; --i) {
          while (p->forward[i]->key < key) {
            p = p->forward[i];
          }
        }
        p = p->forward[0];
        if (p->key == key) return p->value;
        return tail->value;
      }
    
      bool count(const K &key) { return find(key) != tail->value; }
    };
    
    int main() {
      SkipList<int, int> L;
      map<int, int> M;
    
      clock_t s = clock();
    
      for (int i = 0; i < 1e5; ++i) {
        int key = rand(), value = rand();
        L[key] = value;
        M[key] = value;
      }
    
      for (int i = 0; i < 1e5; ++i) {
        int key = rand();
        if (i & 1) {
          L.erase(key);
          M.erase(key);
        } else {
          int r1 = L.count(key) ? L[key] : 0;
          int r2 = M.count(key) ? M[key] : 0;
          assert(r1 == r2);
        }
      }
    
      clock_t e = clock();
      cout << "Time elapsed: " << (double)(e - s) / CLOCKS_PER_SEC << endl;
      // about 0.2s
    
      return 0;
    }
    ```

## Tối ưu hóa truy cập ngẫu nhiên trên Skip List

Việc truy cập nút thứ $k$ trong Skip List tương đương với việc truy cập nút thứ $k$ trong danh sách liên kết có thứ tự ban đầu; rõ ràng thao tác này có độ phức tạp thời gian là $O(n)$, chưa đủ tối ưu.

Tối ưu hóa truy cập ngẫu nhiên trên Skip List là duy trì thêm độ dài của mỗi con trỏ tiến (forward pointer). Giả sử $A$ và $B$ đều là các nút trong Skip List, trong đó $A$ là nút thứ $a$ của Skip List, $B$ là nút thứ $b$ của Skip List $(a < b)$, và tại một tầng nào đó của Skip List, con trỏ tiến của $A$ trỏ tới $B$, khi đó độ dài của con trỏ tiến này là $b - a$.

Bây giờ, để truy cập nút thứ $k$ trong Skip List, ta có thể bắt đầu từ tầng cao nhất, duyệt theo chiều ngang danh sách liên kết của tầng đó cho đến khi vị trí của nút hiện tại cộng với độ dài con trỏ tiến của nút hiện tại ở tầng đó lớn hơn hoặc bằng $k$, rồi di chuyển xuống tầng tiếp theo. Lặp lại quá trình này cho đến khi xuống đến tầng đầu tiên và không thể tiếp tục thao tác được nữa. Lúc này, nút hiện tại chính là nút thứ $k$ trong Skip List.

Như vậy, ta có thể truy cập nhanh chóng vào phần tử thứ $k$ của Skip List. Có thể chứng minh rằng độ phức tạp thời gian của thao tác này là $O(\log n)$.

## Tài liệu tham khảo

1.  [Skip Lists: A Probabilistic Alternative to Balanced Trees](https://15721.courses.cs.cmu.edu/spring2018/papers/08-oltpindexes1/pugh-skiplists-cacm1990.pdf)
2.  [Skip List](https://en.wikipedia.org/wiki/Skip_list)
3.  [A Skip List Cookbook](http://cglab.ca/~morin/teaching/5408/refs/p90b.pdf)
