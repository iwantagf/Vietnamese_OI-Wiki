## `set`

`set` là một container liên kết chứa tập hợp các đối tượng kiểu khóa đã được sắp xếp, với độ phức tạp tìm kiếm, xóa và chèn là logarit. Bên trong `set` thường được cài đặt bằng [Cây đỏ đen](../../ds/rbtree.md). Đặc tính của [cây nhị phân cân bằng](../../ds/bst.md) khiến `set` rất phù hợp để xử lý các tình huống cần đồng thời tìm kiếm, chèn và xóa.

Tương tự như tập hợp trong toán học, trong `set` sẽ không xuất hiện các phần tử có giá trị giống nhau. Nếu cần một tập hợp cho phép các phần tử trùng nhau, ta cần sử dụng `multiset`. Cách sử dụng của `multiset` về cơ bản giống với `set`.

### Thao tác chèn và xóa

-   `insert(x)`: Khi trong container chưa có phần tử tương đương, chèn phần tử `x` vào `set`.
-   `erase(x)`: Xóa **tất cả** các phần tử có giá trị bằng `x`, trả về số lượng phần tử đã xóa.
-   `erase(pos)`: Xóa phần tử tại iterator `pos`, yêu cầu iterator phải hợp lệ.
-   `erase(first,last)`: Xóa tất cả các phần tử có iterator nằm trong khoảng $[first,last)$.
-   `clear()`: Làm rỗng `set`.

???+ note "Giá trị trả về của hàm insert"
    Kiểu giá trị trả về của hàm `insert` là `pair<iterator, bool>`, trong đó `iterator` là con trỏ trỏ tới phần tử được chèn (nếu trong container đã có phần tử có giá trị bằng nó, thì trỏ tới phần tử đó), còn `bool` biểu thị việc chèn có thành công hay không. Do các phần tử trong `set` có tính duy nhất, nên nếu trong `set` đã có phần tử có giá trị bằng nó, việc chèn sẽ thất bại và trả về `false`, ngược lại chèn thành công và trả về `true`; hàm `insert` trong `map` cũng tương tự như vậy.

### Iterator

`set` cung cấp các loại iterator sau:

1.  `begin()/cbegin()`   
    Trả về iterator trỏ tới phần tử đầu tiên, trong đó `*begin = front`.
2.  `end()/cend()`   
    Trả về iterator trỏ tới vị trí đánh dấu cuối mảng, lưu ý là vị trí này không chứa phần tử nào.
3.  `rbegin()/crbegin()`   
    Trả về iterator ngược trỏ tới phần tử đầu tiên của mảng đảo ngược, có thể hiểu là phần tử cuối cùng của container xuôi.
4.  `rend()/crend()`   
    Trả về iterator trỏ tới vị trí ngay sau phần tử cuối cùng của mảng đảo ngược, tương ứng với vị trí ngay trước phần tử đầu tiên của container, không chứa phần tử nào.

Trong các iterator liệt kê ở trên, những iterator có chứa chữ cái `c` là iterator chỉ đọc (const iterator), bạn không thể sửa đổi giá trị phần tử trong `set` thông qua iterator chỉ đọc. Nếu bản thân một `set` là chỉ đọc (const), thì iterator thông thường và iterator chỉ đọc của nó hoàn toàn tương đương nhau. Iterator chỉ đọc được hỗ trợ từ C++11 trở đi.

### Thao tác tìm kiếm

-   `count(x)`: Trả về số lượng phần tử có khóa là `x` trong `set`.
-   `find(x)`: Nếu trong `set` tồn tại phần tử có khóa là `x` sẽ trả về iterator của phần tử đó, ngược lại trả về `end()`.
-   `lower_bound(x)`: Trả về iterator trỏ tới phần tử đầu tiên không nhỏ hơn khóa đã cho. Nếu không tồn tại phần tử như vậy, trả về `end()`.
-   `upper_bound(x)`: Trả về iterator trỏ tới phần tử đầu tiên lớn hơn khóa đã cho. Nếu không tồn tại phần tử như vậy, trả về `end()`.
-   `empty()`: Trả về container có rỗng hay không.
-   `size()`: Trả về số lượng phần tử trong container.

???+ warning "Độ phức tạp thời gian của `lower_bound` và `upper_bound`"
    `lower_bound` và `upper_bound` tích hợp sẵn của `set` có độ phức tạp thời gian là $O(\log n)$.
    
    Tuy nhiên, nếu sử dụng hàm `lower_bound` và `upper_bound` trong thư viện `algorithm` để truy vấn phần tử trong `set`, độ phức tạp thời gian sẽ là $O(n)$.

???+ warning "Độ phức tạp thời gian của `nth_element`"
    `set` không cung cấp sẵn `nth_element`. Việc sử dụng `nth_element` trong thư viện `algorithm` để tìm phần tử lớn thứ $k$ có độ phức tạp thời gian là $O(n)$.
    
    Nếu cần cài đặt chức năng tìm phần tử lớn thứ $k$ trong $O(\log n)$ của cây nhị phân cân bằng, bạn cần tự viết tay cây nhị phân cân bằng hoặc Cây phân đoạn trọng số (Weight Segment Tree), hoặc chọn sử dụng cây nhị phân cân bằng trong thư viện `pb_ds`.

### Ví dụ sử dụng

#### Sử dụng `set` trong thuật toán Tham lam

Thuật toán tham lam thường xuyên cần **tìm và xóa phần tử nhỏ nhất lớn hơn hoặc bằng một giá trị nào đó**. Thao tác này có thể dễ dàng thực hiện bằng `set`.

```cpp
// Các phần tử hiện có thể sử dụng
set<int> available;
// Giá trị cần lớn hơn hoặc bằng
int x;

// Tìm phần tử nhỏ nhất lớn hơn hoặc bằng x
set<int>::iterator it = available.lower_bound(x);
if (it == available.end()) {
  // Không tồn tại phần tử như vậy, thực hiện thao tác tương ứng...
} else {
  // Đã tìm thấy phần tử như vậy, xóa nó khỏi tập phần tử hiện có
  available.erase(it);
  // Thực hiện thao tác tương ứng...
}
```

## `map`

`map` là container chứa các cặp khóa-giá trị có thứ tự, khóa của các phần tử là duy nhất. Các thao tác tìm kiếm, xóa và chèn có độ phức tạp logarit. `map` thường được cài đặt dưới dạng [Cây đỏ đen](../../ds/rbtree.md).

Hãy hình dung tình huống sau: hiện tại cần lưu trữ một số cặp khóa-giá trị, ví dụ như lưu điểm số tương ứng với tên học sinh: `Tom 0`, `Bob 100`, `Alan 100`. Nhưng chỉ số của mảng chỉ có thể là số nguyên không âm, không thể dùng tên làm chỉ số để lưu trữ, lúc này cách đơn giản nhất là sử dụng `map` trong STL.

`map` đã nạp chồng toán tử `operator[]`, có thể dùng bất kỳ kiểu dữ liệu nào đã định nghĩa `operator <` làm chỉ số (trong `map` gọi là `key`, tức là khóa chỉ mục):

```cpp
map<Key, T> yourMap;
```

Trong đó, `Key` là kiểu của khóa, `T` là kiểu của giá trị. Dưới đây là ví dụ sử dụng `map`:

```cpp
map<string, int> mp;
```

Trong `map` sẽ không tồn tại các phần tử có khóa giống nhau, còn `multimap` cho phép nhiều phần tử có cùng một khóa. Cách dùng của `multimap` về cơ bản giống với `map`.

??? warning "Warning"
    Chính vì đặc điểm `multimap` cho phép nhiều phần tử có cùng một khóa, nên `multimap` không cung cấp phương thức truy cập giá trị tương ứng thông qua khóa.

### Thao tác chèn và xóa

-   Có thể truy vấn hoặc chèn trực tiếp thông qua chỉ số. Ví dụ: `mp["Alan"]=100`.
-   Chèn một giá trị kiểu `pair<Key, T>` vào `map` để thêm phần tử, ví dụ: `mp.insert(pair<string,int>("Alan",100));`.
-   Hàm `erase(key)` sẽ xóa **tất cả** các phần tử có khóa là `key`. Giá trị trả về là số lượng phần tử đã xóa.
-   `erase(pos)`: Xóa phần tử tại iterator `pos`, yêu cầu iterator phải hợp lệ.
-   `erase(first,last)`: Xóa tất cả các phần tử có iterator nằm trong khoảng $[first,last)$.
-   Hàm `clear()` sẽ làm rỗng toàn bộ container.

???+ note "Lưu ý khi truy cập bằng chỉ số"
    Khi truy cập một phần tử nào đó trong `map` bằng chỉ số, nếu trong `map` chưa tồn tại phần tử có khóa tương ứng, nó sẽ tự động chèn một phần tử mới vào `map` và đặt giá trị của phần tử đó thành giá trị mặc định (đối với số nguyên, giá trị là 0; đối với kiểu dữ liệu có hàm khởi tạo mặc định, sẽ gọi hàm khởi tạo mặc định để khởi tạo).
    
    Khi thao tác truy cập bằng chỉ số diễn ra quá thường xuyên, trong container sẽ xuất hiện rất nhiều phần tử vô nghĩa, làm ảnh hưởng đến hiệu năng của `map`. Vì vậy thông thường nên ưu tiên dùng hàm `find()` để tìm kiếm phần tử có khóa cụ thể.

### Thao tác truy vấn

-   `count(x)`: Trả về số lượng phần tử có khóa là `x` trong container. Độ phức tạp là $O(\log(size)+ans)$ (độ phức tạp logarit theo kích thước container, cộng với số lượng phần tử khớp).
-   `find(x)`: Nếu trong container tồn tại phần tử có khóa là `x`, sẽ trả về iterator của phần tử đó; ngược lại trả về `end()`.
-   `lower_bound(x)`: Trả về iterator trỏ tới phần tử đầu tiên không nhỏ hơn khóa đã cho.
-   `upper_bound(x)`: Trả về iterator trỏ tới phần tử đầu tiên lớn hơn khóa đã cho. Nếu tất cả các phần tử trong container đều nhỏ hơn hoặc bằng khóa đã cho, trả về `end()`.
-   `empty()`: Trả về container có rỗng hay không.
-   `size()`: Trả về số lượng phần tử trong container.

### Ví dụ sử dụng

#### Sử dụng `map` để lưu trữ trạng thái phức tạp

Trong quá trình tìm kiếm, đôi khi chúng ta cần lưu trữ một số trạng thái khá phức tạp (như tọa độ, các giá trị không thể rời rạc hóa, chuỗi ký tự, v.v.) cùng với đáp án liên quan đến chúng (như số bước tối thiểu để đạt tới trạng thái này). `map` có thể dùng để thực hiện chức năng này. Trong đó, khóa là trạng thái, còn giá trị là đáp án tương ứng. Ví dụ dưới đây minh họa cách sử dụng `map` để lưu trữ trạng thái được biểu diễn bằng `string`.

```cpp
// Lưu trữ trạng thái và đáp án tương ứng
map<string, int> record;

// Trạng thái mới tìm được và đáp án tương ứng
string status;
int ans;
// Tìm xem trạng thái tương ứng đã xuất hiện hay chưa
map<string, int>::iterator it = record.find(status);
if (it == record.end()) {
  // Chưa từng duyệt qua trạng thái này, thêm nó vào bản ghi trạng thái
  record[status] = ans;
  // Thực hiện thao tác tương ứng...
} else {
  // Đã từng duyệt qua trạng thái này, thực hiện thao tác tương ứng...
}
```

## Duyệt container

Có thể sử dụng iterator để duyệt qua tất cả các phần tử của container liên kết.

```cpp
set<int> s;
using si = set<int>::iterator;
for (si it = s.begin(); it != s.end(); it++) cout << *it << endl;
```

Lưu ý, sau khi giải tham chiếu (dereference) iterator của `map`, ta sẽ nhận được cặp khóa-giá trị có kiểu `pair<Key, T>`.

Trong C++11, việc sử dụng vòng lặp range-based `for` sẽ giúp mã nguồn ngắn gọn hơn rất nhiều:

```cpp
set<int> s;
for (auto x : s) cout << x << endl;
```

Đối với mọi container liên kết, độ phức tạp thời gian khi dùng iterator để duyệt toàn bộ container đều là $O(n)$.

## Tùy chỉnh cách so sánh

Trong trường hợp mặc định, hàm so sánh của `set` là `<` (nếu không phải kiểu dữ liệu cơ bản thì cần [nạp chồng toán tử `<`](../op-overload.md#toán-tử-so-sánh)). Tuy nhiên, trong một số trường hợp đặc biệt, chúng ta muốn tùy chỉnh cách so sánh bên trong `set`.

Lúc này ta có thể truyền vào bộ so sánh (comparator) tùy chỉnh.

Cụ thể, ta cần định nghĩa một lớp (class/struct), và trong lớp đó [nạp chồng toán tử `()`](../op-overload.md#toán-tử-gọi-hàm).

Ví dụ, nếu muốn duy trì một `set` lưu trữ số nguyên sao cho giá trị lớn hơn đứng trước, ta có thể cài đặt như sau:

```cpp
struct cmp {
  bool operator()(int a, int b) const { return a > b; }
};

set<int, cmp> s;
```

Đối với các container liên kết khác, ta cũng có thể tùy chỉnh cách so sánh theo phương pháp tương tự, không trình bày lại ở đây.
