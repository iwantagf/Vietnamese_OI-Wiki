author: Ir1d, cjsoft, Lans1ot, JasonkayZK

Lớp (class) là phần mở rộng của cấu trúc (struct), không chỉ có thể chứa các phần tử thành viên mà còn có các hàm thành viên.

Trong lập trình hướng đối tượng (OOP), đối tượng (object) chính là một thể hiện (instance) của lớp, tức là biến.

Trong C++, từ khóa `struct` cũng dùng để định nghĩa lớp; định nghĩa **cấu trúc (struct)** được đề cập ở trên bắt nguồn từ ngôn ngữ C. Vì một số lý do lịch sử, C++ giữ lại và mở rộng `struct`.

## Định nghĩa lớp

Lớp được định nghĩa bằng từ khóa `class` hoặc `struct`, dưới đây lấy `class` làm ví dụ.

```cpp
class ClassName {
  ...
};

// Example:
class Object {
 public:
  int weight;
  int value;
} e[array_length];

const Object a;
Object b, B[array_length];
Object *c;
```

Tương tự như khi dùng `struct`. Ví dụ này định nghĩa một lớp tên là `Object`. Lớp này có hai phần tử thành viên là `weight,value`; và ngay sau dấu `}` sử dụng kiểu này để định nghĩa một mảng `e`.

Cách định nghĩa con trỏ của lớp tương tự như [`struct`](./struct.md).

### Chỉ định truy cập

Khác với ví dụ trong [`struct`](./struct.md), ví dụ này xuất hiện từ khóa `public`, đây thuộc về chỉ định truy cập (access specifier).

-   `public`: các thành viên sau chỉ định truy cập này đều có thể được truy cập công khai, nói đơn giản là dù ở **bên trong lớp** hay **bên ngoài lớp** đều có thể truy cập được.
-   `protected`: các thành viên sau chỉ định truy cập này có thể được truy cập bởi các thành viên **bên trong lớp**, lớp dẫn xuất hoặc bạn (`friend`), nhưng **không thể truy cập** từ bên ngoài lớp.
-   `private`: các thành viên sau chỉ định truy cập này **chỉ** có thể được truy cập bởi các thành viên **bên trong lớp** hoặc thành viên của bạn (`friend`), **không thể** truy cập từ bên ngoài lớp hoặc từ lớp dẫn xuất.

Mọi thành viên của `struct` mặc định là `public`, còn mọi thành viên của `class` mặc định là `private`.

??? note "Khái niệm cơ bản về bạn (`friend`) và lớp dẫn xuất"
    Bạn (`friend`): sử dụng từ khóa `friend` để bổ nghĩa cho một hàm hoặc một lớp nào đó. Điều này cho phép **đối tượng được bổ nghĩa** truy cập vào các thành viên riêng tư (`private`) hoặc được bảo vệ (`protected`) của lớp đó mà không cần trở thành hàm thành viên hay lớp thành viên. Nói đơn giản là chỉ cần mang đánh dấu `friend` của lớp này thì có thể truy cập các phần tử thành viên `private` hoặc `protected`.
    
    Lớp dẫn xuất (`derived class`): C++ cho phép sử dụng một lớp làm **lớp cơ sở** (base class), và thông qua lớp cơ sở **dẫn xuất** ra **lớp dẫn xuất**. Trong đó, lớp dẫn xuất kế thừa các biến thành viên và hàm thành viên trong lớp cơ sở (theo các quy tắc nhất định). Điều này giúp nâng cao khả năng tái sử dụng mã nguồn.
    
    Kế thừa giống như quan hệ "is" (là). Ví dụ: mèo (lớp dẫn xuất) "is" động vật có vú (lớp cơ sở).
    
    Đối với sự khác biệt giữa `private` và `protected` ở trên, có thể hiểu là lớp dẫn xuất có thể truy cập các phần tử `protected` của lớp cơ sở (tương tự với `public`), nhưng không thể truy cập các phần tử `private`.

## Truy cập và sửa đổi giá trị của phần tử thành viên

Cách thức tương tự như [`struct`](./struct.md)

-   Biến sử dụng toán tử `.`.
-   Con trỏ sử dụng toán tử `->`.

## Hàm thành viên

Hàm thành viên là hàm nằm bên trong lớp.

??? note "Ví dụ về các hàm thành viên thường gặp"
    ```cpp
    vector.push_back();
    set.insert();
    queue.empty();
    ```

```cpp
class Class_Name {
  ... type Function_Name(...) { ... }
};

// Example:
class Object {
 public:
  int weight;
  int value;

  void print() {
    cout << weight << endl;
    return;
  }

  void change_w(int);
};

void Object::change_w(int _weight) { weight = _weight; }

Object var;
```

Lớp này có một hàm để in phần tử thành viên của `Object`, và một hàm để thay đổi phần tử thành viên `weight`.

Tương tự như hàm thông thường, hàm thành viên cũng có thể được khai báo trước rồi định nghĩa sau, như ở dòng 14 (phần khai báo) và sau dòng 17 (phần định nghĩa).

Để gọi hàm thành viên `print` của `var`, có thể sử dụng `var.print()`.

### Nạp chồng toán tử

??? note "Nạp chồng là gì"
    C++ cho phép người viết chỉ định các định nghĩa khác nhau cho các hàm hoặc toán tử có cùng tên. Điều này gọi là **nạp chồng** (overload).
    
    Nếu các hàm cùng tên khác nhau từng đôi một ở kiểu tham số, số lượng tham số (một hoặc nhiều yếu tố), thì các hàm cùng tên này được coi là các hàm khác nhau.
    
    Lưu ý: nếu hai hàm cùng tên chỉ khác nhau ở kiểu giá trị trả về thì không thể nạp chồng, lúc này trình biên dịch sẽ từ chối biên dịch!
    
    Nếu khi gọi không gây nhầm lẫn (tức là khi gọi một số hàm cùng tên, không thể xác định duy nhất hàm cần gọi dựa trên kiểu và số lượng tham số truyền vào; thường xảy ra ở các hàm có tham số mặc định), trình biên dịch sẽ dựa vào các tham số được truyền vào lúc gọi để xác định hàm tương ứng.
    
    Quá trình trên được gọi là phân giải nạp chồng (overload resolution).

Nạp chồng toán tử có thể thay thế hàm ở một mức độ nhất định, giúp đơn giản hóa mã nguồn.

Dưới đây là ví dụ về nạp chồng toán tử.

```cpp
class Vector {
 public:
  int x, y;

  Vector() : x(0), y(0) {}

  Vector(int _x, int _y) : x(_x), y(_y) {}

  int operator*(const Vector& other) const { return x * other.x + y * other.y; }

  Vector operator+(const Vector&) const;
  Vector operator-(const Vector&) const;
};

Vector Vector::operator+(const Vector& other) const {
  return Vector(x + other.x, y + other.y);
}

Vector Vector::operator-(const Vector& other) const {
  return Vector(x - other.x, y - other.y);
}

// Về việc dòng 4, 5 gán giá trị cho x, y, cách cài đặt cụ thể xem phần sau.
```

Ví dụ này định nghĩa một lớp vector và nạp chồng các toán tử `* + -`, lần lượt đại diện cho tích vô hướng hai vector, phép cộng vector và phép trừ vector.

Mẫu nạp chồng toán tử nhìn chung có thể chia thành các phần sau.

```text
/* Nạp chồng bên trong định nghĩa lớp */ Kiểu_trả_về operatorKý_hiệu(Tham_số){...}

/* Khai báo trong định nghĩa lớp, định nghĩa bên ngoài */ Kiểu_trả_về Tên_lớp::operatorKý_hiệu(Tham_số){...}
```

Đối với lớp tự định nghĩa, nếu đã nạp chồng một số toán tử (nói chung chỉ cần nạp chồng toán tử so sánh `<`), thì có thể sử dụng các container hoặc thuật toán STL tương ứng, chẳng hạn như [`sort`](../basic/stl-sort.md).

Nếu muốn tìm hiểu thêm, có thể tham khảo mục thứ tư trong phần "Tài liệu tham khảo".

??? note "Các toán tử có thể nạp chồng"
    ```text
    +       -       *       /       %       ^       &
    |       ~       !       =       <       >       +=
    -=      *=      /=      %=      ^=      &=      |=
    <<      >>      >>=     <<=     ==      !=      <=
    >=      &&      ||      ++      --      ,       ->*
    ->      ()      []      new     new []  delete  delete []
    ```

### Thiết lập giá trị ban đầu khi khởi tạo biến

Để thực hiện thao tác này, cần định nghĩa **hàm tạo mặc định** (Default constructor).

```cpp
class ClassName {
  ... ClassName(...)... { ... }
};

// Example:
class Object {
 public:
  int weight;
  int value;

  Object() {
    weight = 0;
    value = 0;
  }
};
```

Ví dụ này định nghĩa hàm tạo mặc định của `Object`, hàm này có thể khởi tạo tất cả các phần tử thành viên về `0` khi chúng ta khởi tạo một biến kiểu `Object`.

Nếu không có hàm tạo tường minh, trình biên dịch sẽ coi lớp đó có một hàm tạo mặc định ngầm định. Nói cách khác, nếu không định nghĩa bất kỳ hàm tạo nào, trình biên dịch sẽ tự động sinh ra một hàm tạo mặc định và khởi tạo theo kiểu của các phần tử thành viên (giống như khi định nghĩa biến kiểu dựng sẵn).

Trong trường hợp này, các phần tử thành viên đều chưa được khởi tạo; kết quả của việc truy cập biến chưa khởi tạo là không xác định (tức là không biết sẽ trả về giá trị gì).

Nếu cần tùy chỉnh giá trị khởi tạo, có thể định nghĩa thêm (hoặc nạp chồng) hàm tạo.

??? note "Về việc định nghĩa (hoặc nạp chồng) hàm tạo"
    Nhìn chung, hàm tạo mặc định không nhận tham số, điểm này phân biệt với hàm tạo thông thường. Định nghĩa của hàm tạo và hàm tạo mặc định khá giống nhau, chỉ khác ở số lượng tham số.
    
    Hàm tạo có thể được nạp chồng (tất nhiên lần đầu gọi là định nghĩa). Lưu ý rằng nếu đã định nghĩa hàm tạo, trình biên dịch sẽ không tự động sinh ra hàm tạo mặc định không tham số nữa. Điều này có thể khiến việc cố gắng tạo biến theo cách mặc định (tức không truyền tham số khởi tạo) bị lỗi biên dịch.

Từ chuẩn C++11 trở lên có thể dùng `{}` để khởi tạo biến.

??? note "Về `{}`"
    Khi khởi tạo bằng `{}`, đối tượng đại diện nhẹ `std::initializer_list` sẽ được sử dụng.
    
    Các bước khởi tạo đại khái như sau
    
    1.  Thử tìm hàm tạo mặc định có `std::initializer_list` trong tham số; nếu có thì gọi nó (sau khi gọi xong sẽ không tìm tiếp nữa, tương tự bên dưới).
    2.  Thử điền các phần tử trong `{}` vào các tham số hàm tạo khác; nếu có thể điền đầy đủ theo đúng thứ tự (tính cả tham số mặc định) thì gọi hàm tạo đó.
    3.  Nếu không có phần tử thành viên `private`, thử lần lượt gán giá trị từ **bên ngoài lớp** theo thứ tự định nghĩa phần tử hoặc thứ tự chỉ số.
    
    *Quá trình trên chỉ là phiên bản rút gọn của quá trình đầy đủ, nội dung chi tiết xem "Tài liệu tham khảo 9"*

```cpp
class Object {
 public:
  int weight;
  int value;

  Object() {
    weight = 0;
    value = 0;
  }

  Object(int _weight, int _value) {
    weight = _weight;
    value = _value;
  }

  // the same as
  // Object(int _weight,int _value):weight(_weight),value(_value) {}
};

// the same as
// Object::Object(int _weight,int _value){
//   weight = _weight;
//   value = _value;
// }
//}

Object A;        // ok
Object B(1, 2);  // ok
Object C{1, 2};  // ok,(C++11)
```

??? note "Về chuyển đổi kiểu ngầm định"
    Đôi khi ta có thể viết đoạn mã như sau
    
    ```cpp
    class Node {
     public:
      int var;
    
      Node(int _var) : var(_var) {}
    };
    
    Node a = 1;
    ```
    
    Nhìn có vẻ phi logic: kiểu `int` dường như không thể chuyển đổi thành kiểu `Node`, nhưng trình biên dịch lại không báo lỗi.
    
    Nguyên nhân là khi gán, trình biên dịch sẽ gọi `Node::Node(int)` với tham số `1` trước, sau đó gọi hàm sao chép mặc định để gán.
    
    Tuy nhiên trong đa số trường hợp, người viết muốn trình biên dịch báo lỗi. Lúc này có thể thêm từ khóa `explicit` trước hàm tạo để yêu cầu gọi tường minh.
    
    ```cpp
    class Node {
     public:
      int var;
    
      explicit Node(int _var) : var(_var) {}
    };
    ```
    
    Nghĩa là `Node a = 1` sẽ báo lỗi, nhưng `Node a = Node(1)` thì không. Vì câu lệnh sau đã gọi tường minh hàm tạo. Tất nhiên đa số mọi người sẽ không viết kiểu thứ hai, nhưng ví dụ này đủ để minh họa tác dụng của `explicit`.
    
    *Tuy nhiên trong lập trình thi đấu thuật toán, để tránh tình huống như vậy, cách thường dùng là "tăng cường mức độ chuẩn mực của mã nguồn", phòng tránh ngay từ đầu*

### Hủy bỏ

Đây là vấn đề không thể tránh khỏi. Mỗi biến đều sẽ bị hủy khi kết thúc phạm vi hoạt động (scope).

Nhưng khi con trỏ trỏ tới vùng nhớ cấp phát động bị hủy, vùng nhớ mà nó trỏ tới sẽ không tự động được giải phóng mà cần phải giải phóng thủ công.

Nếu phần tử thành viên của struct có chứa con trỏ, cũng sẽ gặp vấn đề này. Cần dùng đến hàm hủy để giải phóng bộ nhớ động một cách thủ công.

Khi hủy biến đó, **hàm hủy** (Destructor) sẽ được gọi. Cách viết tương tự như hàm tạo, nhưng cần thêm dấu `~` ở phía trước

*Hàm hủy được định nghĩa mặc định thường đã đủ dùng cho lập trình thi đấu thuật toán; thông thường chúng ta chỉ viết lại hàm hủy khi phần tử thành viên có chứa con trỏ.*

```cpp
class Object {
 public:
  int weight;
  int value;
  int* ned;

  Object() {
    weight = 0;
    value = 0;
  }

  ~Object() { delete ned; }
};
```

### Gán giá trị cho biến lớp

Trong trường hợp mặc định, phép gán sẽ thực hiện theo quy tắc gán từng phần tử thành viên tương ứng. Cũng có thể dùng `Tên_lớp()` hoặc `Tên_lớp{}` để tạo biến tạm thời, rồi dùng nó để gán.

Cách đầu chỉ gọi hàm tạo sao chép (copy constructor), còn cách sau sẽ gọi hàm tạo mặc định trước khi gọi hàm tạo sao chép.

Ngoài ra, phép gán mặc định sẽ thực hiện **sao chép nông** (shallow copy) đối với từng phần tử tương ứng; nếu trong các phần tử thành viên có con trỏ, thì sau khi gán xong, con trỏ thành viên của hai biến sẽ có cùng một địa chỉ.

```cpp
// A, tmp1, tmp2, tmp3 có kiểu Object
tmp1 = A;
tmp2 = Object(...);
tmp3 = {...};
```

Nếu cần giải quyết vấn đề con trỏ hoặc thực hiện nhiều thao tác hơn, cần nạp chồng các hàm tạo tương ứng.

*Để biết thêm nội dung về hàm tạo (constructor), tham khảo mục thứ sáu trong phần "Tài liệu tham khảo".*

## Tài liệu tham khảo

1.  [cppreference class](https://zh.cppreference.com/w/cpp/language/class)
2.  [cppreference access](https://zh.cppreference.com/w/cpp/language/access)
3.  [cppreference default\_constructor](https://zh.cppreference.com/w/cpp/language/default_constructor)
4.  [cppreference operator](https://zh.cppreference.com/w/cpp/language/operators)
5.  [cplusplus Data structures](http://www.cplusplus.com/doc/tutorial/structures/)
6.  [cplusplus Special members](http://www.cplusplus.com/doc/tutorial/classes2/)
7.  [C++11 FAQ](http://www.stroustrup.com/C++11FAQ.html)
8.  [cppreference Friendship and inheritance](http://www.cplusplus.com/doc/tutorial/inheritance/)
9.  [cppreference value initialization](https://zh.cppreference.com/w/cpp/language/value_initialization)
