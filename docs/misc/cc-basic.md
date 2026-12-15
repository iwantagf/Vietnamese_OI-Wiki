Phần này sẽ giới thiệu kiến thức cơ bản về lý thuyết tính toán. Nội dung này không có nhiều tác dụng trong OI (nhưng vẫn có ích một chút: nếu bạn gặp một bài toán NP-hard, bạn có thể cho rằng nó không tồn tại lời giải với độ phức tạp đa thức), có thể tìm hiểu để thỏa mãn sự tò mò hoặc chuẩn bị cho việc học tập sau này.

Nhiều kết luận trong bài viết này không kèm theo chứng minh, độc giả quan tâm có thể tự tra cứu thêm.

Kiến thức tiên quyết: [Độ phức tạp thời gian](../basic/complexity.md).

## Bài toán

### Ngôn ngữ

Một **bảng chữ cái (alphabet)** là một tập hợp hữu hạn khác rỗng, các phần tử trong tập hợp này được gọi là **ký hiệu / ký tự (symbol)**.

Gọi $\Sigma^\ast$ là tập hợp các string được tạo thành bằng cách nối một số nguyên không âm các ký tự trong $\Sigma$, một **ngôn ngữ (language)** trên bảng chữ cái $\Sigma$ là một tập con của $\Sigma^\ast$.

Lưu ý rằng "ngôn ngữ" ở đây là một khái niệm trừu tượng: string theo nghĩa thông thường là một ngôn ngữ, và tập hợp tất cả các đồ thị có hướng không chu trình (DAG) cũng có thể là một ngôn ngữ (có thể thiết lập song ánh giữa string nhị phân 01 và đồ thị có hướng, không cần tìm hiểu cách làm cụ thể).

Vì mọi ngôn ngữ đều có thể chuyển đổi về dạng string 01, nên trong phần dưới đây, nếu không nói gì thêm thì mặc định $\Sigma=\{0, 1\}$.

### Bài toán quyết định

Bài toán quyết định (decision problem) là bài toán chỉ có thể trả lời bằng YES/NO, về bản chất là xác định xem một string có thuộc về một ngôn ngữ hay không, tức là: $f:\Sigma^\ast\rightarrow\{0, 1\}, f(x)=1\iff x\in L$ là một bài toán quyết định đối với bảng chữ cái $\Sigma$ và ngôn ngữ $L$. Ví dụ, "kiểm tra xem một đồ thị có phải là đồ thị có hướng không chu trình hay không" là một bài toán quyết định.

Bài toán quyết định thường được chọn làm đối tượng nghiên cứu của lý thuyết tính toán nhờ tính đơn giản của nó. Trong bài viết này, nếu không nói gì thêm, "bài toán" đều chỉ "bài toán quyết định"; tất nhiên, đôi khi một số mệnh đề cũng có thể mở rộng một cách đơn giản sang các bài toán khác.

Một ngôn ngữ cũng có thể dùng để chỉ bài toán quyết định "xác định xem một string có thuộc ngôn ngữ này hay không", do đó, "ngôn ngữ" và "bài toán" có thể được xem là đồng nghĩa.

### Bài toán hàm

Câu trả lời của bài toán hàm (function problem) không chỉ dừng lại ở YES/NO, mà có thể là một số hoặc đối tượng khác. Ví dụ, "tính tổng hai số" là một bài toán hàm.

Mọi bài toán hàm đều có thể chuyển đổi thành một bài toán quyết định, ví dụ "tính tổng hai số" có thể chuyển thành "kiểm tra xem tổng hai số có bằng số thứ ba hay không".

Bài toán quyết định cũng có thể chuyển đổi thành một bài toán hàm: tìm hàm chỉ thị (indicator function) của bài toán quyết định đó, tức là hàm $f$ trong định nghĩa bài toán quyết định ở trên.

## Máy Turing

### Máy Turing tất định

Nếu không nói gì thêm, "máy Turing" thường chỉ "máy Turing tất định" (deterministic Turing machine), trong bài viết này cũng vậy.

Máy Turing có nhiều định nghĩa khác nhau, ở đây ta chọn một trong số đó; các máy Turing theo định nghĩa khác thường có năng lực tính toán tương đương với máy Turing được định nghĩa dưới đây.

Máy Turing hoạt động trên một băng giấy kéo dài vô hạn về hai phía và được chia thành các ô. Nó có trạng thái bên trong và một đầu đọc/ghi có thể sửa nội dung trên băng giấy cũng như di chuyển dọc theo băng giấy.

Một cách hình thức, máy Turing là một bộ bảy $M=\langle Q,\Gamma,b,\Sigma,\delta,q_0,F\rangle$, trong đó:

-   $Q$ là một **tập trạng thái** hữu hạn khác rỗng;
-   $\Gamma$ là một **bảng chữ cái băng** hữu hạn khác rỗng;
-   $b\in\Gamma$ là **ký tự trống**, đây là ký tự duy nhất có thể xuất hiện vô hạn lần trên băng trong quá trình tính toán;
-   $\Sigma\subseteq(\Gamma\setminus\{b\})$ là **tập ký hiệu đầu vào**, gồm các ký tự có thể xuất hiện trên băng ban đầu (tức đầu vào);
-   $q_0\in Q$ là **trạng thái ban đầu**;
-   $F\subseteq Q$ là **tập trạng thái chấp nhận**; nếu một máy Turing dừng tại một trạng thái chấp nhận nào đó, thì nội dung trên băng ban đầu được gọi là được máy Turing này **chấp nhận**.
-   $\delta :(Q\setminus F)\times \Gamma \not \to Q\times \Gamma \times \{L,R\}$ là một hàm bộ phận (partial function, tức hàm chỉ xác định trên một tập con của miền xác định) được gọi là **hàm chuyển trạng thái**. Nếu $\delta$ không xác định ở trạng thái hiện tại, máy Turing sẽ dừng.

Máy Turing bắt đầu từ trạng thái ban đầu và điểm xuất phát trên băng giấy. Ở mỗi bước, nó dựa vào trạng thái bên trong hiện tại $x$ và ký tự $y$ tại ô trên băng mà đầu đọc/ghi đang trỏ tới để thực hiện thao tác: nếu $\delta(x, y)$ không xác định thì dừng; ngược lại, nếu $\delta(x, y)=(a, b, c)$, thì đổi trạng thái bên trong thành $a$, sửa ký tự tại ô mà đầu đọc/ghi đang trỏ tới thành $b$, nếu $c$ là $L$ thì di chuyển sang trái một ô, còn nếu là $R$ thì di chuyển sang phải một ô.

Thực tế, không cần thiết phải nắm rõ từng chi tiết hoạt động của máy Turing, chỉ cần xây dựng được trực giác hiểu về nó là đủ.

Đầu ra của máy Turing $M$ trên đầu vào $x$ được ký hiệu là $M(x)$ ($M(x)=1$ khi và chỉ khi $M$ chấp nhận $x$, $M(x)=0$ khi và chỉ khi $M$ dừng sau hữu hạn bước trên đầu vào $x$ và $M$ không chấp nhận $x$). Trong ngoặc cũng có thể chứa nhiều tham số, cách nhau bởi dấu phẩy; khi cài đặt cụ thể có thể thêm một phần tử vào bảng chữ cái để biểu thị dấu phẩy nhằm ngăn cách các tham số.

Sự khác biệt về độ phức tạp thời gian khi giải quyết bài toán giữa máy Turing và máy tính Von Neumann nằm trong phạm vi mức đa thức, vì vậy khi nghiên cứu các lớp độ phức tạp có thể sử dụng máy Turing làm mô hình tính toán.

### Máy Turing không tất định

Máy Turing không tất định (non-deterministic Turing machine) là một loại máy Turing, khác với máy Turing tất định ở chỗ: ở mỗi bước, máy Turing tất định chỉ có thể chuyển sang một trạng thái, còn máy Turing không tất định có thể chuyển sang nhiều trạng thái "cùng một lúc", từ đó tính toán song song trên nhiều "nhánh". Chỉ cần một trong các "nhánh" này dừng ở trạng thái chấp nhận, máy Turing không tất định sẽ chấp nhận đầu vào đó.

Trên thực tế, bất kỳ máy Turing tất định nào cũng có thể mô phỏng hành vi trong thời gian đa thức của một máy Turing không tất định trong thời gian hàm mũ bằng cách tương tự như tìm kiếm sâu dần lặp (iterative deepening search).

Trong đời sống thực tế, máy Turing tất định tương đương với bộ xử lý đơn nhân, chỉ hỗ trợ xử lý tuần tự; còn máy Turing không tất định tương đương với bộ xử lý đa nhân lý tưởng, hỗ trợ xử lý song song với quy mô vô hạn.

### Máy Turing nhiều băng

Máy Turing tiêu chuẩn chỉ có thể thao tác trên một băng giấy, nhưng để thuận tiện, bài viết này nghiên cứu máy Turing nhiều băng. Đối với một máy Turing $k$ băng, một băng trong số đó là băng đầu vào chỉ đọc, $k-1$ băng còn lại có thể đọc và ghi, và trong $k-1$ băng này có một băng được dùng làm đầu ra.

Số băng của máy Turing nhiều băng phải là hữu hạn.

Không gian mà máy Turing nhiều băng sử dụng là số lượng ô mà đầu đọc/ghi đã đi qua trên các băng khác ngoài băng đầu vào.

### Mã hóa máy Turing

Máy Turing có thể được mã hóa bằng số tự nhiên, tức là tồn tại toàn ánh $f:\mathbb{N}\to\mathbb{M}$, sao cho mỗi số tự nhiên tương ứng với một máy Turing, và mỗi máy Turing có vô số mã. Do đó, một tập hợp gồm nhiều máy Turing có thể là một ngôn ngữ.

Ký hiệu máy Turing được mã hóa bởi số tự nhiên $\alpha$ là $M_{\alpha}$.

### Máy Turing vạn năng

Tồn tại một máy Turing $\mathcal U$ thỏa mãn:

1.  Nếu $M_{\alpha}$ dừng trong thời gian hữu hạn trên đầu vào $x$, thì $\mathcal{U}(x, \alpha)=M_{\alpha}(x)$; ngược lại $\mathcal{U}(x, \alpha)$ sẽ không dừng trong thời gian hữu hạn;
2.  Nếu với mọi $x\in\{0, 1\}^\ast$, $M_\alpha$ dừng trong thời gian $T(|x|)$ trên đầu vào $x$, thì với mọi $x\in\{0, 1\}^\ast$, $\mathcal{U}(x, \alpha)$ dừng trong thời gian $O(T(|x|)\log T(|x|))$.

Tức là: tồn tại một máy Turing vạn năng (universal Turing machine) có thể mô phỏng bất kỳ máy Turing nào khác, và thời gian tiêu tốn chỉ chậm hơn máy Turing được mô phỏng một thừa số logarit của thời gian chạy máy đó.

## Tính khả tính

### Bài toán không khả tính

Đối với một bài toán quyết định, nếu tồn tại một máy Turing luôn dừng sau hữu hạn bước và có thể quyết định đúng bài toán đó, thì bài toán này **khả tính Turing** (Turing computable), ngược lại là **không khả tính Turing** (Turing uncomputable).

Vì máy Turing có thể được mã hóa bằng số tự nhiên nên số lượng máy Turing là vô hạn đếm được, trong khi số lượng ngôn ngữ (tức tập hợp các string nhị phân) là vô hạn không đếm được, mà mỗi máy Turing quyết định tối đa một ngôn ngữ, nên chắc chắn tồn tại các bài toán không khả tính Turing.

### Bài toán dừng

Bài toán dừng (Halting problem) là một bài toán không khả tính Turing kinh điển: cho trước $\alpha$ và $x$, hãy xác định xem $M_{\alpha}$ có dừng sau hữu hạn bước trên đầu vào $x$ hay không.

??? note "Chứng minh bài toán dừng là không khả tính Turing"
    Định nghĩa hàm $\mathsf{UC}:\{0,1\}^\ast\to\{0,1\}$ như sau:
    
    $$
    \mathsf{UC}(\alpha)=\begin{cases}0&M_\alpha(\alpha)=1\\1&\text{otherwise}\end{cases}
    $$
    
    Trước tiên ta chứng minh hàm $\mathsf{UC}$ là không khả tính Turing:
    
    Giả sử tồn tại một máy Turing $M_{\beta}$ có thể tính được $\mathsf{UC}$, khi đó theo định nghĩa của $\mathsf{UC}$ ta có $\mathsf{UC}(\beta)=1\iff M_\beta(\beta)\neq 1$, còn theo việc $M_{\beta}$ tính được $\mathsf{UC}$ ta có $M_{\beta}(\beta)=\mathsf{UC}(\beta)$, dẫn đến mâu thuẫn. Vậy giả thiết sai, không tồn tại máy Turing nào tính được $\mathsf{UC}$.
    
    Gọi $M_{\mathsf{HALT}}$ là một máy Turing có thể giải quyết bài toán dừng, giá trị của $M_{\mathsf{HALT}}(x,\alpha)$ là đáp án cho bài toán quyết định xem $M_\alpha$ có dừng sau hữu hạn bước trên đầu vào $x$ hay không. Khi đó ta có thể xây dựng một máy Turing $M_{\mathsf{UC}}$ tính được hàm $\mathsf{UC}$:
    
    $M_\mathsf{UC}$ trước tiên gọi $M_\mathsf{HALT}(α,α)$, nếu nó xuất ra $0$, thì $M_\mathsf{UC}(α)=1$; ngược lại, $M_\mathsf{UC}$ sử dụng máy Turing vạn năng để mô phỏng tính toán và thu được đáp án.
    
    Vì hàm $\mathsf{UC}$ là không khả tính Turing, nên $M_\mathsf{HALT}$ không tồn tại, nói cách khác bài toán dừng là không khả tính Turing.

## Luận đề Church - Turing

Luận đề Church - Turing phát biểu rằng: nếu một lớp bài toán có một phương pháp hữu hiệu để giải quyết, thì lớp bài toán đó có thể được giải quyết bởi một máy Turing nào đó.

Trong đó, "phương pháp hữu hiệu" cần thỏa mãn:

1.  Bao gồm hữu hạn các chỉ dẫn rõ ràng;
2.  Khi dùng nó để giải một bài toán trong lớp đó, phương pháp này phải kết thúc sau hữu hạn bước và cho ra đáp án đúng.

Luận đề này không được chứng minh, nhưng là một tiên đề cơ bản của lý thuyết tính toán.

## Các lớp độ phức tạp

Có rất nhiều lớp độ phức tạp, bài viết này chỉ giới thiệu một phần nhỏ các lớp phổ biến hơn.

### R và RE

Đối với ngôn ngữ $L$ và máy Turing $M$, nếu $M$ luôn dừng sau hữu hạn bước với mọi đầu vào và $M(x)=1\iff x\in L$, thì ta nói $M$ có thể **quyết định** (decide) $L$.

Đối với ngôn ngữ $L$ và máy Turing $M$, nếu với mọi đầu vào thuộc $L$, $M$ đều dừng sau hữu hạn bước và $M(x)=1\iff x\in L$, thì ta nói $M$ có thể **nhận biết** (recognize) $L$.

Lớp độ phức tạp $\mathsf R$ biểu thị tập hợp các ngôn ngữ có thể được quyết định bởi một máy Turing nào đó, tức là tất cả các ngôn ngữ khả tính Turing.

Lớp độ phức tạp $\mathsf{RE}$ biểu thị tập hợp các ngôn ngữ có thể được nhận biết bởi một máy Turing nào đó. $\mathsf{RE}$ còn được gọi là ngôn ngữ đệ quy khả liệt (recursively enumerable language).

Từ định nghĩa có thể suy ra $\mathsf{R}\subseteq\mathsf{RE}$.

### DTIME

Nếu tồn tại một máy Turing tất định có thể quyết định một ngôn ngữ, và với mọi đầu vào $x$, máy Turing này có thể dừng trong thời gian $O(f(|x|))$, thì ngôn ngữ đó thuộc lớp $\mathsf{DTIME}(f(n))$.

### P

Lớp độ phức tạp $\mathsf P$ biểu thị các bài toán quyết định có thể giải được bởi máy Turing tất định trong thời gian đa thức, tức là:

$$
\mathsf{P}=\bigcup\limits_{k\in\mathbb{N}}\mathsf{DTIME}(n^k)
$$

Quy hoạch tuyến tính, tính ước chung lớn nhất, và phiên bản quyết định của bài toán tìm cặp ghép cực đại trên đồ thị đều là các bài toán thuộc lớp $\mathsf P$.

### EXPTIME

Lớp độ phức tạp $\mathsf{EXPTIME}$ biểu thị các bài toán quyết định có thể giải được bởi máy Turing tất định trong thời gian hàm mũ, tức là:

$$
\mathsf{EXPTIME}=\bigcup\limits_{k\in\mathbb{N}}\mathsf{DTIME}(2^{n^k})
$$

Phiên bản làm yếu của bài toán dừng — cho trước mã của một máy Turing và một số nguyên dương $k$, xác định xem máy Turing này có dừng trong vòng $k$ bước hay không — là một bài toán thuộc lớp $\mathsf{EXPTIME}$. Bởi vì lời giải của bài toán này cần thời gian $O(k)$, mà số $k$ có thể được mã hóa thành một string nhị phân có độ dài $O(\log k)$.

### NTIME

Nếu tồn tại một máy Turing không tất định có thể quyết định một ngôn ngữ, và với mọi đầu vào $x$, máy Turing này có thể dừng trong thời gian $O(f(|x|))$, thì ngôn ngữ đó thuộc lớp $\mathsf{NTIME}(f(n))$.

### NP

Lớp độ phức tạp $\mathsf{NP}$ biểu thị các bài toán quyết định có thể giải được bởi máy Turing không tất định trong thời gian đa thức, tức là:

$$
\mathsf{NP}=\bigcup\limits_{k\in\mathbb{N}}\mathsf{NTIME}(n^k)
$$

Mọi bài toán lớp $\mathsf P$ đều là bài toán lớp $\mathsf{NP}$. Để biết thêm về các bài toán lớp $\mathsf{NP}$, vui lòng xem phần bài toán NPC và bài toán NP-intermediate bên dưới.

#### NP-hard

Nếu mọi bài toán thuộc lớp $\mathsf{NP}$ đều có thể quy dẫn về bài toán $H$ trong thời gian đa thức, thì bài toán $H$ là NP-hard.

Nói cách khác, nếu có thể giải bài toán NP-hard $H$ trong một đơn vị thời gian, thì mọi bài toán lớp $\mathsf{NP}$ đều có thể giải được trong thời gian đa thức.

#### NP-complete

Nếu một bài toán vừa thuộc lớp $\mathsf{NP}$ vừa là NP-hard, thì bài toán này là NP-đầy đủ (NP-complete), hay còn gọi là bài toán NPC.

Một số bài toán NPC kinh điển: phiên bản quyết định của bài toán người du lịch (TSP), phiên bản quyết định của bài toán tập độc lập cực đại, phiên bản quyết định của bài toán phủ đỉnh cực tiểu, phiên bản quyết định của bài toán đường đi dài nhất, phiên bản quyết định của bài toán quy hoạch nguyên 0-1, bài toán phủ tập hợp, bài toán tô màu đồ thị, bài toán Knapsack, bài toán ghép 3 chiều, phiên bản quyết định của bài toán lát cắt cực đại (Max-Cut).

Phiên bản hàm của bài toán NPC thường là NP-hard, ví dụ: "kiểm tra xem trong một đồ thị có tồn tại clique kích thước $k$ hay không" vừa thuộc lớp $\mathsf{NP}$ vừa là NP-hard, do đó nó là một bài toán NPC; còn phiên bản hàm của nó là "tìm clique lớn nhất của một đồ thị" không phải bài toán NPC, nhưng phiên bản hàm này vẫn là NP-hard.

Tương tự, các lớp độ phức tạp khác cũng có "XX-complete", chẳng hạn mọi bài toán thuộc lớp $\mathsf{EXPTIME}$ đều có thể quy dẫn trong thời gian đa thức về bài toán EXPTIME-complete.

#### co-NP

Một bài toán là bài toán lớp $\mathsf{co-NP}$ khi và chỉ khi phần bù của nó là bài toán lớp $\mathsf{NP}$. Nếu hiểu "bài toán" là "ngôn ngữ", và "ngôn ngữ" là tập con của $\Sigma^\ast$, thì sẽ hiểu được khái niệm "phần bù".

Ví dụ: "Cho $n$ tập con, kiểm tra xem có thể chọn ra $k$ tập để phủ toàn bộ tập hợp hay không" là một bài toán NPC, còn phần bù của nó "Cho $n$ tập con, kiểm tra xem liệu chọn bất kỳ $k$ tập nào cũng không thể phủ toàn bộ tập hợp hay không" là một bài toán lớp $\mathsf{co-NP}$. Nếu đáp án của bài toán thứ nhất là "Có", thì tương đương với việc tìm thấy một phản ví dụ cho bài toán thứ hai, do đó đáp án của bài toán thứ hai là "Không".

#### NP-intermediate

Nếu một bài toán thuộc lớp $\mathsf{NP}$, nhưng không thuộc lớp $\mathsf{P}$ và cũng không phải bài toán NPC, thì nó được gọi là bài toán NP-intermediate.

Theo hiểu biết hiện nay, bài toán đẳng cấu đồ thị (graph isomorphism), bài toán logarit rời rạc và bài toán phân tích thừa số nguyên tố có thể là NP-intermediate.

Định lý Ladner chỉ ra rằng nếu $\mathsf{P}\ne\mathsf{NP}$, thì chắc chắn tồn tại bài toán là NP-intermediate.

### NEXPTIME

Lớp độ phức tạp $\mathsf{NEXPTIME}$ biểu thị các bài toán quyết định có thể giải được bởi máy Turing không tất định trong thời gian hàm mũ, tức là:

$$
\mathsf{NEXPTIME}=\bigcup\limits_{k\in\mathbb{N}}\mathsf{NTIME}(2^{n^k})
$$

### #P

Các bài toán lớp $\mathsf{\#P}$ không phải là bài toán quyết định, mà là bài toán đếm liên quan đến các bài toán lớp $\mathsf{NP}$: đếm số lượng lời giải của một bài toán lớp $\mathsf{NP}$ là một bài toán thuộc lớp $\mathsf{\#P}$. Nói cách khác, đếm xem một string được chấp nhận tại bao nhiêu nhánh của một máy Turing không tất định luôn dừng trong thời gian đa thức là một bài toán lớp $\mathsf{\#P}$.

Đếm số lượng cặp ghép hoặc cặp ghép hoàn hảo của một đồ thị thông thường hay đồ thị hai phía đều là #P-đầy đủ (#P-complete), bài toán quyết định tương ứng là "kiểm tra xem một đồ thị có tồn tại cặp ghép (hoàn hảo) hay không".

### DSPACE

Nếu tồn tại một máy Turing tất định có thể quyết định một ngôn ngữ trong không gian $O(f(|x|))$ khi đầu vào là $x$, thì ngôn ngữ này thuộc lớp $\mathsf{DSPACE}(f(n))$.

-   $\mathsf{REG}=\mathsf{DSPACE}(O(1))$, tức ngôn ngữ chính quy (regular language), cũng là ngôn ngữ mà automaton có thể quyết định.

-   $\mathsf{L}=\mathsf{DSPACE}(O(\log n))$, cần lưu ý rằng không gian mà máy Turing sử dụng không bao gồm không gian chiếm dụng bởi đầu vào.

-   $\mathsf{PSPACE}=\bigcup\limits_{k\in\mathbb N}\mathsf{DSPACE}(n^k)$

-   $\mathsf{EXPSPACE}=\bigcup\limits_{k\in\mathbb N}\mathsf{DSPACE}(2^{n^k})$

### NSPACE

Nếu tồn tại một máy Turing không tất định có thể quyết định một ngôn ngữ trong không gian $O(f(|x|))$ khi đầu vào là $x$, thì ngôn ngữ này thuộc lớp $\mathsf{NSPACE}(f(n))$.

-   $\mathsf{REG}=\mathsf{DSPACE}(O(1))=\mathsf{NSPACE}(O(1))$

-   $\mathsf{NL}=\mathsf{NSPACE}(O(\log n))$

-   $\mathsf{CSL}=\mathsf{NSPACE}(O(n))$, tức ngôn ngữ phụ thuộc ngữ cảnh (context-sensitive language).

-   $\mathsf{PSPACE}=\mathsf{NPSPACE}=\bigcup\limits_{k\in\mathbb N}\mathsf{NSPACE}(n^k)$

-   $\mathsf{EXPSPACE}=\mathsf{NEXPSPACE}=\bigcup\limits_{k\in\mathbb N}\mathsf{NSPACE}(2^{n^k})$

## Thời gian đa thức

Nói một cách đơn giản, nếu tồn tại số dương $k$ sao cho độ phức tạp thời gian của một thuật toán là $O(n^k)$ (lưu ý, không phải $\Theta(n^k)$), trong đó $n$ là kích thước bài toán (độ dài đầu vào), thì thuật toán này chạy trong **thời gian đa thức**. Nếu một bài toán có thuật toán thời gian đa thức (trên máy Turing tất định) để giải quyết, thì bài toán này thuộc lớp độ phức tạp $\mathsf{P}$.

Thời gian đa thức có thể chia thành thời gian đa thức mạnh và thời gian đa thức yếu, ngoài ra còn có thời gian giả đa thức.

### Strongly polynomial time Thời gian đa thức mạnh

Trước tiên ta định nghĩa một mô hình tính toán, gọi là mô hình số học (arithmetic model). Trong mô hình số học, các phép toán số học giữa các số (cộng, trừ, nhân, chia, so sánh) có thể hoàn thành trong thời gian đơn vị (tức hoàn thành trong thời gian $O(1)$, không phụ thuộc vào độ lớn của các số).

Nếu số lượng phép toán của một thuật toán trong mô hình số học là đa thức theo số lượng các số trong đầu vào, đồng thời độ phức tạp không gian là đa thức theo kích thước đầu vào (chứ không phải số lượng các số), thì thuật toán này có **thời gian đa thức mạnh** (strongly polynomial time). Vì các phép toán số học trong mô hình tính toán thông thường có thể hoàn thành trong thời gian đa thức theo kích thước đầu vào (tức logarit của độ lớn các số), nên thuật toán có thời gian đa thức mạnh chắc chắn chạy trong thời gian đa thức.

Thông thường, độ phức tạp thời gian của thuật toán có thời gian đa thức mạnh không phụ thuộc vào miền giá trị.

### Weakly polynomial time Thời gian đa thức yếu

Nếu một thuật toán chạy trong thời gian đa thức nhưng không phải thời gian đa thức mạnh, thì nó có **thời gian đa thức yếu** (weakly polynomial time).

Ví dụ, thuật toán Euclid để tính ước chung lớn nhất có độ phức tạp thời gian là $O(\log a + \log b)$ ($a$ và $b$ là độ lớn của các số đầu vào), là thuật toán có thời gian đa thức yếu.

### Pseudo-polynomial time Thời gian giả đa thức

Nếu thời gian chạy của một thuật toán là đa thức theo miền giá trị, thì nó được gọi là có **thời gian giả đa thức** (pseudo-polynomial time). Thuật toán có thời gian giả đa thức có thể là thời gian đa thức hoặc không; lý do có thể không phải thời gian đa thức là vì để biểu diễn một số nguyên dương có độ lớn $n$ thường chỉ cần $O(\log n)$ bit nhị phân, nên thuật toán có thời gian đa thức theo miền giá trị thường có thời gian hàm mũ theo độ dài đầu vào. Mặc dù theo định nghĩa thời gian giả đa thức cũng có thể là thời gian đa thức, nhưng khi nói một thuật toán có thời gian giả đa thức, thông thường là nói thuật toán đó không chạy trong thời gian đa thức.

Ví dụ, bài toán Knapsack là bài toán NP-hard, nhưng nó có lời giải thời gian giả đa thức dựa trên Quy hoạch động (DP).

Nếu một bài toán NPC/NP-hard có lời giải thời gian giả đa thức, thì bài toán này được gọi là bài toán **weakly NPC** / **weakly NP-hard**. Nếu một bài toán NPC/NP-hard không có lời giải thời gian giả đa thức với giả thiết $\mathsf{P} \ne \mathsf{NP}$, thì bài toán này được gọi là bài toán **strongly NPC** / **strongly NP-hard**.

## Hàm khả dựng

### Hàm khả dựng thời gian

Đôi khi, cần phải cho máy Turing biết mình đã dùng bao nhiêu thời gian, ví dụ như ép máy Turing dừng lại sau khi chạy $T(n)$ bước. Nhưng nếu bản thân thời gian tính $T(n)$ đã vượt quá $T(n)$, điều này sẽ không thể thực hiện được. Vì vậy, người ta đưa ra khái niệm hàm khả dựng thời gian (time-constructible function) để tránh các vấn đề như vậy.

Nếu tồn tại máy Turing $M$ sao cho khi đầu vào là $1^n$ ($n$ chữ số 1), $M$ có thể dừng trong thời gian $O(f(n))$ và xuất ra biểu diễn nhị phân của $f(n)$ (lưu ý, đầu ra của máy Turing ở đây không phải chấp nhận / không chấp nhận mà là một string, đầu ra có thể được thực hiện trên băng giấy), thì $f(n)$ là một **hàm khả dựng thời gian**.

Vì việc đọc đầu vào cần thời gian $O(n)$, nên các hàm không phải hằng số có bậc $o(n)$ đều không phải là hàm khả dựng thời gian.

### Hàm khả dựng không gian

Tương tự có thể định nghĩa hàm khả dựng không gian (space-constructible function).

Nếu tồn tại máy Turing $M$ sao cho khi đầu vào là $1^n$ ($n$ chữ số 1), $M$ có thể dừng trong không gian $O(f(n))$ và xuất ra biểu diễn nhị phân của $f(n)$, thì $f(n)$ là một **hàm khả dựng không gian**.

## Quan hệ giữa các lớp độ phức tạp

### Định lý phân cấp thời gian

#### Định lý phân cấp thời gian tất định

Nếu $f(n)$ là một hàm khả dựng thời gian, thì:

$$
\mathsf {DTIME}\left(o\left({\frac {f(n)}{\log f(n)}}\right)\right)\subsetneq \mathsf {DTIME}(f(n))
$$

Từ định lý phân cấp thời gian tất định có thể suy ra $\mathsf{P}\subsetneq\mathsf{EXPTIME}$.

??? note "Chứng minh định lý phân cấp thời gian tất định"
    Định nghĩa ngôn ngữ $L=\{(x, y)|\mathcal{U}((x, y), x)\text{ dừng và từ chối trong thời gian }f(|x|+|y|)\}$. Vì $f(n)$ là một hàm khả dựng thời gian, ta có thể tính toán theo định nghĩa để quyết định $L$ với thời gian là $O(f(|x|+|y|))$, do đó $L\in\mathsf{DTIME}(f(n))$.
    
    Bây giờ giả sử $L\in\mathsf{DTIME}(o\left({\dfrac {f(n)}{\log f(n)}}\right))$, gọi $M_z$ là máy Turing quyết định $L$ trong thời gian $o\left({\dfrac {f(n)}{\log f(n)}}\right)$.
    
    Gọi thời gian chạy của máy Turing vạn năng $\mathcal{U}(x, z)$ theo $x$ là $g(|x|)$. Từ phần giới thiệu về máy Turing vạn năng ở trên ta có $g(n)=o(f(n))$, do đó khi $y$ đủ lớn, $g(|z|+|y|)<f(|z|+|y|)$.
    
    Gọi $y'$ là một $y$ đủ lớn, khi đó $\mathcal{U}((z, y'), z)$ chắc chắn dừng được trong thời gian $f(|z|+|y'|)$, suy ra $M_z(z, y')\ne M_z(z, y')$, dẫn đến mâu thuẫn. Vậy giả thiết sai, định lý phân cấp thời gian tất định được chứng minh xong.

#### Định lý phân cấp thời gian không tất định

Nếu $g(n)$ là một hàm khả dựng thời gian và $f(n+1)=o(g(n))$, thì $\mathsf{NTIME}(f(n))\subsetneq\mathsf{NTIME}(g(n))$.

Từ định lý phân cấp thời gian không tất định có thể suy ra $\mathsf{NP}\subsetneq\mathsf{NEXPTIME}$.

### Định lý phân cấp không gian

Nếu $f(n)$ là một hàm khả dựng không gian và $f(n)=\Omega(\log n)$, thì $\mathsf{SPACE}(o(f(n)))\subsetneq\mathsf{SPACE}(f(n))$.

Trong đó $\mathsf{SPACE}$ có thể thay thế cho $\mathsf{DSPACE}$ hoặc $\mathsf{NSPACE}$.

Từ định lý phân cấp không gian có thể suy ra $\mathsf{PSPACE}\subsetneq\mathsf{EXPSPACE}$.

### Định lý Savitch

Một máy Turing tất định có thể mô phỏng một máy Turing không tất định trong bình phương lượng không gian mà máy không tất định đó tiêu tốn (mặc dù thời gian tiêu tốn có thể nhiều hơn rất nhiều), tức là:

Nếu $f(n)=\Omega(\log n)$, thì:

$$
\mathsf{NSPACE}\left(f\left(n\right)\right)\subseteq \mathsf {DSPACE}\left(\left(f\left(n\right)\right)^2\right)
$$

Hệ quả: $\mathsf{PSPACE}=\mathsf{NPSPACE}$, $\mathsf{EXPSPACE}=\mathsf{NEXPSPACE}$.

### P?=NP

Liệu hai lớp độ phức tạp $\mathsf{P}$ và $\mathsf{NP}$ có bằng nhau hay không là một bài toán mở nổi tiếng trong lý thuyết độ phức tạp tính toán.

Nếu $\mathsf{P}=\mathsf{NP}$, ta có thể suy ra $\mathsf{NP}=\mathsf{co-NP}$, nhưng chiều ngược lại thì không (hiện tại chưa có phương pháp nào chứng minh $\mathsf{P}=\mathsf{NP}$ dựa trên $\mathsf{NP}=\mathsf{co-NP}$).

???+ note "Tại sao NP?=co-NP không phải là điều hiển nhiên?"
    Vì bài toán $\mathsf{NP}$ và bài toán $\mathsf{co-NP}$ tương ứng với nó có đáp án trái ngược nhau, người ta rất dễ nảy sinh suy nghĩ: đối với một bài toán $\mathsf{co-NP}$, chỉ cần đảo ngược đầu ra của máy Turing không tất định giải phần bù của nó, là đã giải được bài toán $\mathsf{co-NP}$ đó rồi, vậy nên $\mathsf{NP}=\mathsf{co-NP}$.
    
    Trên thực tế, phương pháp nêu trên đúng là có thể giải được bài toán $\mathsf{co-NP}$ đó, nhưng lại không tìm ra một máy Turing không tất định để giải nó: nếu một máy Turing làm công việc đảo ngược đầu ra của một máy Turing không tất định, thì máy Turing đó không phải là một máy Turing không tất định. Bởi vì máy Turing không tất định chấp nhận khi có ít nhất một nhánh chấp nhận, và từ chối khi tất cả các nhánh đều từ chối; còn khi đảo ngược đầu ra của nó, điều kiện lại biến thành chấp nhận khi tất cả các nhánh chấp nhận, và từ chối khi có một nhánh từ chối, như vậy không phù hợp với định nghĩa của máy Turing không tất định. Do đó việc dùng máy Turing này giải được bài toán $\mathsf{co-NP}$ không thể biến bài toán $\mathsf{co-NP}$ này thành một bài toán $\mathsf{NP}$ được.

Nếu $\mathsf{P}=\mathsf{NP}$, còn có thể suy ra $\mathsf{EXPTIME}=\mathsf{NEXPTIME}$.

Nếu $\mathsf{P}\ne\mathsf{NP}$, có thể suy ra NP-intermediate khác rỗng.

## Tài liệu tham khảo

1.  [计算复杂性（1）自动机与正则语言](https://lingerois.com/p/%E8%AE%A1%E7%AE%97%E5%A4%8D%E6%9D%82%E6%80%A71-%E8%87%AA%E5%8A%A8%E6%9C%BA%E4%B8%8E%E6%AD%A3%E5%88%99%E8%AF%AD%E8%A8%80/);

2.  [计算复杂性（2）图灵机与可计算性](https://lingerois.com/p/%E8%AE%A1%E7%AE%97%E5%A4%8D%E6%9D%82%E6%80%A72-%E5%9B%BE%E7%81%B5%E6%9C%BA%E4%B8%8E%E5%8F%AF%E8%AE%A1%E7%AE%97%E6%80%A7/);

3.  Các mục từ liên quan trên [Wikipedia](https://en.wikipedia.org/) cùng tài liệu tham khảo của các mục từ đó.
