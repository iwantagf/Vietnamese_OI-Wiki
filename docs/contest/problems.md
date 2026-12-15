author: StudyingFather, NachtgeistW, countercurrent-time, Ir1d, H-J-Granger, Chrogeek, sshwy, Suyun514, hsfzLZH1, CBW2007, Xeonacid, kawa-yoiko, Konano

Trong các kỳ thi thuật toán, có rất nhiều dạng bài tập khác nhau.

## Bài toán truyền thống

**Bài toán truyền thống** là dạng bài phổ biến hơn cả trong các kỳ thi thuật toán hiện nay.

Thí sinh cần nộp mã nguồn, hệ thống chấm bài sẽ sử dụng các dữ liệu đầu vào và dữ liệu đầu ra tương ứng đã chuẩn bị trước làm các test case[^note1], biên dịch mã nguồn thí sinh nộp[^note2], cho chương trình của thí sinh đọc dữ liệu đầu vào, so sánh đầu ra của thí sinh với đầu ra đã chuẩn bị trước để phán đoán chương trình của thí sinh có đúng hay không. Phương thức chấm bài này được gọi là **chấm hộp đen**[^note3].

Đối với một test case, thường sẽ thiết lập thêm giới hạn thời gian và giới hạn bộ nhớ.

Giới hạn thời gian là giới hạn về thời gian chạy của chương trình[^note4]. Thời gian chạy của chương trình thí sinh trên một test case không được vượt quá giới hạn thời gian đã cho.

Giới hạn bộ nhớ là giới hạn về lượng bộ nhớ mà chương trình sử dụng. Dung lượng bộ nhớ tối đa mà chương trình thí sinh chiếm dụng khi chạy không được vượt quá giới hạn bộ nhớ đã cho.

Sau khi chương trình kết thúc bình thường, đầu ra của thí sinh sẽ được đối chiếu với đầu ra của test case. Việc đối chiếu này thông thường sẽ lọc bỏ ký tự xuống dòng ở cuối tệp và khoảng trắng ở cuối mỗi dòng trước, sau đó mới đối chiếu toàn bộ văn bản. Đối với một số bài toán đặc biệt, sẽ sử dụng [Special Judge](../tools/special-judge.md) để đối chiếu.

Sau khi quá trình này kết thúc, hệ thống chấm bài sẽ căn cứ vào trạng thái chạy của chương trình để đưa ra các **kết quả chấm bài** khác nhau[^note5]:

-   Accepted (AC): Chương trình của thí sinh được chấp nhận.
-   Compile Error (CE): Chương trình của thí sinh không thể biên dịch bình thường.
-   Wrong Answer (WA): Chương trình của thí sinh kết thúc bình thường, nhưng đầu ra của chương trình không khớp với đầu ra của test case.
-   Presentation Error (PE): Chương trình của thí sinh kết thúc bình thường, nhưng định dạng không đúng yêu cầu[^note6].
-   Runtime Error (RE): Chương trình của thí sinh kết thúc bất thường (giá trị trả về khi chương trình kết thúc khác 0).
-   Time Limit Exceeded (TLE): Thời gian chạy của chương trình thí sinh vượt quá giới hạn thời gian đã cho.
-   Memory Limit Exceeded (MLE): Dung lượng bộ nhớ tối đa mà chương trình thí sinh chiếm dụng vượt quá giới hạn bộ nhớ đã cho.
-   Output Limit Exceeded (OLE): Lượng nội dung mà chương trình thí sinh xuất ra vượt quá giới hạn tối đa.

Trong các kỳ thi ICPC, chương trình của bạn cần đạt trạng thái AC trên tất cả các test case của một bài toán thì mới được tính là vượt qua bài toán đó. Trong các kỳ thi OI, khi đạt trạng thái AC ở một test case, bạn có thể nhận được số điểm của test case đó[^note7].

## Bài toán nộp đáp án

**Bài toán nộp đáp án** là dạng bài nộp trực tiếp kết quả. Dạng bài này thường cung cấp các tệp đầu vào, yêu cầu nộp tệp nén, thư mục hoặc các tệp thuần chứa `XXX1.out`, `XXX2.out`, `XXX3.out`…`XXXn.out`.

Sau khi nộp đáp án, hệ thống chấm bài sẽ so sánh tệp đáp án với đáp án chuẩn, dựa trên mức độ tối ưu của đáp án và mức độ hoàn thành nhiệm vụ của thí sinh để cho một số điểm nhất định.

Vì bài toán nộp đáp án không cần chạy chương trình nguồn, nên dạng bài này không có giới hạn thời gian và giới hạn bộ nhớ.

Thông thường có hai cách để làm dạng bài này:

-   Giải thủ công. Cách này đơn giản trực tiếp, nhưng khi gặp dữ liệu lớn thì đành bó tay.
-   Viết một chương trình để thu được tệp đáp án.

## Bài toán tương tác

**Bài toán tương tác** là dạng bài đòi hỏi chương trình của thí sinh phải tương tác với chương trình chấm để hoàn thành nhiệm vụ. Một tình huống phổ biến là chương trình của thí sinh gửi truy vấn tới chương trình chấm và nhận lại phản hồi từ nó. Chương trình chấm có thể đặt ra giới hạn đối với số lần truy vấn của thí sinh, hoặc điều chỉnh chiến lược phản hồi nhằm làm tăng số lần truy vấn nhiều nhất có thể, điều này cũng mang lại nhiều biến hóa hơn cho bài toán.

Để xem hướng dẫn chi tiết hơn về bài toán tương tác, bạn có thể tham khảo [Bài toán tương tác](./interaction.md).

Chủ yếu có hai phương thức tương tác như sau. Tuy có sự khác biệt không nhỏ về mặt kỹ thuật, nhưng xét về bản chất thuật toán được kiểm tra thì chúng không có sự khác biệt thực sự.

### Tương tác STDIO

Tương tác STDIO (tương tác I/O chuẩn) là phương thức tương tác trên các nền tảng trực tuyến như Codeforces, AtCoder, đồng thời cũng là tiêu chuẩn trong hệ thống các giải đấu ICPC. Codeforces có cung cấp một bản [hướng dẫn ngắn gọn (tiếng Anh)](https://codeforces.com/blog/entry/45307).

???+ note "Bài tập ví dụ [LOJ #559.「LibreOJ Round #9」Mê cung của ZQC](https://loj.ac/problem/559)"
    Vui lòng chú ý phần nội dung bổ sung ở phía dưới cùng.
    
    Đây là một bài toán tương tác.
    
    Bạn đang ở trong một mê cung tối tăm gồm $n \times m$ ô vuông, cần phải đi tới đích của mê cung này để hoàn thành thử thách mê cung.
    
    Ban đầu, bạn đứng tại điểm xuất phát của mê cung là $(1,1)$ và hướng mặt sang bên phải, đích nằm tại $(n,m)$. Hai ô vuông bất kỳ trong mê cung đều liên thông với nhau và chỉ có duy nhất một đường đi, khoảng cách giữa hai ô vuông kề nhau (tức là liên thông bốn hướng trên, dưới, trái, phải) là một đơn vị độ dài. Giữa hai ô vuông kề nhau có thể có tường, độ dày của tường rất nhỏ so với ô vuông nên có thể bỏ qua. Biên của mê cung đều có tường, và mỗi bức tường đều thông với biên. Mê cung hoàn toàn tối tăm, điều này có nghĩa là bạn không thể thu được bất kỳ thông tin nào ngoài $(n,m)$.
    
    Để hạn chế bị lạc trong điều kiện tối tăm, mỗi lần tiến lên bạn chỉ có thể xuất phát từ ô hiện tại, men theo bức tường bên trái hoặc bên phải, dùng tay trái hoặc tay phải vịn vào tường để tiến lên, sao cho bàn tay đang vịn tường di chuyển một khoảng cách đúng bằng một đơn vị độ dài. Cần lưu ý rằng nếu không có tường ở bên trái hoặc bên phải thì không thể tiến lên theo hướng phía đó.
    
    Ở trong bóng tối quá lâu sẽ khiến bạn cảm thấy sợ hãi, vì vậy bạn cần thoát khỏi mê cung càng sớm càng tốt. Nếu bạn không thoát khỏi mê cung trong số bước quy định, thử thách sẽ thất bại.

Đối với dạng bài này, thí sinh chỉ cần ghi truy vấn ra đầu ra chuẩn như bình thường, sau khi **xả bộ đệm đầu ra** (flush) thì đọc kết quả từ đầu vào chuẩn. Sau khi chương trình của thí sinh xả bộ đệm đầu ra, chương trình chấm được kết nối với nó qua đường ống (gọi là bộ tương tác - interactor) mới có thể lập tức nhận được dữ liệu này. Trong C/C++, `fflush(stdout)` và `std::cout << std::flush` có thể thực hiện thao tác này (khi dùng `std::cout << std::endl` để xuống dòng cũng sẽ tự động xả bộ đệm, nhưng `std::cout << '\n'` thì không); trong Pascal là `flush(output)`.

### Tương tác Grader

Phương thức tương tác Grader thường thấy ở các kỳ thi OI quốc tế như IOI, APIO (đặc biệt là các kỳ thi sử dụng nền tảng CMS).

???+ note "Bài tập ví dụ [UOJ #206.【APIO2016】Gap](https://uoj.ac/problem/206)"
    Có $N$ số nguyên không âm tăng ngặt $a_1,a_2,\cdots,a_N (0\leq a_1<a_2<\cdots<a_N\leq 10^{18})$. Bạn cần tìm giá trị lớn nhất trong các hiệu $a_{i+1}−a_i (1\leq i\leq N−1)$.
    
    Chương trình của bạn không thể đọc trực tiếp dãy số nguyên này, nhưng bạn có thể truy vấn thông tin của dãy số thông qua các hàm được cung cấp sẵn. Về chi tiết của các hàm truy vấn, vui lòng tham khảo phần chi tiết cài đặt bên dưới tùy theo ngôn ngữ bạn sử dụng.
    
    Bạn cần cài đặt một hàm, hàm này trả về giá trị lớn nhất trong các hiệu $a_{i+1}−a_i (1\leq i\leq N−1)$.

Đối với dạng bài này, thí sinh chỉ cần viết một hàm cụ thể để hoàn thành một nhiệm vụ nào đó, hàm này gọi một số hàm phụ trợ đã cho để tương tác. Để thuận tiện cho thí sinh kiểm tra trên máy cục bộ, đề bài sẽ phát kèm một tệp tiêu đề (header file) và một chương trình chấm tham khảo `grader.cpp` (đối với ngôn ngữ Pascal là một thư viện `graderlib`), thí sinh biên dịch chương trình của mình cùng với `grader.cpp` để thu được tệp thực thi.

```sh
g++ grader.cpp my_solution.cpp -o my_solution -Wall -O2
./my_solution   # Thực thi chương trình
```

Chương trình thu được sau khi biên dịch hoạt động tương tự như chương trình của bài toán truyền thống. Nó sẽ mở một tệp cố định, đọc dữ liệu theo một định dạng cố định, gọi hàm do thí sinh viết, rồi hiển thị kết quả cùng một số thông tin (ví dụ như số lần truy vấn, tính đúng đắn của đáp án) lên đầu ra chuẩn.

Khi chấm bài thực tế, chương trình của thí sinh sẽ được biên dịch cùng với một tệp `grader.cpp` khác. Tệp `grader.cpp` này sẽ gọi hàm do thí sinh viết theo cách tương tự và ghi nhận điểm số. Thông thường, toàn bộ các ký hiệu toàn cục (global symbols) của phiên bản `grader.cpp` này đều được đặt là `static`, tức là không thể bẻ khóa nó bằng cách đặt tên trùng lặp; hơn nữa mọi hành vi cố gắng vượt qua giới hạn của grader đều sẽ bị xử thua cuộc (disqualification).

### Sự khác biệt

Một ưu điểm rõ rệt của tương tác STDIO là nó có thể hỗ trợ mọi ngôn ngữ lập trình, nhưng chi phí thời gian cho việc nhập xuất dễ trở thành nút thắt cổ chai trong thiết kế bài toán, dẫn đến đôi khi không thể phân biệt được sự khác biệt về hiệu suất thời gian của chương trình; ngược lại, tương tác Grader có chi phí gọi hàm không lớn, nên thường có thể cho phép số lần truy vấn ở mức $10^6$, nhưng hạn chế về ngôn ngữ lập trình lại là điểm yếu của nó.

Nếu tự thiết kế bài toán hoặc tổ chức kỳ thi, cần cân nhắc và so sánh kỹ lưỡng giữa hai phương thức này.

## Bài toán truyền thông

**Bài toán truyền thông** là dạng bài đòi hỏi hai chương trình của thí sinh phải truyền thông tin cho nhau, phối hợp để hoàn thành một nhiệm vụ nào đó. Chương trình thứ nhất nhận đầu vào của bài toán và tạo ra một số đầu ra; đầu vào của chương trình thứ hai sẽ liên quan đến đầu ra của chương trình thứ nhất (đôi khi được truyền nguyên vẹn như một tham số, đôi khi được xử lý bởi phía máy chấm), và nó cần tạo ra lời giải của bài toán.

Ví dụ về bài toán truyền thông có: [UOJ #178. Thiệp chúc mừng năm mới](https://uoj.ac/problem/178), [#454.【UER #8】Ném tuyết](https://uoj.ac/problem/454), v.v.

Cách kiểm tra trên máy cục bộ rất đa dạng tùy theo thiết lập của từng bài toán, các hình thức thường dùng như:

-   Nhập thủ công
-   Viết một chương trình phụ trợ để chuyển đổi đầu ra của chương trình thứ nhất thành đầu vào của chương trình thứ hai
-   Dùng đường ống hai chiều (bidirectional pipe) để nối đầu vào/đầu ra chuẩn của hai chương trình với nhau

Do sự hỗ trợ của các nền tảng chấm bài đối với bài toán truyền thông còn hạn chế, nên cho đến nay, dạng bài này chỉ thường xuất hiện ở hệ thống các kỳ thi IOI và một số ít nền tảng trực tuyến như UOJ. Đây vẫn là một lĩnh vực còn nhiều tiềm năng để khám phá.

## Bài toán hoàn thiện hàm

**Bài toán hoàn thiện hàm** là dạng bài yêu cầu thí sinh hoàn thiện nốt chương trình. Có thể hiểu là trong một bài toán tương tác, đề bài đã cho sẵn mã nguồn của thí sinh và yêu cầu viết các hàm phụ trợ.

Thường có các hình thức sau:

-   Cho sẵn một chương trình và cho biết đoạn mã cần hoàn thiện sẽ được nhúng vào vị trí nào.
-   Không đưa ra chương trình, mà truyền thông tin đầu vào dưới dạng tham số của hàm cần nộp.

Dạng bài này xuất hiện khá phổ biến trên [LeetCode](https://leetcode.com/) và [PTA - Pintia](https://pintia.cn/problem-sets).

## Các dạng khác

???+ note "Bài tập ví dụ [Quine](https://loj.ac/problem/4)"
    Viết một chương trình sao cho nó có thể xuất ra chính mã nguồn của mình.
    
    Mã nguồn phải chứa ít nhất mười ký tự hiển thị được.

Bài toán này rất kinh điển, nhưng trên đại đa số các hệ thống OJ đều rất khó cài đặt.

??? note "Mã nguồn tham khảo"
    **Chú ý**: Mã nguồn không bao gồm dòng đầu tiên bên dưới (tức `// clang-format off`).
    
    ```cpp
    // clang-format off
    #include<cstdio>
    
    char *s={"#include<cstdio>%cchar *s={%c%s%c};%cint main(){printf(s,10,34,s,34,10);return 0;}"};
    
    int main(){printf(s,10,34,s,34,10);return 0;}
    ```

## Tài liệu tham khảo và chú thích

[^note1]: Vì những hạn chế về mặt kỹ thuật và tài nguyên, trong đa số trường hợp, các test case của một bài toán không thể bao phủ toàn bộ dữ liệu thỏa mãn giới hạn dữ liệu.

[^note2]: Đối với các ngôn ngữ thông dịch như Python thì chương trình sẽ được trình thông dịch giải thích và chạy trực tiếp.

[^note3]: Thực tế việc cài đặt hệ thống chấm bài phức tạp hơn thế này nhiều, ở đây chỉ giới thiệu sơ lược quy trình chấm bài của hệ thống.

[^note4]: Nói một cách chính xác, thông thường là thời gian ở chế độ người dùng (user time) của chương trình.

[^note5]: Phần lớn các kết quả chấm bài ở đây cũng áp dụng cho các dạng bài toán khác.

[^note6]: Đa số các hệ thống chấm bài sẽ gộp trạng thái PE vào trong trạng thái WA.

[^note7]: Một số test case có thể có điểm thành phần (partial score); thí sinh khi hoàn thành một phần nhiệm vụ của test case, hoặc khi đầu ra của thí sinh đúng nhưng chưa đủ tối ưu, có thể nhận được một tỷ lệ điểm nhất định.
