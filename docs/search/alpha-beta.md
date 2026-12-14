Trang này sẽ giới thiệu ngắn gọn về thuật toán Minimax và cắt tỉa Alpha–Beta.

## Thuật toán Minimax

Thuật toán Minimax, còn gọi là thuật toán cực tiểu hóa cực đại, là một thuật toán tối thiểu hóa tổn thất tiềm ẩn trong tình huống xấu nhất (tức tổn thất lớn nhất).

### Quá trình

Trong trò chơi đối kháng hai người có tổng bằng không với trạng thái xác định, thường cần thực hiện tìm kiếm đối kháng bằng cách xây dựng một cây tìm kiếm mà mỗi nút biểu diễn một trạng thái xác định. Tầng lẻ đến lượt phe ta hành động, tầng chẵn đến lượt đối phương hành động. Ta gán cho mỗi nút lá trên cây tìm kiếm một giá trị đánh giá; giá trị đánh giá càng lớn thể hiện khả năng thắng của phe ta càng cao. Phe ta luôn hướng tới khả năng thắng lớn hơn, trong khi đối phương sẽ tìm cách làm giảm khả năng thắng của phe ta; thể hiện trên cây tìm kiếm là các nút ở tầng lẻ (nút của phe ta) luôn chọn trạng thái nút con có khả năng thắng lớn nhất, còn các nút ở tầng chẵn (nút của đối phương) luôn chọn trạng thái nút con có khả năng thắng (của phe ta) nhỏ nhất.

Trong thuật toán Minimax, cây tìm kiếm được duyệt từ trên xuống dưới, khi quay lui sẽ sử dụng thông tin từ cây con để cập nhật đáp án, cuối cùng thu được giá trị tại nút gốc — đó chính là điểm số lớn nhất mà phe ta có thể đạt được khi cả hai bên đều áp dụng chiến lược tối ưu.

### Ví dụ

Hãy xem một ví dụ đơn giản.

Gọi phe ta là MAX, đối phương là MIN, minh họa như sau:

![](images/minimax-1.svg)

Chẳng hạn, với thế cờ như sau, giả sử tìm kiếm từ trái sang phải, giá trị tại nút gốc là khả năng thắng của phe ta:

![](images/minimax-2.svg)

Phe ta nên chọn nhánh ở giữa. Bởi vì, nếu chọn nhánh bên trái, khả năng thắng xấu nhất là $3$; nếu chọn nhánh ở giữa, khả năng thắng xấu nhất là $15$; nếu chọn nhánh bên phải, khả năng thắng xấu nhất là $1$. Mặc dù chọn nhánh bên phải có thể có khả năng thắng là $22$, nhưng đối phương đủ lý trí sẽ khiến phe ta chỉ có khả năng thắng là $1$. Như vậy, sau khi cân nhắc, rõ ràng chọn nhánh ở giữa là tối ưu hơn.

![](images/minimax-3.svg)

Thực tế, khi xét nhánh bên phải, ngay khi phát hiện khả năng thắng có thể là $1$ thì không cần xét tiếp các nhánh có khả năng thắng là $12$, $20$, $22$ nữa. Bởi vì so với khả năng thắng của hai nhánh bên trái, đã có thể khẳng định nhánh bên phải không phải là lựa chọn tốt nhất.

Thuật toán Minimax thuần túy thường cần xây dựng một cây tìm kiếm khổng lồ, độ phức tạp thời gian và không gian đều không thể chấp nhận được. Trong khi đó, cắt tỉa Alpha–Beta là một phương pháp tối ưu hóa Minimax bằng cách sử dụng cận trên và cận dưới điểm số của hai bên tại mỗi nút trên cây tìm kiếm để thực hiện cắt tỉa.

Lưu ý rằng trong các bài toán khác nhau, ý nghĩa giá trị của nút trên cây tìm kiếm cũng khác nhau: nó có thể là giá trị đánh giá, điểm số, xác suất thắng, v.v. Để thuận tiện, phần dưới đây gọi chung là điểm số.

## Cắt tỉa Alpha–Beta

Cắt tỉa Alpha–Beta là kỹ thuật cắt tỉa tìm kiếm dành cho thuật toán Minimax.

### Quá trình

Trong thuật toán Minimax, nếu đã biết điểm số của tất cả các nút con của một nút, ta có thể tính được điểm số của nút đó: đối với nút MAX, lấy điểm số lớn nhất; đối với nút MIN, lấy điểm số nhỏ nhất.

Khi việc tìm kiếm một nút chưa hoàn tất, tuy chưa thể tính được điểm số của nút đó, nhưng có thể tính được khoảng giá trị điểm số của hai bên **trong số các nút đã được tìm kiếm cho đến hiện tại**. Khi tìm kiếm, duy trì hai biến $\alpha$ và $\beta$, lần lượt biểu thị cận dưới và cận trên của điểm số mà người chơi Alpha (tức bên tìm kiếm điểm số lớn nhất) và người chơi Beta (tức bên tìm kiếm điểm số nhỏ nhất) có thể đảm bảo đạt được khi thế cờ đi đến nút đó, **xét trên tất cả các nút đã được tìm kiếm**.

Chiến lược cắt tỉa của cắt tỉa Alpha–Beta phụ thuộc vào giá trị của $\alpha$ và $\beta$ khi tìm kiếm nút hiện tại. Nếu nút hiện tại là nút MAX, người chơi Alpha có thể tiếp tục tìm kiếm các nút con của nó để nâng cao cận dưới điểm số $\alpha$. Tuy nhiên, nếu sau một lần tìm kiếm nào đó đã có $\alpha\ge\beta$, việc tiếp tục tìm kiếm nút này sẽ không ảnh hưởng đến kết quả ván đấu: chỉ cần đi đến nút này, người chơi Alpha đã có thể đảm bảo điểm số ít nhất là $\alpha$; nhưng người chơi Beta đã biết tồn tại một chiến lược (lệch khỏi đường đi hiện tại) có thể đảm bảo điểm số không vượt quá $\beta\le\alpha$, do đó người chơi Beta không cần để thế cờ phát triển đến **nút hiện tại**. Tương tự, nếu nút hiện tại là nút MIN, và sau khi tìm kiếm một nút con nào đó của nó đã phát hiện tại nút này thỏa mãn $\beta\le\alpha$, thì cũng không cần tiếp tục tìm kiếm các nút con khác, vì người chơi Alpha không có lý do gì để đưa thế cờ vào **nút hiện tại**. Tổng hợp cả hai trường hợp ta có: khi $\alpha \geq \beta$, không cần tiếp tục tìm kiếm các nhánh còn lại của nút đó (tức là có thể cắt tỉa). Lưu ý rằng khi $\alpha = \beta$ cũng có thể cắt tỉa, bởi vì đối phương đã có một phương án dự phòng đảm bảo điểm số không tệ hơn $\alpha$ (tức $\beta$) đối với họ, nên việc tiếp tục tìm kiếm các nhánh còn lại sẽ không làm thay đổi kết quả của nút tầng trên.

Trong quá trình tìm kiếm, không cần duy trì điểm số của nút mà chỉ cần duy trì $\alpha$ và $\beta$ là đủ. Ban đầu, đặt $\alpha=-\infty,~\beta=+\infty$. Khi tìm kiếm xuống dưới, cần truyền đồng thời thông tin $\alpha$ và $\beta$ xuống để ghi nhận các phương án dự phòng của hai người chơi.

Khi tìm kiếm xong một nút con, cần cập nhật thông tin tại nút hiện tại. Giả sử nút hiện tại $X$ là nút MAX và vừa tìm kiếm xong nút con $Y$ của nó. Khi đó, giá trị $\beta$ tại nút $X$ không thay đổi, chỉ có giá trị $\alpha$ cần lấy giá trị lớn nhất với điểm số của nút con $Y$. Nếu nút con $Y$ là nút lá, trực tiếp dùng điểm số của nút con $Y$ để cập nhật giá trị $\alpha$ tại nút hiện tại $X$; ngược lại, chỉ cần dùng giá trị $\beta$ của nút con $Y$ để cập nhật giá trị $\alpha$ của nút hiện tại $X$. Lúc này có ba khả năng:

1.  Giá trị $\beta$ của nút con $Y$ nằm nghiêm ngặt giữa giá trị $\alpha$ và giá trị $\beta$ của nút $X$. Vì nút con $Y$ kế thừa giá trị $\alpha$ của nút $X$ và không cập nhật nó, nên sau khi tìm kiếm xong nút con $Y$ mà vẫn có $\beta > \alpha$ thì chứng tỏ không xảy ra cắt tỉa khi tìm kiếm nút con $Y$. Giá trị $\beta$ cuối cùng của nút con $Y$ chính bằng giá trị nhỏ nhất trong số giá trị $\beta$ của nút $X$ mà nó kế thừa và điểm số của tất cả các nút con của nó (tức nút con $Y$). Vì giá trị nhỏ nhất này nhỏ hơn nghiêm ngặt so với giá trị $\beta$ của nút $X$, điều đó chứng tỏ nó chắc chắn là điểm số nhỏ nhất trong tất cả các nút con của nút con $Y$. Do đó, với tư cách là một nút MIN, điểm số của nút con $Y$ chính là giá trị $\beta$ này. Việc dùng nó để cập nhật giá trị $\alpha$ của nút $X$ là hoàn toàn hợp lý.
2.  Giá trị $\beta$ của nút con $Y$ bằng đúng giá trị $\beta$ của nút $X$. Như đã nêu ở trên, điều này chứng tỏ điểm số của tất cả các nút con của nút con $Y$ đều không nhỏ hơn giá trị $\beta$ của nút $X$. Điều này càng cho thấy người chơi Beta không cần để thế cờ đi vào nút $X$: bởi vì chỉ cần người chơi Alpha chọn nút con $Y$, người chơi Beta sẽ không thể đạt được điểm số thấp hơn $\beta$. Do đó, lúc này việc dùng giá trị $\beta$ của nút con $Y$ để cập nhật giá trị $\alpha$ của nút $X$ là nhằm làm cho tại nút $X$ có $\alpha=\beta$, kích hoạt điều kiện cắt tỉa. Hiệu quả của nó hoàn toàn giống với việc dùng điểm số thực tế tại $Y$ — một con số lớn hơn hoặc bằng giá trị $\beta$ tại nút $X$ — để cập nhật giá trị $\alpha$ của nút $X$.
3.  Giá trị $\beta$ của nút con $Y$ nhỏ hơn hoặc bằng giá trị $\alpha$ của nút $X$. Lúc này, nút con $Y$ đã kích hoạt điều kiện cắt tỉa, điểm số thực tế của nó sẽ không vượt quá giá trị $\beta$ của nút con $Y$, và càng không vượt quá giá trị $\alpha$ của nút $X$. Việc dùng điểm số thực tế của nút con $Y$ để cập nhật giá trị $\alpha$ của nút $X$ sẽ không làm thay đổi giá trị $\alpha$. Điều này có hiệu quả giống hệt như việc dùng giá trị $\beta$ của nút con $Y$ để cập nhật giá trị $\alpha$ của nút $X$.

Phân tích này cho thấy, sau khi tìm kiếm xong một nút con nào đó, chỉ trong trường hợp đầu tiên thì $\alpha$ (hoặc $\beta$) mới ghi nhận chính xác điểm số thực tế của nút con này với tư cách là một nút MAX (hoặc nút MIN). Đối với các trường hợp khác, mặc dù nó chưa chắc là điểm số chính xác, nhưng thông tin mà nó cung cấp đủ để đảm bảo việc cắt tỉa là đúng đắn, qua đó không làm ảnh hưởng đến việc ghi nhận điểm số tại nút gốc.

### Ví dụ

Mục này dùng một ví dụ để minh họa cách cập nhật giá trị $\alpha$ và $\beta$ tại các nút trong quá trình tìm kiếm. Trong quá trình đó, cũng tính luôn điểm số tại các nút liên quan. Nhờ vậy, ta có thể quan sát mối quan hệ giữa điểm số thực tế tại mỗi nút với giá trị $\alpha$ và $\beta$ được ghi nhận. Tuy nhiên cần lưu ý rằng khi cài đặt thuật toán này, ta sẽ không tính điểm số thực tế của các nút đó.

Với thế cờ như sau, giả sử tìm kiếm từ trái sang phải:

![](images/alpha-beta-1.svg)

Khi khởi tạo, đặt $\alpha = -\infty,~\beta = +\infty$, và truyền thông tin này xuống theo đường đi tìm kiếm.

![](images/alpha-beta-2.svg)

Khi tìm kiếm đến nút A, do nút con bên trái có điểm số là $3$, mà nút A là nút MIN đang cố tìm nước đi có điểm số nhỏ, nên sửa giá trị $\beta$ thành $3$, vì $3$ nhỏ hơn giá trị $\beta$ hiện tại ($\beta = +\infty$). Sau đó nút con bên phải của nút A có điểm số là $17$, lúc này không sửa giá trị $\beta$ của nút A, vì $17$ lớn hơn giá trị $\beta$ hiện tại ($\beta = 3$). Lúc này, tất cả các nút con của nút A đã được tìm kiếm xong, có thể tính ra điểm số của nút A là $3$, trùng khớp với giá trị $\beta$ được ghi nhận tại nút đó (trường hợp 1 ở trên).

![](images/alpha-beta-3.svg)

Nút A là nút con của nút B, sau khi tính được điểm số của nút A, có thể cập nhật giá trị $\alpha$ và $\beta$ của nút B. Do nút B là nút MAX đang cố tìm nước đi có điểm số lớn, nên sửa giá trị $\alpha$ thành $3$, vì giá trị $\beta$ tại nút con A ($\beta=3$) lớn hơn giá trị $\alpha$ hiện tại ($\alpha = -\infty$). Sau đó, tìm kiếm nút con bên phải C của nút B, và truyền giá trị $\alpha$ và $\beta$ của nút B sang cho nút C.

![](images/alpha-beta-4.svg)

Đối với nút C, do nút con bên trái có điểm số là $2$, mà nút C là nút MIN, nên sửa giá trị $\beta$ thành $2$. Lúc này $\alpha \geq \beta$, do đó các nút con còn lại của nút C không cần tìm kiếm nữa, vì có thể khẳng định người chơi Alpha sẽ không cho phép thế cờ phát triển đến nút C. Lúc này, nút C là nút MIN, điểm số của nó là $2$, không vượt quá giá trị $\beta$ được ghi nhận (trường hợp 3 ở trên). Do tất cả các nút con của nút B đã tìm kiếm xong, có thể tính ra điểm số của nút B là $3$, giống với giá trị $\alpha$ được ghi nhận (trường hợp 1 ở trên).

![](images/alpha-beta-5.svg)

Sau khi tính được điểm số của nút B, vì nút B là một nút con của nút D nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút D. Do nút D là nút MIN, nên sửa giá trị $\beta$ thành $3$. Sau đó nút D truyền giá trị $\alpha$ và $\beta$ cho nút E, nút E lại truyền cho nút F. Đối với nút F, nó chỉ có một nút con có điểm số là $15$; do $15$ lớn hơn giá trị $\beta$ hiện tại mà nút F là nút MIN, nên không cập nhật giá trị $\beta$ của nó, sau đó có thể tính ra điểm số của nút F là $15$, lớn hơn giá trị $\beta$ được ghi nhận (trường hợp 2 ở trên).

![](images/alpha-beta-6.svg)

Sau khi tính được điểm số của nút F, vì nút F là một nút con của nút E nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút E. Nút E là nút MAX, cập nhật giá trị $\alpha$, lúc này $\alpha \geq \beta$, do đó có thể cắt bỏ nhánh còn lại của nút E (tức nút G). Sau đó, vì nút E là nút MAX, đặt điểm số của nút E là $15$, lớn hơn nghiêm ngặt giá trị $\alpha$ được ghi nhận (trường hợp 3 ở trên). Dùng giá trị $\alpha$ của nút E để cập nhật giá trị $\beta$ của nút D, vẫn là $3$. Lúc này, tất cả các nút con của nút D đã tìm kiếm xong, có thể tính ra điểm số của nút D là $3$, bằng với giá trị $\beta$ được ghi nhận (trường hợp 1 ở trên).

![](images/alpha-beta-7.svg)

Sau khi tính được điểm số của nút D, vì nút D là một nút con của nút H nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút H. Nút H là nút MAX, cập nhật $\alpha$. Sau đó, theo thứ tự tìm kiếm, truyền lần lượt giá trị $\alpha$ và $\beta$ của nút H sang cho các nút I, J, K. Đối với nút K, nút con bên trái của nó có điểm số là $2$, mà nút K là nút MIN, cập nhật $\beta$, lúc này $\alpha \geq \beta$, do đó có thể cắt bỏ nhánh còn lại của nút K. Sau đó, đặt điểm số của nút K là $2$, nhỏ hơn hoặc bằng giá trị $\beta$ được ghi nhận (trường hợp 3 ở trên).

![](images/alpha-beta-8.svg)

Sau khi tính được điểm số của nút K, vì nút K là một nút con của nút J nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút J. Nút J là nút MAX, cập nhật $\alpha$, tuy nhiên do điểm số của nút K nhỏ hơn $\alpha$ nên giá trị $\alpha$ của nút J vẫn giữ nguyên là $3$. Sau đó, truyền giá trị $\alpha$ và $\beta$ của nút J cho nút L. Do nút L là nút MIN, cập nhật $\beta = 3$, lúc này $\alpha \geq \beta$, do đó có thể cắt bỏ nhánh còn lại của nút L. Vì nút L không có nhánh nào còn lại nên ở đây thực tế không xảy ra cắt tỉa. Sau đó, đặt điểm số của nút L là $3$, nhỏ hơn hoặc bằng giá trị $\beta$ được ghi nhận (trường hợp 3 ở trên).

![](images/alpha-beta-9.svg)

Sau khi tính được điểm số của nút L, vì nút L là một nút con của nút J nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút J. Nút J là nút MAX, cập nhật $\alpha$, nhưng do điểm số của nút L nhỏ hơn hoặc bằng $\alpha$ nên giá trị $\alpha$ của nút J vẫn giữ nguyên là $3$. Lúc này, tất cả các nút con của nút J đã tìm kiếm xong, có thể tính ra điểm số của nút J là $3$, bằng với giá trị $\alpha$ được ghi nhận (trường hợp 2 ở trên).

Sau khi tính được điểm số của nút J, vì nút J là một nút con của nút I nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút I. Nút I là nút MIN, cập nhật $\beta$, lúc này $\alpha \geq \beta$, do đó có thể cắt bỏ nhánh còn lại của nút I. Đáng chú ý là do sự tồn tại của nút con bên phải, điểm số thực tế của nút I là $2$, nhỏ hơn giá trị $\beta$ được ghi nhận (trường hợp 3 ở trên).

Sau khi tính được điểm số của nút I, vì nút I là một nút con của nút H nên có thể cập nhật giá trị $\alpha$ và $\beta$ của nút H. Nút H là nút MAX, cập nhật $\alpha$, nhưng do điểm số của nút I nhỏ hơn hoặc bằng $\alpha$ nên giá trị $\alpha$ của nút H vẫn giữ nguyên là $3$. Lúc này, tất cả các nút con của nút H đã tìm kiếm xong, có thể tính ra điểm số của nút H là $3$, bằng với giá trị $\alpha$ được ghi nhận (trường hợp 1 ở trên).

![](images/alpha-beta-10.svg)

Đây chính là kết quả cuối cùng.

### Cài đặt

???+ example "Mã tham khảo"
    ```cpp
    int alpha_beta(int u, int alph, int beta, bool is_max) {
      if (!son_num[u]) return val[u];
      if (is_max) {
        for (int i = 0; i < son_num[u]; ++i) {
          int d = son[u][i];
          alph = max(alph, alpha_beta(d, alph, beta, !is_max));
          if (alph >= beta) break;
        }
        return alph;
      } else {
        for (int i = 0; i < son_num[u]; ++i) {
          int d = son[u][i];
          beta = min(beta, alpha_beta(d, alph, beta, !is_max));
          if (alph >= beta) break;
        }
        return beta;
      }
    }
    ```

## Tài liệu tham khảo và chú thích

-   [Minimax Algorithm - Wikipedia](https://en.wikipedia.org/wiki/Minimax#Minimax_algorithm_with_alternate_moves)
-   [Alpha–beta pruning - Wikipedia](https://en.wikipedia.org/wiki/Alpha%E2%80%93beta_pruning)

**Một phần bài viết này được trích dẫn từ bài đăng [详解 Minimax 算法与α-β剪枝\_文剑木然](https://blog.csdn.net/wenjianmuran/article/details/90633418), tuân theo giấy phép bản quyền CC 4.0 BY-SA. Nội dung có chỉnh sửa.**
