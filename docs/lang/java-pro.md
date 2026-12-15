???+ warning "Lưu ý"
    Các nội dung dưới đây đều được viết dựa trên phiên bản Java JDK 8, không loại trừ khả năng có một số thay đổi ở các phiên bản cao hơn.

## Nhập xuất tốc độ cao hơn

`Scanner` và `System.out.print` hoạt động khá tốt ở giai đoạn ban đầu, nhưng hiệu năng sẽ giảm đi khi xử lý đầu vào lớn hơn, do đó cần tăng tốc độ IO.

### Sử dụng Kattio + StringTokenizer làm đầu vào

Một trong những phương pháp phổ biến nhất là sử dụng [Kattio.java](https://github.com/Kattis/kattio/blob/master/Kattio.java) từ Kattis để tăng hiệu năng IO.[^ref1] Phương pháp này đóng gói `StringTokenizer` và `PrintWriter` trong cùng một lớp để tiện sử dụng. Khi giải bài (nếu kỳ thi/ban tổ chức cho phép), bạn có thể sử dụng trực tiếp mẫu này.

Dưới đây là mẫu IO nên đưa vào mã nguồn. Do Kattio gốc của Kattis chứa một số tính năng ít dùng, mẫu dưới đây đã được điều chỉnh lại một chút (Kattio gốc sử dụng giấy phép MIT).

```java
class Kattio extends PrintWriter {
    private BufferedReader r;
    private StringTokenizer st;
    // IO chuẩn
    public Kattio() { this(System.in, System.out); }
    public Kattio(InputStream i, OutputStream o) {
        super(o);
        r = new BufferedReader(new InputStreamReader(i));
    }
    // IO tệp tin
    public Kattio(String input, String output) throws IOException {
        super(output);
        r = new BufferedReader(new FileReader(input));
    }
    // Trả về null khi không còn đầu vào nào khác
    public String next() {
        try {
            while (st == null || !st.hasMoreTokens())
                st = new StringTokenizer(r.readLine());
            return st.nextToken();
        } catch (Exception e) {}
        return null;
    }
    public int nextInt() { return Integer.parseInt(next()); }
    public double nextDouble() { return Double.parseDouble(next()); }
    public long nextLong() { return Long.parseLong(next()); }
}
```

Đoạn mã dưới đây minh họa đơn giản cách sử dụng Kattio:

```java
class Test {
    public static void main(String[] args) {
        Kattio io = new Kattio();
        // Nhập chuỗi
        String str = io.next();
        // Nhập int
        int num = io.nextInt();
        // Xuất dữ liệu
        io.println("Result");
        // Hãy đảm bảo đóng luồng IO để chắc chắn đầu ra được ghi chính xác
        io.close();
    }
}
```

### Sử dụng StreamTokenizer làm đầu vào

Trong một số trường hợp, việc sử dụng `StringTokenizer` sẽ dẫn đến MLE (Memory Limit Exceeded, vượt quá giới hạn bộ nhớ), khi đó chúng ta cần sử dụng `StreamTokenizer` làm đầu vào.

```java
import java.io.*;
public class Main {
    // Mã IO
    public static StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in), 32768));
    public static PrintWriter out = new PrintWriter(new OutputStreamWriter(System.out));
    public static double nextDouble() throws IOException { in.nextToken(); return in.nval; }
    public static float nextFloat() throws IOException { in.nextToken(); return (float)in.nval; }
    public static int nextInt() throws IOException { in.nextToken(); return (int)in.nval; }
    public static String next() throws IOException { in.nextToken(); return in.sval; }
    public static long nextLong() throws Exception { in.nextToken(); return (long)in.nval;}
    
    // Ví dụ sử dụng
    public static void main(String[] args) throws Exception {
        int n = nextInt();
        out.println(n);
        out.close();
    }
}
```

### Phân tích và so sánh giữa phương pháp Kattio + StringTokenizer và phương pháp StreamTokenizer

1.  `StreamTokenizer` sử dụng ít bộ nhớ hơn so với `StringTokenizer`. Khi lời giải chuẩn Java bị MLE, bạn có thể thử dùng `StreamTokenizer`, nhưng `StreamTokenizer` sẽ bị mất độ chính xác và gặp sự cố khi đọc một số loại dữ liệu;
    -   Trong mã nguồn của `StreamTokenizer` có thuộc tính `Type`, `Type` này quyết định kiểu dữ liệu dựa trên nội dung đầu vào. Nếu đầu vào là string **bắt đầu bằng chữ số** như `123oi`, nó sẽ ép kiểu thành `double`, do đó khi đọc kiểu `String` bằng kiểu `double` sẽ ném ra ngoại lệ;
    -   `StreamTokenizer` sẽ bị mất độ chính xác khi đọc các số lớn hơn `1e14`;
2.  Khi sử dụng `PrintWriter`, cần đóng luồng xuất bằng `close()` trước khi chương trình kết thúc, hoặc dùng `flush()` để xả bộ đệm khi cần xuất dữ liệu, nếu không nội dung sẽ không được ghi ra console/tệp tin.
3.  `Kattio` kế thừa từ lớp `PrintWriter`, đối tượng của nó có đầy đủ chức năng của `PrintWriter`, do đó có thể gọi trực tiếp các hàm của lớp `PrintWriter` để xuất dữ liệu, đồng thời giữ `StringTokenizer` làm biến thành viên để xử lý. Trong khi đó, lớp `Main` ở cách thứ hai dùng cả `StreamTokenizer` và `PrintWriter` làm biến thành viên nên cách sử dụng hơi khác một chút.

Tóm lại, trong hầu hết các trường hợp, việc sử dụng `StringTokenizer` ưu việt hơn `StreamTokenizer`. Trong các tình huống MLE khắc nghiệt, có thể thử dùng `StreamTokenizer`, tuy nhiên `StreamTokenizer` bất lực với các dữ liệu vượt quá phạm vi `int`.

## BigInteger và Số học

`BigInteger` là lớp tính toán số lớn (độ chính xác cao) do Java cung cấp, thuận tiện để giải quyết các bài toán số lớn.

### Khởi tạo

Có hai cách khởi tạo `BigInteger` thường dùng như sau:

```java
import java.io.PrintWriter;
import java.math.BigInteger;

class Main {
    static PrintWriter out = new PrintWriter(System.out);
    public static void main(String[] args) {
        BigInteger a = new BigInteger("12345678910");  // Tạo đối tượng BigInteger từ chuỗi ở hệ thập phân
        out.println(a);  // Giá trị của a là 12345678910 
        BigInteger b = new BigInteger("1E", 16);  // Tạo đối tượng BigInteger từ chuỗi ở hệ cơ số chỉ định
        out.println(b);  // Giá trị của b là 30 
        out.close();
    }
}

```

### Các phép toán cơ bản

Dưới đây đều dùng `this` để thay thế cho `BigInteger` hiện tại:

|           Tên hàm           |                                     Chức năng                                    |
| :-------------------------: | :------------------------------------------------------------------------------: |
|           `abs()`           |                        Trả về giá trị tuyệt đối của `this`                       |
|          `negate()`         |                             Trả về số đối của `this`                             |
|    `add(BigInteger val)`    |                          Trả về tổng của `this` và `val`                         |
|  `subtract(BigInteger val)` |                          Trả về hiệu của `this` và `val`                         |
|  `multiply(BigInteger val)` |                          Trả về tích của `this` và `val`                         |
|   `divide(BigInteger val)`  |                         Trả về thương của `this` và `val`                        |
| `remainder(BigInteger val)` |                      Trả về số dư khi chia `this` cho `val`                      |
|    `mod(BigInteger val)`    |                        Trả về giá trị `this` modulo `val`                        |
|        `pow(int val)`       |                              Trả về `this` mũ `val`                              |
|    `and(BigInteger val)`    |                   Trả về phép AND từng bit của `this` và `val`                   |
|     `or(BigInteger val)`    |                    Trả về phép OR từng bit của `this` và `val`                   |
|           `not()`           |                          Trả về phép đảo bit của `this`                          |
|    `xor(BigInteger val)`    |                   Trả về phép XOR từng bit của `this` và `val`                   |
|      `shiftLeft(int n)`     |                          Trả về `this` dịch trái `n` bit                         |
|     `shiftRight(int n)`     |                          Trả về `this` dịch phải `n` bit                         |
|    `max(BigInteger val)`    |                    Trả về giá trị lớn hơn giữa `this` và `val`                   |
|    `min(BigInteger val)`    |                    Trả về giá trị nhỏ hơn giữa `this` và `val`                   |
|         `bitCount()`        | Trả về số lượng bit `1` trong biểu diễn nhị phân của `this` (không tính bit dấu) |
|        `bitLength()`        |              Trả về độ dài nhị phân của `this` (không tính bit dấu)              |
|     `getLowestSetBit()`     |        Trả về vị trí bit `1` ngoài cùng bên phải trong nhị phân của `this`       |
| `compareTo(BigInteger val)` |                        So sánh giá trị của `this` và `val`                       |
|         `toString()`        |                  Trả về string biểu diễn hệ thập phân của `this`                 |
|    `toString(int radix)`    |                Trả về string biểu diễn hệ cơ số `radix` của `this`               |

Ví dụ minh họa như sau:

```java
import java.io.PrintWriter;
import java.math.BigInteger;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static BigInteger a, b;
    
    static void abs() {
        out.println("abs:");
        a = new BigInteger("-123");
        out.println(a.abs());  // Xuất 123 
        a = new BigInteger("123");
        out.println(a.abs());  // Xuất 123 
    }
    
    static void negate() {
        out.println("negate:");
        a = new BigInteger("-123");
        out.println(a.negate());  // Xuất 123 
        a = new BigInteger("123");
        out.println(a.negate());  // Xuất -123 
    }
    
    static void add() {
        out.println("add:");
        a = new BigInteger("123");
        b = new BigInteger("123");
        out.println(a.add(b));  // Xuất 246 
    }
    
    static void subtract() {
        out.println("subtract:");
        a = new BigInteger("123");
        b = new BigInteger("123");
        out.println(a.subtract(b));  // Xuất 0 
    }
    
    static void multiply() {
        out.println("multiply:");
        a = new BigInteger("12");
        b = new BigInteger("12");
        out.println(a.multiply(b));  // Xuất 144 
    }
    
    static void divide() {
        out.println("divide:");
        a = new BigInteger("12");
        b = new BigInteger("11");
        out.println(a.divide(b));  // Xuất 1 
    }
    
    static void remainder() {
        out.println("remainder:");
        a = new BigInteger("12");
        b = new BigInteger("10");
        out.println(a.remainder(b));  // Xuất 2 
        a = new BigInteger("-12");
        b = new BigInteger("10");
        out.println(a.remainder(b));  // Xuất -2 
    }
    
    static void mod() {
        out.println("mod:");
        a = new BigInteger("12");
        b = new BigInteger("10");
        out.println(a.mod(b));  // Xuất 2 
        a = new BigInteger("-12");
        b = new BigInteger("10");
        out.println(a.mod(b));  // Xuất 8 
    }
    
    static void pow() {
        out.println("pow:");
        a = new BigInteger("2");
        out.println(a.pow(10));  // Xuất 1024 
    }
    
    static void and() {
        out.println("and:");
        a = new BigInteger("3");  // 11 
        b = new BigInteger("5");  // 101 
        out.println(a.and(b));  // Xuất 1 
    }
    
    static void or() {
        out.println("or:");
        a = new BigInteger("2");  // 10 
        b = new BigInteger("5");  // 101 
        out.println(a.or(b));  // Xuất 7 
    }
    
    static void not() {
        out.println("not:");
        a = new BigInteger("2147483647");  // 01111111 11111111 11111111 11111111 
        out.println(a.not());  // Xuất -2147483648, nhị phân là: 10000000 00000000 00000000 00000000 
    }
    
    static void xor() {
        out.println("xor:");
        a = new BigInteger("6");  // 110 
        b = new BigInteger("5");  // 101 
        out.println(a.xor(b));  // 011, xuất 3 
    }
    
    static void shiftLeft() {
        out.println("shiftLeft:");
        a = new BigInteger("1");
        out.println(a.shiftLeft(10));  // Xuất 1024 
    }
    
    static void shiftRight() {
        out.println("shiftRight:");
        a = new BigInteger("1024");
        out.println(a.shiftRight(8));  // Xuất 4 
    }
    
    static void max() {
        out.println("max:");
        a = new BigInteger("6");
        b = new BigInteger("5");
        out.println(a.max(b));  // Xuất 6 
    }
    
    static void min() {
        out.println("min:");
        a = new BigInteger("6");
        b = new BigInteger("5");
        out.println(a.min(b));  // Xuất 5 
    }
    
    static void bitCount() {
        out.println("bitCount:");
        a = new BigInteger("6");  // 110 
        out.println(a.bitCount());  // Xuất 2 
    }
    
    static void bitLength() {
        out.println("bitLength:");
        a = new BigInteger("6");  // 110 
        out.println(a.bitLength());  // Xuất 3 
    }
    
    static void getLowestSetBit() {
        out.println("getLowestSetBit:");
        a = new BigInteger("8");  // 1000 
        out.println(a.getLowestSetBit());  // Xuất 3 
    }
    
    static void compareTo() {
        out.println("compareTo:");
        a = new BigInteger("8");
        b = new BigInteger("9");
        out.println(a.compareTo(b));  // Xuất -1 
        a = new BigInteger("8");
        b = new BigInteger("8");
        out.println(a.compareTo(b));  // Xuất 0 
        a = new BigInteger("8");
        b = new BigInteger("7");
        out.println(a.compareTo(b));  // Xuất 1 
    }
    
    static void toStringTest() {
        out.println("toString:");
        a = new BigInteger("15");
        out.println(a.toString());  // Xuất 15 
        out.println(a.toString(16));  // Xuất f 
    }
    
    public static void main(String[] args) {
        abs();
        negate();
        add();
        subtract();
        multiply();
        divide();
        remainder();
        mod();
        pow();
        and();
        or();
        not();
        xor();
        shiftLeft();
        shiftRight();
        max();
        min();
        bitCount();
        bitLength();
        getLowestSetBit();
        compareTo();
        toStringTest();
        out.close();
    }
}
```

### Các phép toán toán học

Dưới đây đều dùng `this` để thay thế cho `BigInteger` hiện tại:

|                Tên hàm               |                                         Chức năng                                         |
| :----------------------------------: | :---------------------------------------------------------------------------------------: |
|         `gcd(BigInteger val)`        | Trả về ước chung lớn nhất của giá trị tuyệt đối của `this` và giá trị tuyệt đối của `val` |
|      `isProbablePrime(int val)`      |          Trả về giá trị boolean cho biết `this` có phải là số nguyên tố hay không         |
|         `nextProbablePrime()`        |                        Trả về số nguyên tố đầu tiên lớn hơn `this`                        |
| `modPow(BigInteger b, BigInteger p)` |                        Trả về giá trị của `this` mũ `b` modulo `p`                        |
|      `modInverse(BigInteger p)`      |                    Trả về nghịch đảo modular của `this` theo modulo `p`                   |

Ví dụ minh họa như sau:

```java
import java.io.PrintWriter;
import java.math.BigInteger;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static BigInteger a, b, p;
    
    static void gcd() {  // Ước chung lớn nhất 
        a = new BigInteger("120032414321432144212100");
        b = new BigInteger("240231431243123412432140");
        out.println(String.format("gcd(%s,%s)=%s", a.toString(), b.toString(), a.gcd(b).toString()));  // gcd(120032414321432144212100,240231431243123412432140)=20 
    }
    
    static void isPrime() {  // Kiểm tra số nguyên tố dựa trên Miller-Rabin, tham số càng lớn độ chính xác càng cao, độ phức tạp càng lớn. Độ chính xác là (1-1/(val*2)) 
        a = new BigInteger("1200324143214321442127");
        out.println("a:" + a.toString());
        out.println(a.isProbablePrime(10) ? "a is prime" : "a is not prime");  // a is not prime 
    }
    
    static void nextPrime() {  // Tìm số nguyên tố tiếp theo của số này 
        a = new BigInteger("1200324143214321442127");
        out.println("a:" + a.toString());
        out.println(String.format("a nextPrime is %s", a.nextProbablePrime().toString()));  // a nextPrime is 1200324143214321442199 
    }
    
    static void modPow() {  // Lũy thừa nhanh, nhanh hơn phiên bản thông thường, bên trong có tối ưu toán học 
        a = new BigInteger("2");
        b = new BigInteger("10");
        p = new BigInteger("1000");
        out.println(String.format("a:%s b:%s p:%s", a, b, p));
        out.println(String.format("a^b mod p:%s", a.modPow(b, p).toString()));//  24 
    }
    
    static void modInverse() {  // Nghịch đảo modular 
        a = new BigInteger("10");
        b = new BigInteger("3");
        out.println(a.modInverse(b));  // a ^ (p-2) mod p = 1 
    }
    
    public static void main(String[] args) {
        gcd();
        isPrime();
        nextPrime();
        modPow();
        modInverse();
        out.close();
    }
}
```

Về các kiến thức liên quan đến Miller–Rabin, bạn có thể tham khảo [Kiểm tra tính nguyên tố Miller–Rabin](../math/number-theory/prime.md#kiểm-tra-tính-nguyên-tố-millerrabin).

## Kiểu dữ liệu nguyên thủy và Kiểu dữ liệu bao đóng

### Giới thiệu

Các kiểu nguyên thủy không có đặc tính hướng đối tượng. Để chúng có thể tham gia vào lập trình hướng đối tượng, Java cung cấp các lớp bao đóng (wrapper class) tương ứng cho tám kiểu nguyên thủy, lần lượt là `Byte`, `Double`, `Float`, `Integer`, `Long`, `Short`, `Character` và `Boolean`. Mối quan hệ tương ứng giữa chúng như sau:

| Kiểu dữ liệu nguyên thủy | Kiểu dữ liệu bao đóng |
| :----------------------: | :-------------------: |
|          `byte`          |         `Byte`        |
|          `short`         |        `Short`        |
|         `boolean`        |       `Boolean`       |
|          `char`          |      `Character`      |
|           `int`          |       `Integer`       |
|          `long`          |         `Long`        |
|          `float`         |        `Float`        |
|         `double`         |        `Double`       |

### Sự khác biệt

Ở đây lấy `int` và `Integer` làm ví dụ:

1.  `Integer` là lớp bao đóng của `int`, còn `int` là một kiểu dữ liệu nguyên thủy của Java.
2.  Kiểu `Integer` phải được khởi tạo thực thể (instance) mới có thể sử dụng, trong khi kiểu `int` thì không cần.
3.  `Integer` thực chất tương ứng với một tham chiếu; khi `new` một `Integer`, thực tế một đối tượng được tạo ra, còn `int` thì lưu trữ trực tiếp dữ liệu.
4.  Giá trị mặc định của `Integer` là `null`, có thể nhận dữ liệu kiểu `null` và `int`; giá trị mặc định của `int` là 0, không thể nhận dữ liệu kiểu `null`.
5.  Việc dùng `==` để kiểm tra hai biến `Integer` có giống nhau hay không có thể dẫn đến kết quả sai, chỉ có thể dùng `equals()`, trong khi `int` có thể dùng trực tiếp `==`.

### Đóng hộp và Mở hộp (Boxing & Unboxing)

Ở đây lấy `int` và `Integer` làm ví dụ:

Bản chất của `Integer` là đối tượng, còn `int` là kiểu nguyên thủy, hai kiểu này không thể gán trực tiếp cho nhau. Khi cần chuyển đổi, phải chuyển kiểu cơ bản sang kiểu bao đóng, cách làm này gọi là đóng hộp (boxing), và ngược lại gọi là mở hộp (unboxing).

```java
// Kiểu nguyên thủy
int value1 = 1;
// Đóng hộp chuyển sang kiểu bao đóng
Integer integer = Integer.valueOf(value1);
// Mở hộp chuyển sang kiểu nguyên thủy
int value2 = integer.intValue();
```

Java 5 đã giới thiệu cơ chế tự động đóng hộp và mở hộp (autoboxing/unboxing):

```java
Integer integer = 1;
int value = integer;
```

???+ warning "Lưu ý"
    Mặc dù JDK đã bổ sung cơ chế tự động đóng hộp và mở hộp, nhưng khi khai báo biến hãy chọn kiểu dữ liệu phù hợp, vì kiểu bao đóng `Integer` có thể nhận `null`, còn kiểu nguyên thủy `int` thì không thể nhận `null`. Do đó, khi mở hộp một kiểu bao đóng có giá trị `null`, ngoại lệ sẽ bị ném ra. Đoạn mã dưới đây minh họa hành vi này.
    
    ```java
    Integer integer = Integer.valueOf(null);
    integer.intValue();  // Ném ra ngoại lệ java.lang.NumberFormatException
    
    Integer integer = null;
    integer.intValue();  // Ném ra ngoại lệ java.lang.NullPointerException
    ```

## Kế thừa

Tạo ra thiết kế mới dựa trên thiết kế đã có chính là tính kế thừa trong lập trình hướng đối tượng. Trong kế thừa, lớp mới không được tạo ra từ hư vô, mà được định nghĩa dựa trên một lớp đã tồn tại. Thông qua kế thừa, lớp mới tự động nhận được tất cả các thành viên trong lớp cơ sở, bao gồm biến thành viên và phương thức, gồm cả các thành viên có phạm vi truy cập khác nhau, bất kể là `public` hay `private`. Định nghĩa lớp mới thông qua kế thừa đơn giản và nhanh chóng hơn nhiều so với việc viết lại từ đầu. Kế thừa là một trong những phương tiện quan trọng hỗ trợ tái sử dụng mã nguồn.

Trong Java, từ khóa kế thừa là `extends`, và Java chỉ hỗ trợ đơn kế thừa, nhưng có thể triển khai nhiều giao diện (interface).

Trong Java, mọi lớp đều là lớp con của lớp `Object`.

Lớp con kế thừa lớp cha, tất cả các thành viên của lớp cha, bao gồm biến và phương thức, đều trở thành thành viên của lớp con, ngoại trừ hàm tạo (constructor). Hàm tạo là riêng có của lớp cha, vì tên của chúng chính là tên lớp, nên hàm tạo của lớp cha không tồn tại trong lớp con. Ngoài ra, lớp con kế thừa toàn bộ các thành viên của lớp cha.

Mỗi thành viên có thuộc tính truy cập khác nhau. Dù lớp con kế thừa được tất cả các thành viên của lớp cha, nhưng các thuộc tính truy cập khác nhau khiến lớp con sử dụng chúng theo những cách khác nhau: một số thành viên của lớp cha trở thành giao diện đối ngoại trực tiếp của lớp con, trong khi một số khác bị ẩn giấu sâu, ngay cả chính lớp con cũng không thể truy cập trực tiếp.

Bảng dưới đây liệt kê quyền truy cập trong lớp con đối với các thành viên lớp cha có thuộc tính truy cập khác nhau:

| Thuộc tính truy cập thành viên lớp cha |                           Ý nghĩa trong lớp cha                          |                                                                    Ý nghĩa trong lớp con                                                                    |
| :------------------------------------: | :----------------------------------------------------------------------: | :---------------------------------------------------------------------------------------------------------------------------------------------------------: |
|                `public`                |                          Mở cho mọi lớp truy cập                         |                                                                   Mở cho mọi lớp truy cập                                                                   |
|               `protected`              | Chỉ các lớp khác trong cùng gói, chính nó và lớp con mới có thể truy cập |                                           Chỉ các lớp khác trong cùng gói, chính nó và lớp con mới có thể truy cập                                          |
|          Mặc định (`default`)          |            Chỉ các lớp khác trong cùng gói mới có thể truy cập           | Nếu lớp con và lớp cha nằm trong cùng một gói, chỉ các lớp khác trong cùng gói mới có thể truy cập; nếu không thì tương đương `private`, không thể truy cập |
|                `private`               |                     Chỉ chính nó mới có thể truy cập                     |                                                                      Không thể truy cập                                                                     |

## Đa hình

Trong Java, khi gán một đối tượng cho một biến, kiểu của đối tượng phải khớp với kiểu của biến. Nhưng nhờ Java có khái niệm kế thừa, có thể định nghĩa lại là **một biến có thể lưu trữ kiểu được khai báo của nó hoặc bất kỳ kiểu con nào của kiểu đó**.

Nếu một kiểu triển khai một giao diện (interface), nó cũng có thể được gọi là kiểu con của giao diện đó.

Biến lưu trữ kiểu đối tượng trong Java là biến đa hình. Thuật ngữ "đa hình" (nghĩa đen là nhiều hình thái) chỉ việc một biến có thể lưu trữ các đối tượng thuộc nhiều kiểu khác nhau (tức là kiểu được khai báo của nó hoặc bất kỳ kiểu con nào).

Biến đa hình:

1.  Biến đối tượng của Java có tính đa hình, chúng có thể lưu trữ nhiều hơn một kiểu đối tượng.
2.  Chúng có thể lưu trữ đối tượng thuộc kiểu được khai báo, hoặc đối tượng thuộc lớp con của kiểu được khai báo.
3.  Khi gán đối tượng lớp con cho biến lớp cha, quá trình ép kiểu lên (upcasting) sẽ xảy ra.

## Generic

Generic chỉ việc không thiết lập kiểu cụ thể cho thuộc tính hoặc tham số phương thức khi định nghĩa lớp, mà định nghĩa kiểu khi sử dụng (hoặc tạo đối tượng). Bản chất của Generic là kiểu tham số hóa, tức là chỉ định kiểu dữ liệu được thao tác như một tham số.

Generic cung cấp cơ chế kiểm tra an toàn kiểu tại thời điểm biên dịch, có thể phát hiện các kiểu không hợp lệ ngay khi biên dịch.

## Giao diện (Interface)

### Giới thiệu

Giao diện (Interface) trong Java là một kiểu trừu tượng, là tập hợp các phương thức trừu tượng, thường được khai báo bằng `interface`. Lớp có thể kế thừa các phương thức trừu tượng của giao diện thông qua việc triển khai (implement) giao diện đó.

Giao diện không phải là lớp. Cách viết giao diện và lớp rất giống nhau, nhưng chúng thuộc về hai khái niệm khác nhau. Lớp mô tả thuộc tính và phương thức của đối tượng. Giao diện chứa các phương thức mà lớp cần triển khai.

Trừ khi lớp triển khai giao diện là lớp trừu tượng, nếu không lớp đó phải định nghĩa tất cả các phương thức trong giao diện.

Không thể khởi tạo thực thể cho giao diện, nhưng lớp có thể triển khai giao diện. Một lớp triển khai giao diện bắt buộc phải triển khai tất cả các phương thức được mô tả trong giao diện, nếu không phải khai báo là lớp trừu tượng. Ngoài ra, trong Java, kiểu giao diện có thể dùng để khai báo một biến; biến này có thể là con trỏ null, hoặc gắn kết với một đối tượng đã triển khai giao diện này.

### Điểm khác biệt với lớp

1.  Giao diện không thể dùng để khởi tạo đối tượng.
2.  Giao diện không có hàm tạo (constructor).
3.  Tất cả các phương thức trong giao diện phải là phương thức trừu tượng; từ Java 8 trở đi có thể dùng phương thức không trừu tượng được bổ nghĩa bởi từ khóa `default` trong giao diện.
4.  Giao diện không thể chứa biến thành viên, ngoại trừ biến `static` và `final`.
5.  Lớp không kế thừa giao diện mà triển khai (implement) giao diện.
6.  Giao diện hỗ trợ đa kế thừa, lớp không hỗ trợ đa kế thừa.

### Khai báo

```java
[phạm vi truy cập] interface TênGiaoDiện [extends TênCácGiaoDiệnKhác] {
        // Khai báo biến
        // Phương thức trừu tượng
}
```

### Triển khai

```java
...implements TênGiaoDiện[, TênGiaoDiệnKhác, TênGiaoDiệnKhác..., ...] ...
```

## Biểu thức Lambda

### Giới thiệu

Biểu thức lambda còn có thể gọi là closure, là tính năng mới quan trọng nhất của Java 8.

Biểu thức lambda cho phép truyền một hàm như một tham số của phương thức (hàm được truyền vào phương thức dưới dạng tham số).

Biểu thức lambda giúp mã nguồn trở nên ngắn gọn và súc tích hơn.

### Cú pháp

-   Khai báo kiểu tùy chọn: Không cần khai báo kiểu tham số, trình biên dịch có thể tự động nhận diện giá trị tham số.
-   Dấu ngoặc tròn tham số tùy chọn: Một tham số không cần định nghĩa ngoặc tròn, nhưng nhiều tham số cần định nghĩa ngoặc tròn.
-   Dấu ngoặc nhọn tùy chọn: Nếu phần thân chỉ chứa một câu lệnh, không cần dùng dấu ngoặc nhọn.
-   Từ khóa return tùy chọn: Nếu phần thân chỉ có một biểu thức trả về giá trị thì trình biên dịch sẽ tự động trả về giá trị đó; nếu dùng ngoặc nhọn thì cần chỉ định biểu thức trả về một giá trị.

Cách khai báo biểu thức lambda như sau:

```java
// 1. Không cần tham số, giá trị trả về là 5
() -> 5

// 2. Nhận 1 tham số (kiểu số), trả về giá trị gấp 2 lần nó
x -> 2 * x

// 3. Nhận 2 tham số (số) và trả về hiệu của chúng
(x, y) -> x – y

// 4. Nhận 2 số nguyên kiểu int và trả về tổng của chúng
(int x, int y) -> x + y

// 5. Nhận một đối tượng String và in ra console, không trả về giá trị nào (trông giống như trả về void)
(String s) -> System.out.print(s)
```

Lấy ví dụ bộ so sánh tùy chỉnh sắp xếp mảng string theo độ dài, biểu thức lambda có thể áp dụng theo dạng sau.

```java
import java.util.Arrays;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    public static void main(String[] args) {
        String[] plants = {"Mercury", "venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
        Arrays.sort(plants, (String first, String second) -> (first.length() - second.length()));
        for (String word : plants) {
            out.print(word + " ");
        }
        out.close();
    }
}
```

Cũng có thể sử dụng nhiều câu lệnh trong biểu thức lambda tương tự như ví dụ dưới đây.

```java
import java.io.PrintWriter;
import java.util.Arrays;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    public static void main(String[] args) {
        String[] plants = {"Mercury", "venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
        Arrays.sort(plants, (first, second) ->
        {
            // Tham số hình thức không cần ghi kiểu, có thể suy ra từ ngữ cảnh
            int result = first.length() - second.length();
            return result;
        });
        for (String word : plants) {
            out.print(word + " ");
        }
        out.close();
    }
}
```

Trong đó, `->` là một ký hiệu suy dẫn, biểu thị cặp ngoặc phía trước nhận vào tham số, suy dẫn ra giá trị trả về phía sau (thực chất là truyền phương thức).

### Giao diện hàm (Functional Interface)

1.  Là một giao diện, tuân thủ định nghĩa giao diện của Java.
2.  Là giao diện chỉ chứa duy nhất một phương thức trừu tượng.
3.  Vì chỉ có một phương thức chưa được triển khai, nên biểu thức lambda có thể tự động điền vào đó.

Cách sử dụng giao diện hàm như sau:

???+ example "Xuất các string có độ dài là bội của 2"
    ```java
    import java.io.PrintWriter;
    
    public class Main {
        static PrintWriter out = new PrintWriter(System.out);
        
        public static void main(String[] args) {
            String[] plants = {"Mercury", "venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
            Test test = s -> {  // Biểu thức lambda đóng vai trò là thực thể của giao diện hàm
                if (s.length() % 2 == 0) {
                    return true;
                }
                return false;
            };
            for (String word : plants) {
                if (test.check(word)) {
                    out.print(word + " ");
                }
            }
            out.close();
        }
    }
    
    interface Test {
        public boolean check(String s);
    }
    ```

???+ example "Triển khai bốn phép tính cộng trừ nhân chia"
    ```java
    import java.io.PrintWriter;
    
    public class Main {
        static PrintWriter out = new PrintWriter(System.out);
        
        public static double calc(double a, double b, Calculator util) {
            return util.operation(a, b);
        }
        
        public static void main(String[] args) {
            Calculator util[] = new Calculator[4];  // Định nghĩa mảng giao diện hàm
            util[0] = (a, b) -> a + b;
            util[1] = (a, b) -> a - b;
            util[2] = (a, b) -> a * b;
            util[3] = (a, b) -> a / b;
            double a = 20, b = 15;
            for (Calculator c : util) {
                System.out.println(calc(a, b, c));
            }
            out.close();
        }
    }
    
    interface Calculator {
        public double operation(double a, double b);
    }
    ```

## Collection

`Collection` là một giao diện trong Java, được nhiều giao diện container generic triển khai. Ở đây, `Collection` dùng để chỉ các cấu trúc dữ liệu lưu trữ kiểu đối tượng.

Khi định nghĩa kiểu phần tử cho `Collection` trong Java, bắt buộc phải là đối tượng, không thể là kiểu dữ liệu nguyên thủy.

Các cách dùng dưới đây đều dựa trên tính chất đa hình trong Java, đều xuất hiện dưới dạng triển khai giao diện.

Các giao diện thường dùng bao gồm `List`, `Queue`, `Set` và `Map`.

### Định nghĩa container

Khi định nghĩa lớp container generic, cần chỉ định kiểu dữ liệu. Nếu không chỉ định kiểu dữ liệu mà coi như kiểu `Object` để thêm dữ liệu tùy ý, tuy trong Java 8 vẫn biên dịch được nhưng sẽ tiềm ẩn nhiều rủi ro cảnh báo.

Ví dụ, cách định nghĩa sau là an toàn, container chỉ chấp nhận kiểu `Integer`.

```java
List<Integer> list1 = new LinkedList<>();
```

Còn cách định nghĩa sau sẽ xuất hiện cảnh báo.

```java
List list = new ArrayList<>();
list.add(1);
list.add(true);
list.add(1.01);
list.add(1L);
list.add("I am String");
```

Do đó, nếu không có nhu cầu đặc biệt, không khuyến khích cách làm thứ 2, trình biên dịch sẽ không thể giúp kiểm tra dữ liệu lưu vào có an toàn hay không. Khi lấy giá trị bằng `list.get(index)`, không thể xác định rõ kiểu dữ liệu (kiểu dữ liệu lấy được đều là `Object`), cần phải ép kiểu thủ công về kiểu ban đầu, sơ sẩy một chút có thể xảy ra ngoại lệ ép kiểu sai.

Nếu đã xác định rõ kiểu, như `List<Integer>`, trình biên dịch sẽ kiểm tra kiểu dữ liệu đưa vào, chỉ cho phép dữ liệu số nguyên. Khi khai báo biến tập hợp chỉ có thể dùng kiểu bao đóng `List<Integer>` hoặc `Class` tự định nghĩa, mà không thể dùng kiểu nguyên thủy như `List<int>`.

### List

#### ArrayList

`ArrayList` là mảng có thể tăng trưởng động theo nhu cầu, độ dài ban đầu mặc định là 10. Nếu vượt quá độ dài hiện tại sẽ mở rộng gấp $\dfrac{3}{2}$.

##### Khởi tạo

```java
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    public static void main(String[] args) {
        List<Integer> list1 = new ArrayList<>();  // Tạo một mảng tự tăng có tên là list1, độ dài ban đầu là mặc định (10)
        List<Integer> list2 = new ArrayList<>(30);  // Tạo một mảng tự tăng có tên là list2, độ dài ban đầu là 30
        List<Integer> list3 = new ArrayList<>(list2);  // Tạo một mảng tự tăng có tên là list3, sử dụng các phần tử và size trong list2 làm giá trị ban đầu của nó
    }
}
```

#### LinkedList

`LinkedList` là danh sách liên kết đôi.

##### Khởi tạo

```java
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.List;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    public static void main(String[] args) {
        List<Integer> list1 = new LinkedList<>();  // Tạo một danh sách liên kết đôi tên là list1 
        List<Integer> list2 = new LinkedList<>(list1);  // Tạo một danh sách liên kết đôi tên là list2, thêm toàn bộ phần tử trong list1 vào 
    }
}
```

#### Các phương thức thường dùng

Dưới đây đều dùng `this` thay thế cho `List<Integer>` hiện tại:

|          Tên hàm          |                                        Chức năng                                       |
| :-----------------------: | :------------------------------------------------------------------------------------: |
|          `size()`         |                                Trả về độ dài của `this`                                |
|     `add(Integer val)`    |                           Chèn phần tử `val` vào cuối `this`                           |
| `add(int idx, Integer e)` |                      Chèn phần tử `e` vào vị trí `idx` của `this`                      |
|       `get(int idx)`      | Trả về giá trị tại vị trí thứ `idx` trong `this`, nếu vượt giới hạn sẽ ném ra ngoại lệ |
| `set(int idx, Integer e)` |                 Sửa giá trị tại vị trí thứ `idx` trong `this` thành `e`                |

Ví dụ sử dụng và so sánh sự khác biệt:

```java
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.LinkedList;
import java.util.List;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static List<Integer> array = new ArrayList<>();
    static List<Integer> linked = new LinkedList<>();
    
    static void add() {
        array.add(1);  // Độ phức tạp thời gian là O(1) 
        linked.add(1);  // Độ phức tạp thời gian là O(1) 
    }
    
    static void get() {
        array.get(10);  // Độ phức tạp thời gian là O(1) 
        linked.get(10);  // Độ phức tạp thời gian là O(11) 
    }
    
    static void addIdx() {
        array.add(0, 2);  // Độ phức tạp thời gian trong trường hợp xấu nhất là O(n)
        linked.add(0, 2);  // Độ phức tạp thời gian trong trường hợp xấu nhất là O(n)
    }
    
    static void size() {
        array.size();  // Độ phức tạp thời gian là O(1)
        linked.size();  // Độ phức tạp thời gian là O(1)
    }
    
    static void set() {  // Phương thức này trả về giá trị ban đầu của phần tử tại vị trí đó
        array.set(0, 1);  // Độ phức tạp thời gian là O(1)
        linked.set(0, 1);  // Độ phức tạp thời gian xấu nhất là O(n)
    }

}
```

#### Duyệt

```java
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Iterator;
import java.util.LinkedList;
import java.util.List;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static List<Integer> array = new ArrayList<>();
    static List<Integer> linked = new LinkedList<>();
    
    static void function1() {  // Duyệt thông thường
        for (int i = 0; i < array.size(); i++) {
            out.println(array.get(i));  // Duyệt mảng tự tăng, độ phức tạp là O(n)
        }
        for (int i = 0; i < linked.size(); i++) {
            out.println(linked.get(i));  // Duyệt danh sách liên kết đôi, độ phức tạp là O(n^2), vì độ phức tạp get(i) của LinkedList là O(i)
        }
    }
    
    static void function2() {  // Duyệt bằng vòng lặp for nâng cao 
        for (int e : array) {
            out.println(e);
        }
        for (int e : linked) {
            out.println(e);  // Độ phức tạp đều là O(n) 
        }
    }
    
    static void function3() {  // Duyệt bằng iterator 
        Iterator<Integer> iterator1 = array.iterator();
        Iterator<Integer> iterator2 = linked.iterator();
        while (iterator1.hasNext()) {
            out.println(iterator1.next());
        }
        while (iterator2.hasNext()) {
            out.println(iterator2.next());
        }  // Độ phức tạp đều là O(n) 
    }

}
```

???+ warning "Lưu ý"
    Không được xóa phần tử bên trong khi đang duyệt `List` bằng `for` hoặc `foreach`, nếu không sẽ ném ra ngoại lệ.
    
    Nguyên nhân rất đơn giản: `list.size()` đã thay đổi, nhưng số lần đã lặp trong vòng lặp lại không thay đổi theo. Dữ liệu vốn dự kiến ở `index` tiếp theo do thao tác xóa đã trở thành dữ liệu ở `index` hiện tại, khi chạy vòng lặp tiếp theo thì dữ liệu được thao tác sẽ là dữ liệu vốn dự kiến ở `index` kế tiếp nữa, cuối cùng dẫn đến dữ liệu thao tác không đúng như kỳ vọng.

### Queue

#### LinkedList

Có thể sử dụng `LinkedList` để triển khai hàng đợi thông thường, bên dưới là danh sách liên kết mô phỏng hàng đợi.

##### Khởi tạo

```java
Queue<Integer> q = new LinkedList<>();
```

`LinkedList` bên dưới triển khai giao diện `List` và giao diện `Deque`, còn giao diện `Deque` kế thừa từ giao diện `Queue`, nên `LinkedList` có thể triển khai đồng thời `List` và `Queue`.

#### ArrayDeque

Có thể sử dụng `ArrayDeque` để triển khai hàng đợi thông thường, bên dưới là mảng mô phỏng hàng đợi.

##### Khởi tạo

```java
Queue<Integer> q = new ArrayDeque<>();
```

`ArrayDeque` bên dưới triển khai giao diện `Deque`, còn giao diện `Deque` kế thừa từ giao diện `Queue`, nên `ArrayDeque` có thể triển khai `Queue`.

#### Sự khác biệt giữa LinkedList và ArrayDeque khi triển khai giao diện Queue

1.  Cấu trúc dữ liệu: Cả `ArrayDeque` và `LinkedList` đều triển khai giao diện hàng đợi hai đầu Java Deque. Nhưng `ArrayDeque` không triển khai giao diện danh sách Java List, nên không hỗ trợ thao tác theo vị trí chỉ số.
2.  An toàn luồng (Thread safety): Cả `ArrayDeque` và `LinkedList` đều không xét đến đồng bộ luồng, không đảm bảo an toàn luồng.
3.  Cài đặt bên dưới: `ArrayDeque` dựa trên mảng động, `LinkedList` dựa trên danh sách liên kết hai chiều.
4.  Về tốc độ duyệt: `ArrayDeque` là một vùng nhớ liên tục, dựa trên nguyên lý cục bộ có thể khớp tốt hơn với cache line của CPU, còn `LinkedList` là vùng nhớ rời rạc không thân thiện với cache line.
5.  Về tốc độ thao tác: Hành vi ngăn xếp và hàng đợi của cả `ArrayDeque` và `LinkedList` đều có độ phức tạp thời gian $O(1)$. Việc đẩy vào ngăn xếp và thêm vào hàng đợi của `ArrayDeque` có khả năng kích hoạt mở rộng kích thước, nhưng xét theo phân tích khấu hao (Amortized Analysis) thì độ phức tạp thời gian vẫn là $O(1)$.
6.  Về mức tiêu tốn bộ nhớ phụ: `ArrayDeque` có không gian dư thừa bên ngoài con trỏ đầu và con trỏ cuối của mảng, còn `LinkedList` tăng thêm con trỏ tiền nhiệm và kế nhiệm trên mỗi nút.

#### PriorityQueue

`PriorityQueue` là hàng đợi ưu tiên, mặc định là min-heap (đống cực tiểu).

##### Khởi tạo

```java
Queue<Integer> q1 = new PriorityQueue<>();  // Min-heap
Queue<Integer> q2 = new PriorityQueue<>((x, y) -> {return y - x;});  // Max-heap
```

#### Các phương thức thường dùng

Trong bảng dưới đây, hàng đợi được định nghĩa là `Queue<Integer>`.

|        Tên hàm       |                                                         Chức năng                                                         |
| :------------------: | :-----------------------------------------------------------------------------------------------------------------------: |
|       `size()`       |                                              Trả về độ dài hàng đợi hiện tại                                              |
|  `add(Integer val)`  |             Chèn `val` vào hàng đợi; nếu khi chèn vi phạm giới hạn dung lượng của hàng đợi sẽ ném ra ngoại lệ             |
| `offer(Integer val)` | Chèn `val` vào hàng đợi; nếu khi chèn vi phạm giới hạn dung lượng của hàng đợi thì chèn thất bại nhưng không ném ngoại lệ |
|      `isEmpty()`     |                                  Kiểm tra hàng đợi có rỗng không, nếu rỗng trả về `true`                                  |
|       `peek()`       |                                Trả về phần tử đầu hàng đợi, nếu hàng đợi rỗng trả về `null`                               |
|       `poll()`       |                            Trả về và xóa phần tử đầu hàng đợi, nếu hàng đợi rỗng trả về `null`                            |

Ví dụ sử dụng và so sánh sự khác biệt:

```java
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.PriorityQueue;
import java.util.Queue;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static Queue<Integer> q1 = new LinkedList<>();
    static Queue<Integer> q2 = new PriorityQueue<>();
    
    static void add() {  // add và offer không có sự khác biệt về chức năng, khác nhau ở chỗ có ném ngoại lệ hay không 
        q1.add(1);  // Độ phức tạp thời gian là O(1) 
        q2.add(1);  // Độ phức tạp thời gian là O(logn) 
    }
    
    static void isEmpty() {
        q1.isEmpty();  // Độ phức tạp thời gian là O(1) 
        q2.isEmpty();  // Độ phức tạp thời gian là O(1) 
    }
    
    static void size() {
        q1.size();  // Độ phức tạp thời gian là O(1) 
        q2.size();  // Trả về độ dài của q2 
    }
    
    static void peek() {
        q1.peek();  // Độ phức tạp thời gian là O(1) 
        q2.peek();  // Độ phức tạp thời gian là O(1) 
    }
    
    static void poll() {
        q1.poll();  // Độ phức tạp thời gian là O(1) 
        q2.poll();  // Độ phức tạp thời gian là O(logn) 
    }
}
```

#### Duyệt

```java
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.PriorityQueue;
import java.util.Queue;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static Queue<Integer> q1 = new LinkedList<>();
    static Queue<Integer> q2 = new PriorityQueue<>();
    
    static void test() {
        while (!q1.isEmpty()) {  // Độ phức tạp là O(n) 
            out.println(q1.poll());
        }
        while (!q2.isEmpty()) {  // Độ phức tạp là O(nlogn) 
            out.println(q2.poll());
        }
    }

}
```

### Deque

`Deque` là hàng đợi hai đầu trong `Java`, thường được dùng cho các thao tác hàng đợi và ngăn xếp.

#### Các hàm chính

Trong bảng dưới đây, hàng đợi được định nghĩa là `Deque<Integer>`.

|          Tên hàm          |                                                     Chức năng                                                     |
| :-----------------------: | :---------------------------------------------------------------------------------------------------------------: |
|  `addFirst(Integer val)`  |              Chèn `val` vào đầu hàng đợi; nếu khi chèn vi phạm giới hạn dung lượng sẽ ném ra ngoại lệ             |
| `offerFirst(Integer val)` |  Chèn `val` vào đầu hàng đợi; nếu khi chèn vi phạm giới hạn dung lượng thì chèn thất bại nhưng không ném ngoại lệ |
|      `removeFirst()`      |                      Trả về và xóa phần tử đầu hàng đợi; nếu hàng đợi rỗng sẽ ném ra ngoại lệ                     |
|       `pollFirst()`       |                        Trả về và xóa phần tử đầu hàng đợi; nếu hàng đợi rỗng trả về `null`                        |
|       `peekFirst()`       |                            Trả về phần tử đầu hàng đợi; nếu hàng đợi rỗng trả về `null`                           |
|    `push(Integer val)`    |                                Chèn `val` vào đầu hàng đợi, tương đương `addFirst`                                |
|          `pop()`          |                           Trả về và xóa phần tử đầu hàng đợi, tương đương `removeFirst`                           |
|         `remove()`        |                                Xóa phần tử đầu hàng đợi, tương đương `removeFirst`                                |
|          `poll()`         |                                 Xóa phần tử đầu hàng đợi, tương đương `pollFirst`                                 |
|   `addLast(Integer val)`  |             Chèn `val` vào cuối hàng đợi; nếu khi chèn vi phạm giới hạn dung lượng sẽ ném ra ngoại lệ             |
|  `offerLast(Integer val)` | Chèn `val` vào cuối hàng đợi; nếu khi chèn vi phạm giới hạn dung lượng thì chèn thất bại nhưng không ném ngoại lệ |
|       `removeLast()`      |                     Trả về và xóa phần tử cuối hàng đợi; nếu hàng đợi rỗng sẽ ném ra ngoại lệ                     |
|        `pollLast()`       |                        Trả về và xóa phần tử cuối hàng đợi; nếu hàng đợi rỗng trả về `null`                       |
|        `peekLast()`       |                           Trả về phần tử cuối hàng đợi; nếu hàng đợi rỗng trả về `null`                           |
|     `add(Integer val)`    |                                Chèn `val` vào cuối hàng đợi, tương đương `addLast`                                |
|    `offer(Integer val)`   |                               Chèn `val` vào cuối hàng đợi, tương đương `offerLast`                               |

#### Thao tác ngăn xếp

```java
import java.util.ArrayDeque;
import java.util.Deque;

public class Main {
    static Deque<Integer> stack = new ArrayDeque<>();
    static int[] a = {1, 2, 3, 4, 5};
    
    public static void main(String[] args) {
        for (int v : a) {
            stack.push(v);
        }
        while (!stack.isEmpty()) { // Xuất 5 4 3 2 1
            System.out.println(stack.pop()); 
        }
    }
}

```

#### Thao tác hàng đợi hai đầu

```java
import java.util.ArrayDeque;
import java.util.Deque;

public class Main {
    static Deque<Integer> deque = new ArrayDeque<>();
    
    static void insert() {
        deque.addFirst(1);
        deque.addFirst(2);
        deque.addLast(3);
        deque.addLast(4);
    }
    
    public static void main(String[] args) {
        insert();
        while (!deque.isEmpty()) { // Xuất 2 1 3 4
            System.out.println(deque.poll());
        }
        insert();
        while (!deque.isEmpty()) { // Xuất 4 3 1 2
            System.out.println(deque.pollLast());
        }
    }
}
```

### Set

`Set` là một cấu trúc dữ liệu giữ cho các phần tử trong container không trùng lặp.

#### HashSet

`Set` chèn ở vị trí ngẫu nhiên.

##### Khởi tạo

```java
Set<Integer> s1 = new HashSet<>();
```

#### LinkedHashSet

`Set` giữ nguyên thứ tự chèn.

##### Khởi tạo

```java
Set<Integer> s2 = new LinkedHashSet<>();
```

#### TreeSet

`Set` giữ cho các phần tử trong container có thứ tự, mặc định là tăng dần.

##### Khởi tạo

```java
Set<Integer> s3 = new TreeSet<>();
Set<Integer> s4 = new TreeSet<>((x, y) -> {return y - x;});  // Giảm dần 
```

##### Sử dụng thêm với TreeSet

Các phương thức này được `TreeSet` tạo mới và triển khai, chúng ta không thể dùng giao diện `Set` để gọi các phương thức dưới đây, do đó chúng ta khởi tạo theo cách sau:

```java
TreeSet<Integer> s3 = new TreeSet<>();
TreeSet<Integer> s4 = new TreeSet<>((x, y) -> {return y - x;});  // Giảm dần 
```

Trong bảng dưới đây đều dùng `this` để thay thế cho `TreeSet<Integer>` hiện tại.

|         Tên hàm        |                                              Chức năng                                              |
| :--------------------: | :-------------------------------------------------------------------------------------------------: |
|        `first()`       |  Trả về phần tử đầu tiên (nhỏ nhất) trong `this`, nếu tập hợp rỗng thì ném `NoSuchElementException` |
|        `last()`        | Trả về phần tử cuối cùng (lớn nhất) trong `this`, nếu tập hợp rỗng thì ném `NoSuchElementException` |
|  `floor(Integer val)`  |       Trả về phần tử lớn nhất trong `this` nhỏ hơn hoặc bằng `val`, không có thì trả về `null`      |
| `ceiling(Integer val)` |       Trả về phần tử nhỏ nhất trong `this` lớn hơn hoặc bằng `val`, không có thì trả về `null`      |
|  `higher(Integer val)` |            Trả về phần tử nhỏ nhất trong `this` lớn hơn `val`, không có thì trả về `null`           |
|  `lower(Integer val)`  |            Trả về phần tử lớn nhất trong `this` nhỏ hơn `val`, không có thì trả về `null`           |
|      `pollFirst()`     |               Trả về và xóa phần tử đầu tiên trong `this`, không có thì trả về `null`               |
|      `pollLast()`      |               Trả về và xóa phần tử cuối cùng trong `this`, không có thì trả về `null`              |

Ví dụ mã nguồn:

```java
import java.util.TreeSet;

public class Main {
    static int[] a = {4,7,1,2,3,6};
    
    public static void main(String[] args) {
        TreeSet<Integer> set = new TreeSet<>();
        for(int v:a) {
            set.add(v);
        }
        Integer a2 = set.first();
        System.out.println(a2); // Trả về 1
        Integer a3 = set.last();
        System.out.println(a3); // Trả về 7
        Integer a4 = set.floor(5);
        System.out.println(a4); // Trả về 4
        Integer a5 = set.ceiling(6);
        System.out.println(a5); // Trả về 6
        Integer a6 = set.higher(7);
        System.out.println(a6); // Trả về null
        Integer a7 = set.lower(2);
        System.out.println(a7); // Trả về 1
        Integer a8 = set.pollFirst();
        System.out.println(a8); // Trả về 1
        Integer a9 = set.pollLast();
        System.out.println(a9); // Trả về 7
    }
}
```

#### Các phương thức thường dùng của Set

|          Tên hàm          |                                                        Chức năng                                                        |
| :-----------------------: | :---------------------------------------------------------------------------------------------------------------------: |
|          `size()`         |                                          Trả về kích thước của tập hợp hiện tại                                         |
|     `add(Integer val)`    |                                                  Chèn `val` vào tập hợp                                                 |
|  `contains(Integer val)`  |                                      Kiểm tra trong tập hợp có phần tử `val` không                                      |
|   `addAll(Collection e)`  |                               Thêm tất cả phần tử trong container `e` vào tập hợp hiện tại                              |
| `retainAll(Collection e)` | Xóa các phần tử trong tập hợp hiện tại không xuất hiện trong container `e`, tức là tìm giao của tập hợp hiện tại và `e` |
| `removeAll(Collection e)` |    Xóa các phần tử trong tập hợp hiện tại xuất hiện trong container `e`, tức là tìm hiệu của tập hợp hiện tại và `e`    |

```java
import java.io.PrintWriter;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.Set;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static Set<Integer> s1 = new HashSet<>();
    static Set<Integer> s2 = new LinkedHashSet<>();
    
    static void add() {
        s1.add(1);
    }
    
    static void contains() {  // Kiểm tra trong set có phần tử giá trị 2 hay không, có trả về true, ngược lại trả về false 
        s1.contains(2);
    }
    
    static void test1() {  // Hợp của s1 và s2 
        Set<Integer> res = new HashSet<>();
        res.addAll(s1);
        res.addAll(s2);
    }
    
    static void test2() {  // Giao của s1 và s2 
        Set<Integer> res = new HashSet<>();
        res.addAll(s1);
        res.retainAll(s2);
    }
    
    static void test3() {  // Hiệu: s1 - s2 
        Set<Integer> res = new HashSet<>();
        res.addAll(s1);
        res.removeAll(s2);
    }
}
```

#### Duyệt

```java
import java.io.PrintWriter;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.Set;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    static Set<Integer> s1 = new HashSet<>();
    static Set<Integer> s2 = new LinkedHashSet<>();
    
    static void test() {
        for (int key : s1) {
            out.println(key);
        }
        out.close();
    }
}
```

### Map

`Map` là một cấu trúc dữ liệu duy trì các cặp khóa-giá trị `<Key, Value>`, trong đó `Key` là duy nhất.

#### HashMap

`Map` chèn ở vị trí ngẫu nhiên.

##### Khởi tạo

```java
Map<Integer, Integer> map1 = new HashMap<>();
```

#### LinkedHashMap

`Map` giữ nguyên thứ tự chèn.

##### Khởi tạo

```java
Map<Integer, Integer> map2 = new LinkedHashMap<>();
```

#### TreeMap

`Map` giữ cho `key` có thứ tự, mặc định tăng dần.

##### Khởi tạo

```java
Map<Integer, Integer> map3 = new TreeMap<>();
Map<Integer, Integer> map4 = new TreeMap<>((x, y) -> {return y - x;});  // Giảm dần
```

#### Các phương thức thường dùng

Dưới đây đều dùng `this` thay thế cho `Map<Integer, Integer>` hiện tại:

|              Tên hàm              |                                Chức năng                                |
| :-------------------------------: | :---------------------------------------------------------------------: |
| `put(Integer key, Integer value)` |                      Chèn `<key, value>` vào `this`                     |
|              `size()`             |                       Trả về kích thước của `this`                      |
|     `containsKey(Integer key)`    | Kiểm tra trong `this` có tồn tại phần tử nào có khóa là `key` hay không |
|         `get(Integer key)`        |     Trả về giá trị tương ứng với phần tử có khóa `key` trong `this`     |
|             `keySet()`            |  Trả về khóa của tất cả các phần tử trong `this` dưới dạng một tập hợp  |

Ví dụ sử dụng:

```java
import java.io.PrintWriter;
import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.TreeMap;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    static Map<Integer, Integer> map1 = new HashMap<>();
    static Map<Integer, Integer> map2 = new LinkedHashMap<>();
    static Map<Integer, Integer> map3 = new TreeMap<>();
    static Map<Integer, Integer> map4 = new TreeMap<>((x,y)->{return y-x;});
    
    static void put(){  // Chèn phần tử có key là 1, value là 1
        map1.put(1, 1);
    }
    static void get(){  // Trả về value có key là 1
        map1.get(1);
    }
    static void containsKey(){  // Kiểm tra xem có cặp khóa-giá trị nào có key là 1 hay không
        map1.containsKey(1);
    }
    static void KeySet(){
        map1.keySet();
    }
}
```

#### Duyệt

```java
import java.io.PrintWriter;
import java.util.HashMap;
import java.util.Map;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    static Map<Integer, Integer> map1 = new HashMap<>();
    
    static void print() {
        for (int key : map1.keySet()) {
            out.println(key + " " + map1.get(key));
        }
    }
}
```

Tất nhiên, kiểu của khóa và giá trị cũng có thể thay đổi. Ví dụ `Map` cũng có thể được định nghĩa là:

```java
Map<String, Set<Integer>> map = new HashMap<>();
```

## Arrays

`Arrays` là lớp tiện ích thao tác với mảng trong `java.util`. Các phương thức đều là phương thức tĩnh, có thể gọi trực tiếp bằng tên lớp.

### Arrays.sort()

`Arrays.sort()` dùng để sắp xếp mảng, các phương thức nạp chồng chính như sau:

```java
import java.util.Arrays;
import java.util.Comparator;

public class Main {
    static int[] a = new int[10];
    static Integer[] b = new Integer[10];
    static int firstIdx, lastIdx;
    
    public static void main(String[] args) {
        Arrays.sort(a);  // 1 
        Arrays.sort(a, firstIdx, lastIdx);  // 2 
        Arrays.sort(b, new Comparator<Integer>() {  // 3 
            @Override
            public int compare(Integer o1, Integer o2) {
                return o2 - o1;
            }
        });
        Arrays.sort(b, firstIdx, lastIdx, new Comparator<Integer>() {  // 4 
            @Override
            public int compare(Integer o1, Integer o2) {
                return o2 - o1;
            }
        });
        // Do từ Java 8 có biểu thức Lambda, nạp chồng thứ ba và thứ tư cũng có thể viết thành 
        Arrays.sort(b, (x, y) -> {  // 5 
            return y - x;
        });
        Arrays.sort(b, (x, y) -> {  // 6 
            return y - x;
        });
    }
}
```

Ý nghĩa của các phương thức nạp chồng tương ứng với số thứ tự:

1.  Sắp xếp mảng `a`, mặc định tăng dần.
2.  Sắp xếp vị trí chỉ định của mảng `a`, mặc định tăng dần, khoảng sắp xếp là nửa đóng bên trái mở bên phải `[firstIdx, lastIdx)`.
3.  Sắp xếp mảng `a` theo dạng tùy chỉnh, tham số thứ hai `-` tham số thứ nhất là giảm dần, tham số thứ nhất `-` tham số thứ hai là tăng dần; khi tùy chỉnh bộ so sánh sắp xếp, kiểu phần tử của mảng phải là kiểu đối tượng.
4.  Sắp xếp tùy chỉnh cho vị trí chỉ định của mảng `a`, khoảng sắp xếp là nửa đóng bên trái mở bên phải `[firstIdx, lastIdx)`; khi tùy chỉnh bộ so sánh sắp xếp, kiểu phần tử của mảng phải là kiểu đối tượng.
5.  Tương tự 3, dùng biểu thức Lambda để tối ưu độ dài mã nguồn.
6.  Tương tự 4, dùng biểu thức Lambda để tối ưu độ dài mã nguồn.

???+ note "Hàm bên dưới của `Arrays.sort()`"
    1.  Khi kiểu phần tử mảng tham số của `Arrays.sort` là kiểu dữ liệu nguyên thủy (`byte`, `short`, `char`, `int`, `long`, `double`, `float`), mặc định là `DualPivotQuicksort` (QuickSort hai trục), độ phức tạp trong trường hợp xấu nhất có thể đạt $O(n^2)$.
    2.  Khi kiểu phần tử mảng tham số của `Arrays.sort` không phải kiểu dữ liệu nguyên thủy, mặc định sẽ là `legacyMergeSort` và `TimSort` (sắp xếp trộn), độ phức tạp là $O(n\log n)$.

Có thể kiểm chứng qua đoạn mã sau:

???+ example "[Codeforces 1646B - Quality vs Quantity](https://codeforces.com/problemset/problem/1646/B)"
    Có $n$ số nguyên, bạn cần chia chúng thành hai nhóm. Liệu có tồn tại một nhóm có độ dài nhỏ hơn nhóm kia, đồng thời tổng lại lớn hơn nó hay không.

??? note "Mã nguồn bài tập ví dụ"
    ```java
    import java.io.BufferedReader;
    import java.io.IOException;
    import java.io.InputStreamReader;
    import java.io.PrintWriter;
    import java.util.Arrays;
    import java.util.StringTokenizer;
    
    public class Main {
        static class FastReader {
            StringTokenizer st;
            BufferedReader br;
            
            public FastReader() {
                br = new BufferedReader(new InputStreamReader(System.in));
            }
            
            String next() {
                while (st == null || !st.hasMoreElements()) {
                    try {
                        st = new StringTokenizer(br.readLine());
                    } catch (IOException e) {
                        e.printStackTrace();
                    }
                }
                return st.nextToken();
            }
            
            int nextInt() {
                return Integer.parseInt(next());
            }
            
            long nextLong() {
                return Long.parseLong(next());
            }
            
            double nextDouble() {
                return Double.parseDouble(next());
            }
            
            String nextLine() {
                String str = "";
                try {
                    str = br.readLine();
                } catch (IOException e) {
                    e.printStackTrace();
                }
                return str;
            }
        }
        
        static PrintWriter out = new PrintWriter(System.out);
        static FastReader in = new FastReader();
        
        static void solve() {
            int n = in.nextInt();
            // Ở đây nếu đổi kiểu mảng từ Integer sang int sẽ dẫn đến TLE
            Integer[] a = new Integer[n + 10];
            for (int i = 1; i <= n; i++) {
                a[i] = in.nextInt();
            }
            Arrays.sort(a, 1, n + 1);
            long left = a[1];
            long right = 0;
            int x = n;
            for (int i = 2; i < x; i++, x--) {
                left = left + a[i];
                right = right + a[x];
                if (right > left) {
                    out.println("YES");
                    return;
                }
            }
            out.println("NO");
        }
        
        public static void main(String[] args) {
            int t = in.nextInt();
            while (t-- > 0) {
                solve();
            }
            out.close();
        }
    }
    ```

### Arrays.binarySearch()

`Arrays.binarySearch()` dùng để tìm kiếm nhị phân trên một đoạn liên tục trong mảng, điều kiện tiên quyết là mảng phải có thứ tự, độ phức tạp thời gian là $O(\log n)$. Các phương thức nạp chồng chính như sau:

```java
import java.util.Arrays;

public class Main {
    static int[] a = new int[10];
    static Integer[] b = new Integer[10];
    static int firstIdx, lastIdx;
    static int key;
    
    public static void main(String[] args) {
        Arrays.binarySearch(a, key);  // 1 
        Arrays.binarySearch(a, firstIdx, lastIdx, key);  // 2 
    }
}
```

Mã nguồn như sau:

```java
private static int binarySearch0(int[] a, int fromIndex, int toIndex, int key) {
    int low = fromIndex;
    int high = toIndex - 1;
    
    while (low <= high) {
        int mid = (low + high) >>> 1;
        int midVal = a[mid];
        
        if (midVal < key)
            low = mid + 1;
        else if (midVal > key)
            high = mid - 1;
        else
            return mid; // key found
    }
    return -(low + 1);  // key not found.
}
```

Ý nghĩa của các phương thức nạp chồng tương ứng với số thứ tự:

1.  Tìm kiếm nhị phân xem `key` có tồn tại trong mảng `a` hay không; nếu tồn tại thì trả về chỉ số của nó. Nếu không tồn tại, trả về một số âm.
2.  Tìm kiếm nhị phân xem `key` có tồn tại trong mảng `a` hay không; nếu tồn tại thì trả về chỉ số của nó, khoảng tìm kiếm là nửa đóng bên trái mở bên phải `[firstIdx,lastIdx)`. Nếu không tồn tại, trả về một số âm.

### Arrays.fill()

Phương thức `Arrays.fill()` gán giá trị đồng nhất cho các phần tử ở vị trí liên tiếp trong mảng. Các tham số nó nhận vào là mảng, `fromIndex`, `toIndex` và giá trị cần điền. Sau khi thực thi phương thức, tất cả các phần tử trong khoảng nửa đóng bên trái mở bên phải `[fromIndex,toIndex)` của mảng đều mang giá trị cần điền.

## Collections

`Collections` là lớp tiện ích thao tác với tập hợp trong `java.util`. Các phương thức đều là phương thức tĩnh, có thể gọi trực tiếp bằng tên lớp.

### Collections.sort()

Nguyên lý bên dưới của `Collections.sort()` là chuyển toàn bộ phần tử trong đó thành mảng để gọi `Arrays.sort()`, sau khi sắp xếp xong thì gán ngược lại vào tập hợp ban đầu. Do kiểu phần tử của `Collection` trong Java đều là kiểu đối tượng, nên luôn được xử lý bằng sắp xếp trộn (Merge Sort).

Phương thức này không thể sắp xếp một khoảng chỉ định của tập hợp.

Mã nguồn bên dưới:

```java
default void sort(Comparator<? super E> c) {
    Object[] a = this.toArray();
    Arrays.sort(a, (Comparator) c);
    ListIterator<E> i = this.listIterator();
    for (Object e : a) {
        i.next();
        i.set((E) e);
    }
}
```

### Collections.binarySearch()

`Collections.binarySearch()` tìm kiếm tập hợp bằng phương pháp tìm kiếm nhị phân, chức năng giống với `Arrays.binarySearch()`.

```java
Collections.binarySearch(list, key);
```

Phương thức này không thể tìm kiếm trên một khoảng chỉ định.

### Collections.swap()

`Collections.swap()` hoán đổi phần tử tại hai vị trí chỉ định trong tập hợp.

```java
 Collections.swap(list, i, j);
```

## Khác

### Vấn đề so sánh số học

Trong Java, nếu chỉ là kiểu số thuần túy, `-0.0 = 0.0`. Nếu là kiểu đối tượng, thì `-0.0 != 0.0`. Nếu thử dùng `Set` để thống kê số lượng hệ số góc, vấn đề này sẽ gây rắc rối. Cách giải quyết được đưa ra là cộng thêm `0.0` vào giá trị của tất cả các hệ số góc trước khi thêm vào `Set`.

```java
import java.io.PrintWriter;

public class Main {
    static PrintWriter out = new PrintWriter(System.out);
    
    static void A() {
        Double a = 0.0;
        Double b = -0.0;
        out.println(a.equals(b));  // false 
    }
    
    static void B() {
        Double a = 0.0;
        Double b = -0.0 + 0.0;
        out.println(a.equals(b));  // true 
    }
    
    static void C() {
        double a = 0.0;
        double b = -0.0;
        out.println(a == b);  // true 
    }
    
    
    public static void main(String[] args) {
        A();
        B();
        C();
        out.close();
    }
}
```

## Tài liệu tham khảo

[^ref1]: [Input & Output - USACO Guide](https://usaco.guide/general/input-output?lang=java#method-3---io-template)
