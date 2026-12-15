## Giới thiệu về Java

Java là một ngôn ngữ lập trình máy tính được sử dụng rộng rãi, sở hữu các đặc tính **đa nền tảng**, **hướng đối tượng** và **lập trình tổng quát (generic programming)**, được ứng dụng phổ biến trong phát triển ứng dụng Web doanh nghiệp và phát triển ứng dụng di động.

## Cài đặt môi trường

Xem thêm tại [JDK](../tools/compiler.md#jdk).

## Cú pháp cơ bản

### Hàm main

Tương tự như ngôn ngữ C/C++, Java cần một hàm (trong lập trình hướng đối tượng gọi là phương thức) làm điểm bắt đầu thực thi chương trình.

Cú pháp hàm main của Java là cố định, có dạng như sau:

```java
class Test {
    public static void main(String[] args) {
        // Mã nguồn của chương trình
    }
}
```

Các chương trình Java đã đóng gói (thường có tên là `*.jar`) có thể chứa nhiều hàm tương tự, nhưng khi chạy chỉ thực thi một trong số đó, được chỉ định bởi tệp `Manifest` của `Jar`. Trong các kỳ thi OI thường không cần dùng đến kiến thức này.

### Chú thích

Giống như C/C++, Java sử dụng `//` và `/* */` để chú thích tương ứng cho một dòng và nhiều dòng.

### Kiểu dữ liệu cơ bản

| Tên kiểu |                  Ý nghĩa                  |
| :------: | :---------------------------------------: |
| boolean  |           Kiểu logic (Boolean)            |
|   byte   |                 Kiểu byte                 |
|   char   |                Kiểu ký tự                 |
|  double  | Số thực dấu phẩy động độ chính xác kép    |
|  float   | Số thực dấu phẩy động độ chính xác đơn    |
|   int    |              Kiểu số nguyên               |
|   long   |            Kiểu số nguyên dài             |
|  short   |            Kiểu số nguyên ngắn            |
|   null   |                Rỗng (null)                |

### Khai báo biến

```java
int a = 12; // Đặt a là kiểu số nguyên và gán giá trị 12 cho a
String str = "Hello, OI-wiki"; // Khai báo biến chuỗi str
char ch = 'W';
double PI = 3.1415926;
```

### Từ khóa final

`final` biểu thị kết quả cuối cùng, không thể thay đổi; biến được khai báo với `final` chỉ có thể gán giá trị một lần và không thể thay đổi sau khi đã gán.

```java
final double PI = 3.1415926;
```

### Mảng

```java
// Mảng kiểu số nguyên gồm 10 phần tử
// Cú pháp là: Kiểu_dữ_liệu[] Tên_biến = new Kiểu_dữ_liệu[Kích_thước_mảng]
int[] ary = new int[10];
```

### String { #chuỗi-string }

-   Kiểu String là một lớp (class) được tích hợp sẵn trong Java.

```java
// Cách đơn giản nhất để khởi tạo một biến chuỗi như sau
String a = "Hello";

// Cũng có thể sử dụng mảng ký tự để khởi tạo một biến chuỗi
char[] stringArray = { 'H', 'e', 'l', 'l', 'o' };
String s = new String(stringArray);
```

### Gói (Package) và nhập gói (Import)

Các lớp (`Class`) trong Java đều được đặt trong từng gói (`package`). Trong cùng một gói không được phép có các lớp trùng tên. Dòng đầu tiên của lớp thường phải khai báo gói mà nó thuộc về. Ví dụ:

```java
package org.oi-wiki.tutorial;
```

Quy tắc đặt tên gói thường là: `ten_mien_cap_cao_cua_chu_so_huu.ten_mien_cap_hai_cua_chu_so_huu.ten_du_an`.

Dùng từ khóa `import` để nhập các lớp nằm ngoài gói của lớp hiện tại. Ví dụ lớp `Scanner` sẽ dùng dưới đây:

```java
import java.util.Scanner;
```

Để nhập toàn bộ các lớp trong một gói nào đó, chỉ cần thay tên lớp trước dấu chấm phẩy ở cuối câu lệnh này thành `*`.

### Nhập dữ liệu

Có thể dùng lớp `Scanner` để xử lý dữ liệu nhập từ dòng lệnh.

```java
package org.oiwiki.tutorial;

import java.util.Scanner;

class Test {
    public static void main(String[] args) {
        Scanner scan = new Scanner(System.in); // System.in là luồng nhập chuẩn
        int a = scan.nextInt();
        double b = scan.nextDouble();
        String c = scan.nextLine();
    }
}
```

### Xuất dữ liệu

Có thể xuất biến theo định dạng.

| Ký hiệu |    Ý nghĩa     |
| :-----: | :------------: |
|  `%f`   |  Kiểu số thực  |
|  `%s`   |   Kiểu string   |
|  `%d`   | Kiểu số nguyên |
|  `%c`   |   Kiểu ký tự   |

```java
class Test {
    public static void main(String[] args) {
        int a = 12;
        char b = 'A';
        double s = 3.14;
        String str = "Hello world";
        System.out.printf("%f\n", s);
        System.out.printf("%d\n", a);
        System.out.printf("%c\n", b);
        System.out.printf("%s\n", str);
    }
}
```

### Câu lệnh điều khiển

Các câu lệnh điều khiển luồng của Java cơ bản giống với C++.

#### Rẽ nhánh

-   if

```java
class Test {
    public static void main(String[] args) {
        if ( /* Điều kiện kiểm tra */ ){
            // Thực thi đoạn mã bên trong đây khi điều kiện đúng
        }
    }
}
```

-   if...else

```java
class Test {
    public static void main(String[] args) {
        if ( /* Điều kiện kiểm tra */ ) {
            // Thực thi đoạn mã bên trong đây khi điều kiện đúng
        } else {
            // Thực thi đoạn mã bên trong đây khi điều kiện sai
        }
    }
}
```

-   if...else if...else

```java
class Test {
    public static void main(String[] args) {
        if ( /* Điều kiện kiểm tra */ ) {
            // Thực thi đoạn mã bên trong đây khi điều kiện đúng
        } else if ( /* Điều kiện kiểm tra 2 */ ) {
            // Thực thi đoạn mã bên trong đây khi điều kiện 2 đúng
        } else {
          // Thực thi đoạn mã bên trong đây khi các điều kiện trên đều sai
        }
    }
}
```

-   switch...case

```java
class Test {
    public static void main(String[] args) {
        switch ( /* Biểu thức */ ){
          case /* Giá trị 1 */:
              // Thực thi đoạn mã này khi giá trị của biểu thức khớp với Giá trị 1
              break; // Nếu không thêm câu lệnh break, chương trình sẽ thực thi tuần tự xuống dưới cho đến khi gặp break
          case /* Giá trị 2 */:
              // Thực thi đoạn mã này khi giá trị của biểu thức khớp với Giá trị 2
              break;
          default:
              // Thực thi đoạn mã bên trong đây khi biểu thức không khớp với bất kỳ giá trị nào được liệt kê ở trên
        }
    }
}
```

#### Vòng lặp

-   for

Từ khóa `for` có hai cách sử dụng, trong đó cách đầu tiên là vòng lặp `for` thông thường, có dạng như sau:

```java
class Test {
    public static void main(String[] args) {
        for ( /* Khởi tạo */; /* Điều kiện kiểm tra vòng lặp */; /* Bước thực thi sau mỗi lần lặp */ ) {
            // Thực thi đoạn mã trong thân vòng lặp khi điều kiện lặp đúng
        }
    }
}
```

Cách thứ hai tương tự như `foreach` trong C++, dùng để duyệt qua dữ liệu trong mảng hoặc tập hợp, tương đương với việc ẩn đi biến lặp trong cách đầu tiên, có dạng như sau:

```java
class Test {
    public static void main(String[] args) {
        for ( /* Kiểu_phần_tử X */ /* Tên_phần_tử Y */ : /* Tập_hợp Z */ ) {
            // Ở mỗi lần lặp của khối lệnh này, phần tử Y lần lượt là một phần tử trong tập hợp Z.
        }
    }
}
```

-   while

```java
class Test {
    public static void main(String[] args) {
        while ( /* Điều kiện kiểm tra */ ) {
            // Thực thi đoạn mã trong thân vòng lặp khi điều kiện đúng
        }
    }
}
```

-   do...while

```java
class Test {
    public static void main(String[] args) {
        do {
          // Đoạn mã cần thực thi
        } while ( /* Điều kiện kiểm tra vòng lặp */ );
    }
}
```

## Lưu ý

### Tên lớp khớp với tên tệp

Khi tạo chương trình nguồn Java, tên lớp và tên tệp phải trùng nhau thì mới có thể biên dịch thành công, nếu không trình biên dịch sẽ báo lỗi không tìm thấy lớp. Thông thường tên tệp này sẽ được chỉ định cụ thể trên từng hệ thống OJ.

Ví dụ:

`Add.java`

```java
class Add {
    public static void main(String[] args) {
        // ...
    }
}
```

Trong tệp này cần lấy `Add` làm tên lớp thì mới biên dịch thành công.
