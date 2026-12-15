author: CCXXXI, countercurrent-time, Enter-tainer, FFjet, H-J-Granger, Ir1d, mgt, NachtgeistW, orzAtalod, ouuan, SukkaW

Kiến thức tiên quyết: [Ngôn ngữ và bài toán quyết định](./cc-basic.md#bài-toán)

**Finite State Machine (FSM)**, còn gọi là **finite automaton** là lớp mô hình tính toán đơn giản nhất, thể hiện ở việc khả năng biểu diễn và tài nguyên của nó đều cực kỳ hạn chế. Automaton được ứng dụng rộng rãi trong OI và khoa học máy tính, tư tưởng của nó xuất hiện trong rất nhiều thuật toán xử lý string, vì vậy nên hoàn thành việc học automaton trước khi học một số thuật toán string ([KMP](../string/kmp.md), [AC Automaton](../string/ac-automaton.md), [SAM](../string/sam.md)).

## Nhập môn Automaton { #nhập-môn-ô-tô-mát }

Trước hết, hãy cùng tìm hiểu automaton dùng để làm gì: automaton là một mô hình toán học dùng để phán đoán xem một chuỗi tín hiệu có thỏa mãn một mẫu hình (pattern) hay quy tắc cụ thể nào đó hay không.

Một số thuật ngữ trong câu này có thể giải thích cụ thể hơn. "Chuỗi tín hiệu" chỉ một dãy các tín hiệu được sắp xếp theo thứ tự, ví dụ như từng ký tự từ đầu đến cuối của một string, từng số từ $1$ đến $n$ của một mảng, hay từng chữ số từ cao đến thấp của một số. "Phán đoán xem có thỏa mãn một quy tắc nào đó hay không" có thể hiểu là: chúng ta quan tâm liệu chuỗi này có thuộc về một tập hợp cụ thể nào đó hay không. Tập hợp này được định nghĩa bởi các quy tắc đã đặt ra từ trước, ví dụ như "tất cả các string nhị phân có độ dài chẵn" hoặc "tất cả các string đối xứng (palindrome)".

Đôi khi chúng ta cần trả lời những câu hỏi như: một chuỗi cho trước có thỏa mãn tính chất nào đó không? Ví dụ, một số nhị phân có phải là số lẻ không, một string có phải là string đối xứng không, hoặc có phải là dãy con của một string khác không, v.v. Automaton chính là công cụ toán học dùng để giải quyết loại bài toán này.

Nguyên lý hoạt động của automaton rất giống với lưu đồ (flowchart). Giả sử bạn muốn đặt mua một ly trà sữa trên ứng dụng giao đồ ăn, toàn bộ các lựa chọn của bạn sẽ tạo thành một chuỗi. Lưu đồ dưới đây là một ví dụ:

![order fsm](./images/fsm1.svg)

Ví dụ, chuỗi lựa chọn của bạn là "Mở giao diện đặt món -> Chọn trà sữa -> Có tiền mua trà sữa", thì các trạng thái bạn lần lượt đi qua có thể là "Ứng dụng giao đồ ăn -> Giao diện đặt món -> Thanh toán tiền trà sữa -> Mua được trà sữa". "Automaton trà sữa" này dựa vào chuỗi lựa chọn để phán đoán xem bạn có mua được trà sữa hay không. Đường đi dẫn tới cùng một trạng thái có thể không chỉ có một. Cùng là không mua được trà sữa, bạn có thể thoát ra ngay tại giao diện đặt món, hoặc do không có tiền mua trà sữa nên không mua được.

Thông qua automaton này, chúng ta đã chia các chuỗi tín hiệu thành hai loại: một loại là chuỗi tín hiệu mua được trà sữa, và một loại là chuỗi tín hiệu không mua được trà sữa. Dựa vào sự khác nhau của trạng thái dừng lại cuối cùng, chúng ta đã hoàn thành một bài toán quyết định.

Mặc dù vừa rồi chúng ta dùng lưu đồ để ví von quá trình hoạt động của automaton, nhưng bản thân lưu đồ chỉ là một công cụ trực quan hóa, không cấu thành định nghĩa toán học cho automaton. Để khắc họa chính xác hơn cấu trúc của automaton, chúng ta cần trừu tượng hóa các phần tử trong lưu đồ. Sau khi trừu tượng hóa, ta nhận thấy cấu trúc của lưu đồ thực chất có thể đơn giản hóa thành một đồ thị có hướng, trong đó mỗi đỉnh biểu diễn một trạng thái, mỗi cạnh có hướng biểu diễn sự chuyển đổi giữa các trạng thái.

Do đó, cấu trúc cốt lõi của automaton có thể được xem một cách hình thức như một đồ thị có hướng, mà ta gọi là **đồ thị trạng thái** (state diagram).

Cách thức hoạt động của automaton tương tự như lưu đồ, điểm khác biệt là: mỗi đỉnh của automaton đều là một đỉnh phán đoán; đỉnh của automaton chỉ đơn thuần là một trạng thái chứ không phải một tác vụ; cạnh của automaton có thể tiếp nhận nhiều loại ký tự (không bị giới hạn ở `T` hay `F`).

Ví dụ, automaton thực hiện việc "kiểm tra một số nhị phân có phải là số chẵn hay không" như sau:

![example fsm](./images/fsm2.svg)

Bắt đầu từ đỉnh khởi đầu, tiếp nhận dãy nhị phân của số đó từ cao đến thấp, sau đó xem cuối cùng dừng ở đâu. Nếu cuối cùng dừng ở đỉnh vòng tròn đỏ, thì đó là số chẵn; ngược lại thì không phải.

Ở đây, chúng ta cần nhấn mạnh rằng, trong phần bên dưới chúng ta sẽ nhiều lần nhắc đến các thuật ngữ như "ký tự", "bảng chữ cái" (tập ký tự), điều này không có nghĩa là automaton chỉ áp dụng được trong lĩnh vực xử lý string; ký tự không nhất thiết phải là các chữ cái như $\tt abc\cdots z$, mà cũng có thể là một loại lựa chọn nào đó.

Nếu cần phán đoán mối quan hệ giữa một chuỗi tín hiệu hữu hạn và một chuỗi tín hiệu khác (ví dụ như chuỗi tín hiệu hữu hạn này có phải là substring của chuỗi tín hiệu kia không), thì phương pháp thường dùng là xây dựng một automaton cho chuỗi tín hiệu hữu hạn đó. Điều này sẽ được đề cập khi học KMP.

Cần lưu ý rằng, automaton chỉ là một **mô hình toán học**, chứ **không phải thuật toán**, cũng **không phải cấu trúc dữ liệu**. Có nhiều cách để cài đặt cùng một automaton, và chúng có thể có độ phức tạp thời gian và không gian khác nhau.

Tiếp theo, bạn có thể chọn tiếp tục nghiên cứu sâu hơn về automaton tại trang này, hoặc chuyển sang học các ví dụ cụ thể như [KMP](../string/kmp.md), [AC Automaton](../string/ac-automaton.md) hay [SAM](../string/sam.md).

FSM được chia thành hai loại: Deterministic Finite Automaton (DFA) và Nondeterministic Finite Automaton (NFA).

## Deterministic Finite Automaton { #ô-tô-mát-hữu-hạn-đơn-định }

**Deterministic Finite Automaton** (DFA) thể hiện ở chỗ quá trình phán đoán của nó mang tính tất định (đơn định). Lấy ví dụ "automaton trà sữa", chỉ cần bạn mở giao diện đặt món là chắc chắn sẽ vào được giao diện đặt món, không xảy ra những sự cố ngoài ý muốn như mạng sập không mở được hay điện thoại hết pin sập nguồn.

???+ abstract "DFA"
    DFA là một bộ năm $(Q,\Sigma,\delta,q_0,F)$, bao gồm:
    
    1.  **Tập trạng thái hữu hạn** $Q$. Nếu coi một DFA như một đồ thị có hướng, thì các trạng thái trong DFA tương ứng với các đỉnh trên đồ thị.
    2.  **Bảng chữ cái (tập ký tự)** $\Sigma$. Automaton này chỉ có thể nhận đầu vào là các ký tự thuộc tập này.
    3.  **Hàm chuyển trạng thái** $\delta:Q\times \Sigma \to Q$ là một hàm nhận hai tham số và trả về một giá trị, trong đó tham số thứ nhất và giá trị trả về đều là một trạng thái, còn tham số thứ hai là một ký tự trong bảng chữ cái. Nếu coi một DFA như một đồ thị có hướng, thì hàm chuyển trong DFA tương ứng với các cạnh nối giữa các đỉnh, và trên mỗi cạnh đều gắn một ký tự.
    4.  **Trạng thái bắt đầu** $q_0\in Q$ là một trạng thái đặc biệt. Trong các tài liệu khác nhau, trạng thái bắt đầu thường được ký hiệu là $s$, $\textit{start}$, $q_0$; trong bài viết này, ta thống nhất dùng $q_0$.
    5.  **Tập trạng thái kết thúc (trạng thái chấp nhận)** $F\subseteq Q$ là một tập hợp các trạng thái đặc biệt.

DFA có thể được biểu diễn đơn giản bằng cấu trúc sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/misc/code/fsm/dfa.hpp:dfa"
    ```

Quá trình tìm dãy trạng thái của string đầu vào $w$ trong DFA và phán đoán xem nó có được chấp nhận hay không được gọi là **tính toán** (computation).

???+ abstract "Quy trình tính toán của DFA"
    Cho $M=(Q,\Sigma,\delta,q_0,F)$ là một DFA, và $w=w_1w_2\cdots w_n\in\Sigma^*$ là một string. Nếu tồn tại dãy trạng thái $r_0,r_1,\cdots,r_n$ trong $Q$ thỏa mãn:
    
    -   $r_0=q_0$,
    -   $\delta(r_i,w_{i+1})=r_{i+1}$ đúng với mọi $i=0,1,\cdots,n-1$,
    -   $r_n\in F$,
    
    thì ta nói $M$ **chấp nhận** (accepts) $w$. Ngược lại, ta nói $M$ **không chấp nhận** $w$.

Khi một DFA đọc vào một string, nó bắt đầu từ trạng thái khởi đầu và chuyển trạng thái từng ký tự một theo hàm chuyển. Nếu sau khi đọc hết tất cả các ký tự của string mà nó dừng ở một trạng thái kết thúc, thì ta nói DFA này **chấp nhận** string đó; ngược lại ta nói DFA này **không chấp nhận** string đó.

???+ abstract "Ngôn ngữ hình thức"
    Một **ngôn ngữ hình thức** (formal language), hay gọi tắt là **ngôn ngữ** (language), trên tập ký tự $\Sigma$ là một tập hợp $L$ các string trên $\Sigma$.

???+ abstract "Ngôn ngữ được automaton nhận dạng"
    Đối với một automaton $M$, ngôn ngữ mà nó nhận dạng $L(M)$ được định nghĩa là tập hợp tất cả các string mà nó chấp nhận: $\{w\mid M\text{ accepts }w\}$.

Không phải mọi ngôn ngữ đều có thể được nhận dạng thông qua DFA.

???+ abstract "Ngôn ngữ chính quy"
    Nếu một ngôn ngữ có thể được nhận dạng bởi một DFA nào đó, thì nó được gọi là **ngôn ngữ chính quy** (regular language).

Như đã đề cập ở trên, một automaton có thể được biểu diễn bằng đồ thị trạng thái. Dưới đây là một DFA chấp nhận và chỉ chấp nhận các string $\tt a$, $\tt ab$, $\tt aac$:

![](./images/fsm3.svg)

(Trong hình đã lược bỏ trạng thái thất bại, mọi phép chuyển không được vẽ ra đều trỏ về trạng thái thất bại đó)

## Nondeterministic Finite Automaton { #ô-tô-mát-hữu-hạn-không-đơn-định }

**Nondeterministic Finite Automaton**[^nfa-and-nfaepsilon] (NFA) là sự mở rộng tự nhiên của DFA. Trong NFA, với một trạng thái bất kỳ và một ký tự bất kỳ, có thể tồn tại không, một hoặc nhiều trạng thái kế tiếp. Đồng thời, NFA được thảo luận trong mục này cho phép tiếp nhận ký tự rỗng, tức là có thể chuyển từ một trạng thái sang một trạng thái kế tiếp của nó mà không tiêu thụ bất kỳ ký tự nào.

Ví dụ, vẫn là "automaton trà sữa". Sau khi đặt đơn, mặc dù có tiền mua trà sữa, nhưng vẫn có thể không mua được do mạng kém — đây là trường hợp tồn tại nhiều trạng thái kế tiếp; cũng có thể do nhanh tay không bằng người khác, mặc dù chuỗi đầu vào (tức chuỗi thao tác) giống hệt nhau, nhưng vì trà sữa đã bán hết nên không mua được — đây chính là sự tồn tại của ký tự rỗng, ký tự rỗng có thể đi qua hoặc không đi qua. Chỉ cần chỉnh sửa nhẹ automaton ở phần trước là có thể thực hiện được chức năng trên:

![order nfa](./images/fsm4.svg)

Hiển nhiên, mọi DFA đều là một NFA, do đó NFA ít nhất có thể nhận dạng được tất cả các ngôn ngữ chính quy. Tuy nhiên, với tư cách là một mở rộng của DFA, liệu NFA có thể nhận dạng được nhiều ngôn ngữ hơn không? Thực tế thì không, sau đây chúng ta sẽ thảo luận về tính tương đương giữa DFA và NFA.

???+ abstract "NFA"
    Gọi $\mathcal{P}(Q)$ là tập lũy thừa (power set) của $Q$. Gọi $\varepsilon\notin\Sigma$ là string rỗng, và ký hiệu $\Sigma_\varepsilon = \Sigma\cup\{\varepsilon\}$. NFA là một bộ năm $(Q,\Sigma,\delta,q_0,F)$, bao gồm:
    
    1.  **Tập trạng thái hữu hạn** $Q$,
    2.  **Bảng chữ cái** $\Sigma$,
    3.  **Hàm chuyển trạng thái** $\delta:Q\times \Sigma_{\varepsilon} \to \mathcal{P}(Q)$, là một hàm nhận hai tham số và trả về một **tập trạng thái**, trong đó tham số thứ nhất là một trạng thái, tham số thứ hai là một ký tự trong bảng chữ cái hoặc string rỗng $\varepsilon$, còn giá trị trả về là tập hợp tất cả các trạng thái kế tiếp có thể xảy ra (có thể là tập rỗng),
    4.  **Trạng thái bắt đầu** $q_0\in Q$,
    5.  **Tập trạng thái kết thúc** $F\subseteq Q$.

Quá trình tính toán của NFA tương đương với việc chạy đồng thời nhiều DFA cùng lúc. Mỗi bước thao tác đều vét cạn mọi khả năng, và cuối cùng, chỉ cần có một nhánh đi tới được trạng thái kết thúc, NFA sẽ chấp nhận cả string đó.

???+ abstract "Quy trình tính toán của NFA"
    Cho $N=(Q,\Sigma,\delta,q_0,F)$ là một NFA. Nếu string $w$ có thể biểu diễn dưới dạng $y_1y_2\cdots y_m$ nào đó (trong đó $y_i\in\Sigma_\varepsilon$), và tồn tại dãy trạng thái $r_0,r_1,\cdots,r_m$ trong $Q$ thỏa mãn:
    
    -   $r_0=q_0$,
    -   $r_{i+1}\in\delta(r_i,y_{i+1})$ đúng với mọi $i=0,1,\cdots,m-1$,
    -   $r_m\in F$,
    
    thì ta nói $N$ **chấp nhận** $w$. Ngược lại, ta nói $N$ **không chấp nhận** $w$.

Do cho phép ký tự rỗng, khi biểu diễn string $w$ thành $y_1y_2\cdots y_m\in\Sigma^*_\varepsilon$, ta có thể chèn tùy ý bao nhiêu ký tự rỗng cũng được. Ví dụ, string $\texttt{abc}$ có thể được biểu diễn thành $\texttt{a}\varepsilon\texttt{bc}\varepsilon\varepsilon\in\Sigma^*_\varepsilon$. So với việc mỗi đầu vào của DFA chỉ tương ứng với một kết quả duy nhất, mỗi đầu vào của NFA có thể tương ứng với nhiều kết quả, tạo thành một tập kết quả.

## Tính tương đương giữa DFA và NFA

Chúng ta nói hai automaton tương đương với nhau nếu và chỉ nếu ngôn ngữ mà chúng nhận dạng là giống nhau. DFA và NFA là tương đương nhau, tức là mỗi NFA đều tương đương với một DFA nào đó; do đó, lớp ngôn ngữ mà NFA nhận dạng cũng chính là toàn bộ các ngôn ngữ chính quy. Mỗi DFA có thể được xem trực tiếp như một NFA; ngược lại, có thể chuyển đổi một NFA thành DFA thông qua phương pháp **xây dựng tập lũy thừa** (powerset construction).

???+ abstract "Xây dựng tập lũy thừa"
    Giả sử NFA là $N = (Q, \Sigma, \delta, q_0, F)$. Định nghĩa $E(q)$ là tập các trạng thái có thể đi tới được từ trạng thái $q$ bằng cách chỉ đi theo các bước chuyển $\varepsilon$ (bao gồm cả chính $q$), tức là $\varepsilon$-bao đóng ($\varepsilon$-closure) của $q$.
    
    Xây dựng DFA $M = (Q', \Sigma, \delta', E(q_0), F')$, trong đó:
    
    -   **Tập trạng thái hữu hạn** $Q' = \mathcal{P}(Q)$,
    -   **Hàm chuyển trạng thái** $\delta' : Q' \times \Sigma \to Q'$ thỏa mãn $\delta'(S, c) = \bigcup_{q \in S,~q' \in \delta(q, c)} E(q')$,
    -   **Tập trạng thái kết thúc** $F' = \{ S \subseteq Q \mid S \cap F \neq \varnothing \}$.
    
    Hiển nhiên, tại mỗi bước tính toán, trạng thái hiện tại của $M$ tương ứng với tập hợp các trạng thái mà $N$ có thể đang ở đó.

Mặc dù khả năng nhận dạng ngôn ngữ của NFA và DFA là như nhau, NFA vẫn có giá trị riêng: đối với một số ngôn ngữ chính quy, số lượng trạng thái cần thiết để biểu diễn bằng NFA nhỏ hơn rất nhiều so với DFA. Ví dụ, có thể dựng một NFA có $n$ trạng thái sao cho DFA tối tiểu tương ứng với nó có $\Theta(2^n)$ trạng thái. Khi đó, việc tính toán trực tiếp trên NFA sẽ có độ phức tạp thời gian tối ưu hơn.

## Độ phức tạp thời gian tính toán DFA và NFA

Giả sử độ dài string cho trước là $n$, số trạng thái của automaton là $s$, kích thước bảng chữ cái là hằng số. Khi đó hiển nhiên, độ phức tạp thời gian để tính toán DFA là $O(n)$, chỉ cần mô phỏng quá trình nêu trên là được.

Độ phức tạp thời gian tính toán NFA một cách ngây thơ là $O(ns^2)$, vì cần phải xét mọi trạng thái kế tiếp cũng như độ phức tạp để gộp các trạng thái. Tất nhiên, có thể sử dụng bitset hoặc Method of Four Russians để tối ưu hóa độ phức tạp tính toán xuống còn $O\left(\dfrac{ns^2}{w}\right)$ hoặc $O\left(\dfrac{ns^2}{w\cdot \log n}\right)$.

## Biểu thức chính quy và Ngôn ngữ chính quy

Mục này sẽ thảo luận về định nghĩa, tính chất của biểu thức chính quy và ngôn ngữ chính quy, đồng thời nghiên cứu mối quan hệ giữa biểu thức chính quy và FSM.

### Biểu thức chính quy

**Biểu thức chính quy** (regular expression) là một phương pháp phổ biến khác để mô tả ngôn ngữ chính quy. Mặc dù chúng ta có thể thấy tên gọi này trong nhiều ngôn ngữ lập trình hiện đại (như Python), nhưng thực tế các ngôn ngữ đó cài đặt một siêu tập hợp (superset) của biểu thức chính quy.

???+ abstract "Biểu thức chính quy"
    Cho trước một bảng chữ cái $\Sigma$, biểu thức chính quy là một string ký hiệu được định nghĩa quy nạp theo các quy tắc sau:
    
    1.  Mọi ký tự $c \in \Sigma$ là một biểu thức chính quy;
    2.  Ký hiệu string rỗng $\varepsilon$ là một biểu thức chính quy;
    3.  Ký hiệu ngôn ngữ rỗng $\varnothing$ là một biểu thức chính quy;
    4.  Nếu $R_1$ và $R_2$ là các biểu thức chính quy, thì $(R_1 + R_2)$, $(R_1 R_2)$ (cũng ký hiệu là $(R_1 \cdot R_2)$), $(R_1^\ast)$ đều là các biểu thức chính quy.

Mục tiêu của biểu thức chính quy là mô tả một ngôn ngữ thông qua các ký hiệu này. Mỗi biểu thức chính quy đều có một ngôn ngữ hình thức tương ứng.

???+ abstract "Ngôn ngữ được biểu diễn bởi biểu thức chính quy"
    Gọi ngôn ngữ hình thức tương ứng với mỗi biểu thức chính quy $R$ là $L(R)$, ta có:
    
    1.  Nếu $R = c$, với $c \in \Sigma$, thì $L(R) = \{c\}$;
    2.  Nếu $R = \varepsilon$, thì $L(R) = \{\varepsilon\}$;
    3.  Nếu $R = \varnothing$, thì $L(R) = \varnothing$;
    4.  Nếu $R = (R_1 + R_2)$, thì $L(R) = L(R_1) \cup L(R_2)$;
    5.  Nếu $R = (R_1 R_2) = (R_1\cdot R_2)$, thì $L(R) = \{ uv \mid u \in L(R_1),~ v \in L(R_2) \}$, trong đó $uv$ chỉ việc ghép nối hai string trước sau lại với nhau;
    6.  Nếu $R = (R_1^\ast)$, thì $L(R) = \{u_1 u_2 \cdots u_n \mid u_i \in L(R_1),\ n \in \mathbf{N}_+\}\cup\{\varepsilon\}$, còn gọi là **dấu sao Kleene** (Kleene star) hoặc **bao đóng Kleene** (Kleene closure), gọi tắt là bao đóng.

Tất nhiên, sau khi quy định thứ tự ưu tiên của các phép toán, các dấu ngoặc đơn này có thể được lược bỏ nếu không gây nhầm lẫn.

???+ example "Ví dụ"
    Cho $L(R_1) = \{0,\ 01\}$, $L(R_2) = \{\varepsilon,\ 1,\ 11,\ 111,\ \dots\}$, khi đó ta có:
    
    -   $L(R_1R_2) = \{0,\ 01,\ 011,\ 0111,\ \dots\}$,
    -   $L(R_2^\ast) = L(R_2)$,
    -   $L(R_1 + R_2) = \{0,\ 01,\ \varepsilon,\ 1,\ 11,\ 111,\ \dots\}$.

Mỗi biểu thức chính quy đều có thể được chuyển đổi thành một NFA thông qua [Phép dựng Thompson](https://zh.wikipedia.org/wiki/%E6%B1%A4%E6%99%AE%E6%A3%AE%E6%9E%84%E9%80%A0%E6%B3%95) (Thompson's construction), và mỗi DFA cũng đều có thể được chuyển đổi thành một biểu thức chính quy thông qua phương pháp khử trạng thái[^state-elimination-method] (State Elimination Method). Do đó, biểu thức chính quy và FSM là tương đương nhau.

### Ngôn ngữ chính quy

Trong tiểu mục này, chúng ta không xét các biểu thức chính quy cụ thể, mà chuyển sang xét các biểu thức chính quy lấy biến làm tham số (các biến có thể là ngôn ngữ chính quy bất kỳ). Việc vận dụng các định luật đại số của biểu thức chính quy giúp rút gọn biểu thức chính quy.

???+ note "Tính chất đại số của ngôn ngữ chính quy"
    1.  Tính giao hoán của phép hợp: $L + M = M + L$
    2.  Tính kết hợp của phép hợp: $(L + M) + N = L + (M + N)$
    3.  Tính kết hợp của phép nối: $(LM)N = L(MN)$
    4.  $\varnothing$ là phần tử đơn vị của phép hợp: $\varnothing + L = L + \varnothing = L$
    5.  $\varepsilon$ là phần tử đơn vị của phép nối: $\varepsilon L = L \varepsilon = L$
    6.  $\varnothing$ là phần tử không của phép nối: $\varnothing L = L \varnothing = \varnothing$
    7.  Tính phân phối: $L(M + N) = LM + LN$, $(M + N)L = ML + NL$
    8.  Tính lũy đẳng của phép hợp: $L + L = L$
    9.  Các định luật liên quan đến bao đóng: $(L^\ast)^\ast = L^\ast$, $\varnothing^\ast = \varepsilon$, $\varepsilon^\ast = \varepsilon$

**Tính đóng** (closure properties) của ngôn ngữ chính quy cũng là một tính chất quan trọng. Những tính chất này cho phép chúng ta xuất phát từ một số automaton đơn giản, thông qua các phép toán nhất định, để xây dựng nên các máy hữu hạn trạng thái (FSM) có khả năng nhận dạng các ngôn ngữ khác. Nói ngắn gọn, tính đóng có thể dùng làm công cụ để xây dựng các FSM phức tạp.

Về tính đóng của ngôn ngữ chính quy, ta có:

???+ note "Tính đóng của ngôn ngữ chính quy"
    Cho $L,M$ là hai ngôn ngữ chính quy trên bảng chữ cái $\Sigma$, và ánh xạ $h:\Sigma\to\Sigma^*$. Định nghĩa đồng cấu của string $s=s_1s_2\cdots s_n$ là $h(s)=h(s_1)h(s_2)\cdots h(s_n)$. Khi đó:
    
    1.  Hợp của hai ngôn ngữ chính quy $L + M$ là chính quy,
    2.  Phép nối của hai ngôn ngữ chính quy $LM$ là chính quy,
    3.  Bao đóng của ngôn ngữ chính quy $L^*$ là chính quy,
    4.  Phần bù của ngôn ngữ chính quy $\Sigma^*\setminus L$ là chính quy,
    5.  Giao của hai ngôn ngữ chính quy $L\cap M$ là chính quy,
    6.  Hiệu của hai ngôn ngữ chính quy $L\setminus M$ là chính quy,
    7.  Đảo ngược của ngôn ngữ chính quy $L^R=\{s_n\cdots s_2s_1 \mid s=s_1s_2\cdots s_n\in L\}$ là chính quy,
    8.  Đồng cấu của ngôn ngữ chính quy $h(L)=\{h(s)\mid s\in L\}$ là chính quy,
    9.  Nghịch đảo đồng cấu của ngôn ngữ chính quy $h^{-1}(L) = \{ s \in \Sigma^\ast \mid h(s) \in L \}$ là chính quy.

Một hệ quả đơn giản là tất cả các ngôn ngữ hữu hạn đều là ngôn ngữ chính quy. Thực tế, [Trie](../string/trie.md) chính là một automaton nhận dạng chúng.

## Định lý Myhill–Nerode

Định lý Myhill–Nerode đưa ra tiêu chuẩn phán đoán xem một ngôn ngữ có phải là ngôn ngữ chính quy hay không. Định lý này mô tả đặc trưng cấu trúc của ngôn ngữ chính quy thông qua khái niệm lớp tương đương.

???+ abstract "Quan hệ tương đương Nerode"
    Đối với một ngôn ngữ $L$ và hai string bất kỳ $x,y\in \Sigma^\ast$, nếu với mọi $z\in\Sigma^*$, ta đều có $xz\in L\iff yz\in L$, thì ta nói hai string $x$ và $y$ là tương đương đối với $L$, ký hiệu là $x\equiv_L y$.

Nói cách khác, nếu với hai string $x$ và $y$, khi ghép thêm vào sau $x$ và $y$ cùng một string $z$ bất kỳ (bao gồm cả string rỗng), chúng luôn đồng thời thuộc $L$ hoặc đồng thời không thuộc $L$, thì ta nói $x$ và $y$ tương đương đối với $L$.

Dựa theo định nghĩa trên, chúng ta phân hoạch tập hợp tất cả các string hữu hạn thành một hoặc nhiều lớp tương đương. Nếu và chỉ nếu số lượng các lớp tương đương này là hữu hạn, ta có thể tận dụng các lớp tương đương này để xây dựng một DFA nhận dạng ngôn ngữ đó. Số lượng trạng thái của DFA này đúng bằng số lượng lớp tương đương. Hơn nữa, số lượng trạng thái này là nhỏ nhất trong số tất cả các DFA có thể nhận dạng ngôn ngữ đó. Đây chính là định lý Myhill–Nerode.

???+ note "Định lý Myhill–Nerode"
    Một ngôn ngữ $L$ là chính quy nếu và chỉ nếu số lượng lớp tương đương thu được khi phân hoạch $\Sigma^\ast$ theo quan hệ tương đương $\equiv_L$ là hữu hạn.
    
    Đối với bất kỳ DFA nào nhận dạng được ngôn ngữ $L$, hai string $x$ và $y$ bất kỳ đưa nó đến cùng một trạng thái thì chắc chắn nằm trong cùng một lớp tương đương.
    
    Hơn nữa, số lượng lớp tương đương chính là số lượng trạng thái của DFA tối tiểu có thể nhận dạng $L$. Mỗi lớp tương đương tương ứng chính xác với một trạng thái trong DFA tối tiểu. DFA tối tiểu này là duy nhất theo nghĩa đẳng cấu.

Định lý này cung cấp một phương pháp cho phép xây dựng DFA bằng cách sử dụng quan hệ tương đương:

-   Tập trạng thái chính là tất cả các lớp tương đương thu được từ việc phân hoạch theo quan hệ tương đương. Với mỗi lớp tương đương, chọn tùy ý một string đại diện (ví dụ một string nào đó có độ dài nhỏ nhất).
-   Để xây dựng hàm chuyển, chỉ cần thêm ký tự của phép chuyển vào cuối string đại diện đã chọn, rồi tìm trạng thái tương ứng với lớp tương đương chứa string vừa thu được; đó chính là trạng thái kế tiếp của phép chuyển tương ứng. Vì trong cùng một lớp tương đương, mọi string đều tương đương nhau, nên việc chọn bất kỳ string đại diện nào cũng không ảnh hưởng đến kết quả của phép chuyển.
-   Trạng thái khởi đầu chính là lớp tương đương ứng với string rỗng $\varepsilon$.
-   Tập trạng thái kết thúc chính là tập hợp các lớp tương đương mà string đại diện của chúng thuộc về ngôn ngữ đã cho.

Một ví dụ kinh điển là [Suffix Automaton (SAM)](../string/sam.md) chính là DFA tối tiểu được xây dựng bằng cách sử dụng định lý Myhill–Nerode.

Định lý Myhill–Nerode thường được áp dụng để xây dựng DFA tương ứng cho một số ngôn ngữ chính quy vô hạn. Trong nhiều trường hợp, điều kiện của bài toán khá đơn giản, chỉ cần khảo sát tập hợp các string có độ dài không quá lớn là có thể xây dựng được automaton nhận dạng toàn bộ ngôn ngữ.

### Bài tập ví dụ

Mục này giới thiệu cách áp dụng thực tế định lý Myhill–Nerode thông qua một bài tập ví dụ.

???+ example "[P12294 \[THUPC 2025 Chung kết\] Một string 01, n lần toán tử ba ngôi, giá trị cuối cùng là 1 (Bản nâng cao)](https://www.luogu.com.cn/problem/P12294)"
    Ý nghĩa của bảng phép toán ba ngôi $s_0s_1\cdots s_7$ đối với $a,b,c$ ($s$ chỉ gồm $0,1$) là: nếu bit thứ $a+2b+4c$ của $s$ là $1$, thì trả về $1$, ngược lại trả về $0$.
    
    Cho bảng phép toán $s$ và $q$ string nhị phân $01$ có độ dài $2n+1$, với mỗi string nhị phân $01$ bạn cần trả lời riêng biệt:
    
    Có thể thao tác $n$ lần, mỗi lần thay thế ba chữ số liên tiếp bằng giá trị phép toán tương ứng, sao cho kết quả cuối cùng là $1$ hay không; đưa ra phương án, hoặc kết luận vô nghiệm.
    
    $1\le 2n+1\le 10^5,~\sum(2n+1)\le 3\times 10^5$.

??? note "Lời giải"
    Tập hợp các string $01$ có thể tổng hợp ra $1$ là một ngôn ngữ chính quy (tức là tồn tại một DFA có thể phán đoán xem một string $01$ có tổng hợp được ra $1$ hay không)[^prove-regular-language]. Vì vậy ta nghĩ đến việc sử dụng định lý Myhill–Nerode. Do điều kiện khá đơn giản, qua thực nghiệm, chỉ cần phân hoạch các string $01$ có độ dài $\le 9$ thành các lớp tương đương; khi phán đoán hai string có tương đương hay không, chỉ cần duyệt các hậu tố có độ dài $\le 6$ và ghép vào sau string để kiểm tra. Chỉ cần hai string, khi ghép thêm bất kỳ hậu tố nào có độ dài $\le 6$, hoặc cả hai đều tổng hợp được string ta mong muốn, hoặc cả hai đều không thể tổng hợp được string ta mong muốn, thì hai string đó tương đương với nhau.
    
    Mỗi lần chuyển trạng thái tương đương với việc thêm một ký tự $01$ mới vào cuối string hiện tại, sau đó biến string mới này thành string có độ dài nhỏ nhất trong lớp tương đương chứa nó. Dựa theo phép chuyển trên để thiết kế một automaton. Automaton này có thể phán đoán trong độ phức tạp $O(n)$ xem một string có độ dài $n$ có tồn tại một cách tính toán để kết quả bằng $1$ hay không. Đồng thời, số lượng trạng thái của automaton rất ít.
    
    Để thuận tiện, ta sẽ dựng $6$ automaton, $6$ automaton này lần lượt biểu diễn xem có thể thông qua một cách tính toán nào đó để kết quả là $0,1,00,01,10,11$ hay không. Đối với mọi bảng phép toán có thể có, số trạng thái tối đa của automaton là $47$.
    
    Sử dụng automaton, thông qua tiền xử lý thích hợp, có thể dùng Binary Lifting hoặc Disjoint Sparse Table (cây Mèo) để thực hiện truy vấn đoạn tĩnh: phán đoán xem đoạn đó có tồn tại một cách tính toán cho kết quả bằng $1$ hay không, cách thứ nhất tốn $O(\log n)$ mỗi truy vấn, cách thứ hai tốn $O(1)$ mỗi truy vấn.
    
    Xét việc dùng chia để trị để giải bài toán dựng nghiệm. Đặt $f(l,r,t)$ là phương án để đoạn $[l,r]$ gộp thành $t\in\{0,1,00,01,10,11\}$. Lúc này dùng tách theo heuristic (heuristic splitting), duy trì hai con trỏ $i,j$: một cái quét từ trái sang phải, một cái quét từ phải sang trái, để duyệt điểm ngắt $\textit{mid}$ là $i$ hoặc $j$. Với $t\in\{0,1\}$, ta duyệt cách tách $t$ thành hai phần trái phải, trong đó một phần có độ dài $2$, phần còn lại có độ dài $1$. (Ví dụ đối với bảng phép toán trung vị $s=00010111$, $1$ có thể tách thành $01$ và $1$.) Với $t\in\{00,01,10,11\}$, thì $t$ được tách trực tiếp thành hai phần trái và phải.
    
    Nếu khi đó hai phần trái phải tách ra lần lượt là $t_1$ và $t_2$, ta kiểm tra tiếp xem $[l,\textit{mid}]$ có thể sinh ra $t_1$ và $[\textit{mid}+1,r]$ có thể sinh ra $t_2$ hay không; nếu được thì chia để trị tiếp xuống dưới. Nếu dùng Disjoint Sparse Table $O(1)$ để kiểm tra, độ phức tạp của cách dựng tách theo heuristic này là $O(n\log n)$; ngược lại, nếu dùng Binary Lifting để kiểm tra, độ phức tạp của việc dựng là $O(n\log^2n)$.
    
    Nếu sử dụng Disjoint Sparse Table, tổng độ phức tạp là $O(n|Q|\log n+n\log n)$, trong đó $|Q|\le 47$. Code tham khảo vì sự thuận tiện đã sử dụng Binary Lifting và chia khối tầng dưới để giảm hằng số, tương ứng với tổng độ phức tạp là $O(n|Q|\log n+n\log^2 n)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/fsm/fsm_1.cpp:main"
    ```

### Bài tập luyện tập

-   [Median Replace Hard](https://qoj.ac/problem/12010)
-   [JOISC 2024 Thu thập thẻ bài](https://www.luogu.com.cn/problem/P10436) (Xây dựng automaton thông qua định lý Myhill–Nerode, bài này có thể giải quyết nhiều truy vấn đoạn)

## Tối thiểu hóa DFA

Ở phần trước đã đề cập, hai DFA tương đương nếu và chỉ nếu chúng nhận dạng cùng một ngôn ngữ chính quy. Tùy theo ngôn ngữ được nhận dạng khác nhau, toàn bộ các DFA được chia thành vô số lớp tương đương. Khi sử dụng các thuật toán như DP of DP, $|Q|$ của DFA được xây dựng có thể quá lớn, khiến độ phức tạp chuyển trạng thái của DP vòng ngoài quá lớn. Do đó, thường cần phải tìm DFA tối tiểu trong lớp tương đương chứa DFA đó, nhằm giảm độ phức tạp chuyển trạng thái của DP vòng ngoài.

Định lý Myhill–Nerode ở mục trước đã cung cấp một phương pháp xây dựng. Tuy nhiên, đối với một số bài toán phức tạp hơn, việc xây dựng trực tiếp qua định lý Myhill–Nerode đòi hỏi phải duyệt tập hợp các string khá dài, tiêu tốn rất nhiều thời gian. Vì vậy, chúng ta cần một phương pháp có thể xuất phát từ một DFA đã xây dựng sẵn (thường dễ dựng hơn) để tạo trực tiếp một DFA tối tiểu. Điều này được gọi là bài toán **tối thiểu hóa DFA** (DFA minimization).

Thuật toán thường dùng để tối thiểu hóa DFA là **thuật toán Hopcroft**. Định lý Myhill–Nerode chỉ ra rằng, đối với bất kỳ DFA nào nhận dạng được một ngôn ngữ nào đó, các string đưa nó đến cùng một trạng thái chắc chắn là tương đương Nerode với nhau. Mọi string tương đương Nerode đều tương ứng với cùng một trạng thái trong DFA tối tiểu, do đó, một trạng thái của DFA tối tiểu chắc chắn là một tập hợp gồm một số trạng thái của DFA hiện tại (ở đây giả sử mọi trạng thái của DFA hiện tại đều có thể đi tới được từ $q_0$, nếu không thì cần xóa trước các trạng thái không thể đi tới). Chúng ta có thể xuất phát từ tập trạng thái của DFA đã có, phân hoạch chúng thành các lớp tương đương mà không cần khảo sát các string cụ thể. Thuật toán Hopcroft bắt đầu từ phân hoạch thô nhất $\{F,Q\setminus F\}$, sử dụng một loạt các tập chứng cứ (witness) $A$ để tinh chỉnh phân hoạch này, cho đến khi không thể tinh chỉnh thêm được nữa. Đây chính là ý tưởng cốt lõi của thuật toán Hopcroft.

Cái gọi là **chứng cứ** $A$ là một tập trạng thái, sao cho nó và phần bù $Q\setminus A$ chắc chắn tương ứng với các lớp tương đương Nerode khác nhau. Nghĩa là, với mọi $u\in A$ và $v\in Q\setminus A$, đều tồn tại một string $s\in\Sigma^*$ nào đó sao cho khi xuất phát lần lượt từ $u$ và $v$ và đọc string $s$, có đúng một trong hai rơi vào trạng thái kết thúc. Do đó, nếu có hai trạng thái $u,v\in Q$, dưới tác động của một ký tự $c$ nào đó, có đúng một trạng thái chuyển vào trong chứng cứ $A$ và một trạng thái chuyển ra ngoài chứng cứ $A$, tức là trong hai điều kiện $\delta(u,c)\in A$ và $\delta(v,c)\in A$ chỉ có đúng một điều kiện thỏa mãn, thì $u,v$ cũng không tương đương — khi xuất phát lần lượt từ $u$ và $v$ và đọc string $cs$, có đúng một trong hai rơi vào trạng thái kết thúc. Vì vậy, dựa vào việc $\delta(u,c)\in A$ có thỏa mãn hay không, ta có thể tinh chỉnh phân hoạch. Cụ thể, đặt

$$
S_x = \{u\mid u\in P_x,~\delta(u,c)\in A\}.
$$

Nếu cả $S_x$ và $P_x\setminus S_x$ đều khác rỗng, thì tập trạng thái $P_x$ trong phân hoạch hiện tại có thể được tinh chỉnh thành $S_x$ và $P_x\setminus S_x$.

Ban đầu, ta đưa tập trạng thái kết thúc $F$ vào làm một chứng cứ trong tập chứng cứ $W$, tức $W\gets\{F\}$, và duy trì phân hoạch hiện tại là $P\gets\{F,~Q\setminus F\}$. Chứng cứ ban đầu hiển nhiên đúng: các trạng thái trong $F$ và $Q\setminus F$ tuyệt đối không thể tương đương. Mỗi lần, ta lấy tùy ý một tập $A$ từ tập chứng cứ $W$ để tinh chỉnh phân hoạch hiện tại. Duyệt tất cả các ký tự $c\in\Sigma$. Với mỗi tập trạng thái $P_x$ trong phân hoạch $P$ hiện tại, ta đều tính $S_x$ như đã mô tả ở trên. Nếu $S_x\neq\varnothing$ và $|S_x|\neq|P_x|$, điều đó có nghĩa là $P_x$ có thể tách tiếp thành hai tập $S_x$ và $P_x\setminus S_x$, ta thay thế trực tiếp $P_x$ trong $P$ bằng hai tập này.

Mỗi khi thu được một phân hoạch mịn hơn, điều đó có nghĩa là ta đã thu được các chứng cứ mới. Về nguyên tắc, có thể đưa cả $S_x$ và $P_x\setminus S_x$ vừa thu được vào tập chứng cứ $W$ để chờ kiểm chứng tiếp sau này. Nhưng không cần thiết phải làm vậy. Dễ hiểu rằng, đối với ba chứng cứ $P_x,S_x,P_x\setminus S_x$, chỉ cần kiểm chứng hai cái bất kỳ trong số đó là có thể đảm bảo tính đúng đắn của kết quả: vì chỉ có ba khả năng là $\delta(u,c)\in S_x$, $\delta(u,c)\in P_x\setminus S_x$ và $\delta(u,c)\notin P_x$, mà để chia một tập hợp thành ba phần thì chỉ cần hai lần phán đoán. Do đó, khi tách $P_x$ thành $S_x$ và $P_x\setminus S_x$, nếu $P_x$ vẫn còn đang nằm trong tập chứng cứ $W$, điều này cho thấy chứng cứ $P_x$ chưa được kiểm tra, nên cần thay thế $P_x$ trong tập chứng cứ $W$ bằng cả hai tập $S_x$ và $P_x\setminus S_x$; ngược lại, phân hoạch hiện tại chắc chắn tương đương với[^smaller-evidence] kết quả sau khi đã kiểm tra $P_x$, vì vậy chỉ cần đưa tập nhỏ hơn trong hai tập $S_x$ và $P_x\setminus S_x$ vào tập chứng cứ $W$. Tương tự như tách theo heuristic, làm như vậy sẽ đạt được độ phức tạp xuất sắc.

Viết quá trình trên thành mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm } \text{Hopcroft's Algorithm}(Q, \Sigma, \delta, q_0, F): \\
\textbf{Input. } \text{DFA } M=(Q, \Sigma, \delta, q_0, F). \\
\textbf{Output. } \text{A partition of } Q \text{ into equivalence classes of the minimal DFA.} \\
\textbf{Method. } \\
\begin{array}{ll}
1 & P \gets \{F,\; Q \setminus F\} \\
2 & W \gets \{F\} \\
3 & \textbf{while } W \ne \varnothing \\
4 & \quad \text{choose and remove any } A \in W \\
5 & \quad \textbf{for each } c \in \Sigma \\
6 & \quad \quad S \gets \{ q \in Q \mid \delta(q,c) \in A \} \\
7 & \quad \quad \textbf{for each } Y \in P \text{ such that } S \cap Y \ne \varnothing \text{ and } Y \setminus S \ne \varnothing \\
8 & \quad \quad \quad Y_1 \gets S \cap Y,~Y_2 \gets Y \setminus S \\
9 & \quad \quad \quad P \gets (P \setminus \{Y\}) \cup \{Y_1, Y_2\} \\
10 & \quad \quad \quad \textbf{if } Y \in W \\
11 & \quad \quad \quad \quad W \gets (W \setminus \{Y\}) \cup \{Y_1, Y_2\} \\
12 & \quad \quad \quad \textbf{else} \\
13 & \quad \quad \quad \quad \text{add the smaller of } Y_1 \text{ and } Y_2 \text{ to } W \\
14 & \textbf{return } P
\end{array}
\end{array}
$$

Khi cài đặt thuật toán, nút thắt cổ chai về độ phức tạp nằm ở việc tính tập $S$. Việc duyệt trực tiếp tất cả $q\in Q$ rồi kiểm tra xem $\delta(q,c)\in A$ có thỏa mãn hay không là không khả thi. Vì vậy, trước khi chạy thuật toán, cần tiền xử lý các cạnh chuyển ngược $\{q\in Q\mid \delta(q,c)=a\}$, nhờ đó, tận dụng các cạnh chuyển ngược này để duyệt $a\in A$ là có thể thu được tập $S$. Làm như vậy đảm bảo mỗi phép chuyển $\delta(q,c)=a$ chỉ được duyệt qua khi $a$ thuộc về một chứng cứ nào đó; mà phương pháp sàng lọc chứng cứ ở phần trước đã đảm bảo rằng, trong dãy chứng cứ chứa $a$ thực sự được dùng trong thuật toán $A_1\supset A_2\supset\cdots\supset A_k$, tập đứng trước có kích thước ít nhất gấp đôi tập đứng sau, do đó $k\in O(\log |Q|)$. Nói cách khác, mỗi cạnh chuyển chỉ được duyệt qua tối đa $O(\log |Q|)$ lần, còn tổng số phép chuyển là $|Q||\Sigma|$, vì vậy tổng độ phức tạp sẽ là $O(|Q||\Sigma|\log |Q|)$.

Cài đặt tham khảo như sau:[^detail]

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/misc/code/fsm/dfa.hpp:hopcroft"
    ```

Cài đặt tham khảo này cho phép các trạng thái của automaton mang nhãn là bất kỳ giá trị nguyên nào, chứ không chỉ là nhãn nhị phân đơn giản "chấp nhận" và "không chấp nhận". Từ cài đặt tham khảo có thể thấy, điểm khác biệt duy nhất so với thuật toán Hopcroft cơ bản nằm ở việc xây dựng phân hoạch ban đầu và tập chứng cứ. Loại automaton mở rộng này còn được gọi là [Máy Moore](https://en.wikipedia.org/wiki/Moore_machine). Một ứng dụng của nó có thể xem ở bài tập ví dụ thứ hai trong mục này.

### Bài tập ví dụ

Mục này giới thiệu cách áp dụng thực tế kỹ thuật tối thiểu hóa DFA thông qua hai bài tập ví dụ.

???+ example "Bài tập ví dụ"
    Cho một string $a$ độ dài $n$ gồm các ký tự $01?$, biến ban đầu $x = 0$, ta duyệt tuần tự từng vị trí $a_i$ và thực hiện thao tác sau:
    
    1.  Nếu $a_i = 0$, gán $x \gets x - \text{lowbit}(x)$;
    2.  Nếu $a_i = 1$, gán $x \gets x + \text{lowbit}(2^k - 1 - x)$;
    3.  Nếu $a_i = ?$, có thể chọn tùy ý $0$ hoặc $1$, tương ứng với một trong hai thao tác trên.
    
    Cuối cùng nếu $x \in [0, r]$, thì chuỗi thao tác đó được gọi là tốt.
    
    Hiện tại với mỗi $i = 1 \ldots n$, hãy tính xem dưới điều kiện bắt buộc $a_i = 0$, có bao nhiêu chuỗi hoàn chỉnh "tốt". Đặc biệt, khi $a_i = 1$, đáp án là $0$.
    
    $1\le n\le 10^5,~1\le k\le 20,~0\le r<2^k$. In kết quả theo modulo $998244353$.

??? note "Lời giải"
    Xét DP naive. Đặt $f_{i,j}$ là số cách xuất phát từ $x=0$, trải qua các thao tác trên $[1,i]$, số hiện tại là $j$. Đặt $g_{i,j}$ là số cách xuất phát từ $x=j$, trải qua các thao tác trên $[i,n]$, cuối cùng $x \in [0, r]$. Đáp án khi bắt buộc $a_i=0$ chính là $\sum_j f_{i-1,j}g_{i+1,j - \text{lowbit}(j)}$. Độ phức tạp là $O(n2^k)$.
    
    Ta dựng trực tiếp các phép chuyển của $j$ thành một DFA, sau đó chạy tối thiểu hóa DFA, rồi mới DP là được.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/fsm/fsm_2.cpp:main"
    ```

???+ example "[Minimal Subset Difference](https://codeforces.com/contest/956/problem/F)"
    Định nghĩa $f(n)$ là giá trị tuyệt đối nhỏ nhất thu được khi điền dấu cộng hoặc dấu trừ vào giữa tất cả các chữ số thập phân của số $n$.
    
    Có $T$ truy vấn. Mỗi truy vấn cho $l, r, k$, tính số lượng số $m$ thỏa mãn $l \le m \le r$ và $f(m) \le k$.
    
    $1 \le T \le 5\times 10^4$, $1 \le l \le r \le 10^{18}$, $0 \le k \le 9$.

??? note "Lời giải"
    Trước hết đưa ra một cách tham lam để tính $f(n)$. Xét một số từ hàng cao đến hàng thấp, ban đầu đặt tổng thu được là $0$. Khi tính đến một chữ số nào đó, nếu số tổng hợp được hiện tại nhỏ hơn hoặc bằng $0$ thì cộng thêm chữ số hiện tại, ngược lại thì trừ đi chữ số hiện tại. Xử lý như vậy, giá trị tuyệt đối của kết quả tính tham lam chắc chắn nhỏ hơn hoặc bằng $9$. Do đó giá trị tuyệt đối của $f(n)$ thực sự chắc chắn nhỏ hơn hoặc bằng $9$.
    
    Ta suy nghĩ thêm: để tổng hợp ra đáp án cuối cùng, số lớn nhất có thể tổng hợp được trong quá trình trung gian là bao nhiêu. Vì đáp án chắc chắn nhỏ hơn hoặc bằng $9$, mà số chữ số tối đa chỉ có $19$ chữ số, mỗi lần cộng trừ tối đa là $9$. Số tổng hợp được trong quá trình chắc chắn nhỏ hơn hoặc bằng $90$, nếu không cuối cùng sẽ không trừ lại kịp. Thực tế, cận trên này còn có thể thấp hơn nữa[^upper-bound].
    
    Xét DP of DP naive. Đầu tiên, suy nghĩ cách DP vòng trong phán đoán đáp án của một số: định nghĩa $g_{i,c}$ biểu thị số này nếu chỉ xét $i$ chữ số đầu tiên thì có thể tổng hợp ra $c$ hay không. Theo phần trước, $c$ chỉ cần giữ lại các số nhỏ hơn hoặc bằng $90$. Nếu chữ số hiện tại điền là $v$, khi đó ta có chuyển trạng thái:
    
    $$
    g_{i+1,c+v}\gets g_{i+1,c+v}\lor g_{i,c},~
    g_{i+1,|c-v|}\gets g_{i+1,|c-v|}\lor g_{i,c}.
    $$
    
    DP vòng ngoài xét Digit DP. Chia truy vấn theo hiệu (prefix). Đặt trạng thái là $f_{\textit{len},\textit{lim},\textit{sta}}$, các chỉ số của nó lần lượt biểu thị đã xét đến chữ số thứ $\textit{len}$, có bị giới hạn cận trên hay không, trạng thái hiện tại của automaton đang ở $\textit{sta}$, v.v.
    
    Khác với DFA thông thường, chúng ta cần ghi lại đáp án tương ứng cho mỗi trạng thái của automaton. Chạy vét cạn một lần sẽ thấy số trạng thái của DP vòng trong chỉ là $19564$. Sau đó tiếp tục chạy tối thiểu hóa DFA, có thể tối ưu số trạng thái xuống còn $715$.
    
    Lúc này ta tiền xử lý hết các đáp án Digit DP với $\textit{lim}=0$, khi xử lý nhiều bộ test chỉ cần chạy trường hợp $\textit{lim}=1$, có thể tính ra đáp án rất nhanh.
    
    Độ phức tạp thời gian $O(|S||\Sigma|\log |S|+(|Q||\Sigma|+T)|\Sigma|\log_{10} V)$ ($|S|=19564$, $|Q|=715$).

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/misc/code/fsm/fsm_3.cpp:main"
    ```

### Bài tập luyện tập

-   [Language Recognition](http://poj.org/problem?id=3576)
-   [Equanimous](https://qoj.ac/problem/7083)

## Các ứng dụng phổ biến của Automaton { #các-ứng-dụng-phổ-biến-của-ô-tô-mát }

Mục này liệt kê một số ứng dụng phổ biến của automaton trong lập trình thi đấu[^is-dfa].

### Trie { #trie-cây-tiền-tố }

[Trie](../string/trie.md) là automaton đầu tiên mà phần lớn các OIer tiếp xúc, chấp nhận và chỉ chấp nhận các phần tử thuộc tập string chỉ định. Hàm chuyển chính là các cạnh trên Trie, trạng thái kết thúc là trạng thái mà khi chèn từng string vào Trie ta đi tới được.

### KMP Automaton

[Thuật toán KMP](../string/kmp.md) có thể được coi như một automaton: KMP Automaton xây dựng dựa trên string $s$ chấp nhận và chỉ chấp nhận các string có hậu tố là $s$, với trạng thái kết thúc là $|s|$.

Hàm chuyển như sau, trong đó chỉ số của $s$ bắt đầu từ $1$, $\pi(i)$ biểu thị độ dài tiền tố thực sự dài nhất đồng thời là hậu tố của tiền tố $s[1..i]$ (tức là $\pi[i-1]$ trong [hàm tiền tố](../string/kmp.md)):

$$
\delta(i, c)=
\begin{cases}
i+1&i<|s|\land s[i+1]=c\\
0&s[1]\ne c\land i=0\\
\delta(\pi(i),c)&(i=|s|\lor s[i+1]\ne c)\land i>0
\end{cases}
$$

### AC Automaton

[AC Automaton](../string/ac-automaton.md) chấp nhận và chỉ chấp nhận các string có hậu tố là một phần tử nào đó trong tập string chỉ định. Tức là Trie + KMP.

### Suffix Automaton (SAM)

[Suffix Automaton](../string/sam.md) chấp nhận và chỉ chấp nhận các hậu tố của string chỉ định.

### General Suffix Automaton (SAM tổng quát)

[General Suffix Automaton](../string/general-sam.md) chấp nhận và chỉ chấp nhận các hậu tố của một phần tử nào đó trong tập string chỉ định. Tức là Trie + SAM.

Mối quan hệ giữa General SAM và SAM chính là mối quan hệ giữa AC Automaton và KMP Automaton.

### Palindromic Automaton (PAM)

[Palindromic Automaton](../string/pam.md) khá đặc biệt, nó không thể được định nghĩa thành automaton một cách quá thuận tiện.

Nếu cần định nghĩa, nó chấp nhận và chỉ chấp nhận **tâm và nửa bên phải** của tất cả các substring đối xứng của một string nào đó.

"Tâm và nửa bên phải" trong string đối xứng độ dài lẻ chính là theo nghĩa đen, còn trong string đối xứng độ dài chẵn được định nghĩa là một ký tự đặc biệt cộng với nửa bên phải. Định nghĩa này trông có vẻ kỳ lạ, nhưng nó giúp PAM thực sự trở thành một automaton chứ không chỉ là hai cái cây.

### Sequence Automaton { #sequence-automaton-ô-tô-mát-dãy-con }

[Sequence Automaton](../string/seq-automaton.md) chấp nhận và chỉ chấp nhận các dãy con (subsequence) của string chỉ định.

### DP of DP { #dp-lồng-dp-dp-of-dp }

[DP of DP](../dp/dp-of-dp.md) là một ứng dụng của automaton, có thể coi là kỹ thuật trước tiên dựng ra automaton thông qua DP vòng trong, sau đó thực hiện các tác vụ đếm hoặc tối ưu hóa thông qua DP trên automaton ở vòng ngoài.

## Liên kết hậu tố (Suffix Link)

Do automaton và việc khớp string có mối quan hệ mật thiết không thể tách rời, mà một tư tưởng cơ bản của khớp string là "string này không được thì thử xem hậu tố của nó có được không", nên trong rất nhiều automaton (KMP, AC Automaton, SAM, PAM) đều có khái niệm liên kết hậu tố.

Một trạng thái sẽ tương ứng với một số string. Liên kết hậu tố của nó sẽ trỏ tới trạng thái tương ứng với hậu tố thực sự chung dài nhất trong số các string tương ứng với trạng thái đó trên automaton. Thông thường, các liên kết hậu tố sẽ tạo thành một cái cây, và cây liên kết hậu tố của các automaton khác nhau có một số tính chất giống nhau, khi học có thể chú ý thêm.

## Đọc thêm

-   [Độ phức tạp tính toán (1) Warming Up: Mô hình Automaton](https://lingeros-tot.github.io/2019/03/05/Warming-Up-自动机模型/)
-   [Tuyển tập luận văn Đội tuyển Quốc gia Trung Quốc 2021 - Từ Triết An - Bàn về finite automaton và ứng dụng](https://github.com/OIerTFX/IOI/blob/master/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2021%E8%AE%BA%E6%96%87%E9%9B%86/pdf-files/%E5%BE%90%E5%93%B2%E5%AE%89%20%E6%B5%85%E8%B0%88%E6%9C%89%E9%99%90%E7%8A%B6%E6%80%81%E8%87%AA%E5%8A%A8%E6%9C%BA%E5%8F%8A%E5%85%B6%E5%BA%94%E7%94%A8.pdf)
-   [Myhill–Nerode theorem - Wikipedia](https://en.wikipedia.org/wiki/Myhill%E2%80%93Nerode_theorem)
-   Knuutila, Timo. "Re-describing an algorithm by Hopcroft." Theoretical Computer Science 250, no. 1-2 (2001): 333-363.
-   Hopcroft, John E., Rajeev Motwani, and Jeffrey D. Ullman. "Introduction to automata theory, languages, and computation." 2nd ed. Addison-Wesley, 2001.

[^nfa-and-nfaepsilon]: Trong định nghĩa này, chúng ta cho phép các trạng thái chuyển đổi qua ký tự rỗng ($\varepsilon$), do đó nói chính xác hơn, đây là ô-tô-mát hữu hạn không đơn định có bước chuyển $\varepsilon$ (NFA-$\varepsilon$). Một số giáo trình gọi thẳng nó là NFA; để ngắn gọn, bài viết này sử dụng cách gọi đó. Về mặt lý thuyết, NFA và NFA-$\varepsilon$ có sự phân biệt, nhưng thực tế năng lực tính toán của chúng là như nhau.

[^state-elimination-method]: Xem chi tiết tại mục 3.2 trong [Tuyển tập luận văn Đội tuyển Quốc gia Trung Quốc 2021 - Từ Triết An - Bàn về ô-tô-mát hữu hạn trạng thái và ứng dụng](https://github.com/OIerTFX/IOI/blob/master/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2021%E8%AE%BA%E6%96%87%E9%9B%86/pdf-files/%E5%BE%90%E5%93%B2%E5%AE%89%20%E6%B5%85%E8%B0%88%E6%9C%89%E9%99%90%E7%8A%B6%E6%80%81%E8%87%AA%E5%8A%A8%E6%9C%BA%E5%8F%8A%E5%85%B6%E5%BA%94%E7%94%A8.pdf).

[^prove-regular-language]: Xem chi tiết tại [Lời giải chính thức](https://qoj.ac/download.php?type=attachments&id=2079&r=1).

[^smaller-evidence]: Chữ "tương đương với" ở đây có nghĩa là, mặc dù $P_x$ có thể thực sự chưa được kiểm tra qua, nhưng ngay cả khi thực hiện kiểm tra $P_x$ lên phân hoạch hiện tại, cũng sẽ không có bất kỳ sự tinh chỉnh nào thêm. Hiểu đơn giản là trên cây tập chứng cứ thu được từ việc tách tập hợp, một tổ tiên nào đó của nó và tất cả các nhánh phụ trên đường đi đều đã được kiểm tra, do đó có thể chứng minh bằng quy nạp rằng điều đó tương đương với việc chính nó cũng đã được kiểm tra rồi.

[^detail]: Trong cài đặt thuật toán có một chi tiết: đối với một chứng cứ $A$, có khả năng sau khi kiểm tra xong một phần các ký tự, tập chứng cứ này đã bị tách thành $B$ và $C$. Giả sử $|B|\ge |C|$. Trong cài đặt tham khảo, tập nhỏ hơn $C$ được chèn vào cuối hàng đợi chứng cứ, còn tập chứng cứ lớn hơn $B$ được thay thế vào vị trí ban đầu của tập $A$. Khi thuật toán tiếp tục chạy, thực tế nó chỉ dùng chứng cứ $B$ để kiểm tra các ký tự còn lại. Làm như vậy là đúng. Điều này là do đối với các ký tự đã kiểm tra xong, ít nhất đã kiểm chứng hai tập $A$ và $C$; còn đối với các ký tự chưa kiểm tra, ít nhất sẽ kiểm chứng hai tập $B$ và $C$.

[^upper-bound]: Xem chi tiết tại Bài tập ví dụ 5.2 trong [Tuyển tập luận văn Đội tuyển Quốc gia Trung Quốc 2021 - Từ Triết An - Bàn về ô-tô-mát hữu hạn trạng thái và ứng dụng](https://github.com/OIerTFX/IOI/blob/master/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2021%E8%AE%BA%E6%96%87%E9%9B%86/pdf-files/%E5%BE%90%E5%93%B2%E5%AE%89%20%E6%B5%85%E8%B0%88%E6%9C%89%E9%99%90%E7%8A%B6%E6%80%81%E8%87%AA%E5%8A%A8%E6%9C%BA%E5%8F%8A%E5%85%B6%E5%BA%94%E7%94%A8.pdf).

[^is-dfa]: Định nghĩa về ô-tô-mát trong bài viết này yêu cầu nó phải đầy đủ (complete), tức là mọi trạng thái dưới tác động của mọi ký tự đều phải có phép chuyển. Trong mô tả của các ô-tô-mát liên quan đến xâu này, trạng thái thất bại thường được lược bỏ. Trie, SAM, v.v. đều là những ví dụ như vậy. Để phù hợp với định nghĩa được cung cấp trong bài viết này, cần thêm tường minh trạng thái thất bại vào mô tả của các ô-tô-mát đó.
