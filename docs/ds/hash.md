## Giới thiệu

![](images/hashtable.svg)

Bảng băm (Hash Table), còn gọi là bảng tán xạ, là một cấu trúc dữ liệu lưu trữ dữ liệu dưới dạng "key-value". Lưu trữ dữ liệu dưới dạng "key-value" có nghĩa là bất kỳ khóa (key) nào cũng tương ứng duy nhất với một vị trí trong bộ nhớ. Chỉ cần nhập khóa cần tìm kiếm, ta có thể nhanh chóng tìm thấy giá trị (value) tương ứng của nó. Có thể hiểu bảng băm như một loại mảng nâng cao, trong đó chỉ số của mảng này có thể là số nguyên rất lớn, số thực, chuỗi ký tự hoặc thậm chí là struct.

## Hàm băm (Hash Function)

Để khóa tương ứng với một vị trí trong bộ nhớ, ta cần tính chỉ số cho khóa, tức là tính xem dữ liệu này nên được đặt ở đâu. Hàm tính chỉ số dựa trên khóa này được gọi là hàm băm (hash function), hay còn gọi là hàm tán xạ. Ví dụ, nếu khóa là số căn cước công dân của một người, hàm băm có thể là 4 chữ số cuối của số đó, hoặc tất nhiên cũng có thể là 4 chữ số đầu. "Số đuôi điện thoại" thường dùng trong đời sống cũng là một loại hàm băm. Trong các ứng dụng thực tế, khóa có thể là thứ phức tạp hơn, chẳng hạn như số thực, chuỗi ký tự, struct, v.v., lúc này cần thiết kế hàm băm phù hợp tùy theo tình huống cụ thể. Hàm băm phải dễ tính toán và cố gắng làm cho các chỉ số tính ra phân bố đều.

Sau khi có thể tính chỉ số cho key, chúng ta có thể biết giá trị value tương ứng với mỗi khóa nên được đặt ở đâu. Giả sử chúng ta dùng mảng `a` để lưu trữ dữ liệu, hàm băm là `f`, thì cặp khóa-giá trị `(key, value)` sẽ được đặt tại `a[f(key)]`. Bất kể khóa thuộc kiểu dữ liệu gì và phạm vi lớn đến đâu, `f(key)` đều là một số nguyên nằm trong phạm vi chấp nhận được và có thể dùng làm chỉ số của mảng.

Trong OI, kiểu khóa phổ biến nhất hẳn là số nguyên. Khi phạm vi của khóa nhỏ, có thể dùng trực tiếp khóa làm chỉ số mảng, nhưng khi phạm vi của khóa lớn, chẳng hạn như lấy số nguyên trong phạm vi $10^9$ làm khóa, thì cần phải dùng đến bảng băm. Thông thường, người ta lấy khóa chia lấy dư (modulo) cho một số nguyên tố lớn làm chỉ số, tức là chọn $f(x)=x \bmod M$ làm hàm băm.

Một trường hợp phổ biến khác là key là chuỗi ký tự. Do mảng không hỗ trợ chỉ số dạng chuỗi, mà việc chuyển chuỗi thành số để lưu trữ lại có thể tránh việc so sánh chuỗi nhiều lần, nên trong OI, thông thường người ta không dùng trực tiếp chuỗi làm khóa, mà tính giá trị băm (hash) của chuỗi trước, rồi mới lấy giá trị băm đó làm khóa để chèn vào bảng băm. Về giá trị băm của chuỗi, chúng ta thường áp dụng tư tưởng hệ cơ số, coi chuỗi như một số ở hệ cơ số $127$. Khi đó, với mỗi chuỗi $s$ có độ dài $n$, ta có:

$x = s_0 \cdot 127^0 + s_1 \cdot 127^1 + s_2 \cdot 127^2 + \dots + s_{n-1} \cdot 127^{n-1}$

Chúng ta có thể lấy $x$ thu được chia lấy dư cho $2^{64}$ (tức là giá trị lớn nhất của `unsigned long long` cộng thêm 1). Như vậy, hiện tượng tràn số tự nhiên của `unsigned long long` sẽ tương đương với phép toán modulo, giúp thao tác trở nên thuận tiện hơn.

Phương pháp này tuy đơn giản nhưng không hoàn hảo. Có thể tạo bộ test khiến phương pháp này xảy ra xung đột (tức là hai chuỗi có kết quả của $x$ sau khi lấy dư cho $2^{64}$ giống nhau).  
Chúng ta có thể sử dụng phương pháp băm kép (Double Hash): chọn hai số nguyên tố lớn $a, b$. Chỉ khi giá trị băm của hai chuỗi chia lấy dư cho $a$ và chia lấy dư cho $b$ đều bằng nhau, chúng ta mới coi hai chuỗi này bằng nhau. Cách này có thể làm giảm đáng kể xác suất xung đột băm.

## Xung đột

Nếu đối với mọi khóa bất kỳ, chỉ số do hàm băm tính ra đều khác nhau, thì chỉ cần dựa vào chỉ số để đặt `(key, value)` vào vị trí tương ứng là được. Nhưng trên thực tế, thường xuyên xảy ra trường hợp hai khóa khác nhau có chỉ số tính bởi hàm băm giống nhau. Lúc này cần một số phương pháp để xử lý xung đột. Trong OI, phương pháp thường dùng nhất là phương pháp nối chuỗi (separate chaining).

### Phương pháp nối chuỗi

Phương pháp nối chuỗi còn được gọi là băm mở (open hashing).

Phương pháp nối chuỗi là tạo một danh sách liên kết tại mỗi vị trí lưu trữ dữ liệu; nếu có nhiều khóa cùng trỏ tới một vị trí, chỉ cần đưa tất cả chúng vào danh sách liên kết ở vị trí đó là được. Khi truy vấn, cần duyệt qua danh sách liên kết ở vị trí tương ứng, so sánh từng khóa dữ liệu với khóa truy vấn xem có khớp nhau không. Nếu phạm vi chỉ số là $1\ldots M$ và kích thước bảng băm là $N$, thì một lần chèn/truy vấn sẽ cần thực hiện kỳ vọng $O(\frac{N}{M})$ lần so sánh.

#### Cài đặt

=== "C++"
    ```cpp
    constexpr int SIZE = 1000000;
    constexpr int M = 999997;
    
    struct HashTable {
      struct Node {
        int next, value, key;
      } data[SIZE];
    
      int head[M], size;
    
      int f(int key) { return (key % M + M) % M; }
    
      int get(int key) {
        for (int p = head[f(key)]; p; p = data[p].next)
          if (data[p].key == key) return data[p].value;
        return -1;
      }
    
      int modify(int key, int value) {
        for (int p = head[f(key)]; p; p = data[p].next)
          if (data[p].key == key) return data[p].value = value;
        return -1;
      }
    
      int add(int key, int value) {
        if (get(key) != -1) return -1;
        data[++size] = Node{head[f(key)], value, key};
        head[f(key)] = size;
        return value;
      }
    };
    ```

=== "Python"
    ```python
    M = 999997
    SIZE = 1000000
    
    
    class Node:
        def __init__(self, next=None, value=None, key=None):
            self.next = next
            self.value = value
            self.key = key
    
    
    data = [Node() for _ in range(SIZE)]
    head = [0] * M
    size = 0
    
    
    def f(key):
        return key % M
    
    
    def get(key):
        p = head[f(key)]
        while p:
            if data[p].key == key:
                return data[p].value
            p = data[p].next
        return -1
    
    
    def modify(key, value):
        p = head[f(key)]
        while p:
            if data[p].key == key:
                data[p].value = value
                return data[p].value
            p = data[p].next
    
    
    def add(key, value):
        global size
        if get(key) != -1:
            return -1
        size = size + 1
        data[size] = Node(head[f(key)], value, key)
        head[f(key)] = size
        return value
    ```

Ở đây cung cấp thêm một template đã được đóng gói sẵn, có thể dùng giống như `map` và khá ngắn gọn:

```cpp
struct hash_map {  // Mẫu bảng băm

  struct data {
    long long u;
    int v, nex;
  };  // Cấu trúc Forward Star

  data e[SZ << 1];  // SZ là const int biểu thị kích thước
  int h[SZ], cnt;

  int hash(long long u) { return (u % SZ + SZ) % SZ; }

  // Lý do sử dụng (u % SZ + SZ) % SZ thay vì u % SZ ở đây là
  // phép toán % trong C++ không thể chuyển số âm thành số dương

  int& operator[](long long u) {
    int hu = hash(u);  // Lấy con trỏ đầu
    for (int i = h[hu]; i; i = e[i].nex)
      if (e[i].u == u) return e[i].v;
    return e[++cnt] = data{u, -1, h[hu]}, h[hu] = cnt, e[cnt].v;
  }

  hash_map() {
    cnt = 0;
    memset(h, 0, sizeof(h));
  }
};
```

Ở đây, hàm hash được thiết kế riêng cho kiểu dữ liệu của khóa và trả về một con trỏ đầu danh sách liên kết để phục vụ truy vấn. Trong template này, chúng ta viết một bảng hash có kiểu cặp khóa-giá trị là `(long long, int)`, và trả về `-1` khi truy vấn khóa không tồn tại. Hàm `hash_map()` dùng để khởi tạo khi khai báo.

### Phương pháp băm đóng

Phương pháp băm đóng (closed hashing) lưu trữ trực tiếp tất cả các bản ghi trong bảng băm; nếu xảy ra xung đột, nó sẽ tiếp tục thăm dò theo một cách nào đó.

Ví dụ như phương pháp thăm dò tuyến tính (linear probing): nếu xảy ra xung đột tại `d`, ta sẽ lần lượt kiểm tra `d + 1`, `d + 2`...

#### Cài đặt

```cpp
constexpr int N = 360007;  // N là số lượng phần tử tối đa có thể lưu trữ

class Hash {
 private:
  int keys[N];
  int values[N];

 public:
  Hash() { memset(values, 0, sizeof(values)); }

  int& operator[](int n) {
    // Trả về một tham chiếu trỏ tới Hash[Key] tương ứng
    // Sửa thành giá trị khác 0, giá trị 0 được coi là rỗng
    int idx = (n % N + N) % N, cnt = 1;
    while (keys[idx] != n && values[idx] != 0) {
      idx = (idx + cnt * cnt) % N;
      cnt += 1;
    }
    keys[idx] = n;
    return values[idx];
  }
};
```

## Bài tập ví dụ

[「JLOI2011」Số không trùng lặp](https://www.luogu.com.cn/problem/P4305)
