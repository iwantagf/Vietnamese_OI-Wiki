author: cutekibry, woruo27, tinjyu, 2008verser, Backl1ght, billchenchina, Enter-tainer, FFjet, Ir1d, Molmin, orzAtalod, ouuan, SaMiiKaaaa, SamZhangQingChuan, Tiphereth-A, chu-yuehan

Kiến thức tiên quyết: [Giới thiệu Lý thuyết trò chơi](./intro.md)

Bài viết này thảo luận về [Trò chơi tổ hợp công bằng](./intro.md#trò-chơi-tổ-hợp-công-bằng).

Trong các trò chơi tổ hợp công bằng, cơ bản nhất và quan trọng nhất là trò chơi Nim thông thường. Định lý Sprague–Grundy chỉ ra rằng mọi trò chơi tổ hợp công bằng theo quy tắc thông thường đều tương đương với một trò chơi Nim một đống. Từ đó, có thể phát triển khái niệm hàm Sprague–Grundy và số Nim, chúng mô tả hoàn toàn một trò chơi tổ hợp công bằng theo quy tắc thông thường. Do đó, bài viết này trước tiên thiết lập các kết luận của trò chơi Nim thông thường và lý thuyết Sprague–Grundy. Tiếp theo, bài viết thảo luận về một số trò chơi tổ hợp công bằng thường gặp trong lập trình thi đấu.

Cuối cùng, bài viết thảo luận sơ lược về trò chơi Nim ngược (Misère Nim). Trò chơi ngược phức tạp hơn nhiều so với trò chơi thông thường và cũng rất ít khi xuất hiện trong lập trình thi đấu. Các trò chơi được đề cập trong bài viết này, nếu không có giải thích đặc biệt, đều mặc định là trò chơi tổ hợp công bằng theo quy tắc thông thường.

???+ info "“Trạng thái”, “Thế cờ” và “Trò chơi”"
    Bài viết này sẽ sử dụng luân phiên ba thuật ngữ này. Trong lý thuyết trò chơi, trạng thái (state) của một trò chơi thường bao gồm tất cả các thông tin có thể liên quan đến trò chơi tính đến một thời điểm nào đó. Trong trường hợp tổng quát, trạng thái của trò chơi thường bao gồm các hành động trước đó của cả hai người chơi, giá trị của các biến ngẫu nhiên đã được thực hiện, nội dung thông tin mà hai bên đã biết, v.v. Thế cờ (position) của trò chơi tương đối không phải là thuật ngữ chuẩn của lý thuyết trò chơi, thường chỉ tình thế mà hai người chơi đối mặt tại một thời điểm nào đó, ví dụ như vị trí của các quân cờ trong trò chơi cờ, v.v. Chỉ đối với trò chơi tổ hợp công bằng (hoặc tổng quát hơn là trò chơi tổng bằng không, tất định, thông tin hoàn hảo), do trò chơi không liên quan đến tính ngẫu nhiên, và tập hành động tương lai cũng như hàm lợi ích của người chơi đều không phụ thuộc vào đường đi lịch sử dẫn đến thế cờ hiện tại (tức là hành vi của hai bên trước đó), nên trạng thái (state) và thế cờ (position) của trò chơi không có sự khác biệt, và đều có thể coi là một đỉnh (node) trên đồ thị trò chơi. Vì một trò chơi (game) luôn có thể được mô tả bởi trạng thái ban đầu của nó, nên đôi khi người ta cũng dùng trực tiếp từ “thế cờ” để chỉ chính trò chơi đó.

## Trò chơi Nim

Quy tắc của trò chơi Nim rất đơn giản:

???+ abstract "Trò chơi Nim"
    Có $n$ đống sỏi, đống thứ $i$ có $a_i$ viên sỏi. Hai người chơi luân phiên lấy đi một số lượng viên sỏi tùy ý từ một đống bất kỳ, nhưng không được phép không lấy. Người lấy được viên sỏi cuối cùng sẽ thắng.

Dễ dàng kiểm chứng rằng trò chơi Nim là một trò chơi tổ hợp công bằng theo quy tắc thông thường.

???+ example "Ví dụ"
    Lấy một ví dụ. Hiện tại có $3$ đống sỏi, số lượng viên sỏi lần lượt là $2,5,4$. Khi đó, có thể lấy đi $2$ viên sỏi ở đống thứ $1$, thế cờ trở thành $0, 5, 4$; cũng có thể lấy đi $4$ viên sỏi ở đống thứ $2$, thế cờ trở thành $2, 1, 4$. Nếu tại một thời điểm nào đó thế cờ trở thành $0, 0, 5$ và đến lượt người chơi A hành động, thì A có thể lấy đi $5$ viên sỏi ở đống thứ $3$, tức là lấy đi viên sỏi cuối cùng, khi đó A thắng.

### Đồ thị trò chơi và trạng thái

Trong trò chơi Nim, những thay đổi có thể xảy ra của thế cờ có thể được mô tả bằng đồ thị trò chơi.

Xem mỗi trạng thái có thể có như một đỉnh trong đồ thị, và nối cạnh có hướng từ trạng thái đó đến các trạng thái kế tiếp của nó (tức là trạng thái có thể đạt được qua một bước đi), ta sẽ thu được một đồ thị có hướng không chu trình (DAG), đó chính là đồ thị trò chơi. Đồ thị không có chu trình vì trong trò chơi Nim, sau mỗi lần thao tác, tổng số viên sỏi đều giảm nghiêm ngặt.

???+ example "Ví dụ"
    Ví dụ, đối với trò chơi Nim có thế cờ ban đầu gồm $3$ đống sỏi với số lượng viên sỏi mỗi đống lần lượt là $1,1,2$, có thể vẽ đồ thị trò chơi như sau:
    
    ![Ví dụ về đồ thị trò chơi](./images/nim.svg)
    
    Như sẽ đề cập ngay sau đây, các đỉnh màu đỏ trong hình biểu thị trạng thái tất thắng, còn các đỉnh màu đen biểu thị trạng thái tất bại.

Do trò chơi Nim là trò chơi tổ hợp công bằng, việc mỗi người chơi có chiến lược tất thắng hay không chỉ phụ thuộc vào trạng thái hiện tại của trò chơi mà không phụ thuộc vào danh tính người chơi. Vì vậy, tất cả các trạng thái có thể được chia thành **trạng thái tất thắng** (cho người đi trước) và **trạng thái tất bại** (cho người đi trước), ký hiệu lần lượt là trạng thái $\mathcal N$ và trạng thái $\mathcal P$[^n-vs-p]. Định nghĩa này áp dụng cho mọi trò chơi tổ hợp công bằng.

Thông qua bổ đề dưới đây, ta có thể quy nạp để đánh dấu tất cả các trạng thái thành trạng thái tất thắng và trạng thái tất bại:

???+ note "Bổ đề"
    Trong trò chơi tổ hợp công bằng theo quy tắc thông thường:
    
    1.  Trạng thái không có trạng thái kế tiếp là trạng thái tất bại $\mathcal P$,
    2.  Một trạng thái là trạng thái tất thắng $\mathcal N$ khi và chỉ khi tồn tại ít nhất một trạng thái kế tiếp của nó là trạng thái tất bại $\mathcal P$,
    3.  Một trạng thái là trạng thái tất bại $\mathcal P$ khi và chỉ khi tất cả các trạng thái kế tiếp của nó đều là trạng thái tất thắng $\mathcal N$.

??? note "Chứng minh"
    Đối với điều thứ nhất, nếu người chơi hiện tại không còn hành động nào có thể chọn, thì người chơi đó đã thua trò chơi.
    
    Đối với điều thứ hai, nếu trạng thái đó có ít nhất một trạng thái kế tiếp là trạng thái tất bại, thì người chơi có thể thao tác để chuyển sang trạng thái tất bại đó; lúc này, đối thủ phải đối mặt với trạng thái tất bại cho người đi trước, và bản thân người chơi giành chiến thắng.
    
    Đối với điều thứ ba, nếu không tồn tại trạng thái kế tiếp nào là trạng thái tất bại, thì dù thế nào đi nữa, người chơi chỉ có thể thao tác sang trạng thái tất thắng; lúc này, đối thủ đối mặt với trạng thái tất thắng cho người đi trước, và bản thân người chơi thua cuộc.

Trong mọi trò chơi tổ hợp công bằng, đồ thị trò chơi đều là đồ thị có hướng không chu trình. Do đó, bằng ba tính chất này, sau khi dựng được đồ thị trò chơi, ta có thể tính được mỗi trạng thái là trạng thái tất thắng hay trạng thái tất bại trong thời gian $O(|V|+|E|)$. Trong đó, $|V|$ là số lượng trạng thái của đồ thị trò chơi, $|E|$ là số cạnh, tức là tổng số lượng hành động có thể thực hiện ở tất cả các trạng thái.

Bổ đề này có thể mở rộng cho trò chơi ngược và trường hợp đồ thị có hướng có thể có chu trình. Thảo luận chi tiết xem tại mục [Trò chơi trên đồ thị có hướng](#trò-chơi-trên-đồ-thị-có-hướng).

### Tổng Nim

Tiếp tục khảo sát trò chơi Nim.

Bằng cách vẽ đồ thị trò chơi, ta có thể tìm ra một thế cờ nào đó có phải là tất thắng cho người đi trước hay không. Tuy nhiên, làm như vậy cần thời gian $\Omega(\prod_{i=1}^n(a_i+1))$, độ phức tạp quá cao nên không thể áp dụng vào thực tế. Thực tế, có thể nhận thấy trạng thái của trò chơi Nim có tất thắng cho người đi trước hay không chỉ liên quan đến Tổng Nim của số lượng sỏi ở thế cờ hiện tại.

???+ abstract "Tổng Nim"
    **Tổng Nim** (Nim sum) của các số tự nhiên $a_1,a_2,\cdots,a_n$ được định nghĩa là $a_1\oplus a_2\oplus\cdots\oplus a_n$.

Tổng Nim chính là [phép toán XOR](../bit.md#phép-toán-bit).

???+ note "Định lý"
    Trong trò chơi Nim, trạng thái $(a_1,a_2,\cdots,a_n)$ là trạng thái tất bại $\mathcal P$ khi và chỉ khi Tổng Nim
    
    $$
    a_1\oplus a_2\oplus\cdots\oplus a_n = 0.
    $$

??? note "Chứng minh"
    Áp dụng phép quy nạp trên tất cả các trạng thái có thể có:
    
    1.  Nếu $a_i=0$ đúng với mọi $i=1,\cdots,n$, trạng thái này không có trạng thái kế tiếp và Tổng Nim bằng $0$, mệnh đề đúng.
    2.  Nếu $k = a_1\oplus a_2\oplus\cdots\oplus a_n\neq 0$, khi đó cần chứng minh trạng thái này là trạng thái tất thắng. Tức là cần xây dựng một nước đi hợp lệ sao cho trạng thái kế tiếp là trạng thái tất bại; theo giả thiết quy nạp, chỉ cần chứng minh trạng thái kế tiếp thỏa mãn $a'_1\oplus a'_2\oplus\cdots\oplus a'_n=0$. Sử dụng tính chất của Tổng Nim (tức phép XOR), điều này tương đương với việc tồn tại đống sỏi thứ $i$, sau khi lấy đi một số viên sỏi từ đó, số lượng có thể biến thành $a_i\oplus k$, tức là $a_i>a_i\oplus k$.
    
        Thực tế, gọi bit $1$ cao nhất trong biểu diễn nhị phân của $k$ là bit thứ $d$. Khi đó, chắc chắn tồn tại một $a_i$ nào đó có bit thứ $d$ trong biểu diễn nhị phân là $1$. Đối với đống sỏi tương ứng đó, chắc chắn có $a_i>a_i\oplus k$, vì bit thứ $d$ của $a_i\oplus k$ bằng $0$, còn các bit cao hơn giống với $a_i$.
    3.  Nếu $a_1\oplus a_2\oplus\cdots\oplus a_n= 0$, khi đó cần chứng minh trạng thái này là trạng thái tất bại. Theo giả thiết quy nạp, chỉ cần chứng minh Tổng Nim của tất cả các trạng thái kế tiếp của nó đều khác $0$. Điều này là tất yếu, mọi nước đi hợp lệ làm biến đổi $a_i$ thành $a'_i\neq a_i$ chắc chắn sẽ làm cho Tổng Nim biến thành $a'_i\oplus a_i\neq 0$.

Từ đó, có thể phán đoán một trạng thái của trò chơi Nim có phải là trạng thái tất thắng cho người đi trước hay không trong thời gian $O(n)$.

## Lý thuyết Sprague–Grundy

Lý thuyết Sprague–Grundy chỉ ra rằng mọi trò chơi tổ hợp công bằng theo quy tắc thông thường đều tương đương với một trò chơi Nim một đống. Kịch bản ứng dụng chủ yếu của kết luận này là trường hợp trò chơi bao gồm nhiều trò chơi con độc lập với nhau. Lúc này, ta có thể tính Tổng Nim của các giá trị hàm SG của các trò chơi con để phán đoán trạng thái trò chơi. Nếu bản thân trò chơi không có cấu trúc như vậy, thì việc phán đoán trạng thái tất thắng và trạng thái tất bại chỉ cần áp dụng bổ đề ở mục [Đồ thị trò chơi](#đồ-thị-trò-chơi-và-trạng-thái) phía trên.

### Ký hiệu trò chơi

Phần trước đã giải thích rằng mọi trò chơi tổ hợp công bằng đều có thể được mô tả bằng đồ thị trò chơi. Vì trong đồ thị trò chơi, tính chất của mỗi trạng thái chỉ được quyết định bởi các trạng thái kế tiếp của nó, nên có thể biểu diễn một trạng thái $S$ trong đồ thị trò chơi bằng tập hợp các trạng thái kế tiếp của nó.

???+ example "Ví dụ (tiếp)"
    Lấy đồ thị trò chơi ở trên làm ví dụ, ta có thể thu được biểu diễn trạng thái như sau:
    
    $$
    \begin{aligned}
    S_{0,0,0} &= \{\},\\
    S_{0,1,0} &= \{S_{0,0,0}\} = \{\{\}\},\\
    S_{0,0,1} &= \{S_{0,0,0}\} = \{\{\}\},\\
    S_{0,0,2} &= \{S_{0,0,0},S_{0,0,1}\} = \{\{\},\{\{\}\}\},\\
    S_{0,1,1} &= \{S_{0,1,0},S_{0,0,1}\} = \{\{\{\}\}\},\\
    S_{0,1,2} &= \{S_{0,0,2},S_{0,1,0},S_{0,1,1}\} = \{\{\{\},\{\{\}\}\},\{\{\}\},\{\{\{\}\}\}\}.
    \end{aligned}
    $$
    
    Trong đó, $S_{0,1,0}=S_{0,0,1}$.

Một trò chơi có thể được biểu diễn bằng trạng thái ban đầu của nó.

Mặc dù biểu diễn của trò chơi công bằng có thể khá phức tạp, nhưng trò chơi Nim một đống tương đối đơn giản hơn nhiều. Khi chỉ có một đống sỏi và số lượng viên sỏi là $n$, nó có thể được biểu diễn là

$$
*0 = \{\},~*n = \{*m : m<n,~m\in\mathbf N\} = \{*0,*1,\cdots,*(n-1)\}.
$$

Trong đó, ký hiệu $*n$ biểu thị (trạng thái ban đầu của) trò chơi Nim một đống khi số lượng viên sỏi là $n$.

???+ example "Ví dụ (tiếp)"
    Sử dụng ký hiệu này, các trạng thái trong ví dụ trên có thể được biểu diễn đơn giản là
    
    $$
    S_{0,0,0} = *0,~
    S_{0,1,0} = S_{0,0,1} = *1,~
    S_{0,0,2} = *2,~
    S_{0,1,1} = \{*1\},~
    S_{0,1,2} = \{*1, *2, \{*1\}\}.
    $$

Trong các thảo luận tiếp theo, ký hiệu $T\in S$ nên được hiểu là trạng thái $T$ là trạng thái kế tiếp của trạng thái $S$.

### Tổng và sự tương đương của trò chơi

Quan hệ tương đương của trò chơi phụ thuộc vào khái niệm tổng của trò chơi[^more-sums].

???+ note "Tổng của trò chơi"
    **Tổng** (sum), hay còn gọi là **tổ hợp trò chơi** (combined game), của trò chơi $G$ và $H$, ký hiệu là $G+H$, là trò chơi
    
    $$
    G + H = \{g + H : g \in G\} \cup \{G + h : h \in H\}.
    $$

Tổng của trò chơi có thể được hiểu là trò chơi bao gồm hai trò chơi con diễn ra đồng thời và không can thiệp lẫn nhau, người chơi ở mỗi bước chỉ có thể và bắt buộc phải chọn một trong hai trò chơi con để đi một bước, và trò chơi kết thúc khi cả hai trò chơi con đều không thể đi được nữa. Khái niệm tổng của trò chơi có thể mở rộng cho trường hợp số lượng trò chơi tùy ý, và thỏa mãn tính chất kết hợp và giao hoán — nói cách khác, kết quả tổ hợp nhiều trò chơi không phụ thuộc vào thứ tự thực hiện phép tổ hợp cũng như thứ tự của các trò chơi. Trò chơi Nim chính là tổng của nhiều trò chơi Nim một đống.

Một quan sát là, mặc dù trong trò chơi Nim một đống, ngoại trừ trường hợp không có sỏi, tất cả đều là trạng thái tất thắng cho người đi trước, nhưng những trò chơi Nim một đống khác nhau này khi tổ hợp với các trò chơi Nim một đống khác lại tạo ra các trò chơi không giống nhau. Ví dụ, trò chơi $*n$ chỉ khi tổ hợp với một $*n$ khác mới thu được một trò chơi tất bại; khi tổ hợp với tất cả các trò chơi Nim một đống khác $*n'\neq *n$, trò chơi thu được đều là trò chơi tất thắng.

Gợi ý từ quan sát này là có thể nghiên cứu tính chất của một trò chơi thông qua việc khảo sát tổng của nó với các trò chơi khác. Điều này dẫn đến khái niệm sự tương đương của trò chơi.

???+ abstract "Quan hệ tương đương của trò chơi"
    Nếu với mọi trò chơi $H$, trò chơi $G_1+H$ và $G_2+H$ đều cùng ở trạng thái tất bại hoặc cùng ở trạng thái tất thắng, thì ta nói trò chơi $G_1$ và $G_2$ **tương đương** (equivalent), ký hiệu là $G_1\approx G_2$.

Dễ dàng kiểm chứng rằng $\approx$ được định nghĩa như vậy thực sự là một [quan hệ tương đương](../order-theory.md#quan-hệ-hai-ngôi) trên toàn bộ các trò chơi công bằng.

### Hàm Sprague–Grundy

Phân tích về trò chơi Nim chỉ ra rằng các trò chơi Nim một đống khác nhau thì không tương đương với nhau. Tuy nhiên, mọi trò chơi công bằng đều tương đương với một trò chơi Nim một đống nào đó. Từ đó, ta có thể gán cho mỗi trò chơi công bằng một con số, đó chính là hàm Sprague–Grundy.

Để chứng minh các kết luận này, trước tiên cần thiết lập hai bổ đề về quan hệ tương đương của trò chơi. Thứ nhất, tổ hợp một trò chơi tất bại với bất kỳ trò chơi nào đều tương đương với trò chơi ban đầu.

???+ note "Bổ đề 1"
    Với trò chơi $G$ và bất kỳ trò chơi tất bại $A\in\mathcal P$ nào, ta đều có $G\approx G + A$.

??? note "Chứng minh"
    Theo định nghĩa, chỉ cần chứng minh rằng với bất kỳ trò chơi $H$ nào, trò chơi $G+H$ và $G+A+H$ đều cùng ở trạng thái tất bại hoặc cùng ở trạng thái tất thắng.
    
    Nếu trò chơi $G+H$ có chiến lược tất thắng, thì trò chơi $G+A+H$ cũng có chiến lược tất thắng. Nếu đối thủ thực hiện nước đi trong trò chơi con $A$, thì ta cũng thực hiện nước đi trong trò chơi con $A$ để khôi phục nó về trạng thái tất bại; ngược lại, ta đi theo chiến lược tất thắng trong trò chơi $G+H$. Làm như vậy chắc chắn đảm bảo chiến thắng cuối cùng.
    
    Nếu trò chơi $G+H$ là trò chơi tất bại, thì trò chơi $G+A+H$ cũng là trò chơi tất bại. Vì bất kể lượt này thực hiện nước đi ở trò chơi con $G+H$ hay trò chơi con $A$, đối thủ đều có thể ở lượt tiếp theo khôi phục trò chơi con tương ứng về trạng thái tất bại. Cuối cùng, người đi trước chắc chắn không thể thắng.

Thứ hai, hai trò chơi tương đương khi và chỉ khi tổng của chúng là trò chơi tất bại. Bổ đề này cung cấp phương pháp để chứng minh hai trò chơi tương đương.

???+ note "Bổ đề 2"
    Trò chơi $G$ và $G'$ tương đương khi và chỉ khi $G+G'\in\mathcal P$ là trò chơi tất bại.

??? note "Chứng minh"
    Nếu trò chơi $G$ và $G'$ tương đương, thì $G+G'$ và $G+G$ cùng tất thắng hoặc cùng tất bại, mà trò chơi $G+G$ là trò chơi tất bại. Đó là vì với bất kỳ thao tác nào của người đi trước, người đi sau đều có thể thực hiện hành động giống hệt ở trò chơi con kia, cuối cùng chắc chắn người đi trước sẽ không thể di chuyển được nữa.
    
    Ngược lại, nếu $G+G'$ là trò chơi tất bại, thì theo Bổ đề 1, $G\approx G+(G+G') = (G+G)+G' \approx G'$.

Sử dụng các bổ đề này, ta thu được định lý sau:

???+ note "Định lý (Sprague–Grundy)"
    Với bất kỳ trò chơi công bằng (hữu hạn) $G$ nào, đều tồn tại $n\in\mathbf N$ sao cho $G\approx *n$.

??? note "Chứng minh"
    Để chứng minh kết luận của định lý, có thể áp dụng quy nạp toán học. Giả sử trò chơi $G = \{G_1,G_2,\cdots,G_k\}$. Theo giả thiết quy nạp, tồn tại $n_1,n_2,\cdots,n_k$ sao cho $G_i\approx *n_i$, khi đó có thể xét trò chơi
    
    $$
    G' = \{*n_1,*n_2,\cdots,*n_k\}.
    $$
    
    Điều cần chứng minh là $G'\approx *m$, trong đó $m=\operatorname{mex}\{n_1,n_2,\cdots,n_k\}$ là số tự nhiên nhỏ nhất không xuất hiện trong tập hợp.
    
    Bước thứ nhất, cần chỉ ra $G\approx G'$. Theo Bổ đề 2, chỉ cần chứng minh trò chơi $G+G'$ là trò chơi tất bại. Không mất tính tổng quát, giả sử $G\neq *0$. Nếu người đi trước chọn $G_i$, thì người đi sau có thể chọn $*n_i$; ngược lại, nếu người đi trước chọn $*n_i$, người đi sau có thể chọn $G_i$. Tóm lại, sau hai bước thao tác này, trò chơi trở thành $G_i+*n_i$, theo Bổ đề 2 và $G_i\approx *n_i$, đây là trò chơi tất bại. Điều này chứng minh $G\approx G'$.
    
    Bước thứ hai, cần chỉ ra $G'\approx*m$. Theo Bổ đề 2, chỉ cần chứng minh $G'+*m$ là trò chơi tất bại. Không mất tính tổng quát, giả sử $G'\neq *0$. Nếu người đi trước chọn $*n_i\in *m$, thì theo định nghĩa của $m$, người đi sau có thể chọn $*n_i\in G'$, đưa thế cờ về $*n_i + *n_i\in\mathcal P$, người đi trước tất bại. Nếu người đi trước chọn $*n_i\in G'$ và $n_i<m$, thì người đi sau có thể chọn $*n_i\in *m$, thế cờ cũng trở thành $*n_i+*n_i\in\mathcal P$, người đi trước tất bại. Cuối cùng, nếu người đi trước chọn $*n_i\in G'$ và $n_i>m$, thì người đi sau có thể chọn $*m\in *n_i$, thế cờ trở thành $*m+*m\in\mathcal P$, người đi trước tất bại. Điều này chứng minh $G'\approx *m$.
    
    Theo tính bắc cầu của quan hệ tương đương, ta có $G\approx *m$. Như vậy hoàn thành phép quy nạp, chứng minh mọi trò chơi $G$ đều tương đương với một trò chơi Nim một đống.

Kết luận này chỉ ra rằng có thể gán cho mỗi trò chơi công bằng $G$ một số tự nhiên $n$ sao cho $G\approx *n$.

???+ abstract "Số Nim"
    **Số Nim** (nimber) tương ứng với một trò chơi công bằng $G$ chính là số tự nhiên duy nhất $n$ thỏa mãn $G\approx *n$.

Hàm ánh xạ trò chơi công bằng sang số Nim này được gọi là **hàm Sprague–Grundy** (Sprague–Grundy function), gọi tắt là **hàm SG**, ký hiệu là $\operatorname{SG}(\cdot)$. Vì mỗi trạng thái của trò chơi công bằng đều là một trò chơi công bằng khác, nên với mỗi trạng thái của trò chơi công bằng đều có thể tính được số Nim tương ứng, còn gọi là giá trị hàm SG tương ứng.

Theo quá trình chứng minh định lý trong mục này, hàm Sprague–Grundy có thể được tính đệ quy như sau:

???+ note "Hệ quả"
    Giá trị hàm Sprague–Grundy $\operatorname{SG}(x)$ tương ứng với một trạng thái $x$ trong trò chơi công bằng $G$ thỏa mãn
    
    $$
    \operatorname{SG}(x) = \operatorname{mex}\{\operatorname{SG}(x'): x'\in x\}.
    $$
    
    Trong đó, $\operatorname{mex}(A):=\min\{n\in\mathbf N:n\notin A\}$ là số tự nhiên nhỏ nhất không xuất hiện trong tập hợp $A$.

Nói cách khác, giá trị hàm SG của một trạng thái bằng giá trị $\operatorname{mex}$ của tập các giá trị hàm SG của tất cả các trạng thái kế tiếp của nó.

Sử dụng giá trị hàm SG (tức số Nim), ta có thể phán đoán một trạng thái có phải là trạng thái tất thắng cho người đi trước hay không.

???+ note "Hệ quả"
    Một trạng thái $x$ trong trò chơi công bằng $G$ là trạng thái tất thắng cho người đi trước khi và chỉ khi $\operatorname{SG}(x)\neq 0$.

Cuối cùng, giá trị hàm SG của tổng các trò chơi chính là Tổng Nim (tức phép XOR) của các giá trị hàm SG của các trò chơi con.

???+ note "Định lý (Sprague–Grundy)"
    Với các trò chơi công bằng $G_1,G_2,\cdots,G_n$, ta có
    
    $$
    \operatorname{SG}(G_1+ G_2+\cdots + G_n) = \operatorname{SG}(G_1)\oplus \operatorname{SG}(G_2)\oplus\cdots\oplus\operatorname{SG}(G_n).
    $$

??? note "Chứng minh"
    Vì $*a_1+ *a_2 + \cdots + *a_n$ chính là trò chơi Nim có số sỏi là $(a_1,a_2,\cdots,a_n)$, nên theo kết luận của trò chơi Nim, trò chơi
    
    $$
    *a_1+ *a_2 + \cdots + *a_n + *(a_1\oplus a_2\oplus\cdots\oplus a_n)
    $$
    
    là tất bại cho người đi trước. Theo Bổ đề 2, ta có
    
    $$
    *a_1+ *a_2 + \cdots + *a_n \approx *(a_1\oplus a_2\oplus\cdots\oplus a_n).
    $$
    
    Do đó, ta có
    
    $$
    \operatorname{SG}(*a_1 + *a_2 + \cdots + *a_n) = a_1\oplus a_2\oplus\cdots\oplus a_n.
    $$
    
    Đặt $a_i=\operatorname{SG}(G_i)$, ta có $G_i\approx *a_i$, khi đó, sử dụng tính chất đại số của $\approx$, ta có
    
    $$
    (G_1+ G_2+\cdots + G_n) + (*a_1 + *a_2 + \cdots + *a_n) = \sum_{i=1}^n(G_i+*a_i) \in\mathcal P.
    $$
    
    Vì vậy, ta có
    
    $$
    \begin{aligned}
    \operatorname{SG}(G_1+ G_2+\cdots + G_n) &= \operatorname{SG}(*a_1 + *a_2 + \cdots + *a_n) \\
    &= a_1\oplus a_2\oplus \cdots \oplus a_n \\
    &= \operatorname{SG}(G_1)\oplus \operatorname{SG}(G_2)\oplus\cdots\oplus\operatorname{SG}(G_n).
    \end{aligned}
    $$

Sử dụng định lý này, khi tính giá trị hàm SG của tổng các trò chơi, ta có thể đơn giản hóa phép tính đi rất nhiều.

Từ đó, có thể tổng kết phương pháp tính giá trị hàm SG:

-   Với nhiều trò chơi độc lập, có thể tính riêng giá trị hàm SG của chúng, sau đó tính Tổng Nim;
-   Với một trò chơi đơn lẻ, giá trị hàm SG của mỗi trạng thái đều là giá trị $\operatorname{mex}$ của tập giá trị hàm SG của tất cả các trạng thái kế tiếp của nó;
-   Đặc biệt, giá trị hàm SG của trạng thái kết thúc (tức trạng thái không có trạng thái kế tiếp) là $\operatorname{mex}\varnothing = 0$.

### Số Nim

Mọi trò chơi công bằng đều tương ứng duy nhất với một số Nim. Tập hợp các số Nim (hữu hạn) chính là tập số tự nhiên $\mathbf N$. Tuy nhiên, tính chất đại số của nó khác với tập số tự nhiên. Cụ thể, trên số Nim có thể định nghĩa hai phép toán là Tổng Nim $\oplus$ và Tích Nim $\otimes$:

???+ abstract "Phép toán trên số Nim"
    Với các số Nim $a,b$, có thể định nghĩa:
    
    -   Tổng Nim $a\oplus b=\operatorname{mex}(\{a'\oplus b:a'<a,~a'\in\mathbf N\}\cup\{a\oplus b':b'<b,~b'\in\mathbf N\})$,
    -   Tích Nim $a\otimes b=\operatorname{mex}(\{(a'\otimes b)\oplus(a\otimes b')\oplus(a'\otimes b'):a'<a,~b'<b,~a',b'\in\mathbf N\})$.

Toàn bộ các số Nim dưới phép toán $\oplus$ và $\otimes$ tạo thành một [trường](../algebra/basic.md#trường) có đặc số $2$. Hơn nữa, các phép toán này cùng với các phép toán nghịch đảo của chúng là đóng đối với $2^{2^n}$ số Nim đầu tiên; điều này tạo thành một dãy các [trường hữu hạn](../algebra/field-theory.md#trường-hữu-hạn) $\mathbf F_{2^{2^n}}$ có kích thước $2^{2^n}$.

## Các trò chơi công bằng thường gặp

Mặc dù lý thuyết Sprague–Grundy giải quyết hoàn toàn bài toán về trò chơi công bằng, nhưng khi xử lý các trò chơi công bằng thực tế, việc áp dụng trực tiếp định lý Sprague–Grundy để tính toán vẫn có hiệu suất không cao. Ví dụ, trong trò chơi Nim, độ phức tạp của việc tính vét cạn giá trị Sprague–Grundy là hàm mũ. Vì vậy, thường cần phải lập bảng giá trị (viết chương trình chạy thử) để dự đoán kết luận của một trò chơi công bằng cụ thể.

Mục này liệt kê một số trò chơi công bằng thường gặp và kết luận của chúng. Khi trình bày kết luận, mục này chỉ đưa ra quy tắc phán đoán trạng thái tất thắng và trạng thái tất bại. Còn về chiến lược tất thắng, đó là thực hiện thao tác thích hợp sao cho thế cờ để lại cho đối thủ đúng là trạng thái tất bại. Do trong lập trình thi đấu thường xuyên xuất hiện các biến thể của những trò chơi này, nên việc nắm vững quá trình chứng minh kết luận của mỗi trò chơi cũng rất quan trọng.

???+ info "Phương pháp chứng minh các kết luận trong mục này"
    Chứng minh của các kết luận trong mục này đều mang tính kiểm chứng. Đối với một trò chơi, trong kết luận sẽ mô tả trạng thái tất bại cho người đi trước và trạng thái tất thắng cho người đi trước của nó. Trong chứng minh, chỉ cần kiểm chứng rằng xuất phát từ một trạng thái tất bại cho người đi trước, chỉ có thể thu được trạng thái tất thắng cho người đi trước; còn xuất phát từ một trạng thái tất thắng cho người đi trước, luôn có thể thu được ít nhất một trạng thái tất bại cho người đi trước. Để viết lại các chứng minh này thành chứng minh chặt chẽ, cần xây dựng đồ thị trò chơi, sau đó áp dụng quy nạp toán học trên các trạng thái của đồ thị trò chơi, và các bước kiểm chứng này chính là phần bước quy nạp trong đó.

### Trò chơi Bachet

So với trò chơi Nim một đống, trò chơi Bachet giới hạn số lượng viên sỏi có thể lấy đi trong mỗi lần.

???+ abstract "Trò chơi Bachet"
    Có một đống sỏi, tổng cộng $n$ viên. Hai người chơi luân phiên lấy đi ít nhất $1$ viên, nhiều nhất $k$ viên sỏi. Người lấy được viên sỏi cuối cùng sẽ thắng.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Trò chơi tất bại cho người đi trước khi và chỉ khi $n\equiv 0\pmod {k+1}$.

??? note "Chứng minh 1"
    Khi $n\not\equiv 0\pmod {k+1}$, chỉ cần lấy đi $n\bmod{(k+1)}\in[1,k]$ viên sỏi là có thể đảm bảo đối thủ rơi vào trạng thái tất bại. Do đó, lúc này là trạng thái tất thắng cho người đi trước.
    
    Ngược lại, khi $n\equiv 0\pmod {k+1}$, hoặc là đã không còn lựa chọn nào, hoặc sau khi mình lấy đi $k'$ viên sỏi, đối thủ ngay lập tức có thể lấy đi $k+1-k'$ viên sỏi để đưa mình trở lại trạng thái tất bại.

??? note "Chứng minh 2"
    Như một ứng dụng của định lý Sprague–Grundy, có thể tính $f(n)$ là giá trị hàm SG của thế cờ tương ứng khi chỉ còn lại $n$ viên sỏi.
    
    Với $n\le k$, có thể chứng minh bằng quy nạp $f(n)=n$. Điều này giống với trò chơi Nim một đống, vì giới hạn số sỏi lấy đi chưa phát huy tác dụng. Với $n>k$, cần chứng minh $f(n)=n\bmod{(k+1)}$. Do mỗi lần có thể lấy đi từ $1$ đến $k$ viên sỏi, ta có
    
    $$
    f(n) = \operatorname{mex}\{f(n-k),f(n-k+1),\cdots,f(n-1)\}.
    $$
    
    Theo giả thiết quy nạp, tập hợp này duyệt qua toàn bộ các số dư modulo $k+1$, ngoại trừ $n\bmod{(k+1)}$. Do đó, ta có $f(n) = n\bmod{(k+1)}$.

### Trò chơi Moore's Nim-k

So với trò chơi Nim, trò chơi Moore's Nim-$k$ cho phép lấy sỏi từ tối đa $k$ đống sỏi trong một lần.

???+ abstract "Trò chơi Moore's Nim-$k$"
    Có $n$ đống sỏi, đống thứ $i$ có $a_i$ viên sỏi. Hai người chơi luân phiên chọn ít nhất $1$ đống, nhiều nhất $k$ đống và lấy đi số lượng viên sỏi tùy ý từ mỗi đống đã chọn, nhưng không được phép không lấy. Người lấy được viên sỏi cuối cùng sẽ thắng.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Biểu diễn số lượng viên sỏi của mỗi đống dưới dạng số nhị phân, và với mỗi vị trí bit $d$, thống kê xem có bao nhiêu đống sỏi có bit thứ $d$ của số lượng sỏi là $1$, sau đó tính số dư của số lượng đó khi chia cho $(k+1)$. Nếu với mọi vị trí bit, số dư này đều bằng $0$, thì người đi trước tất bại; ngược lại, người đi trước tất thắng.

??? note "Chứng minh"
    Mô phỏng theo chứng minh kết luận của trò chơi Nim, rất dễ chứng minh kết luận này. Gọi $d$ là bit nhị phân cao nhất có số dư khác $0$, và số dư tương ứng là $k'\le k$. Khi đó, chiến lược tất thắng là trong số các đống sỏi có bit nhị phân thứ $d$ bằng $1$, chọn ra $k'$ đống, và chọn số lượng viên sỏi lấy đi sao cho trong thế cờ của đối thủ, số dư ở mọi vị trí bit đều bằng $0$. Điều duy nhất cần giải thích là việc lựa chọn số lượng sỏi lấy đi cuối cùng luôn khả thi.
    
    Thực tế, chỉ cần biến bit thứ $d$ của $k'$ đống đã chọn thành $0$ là có thể làm cho số dư ở bit thứ $d$ trong kết quả trở thành $0$; do các bit cao hơn không đổi, các bit thấp hơn của những đống này có thể thiết lập tùy ý. Đối với các bit thấp hơn, xử lý lần lượt từ cao xuống thấp: giả sử đã chọn $c$ đống, số dư của các đống còn lại tại bit đó là $r$. Nếu $c\ge k+1-r$, thì đặt bit đó của đúng $k+1-r$ đống trong các đống đã chọn thành $1$; ngược lại, có $c+r\le k$, thì chọn thêm $r$ đống có bit đó bằng $1$, biến bit đó của chúng thành $0$, và đặt bit đó của các đống đã chọn ban đầu đều thành $0$. Như vậy, số đống được chọn luôn không vượt quá $k$.

### Trò chơi Nim bậc thang

Trò chơi Nim bậc thang (Staircase Nim) phức tạp hơn một chút, nó cho phép di chuyển sỏi giữa các đống liền kề nhau.

???+ abstract "Trò chơi Nim bậc thang"
    Có $n$ đống sỏi, đống thứ $i$ có $a_i$ viên sỏi. Hai người chơi luân phiên thao tác, trong mỗi lần thao tác, hoặc lấy đi một số lượng viên sỏi tùy ý từ đống thứ $1$, hoặc chuyển một số lượng viên sỏi tùy ý từ đống thứ $i>1$ sang đống thứ $i-1$, nhưng không được phép không làm gì. Người lấy được viên sỏi cuối cùng sẽ thắng.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Trò chơi tất bại cho người đi trước khi và chỉ khi Tổng Nim của số lượng sỏi ở các đống lẻ $a_1\oplus a_3\oplus\cdots\oplus a_{n-1+(n\bmod 2)}=0$.

??? note "Chứng minh"
    Khi bất kỳ người chơi nào chuyển sỏi từ đống chẵn sang đống lẻ, đối thủ đều có thể tiếp tục chuyển số sỏi đó sang đống chẵn tiếp theo (hoặc lấy đi), do đó, nước đi như vậy không làm ảnh hưởng đến thế cờ của các đống lẻ. Lúc này, việc chuyển sỏi từ mỗi đống lẻ xuống đống chẵn liền kề (hoặc lấy đi) đều có thể được coi là các trò chơi Nim một đống độc lập. Theo kết luận của định lý Sprague–Grundy về tổng của các trò chơi, giá trị hàm SG của trò chơi Nim bậc thang là Tổng Nim của giá trị hàm SG của các trò chơi con này. Từ đó thu được kết luận trên.

### Trò chơi Fibonacci Nim

Trò chơi Fibonacci Nim tương tự như trò chơi Bachet, chỉ có một đống sỏi và giới hạn số lượng lấy đi mỗi lần. Khác với trò chơi Bachet, trong trò chơi Fibonacci Nim, giới hạn về số lượng lấy đi mỗi lần là động.

???+ abstract "Trò chơi Fibonacci Nim"
    Có một đống sỏi, tổng cộng $n$ viên. Hai người chơi luân phiên lấy sỏi. Người hành động đầu tiên không bị giới hạn số lượng viên sỏi lấy đi, nhưng không được lấy hết; sau đó, mỗi lần số lượng viên sỏi lấy đi không được vượt quá hai lần số lượng viên sỏi đã lấy ở lần trước (tức lượt của đối thủ). Số lượng viên sỏi lấy đi mỗi lần không được bằng $0$. Người lấy được viên sỏi cuối cùng sẽ thắng.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Khi trò chơi bắt đầu, người đi trước tất bại khi và chỉ khi số lượng viên sỏi $n$ là [số Fibonacci](../combinatorics/fibonacci.md).

??? note "Chứng minh"
    Gọi $q$ là hạn mức (quota) số lượng viên sỏi có thể lấy đi ở thế cờ hiện tại. Khi đó, ở lượt đầu tiên, $q=n-1$; còn ở các lượt sau, $q$ bằng hai lần số lượng viên sỏi đã lấy đi ở lần trước (của đối thủ). Xét [mã hóa Fibonacci](../combinatorics/fibonacci.md#mã-hóa-fibonacci) của số lượng viên sỏi còn lại $n$, tức là phân tích $n$ một cách duy nhất thành tổng của một dãy các số Fibonacci dương không kề nhau. Điều cần chứng minh là trạng thái hiện tại là trạng thái tất thắng khi và chỉ khi $q$ lớn hơn hoặc bằng số Fibonacci nhỏ nhất trong phân tích của $n$.
    
    Chiến lược tất thắng là: nếu có thể, lấy hết toàn bộ số sỏi còn lại; nếu không, lấy đi số Fibonacci nhỏ nhất trong phân tích. Do trong phân tích, số Fibonacci nhỏ thứ hai chắc chắn lớn hơn nghiêm ngặt hai lần số Fibonacci nhỏ nhất, nên hễ ở lượt hiện tại đang ở trạng thái tất thắng mà không thể lấy hết toàn bộ số sỏi, thì đối thủ ở lượt tiếp theo cũng không thể lấy hết được số Fibonacci nhỏ thứ hai (tức là số Fibonacci nhỏ nhất ở lượt tiếp theo), đối thủ chắc chắn rơi vào trạng thái tất bại.
    
    Ngược lại, nếu hiện tại đang ở trạng thái tất bại, thì gọi số lượng lấy đi ở lượt hiện tại là $k$, nó chắc chắn nhỏ hơn nghiêm ngặt số Fibonacci nhỏ nhất $F$ trong phân tích hiện tại. Giả sử số Fibonacci nhỏ nhất ở lượt tiếp theo là $F'$, nó chắc chắn cũng là số Fibonacci nhỏ nhất trong phân tích tương ứng của $F - k$. Nếu $F'\le 2$, thì từ $k\ge 1$ suy ra hạn mức ở lượt tiếp theo là $2k\ge 2\ge F'$, đã là trạng thái tất thắng. Nếu không, đặt $F'=F''+F'''$ với $F''>F'''$, nói cách khác $F''',F'',F'$ là ba số hạng liên tiếp trong dãy số Fibonacci. Nếu $k<F''$, thì khi dùng mã hóa Fibonacci để tính $k + (F-k)$, sẽ không cần nhớ sang hàng kế tiếp, đương nhiên không thể thu được $F$. Vì vậy, chắc chắn phải có $k\ge F''$. Điều này chứng tỏ hạn mức ở lượt tiếp theo $2k>F''+F'''=F'$, là trạng thái tất thắng.

### Trò chơi Wythoff

Trò chơi Wythoff cho phép lấy sỏi từ nhiều đống cùng lúc, nhưng yêu cầu mỗi đống phải lấy đi cùng một số lượng viên sỏi.

???+ abstract "Trò chơi Wythoff"
    Có hai đống sỏi, lần lượt có $a_1$ và $a_2$ viên sỏi. Hai người chơi luân phiên lấy sỏi từ một hoặc cả hai đống, không được phép không lấy, nhưng yêu cầu khi lấy từ cả hai đống thì số lượng viên sỏi lấy đi phải bằng nhau. Người lấy được viên sỏi cuối cùng sẽ thắng.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Không mất tính tổng quát, giả sử $a_1\le a_2$, khi đó, người đi trước tất bại khi và chỉ khi $a_1 = \lfloor(a_2-a_1)\phi\rfloor$, trong đó $\phi=(\sqrt{5}+1)/2$ là tỷ lệ vàng.

Để chứng minh kết luận này, cần sử dụng các bổ đề sau:

???+ abstract "Dãy Beatty"
    Cho $r > 1$ là số vô tỷ. Dãy Beatty sinh bởi nó là $\mathcal B_r = \{\lfloor kr\rfloor : k \in\mathbf N_+\}$.

???+ note "Định lý Rayleigh"
    Cho $r,s > 1$ là hai số vô tỷ thỏa mãn $\dfrac{1}{r}+\dfrac{1}{s}=1$. Khi đó, dãy $\mathcal B_r$ và $\mathcal B_s$ tạo thành một phân hoạch của tập số nguyên dương $\mathbf N_+$. Lúc này, chúng còn được gọi là các dãy Beatty bù nhau.

??? note "Chứng minh"
    Đặt $\mathcal A_r=\{kr:k\in\mathbf N_+\}$. Xét việc sắp xếp các phần tử trong tập $\mathcal A=\mathcal A_r\cup\mathcal A_s$ để thu được dãy $\{a_i\}_{i\in\mathbf N_+}$. Chỉ cần chứng minh $i=\lfloor a_i\rfloor$ đúng với mọi $i\in\mathbf N_+$, thì sẽ thu được $\mathcal B_r\cup\mathcal B_s$ là một phân hoạch của tập số nguyên dương $\mathbf N_+$.
    
    Trước tiên, chứng minh trong dãy không có phần tử trùng lặp. Giả sử ngược lại, tồn tại $k,\ell\in\mathbf N_+$ sao cho $kr=\ell s$. Khi đó, ta có
    
    $$
    \dfrac{\ell}{k} = \dfrac{r}{s} = r - 1.
    $$
    
    Tuy nhiên, vế trái của đẳng thức là số hữu tỷ, vế phải của đẳng thức là số vô tỷ, mâu thuẫn. Do đó, các số trong dãy đôi một khác nhau.
    
    Tiếp theo, chứng minh trong tập $\mathcal A$ có đúng $\lfloor a_i\rfloor$ số nhỏ hơn hoặc bằng $a_i$. Không mất tính tổng quát, giả sử $a_i\in\mathcal A_r$, tức là $a_i=kr$, khi đó, đếm riêng các phần tử trong tập $\mathcal A_r$ và $\mathcal A_s$, ta thu được số lượng phần tử nhỏ hơn hoặc bằng $a_i$ trong tập $\mathcal A$ đúng bằng
    
    $$
    k + \left\lfloor\dfrac{kr}{s}\right\rfloor = k + \lfloor k(r-1)\rfloor = \lfloor kr\rfloor = \lfloor a_i\rfloor.
    $$
    
    Hơn nữa, do dãy $\{a_i\}$ tăng nghiêm ngặt, số lượng số nhỏ hơn hoặc bằng $a_i$ đúng bằng $i$. Từ đó suy ra $i=\lfloor a_i\rfloor$.

Từ đây, có thể thu được chứng minh cho kết luận vừa nêu.

??? note "Chứng minh kết luận trò chơi Wythoff"
    Với mọi trạng thái $(a_1,a_2)$ thỏa mãn $a_1 < a_2$ và người đi trước tất bại được nêu trong định lý, đặt $k = a_2 - a_1 \in\mathbf N_+$, ta đều có $a_1=\lfloor k\phi\rfloor$ và $a_2=\lfloor k(\phi+1)\rfloor$. Do $\phi$ là tỷ lệ vàng, nên $\dfrac{1}{\phi}+\dfrac{1}{\phi+1}=1$. Theo định lý Rayleigh, dãy $\{\lfloor k\phi\rfloor\}$ và $\{\lfloor k(\phi+1)\rfloor\}$ tạo thành một phân hoạch của tập số nguyên dương $\mathbf N_+$. Điều này thực chất chỉ ra rằng trong tất cả các trạng thái $(a_1,a_2)$ có $a_1 < a_2$ và người đi trước tất bại, các thành phần $a_1$ và $a_2$ duyệt qua toàn bộ các số nguyên dương đúng một lần, và hiệu của chúng $a_2-a_1$ cũng duyệt qua toàn bộ các số nguyên dương đúng một lần.
    
    Do trong trò chơi Wythoff, một thao tác hợp lệ hoặc giữ nguyên một trong hai thành phần, hoặc giữ nguyên hiệu của hai thành phần, nên bắt đầu từ một trạng thái tất bại cho người đi trước, quả thực không thể thu được một trạng thái tất bại cho người đi trước khác qua một thao tác hợp lệ. Ngược lại, với bất kỳ trạng thái tất thắng cho người đi trước $(a_1,a_2)$ nào, không mất tính tổng quát giả sử $a_1\le a_2$ và đặt $k=a_2-a_1$. Nếu $a_1>\lfloor k\phi\rfloor$, thì người đi trước có thể lấy đi $(a_1 - \lfloor k\phi\rfloor)$ viên sỏi ở mỗi đống để đưa thế cờ về trạng thái tất bại. Nếu không, do $(a_1,a_2)$ là trạng thái tất thắng cho người đi trước, nên $a_1 < \lfloor k\phi\rfloor$, suy ra $k\ge 1$. Theo kết luận ở đoạn trước (cũng như trạng thái tất bại $(0,0)$), ứng với $a_1$ này tất yếu tồn tại duy nhất một trạng thái tất bại $(a_1,a_2')$ (ở đây không yêu cầu $a_1\le a_2'$). Hơn nữa, nếu $a_1 \ge a_2'$, hiển nhiên có $a_2' \le a_1 < a_2$; ngược lại, nếu $a_1 < a_2'$, thì có thể lấy $k'=a_2'-a_1$ sao cho $a_1=\lfloor k'\phi\rfloor$, lại có $a_1 < \lfloor k\phi\rfloor$, do đó $k' < k$, suy ra $a_2'=a_1 + k' < a_1+k = a_2$. Vì vậy, hễ $a_1 < \lfloor k\phi\rfloor$, thì chắc chắn có $a_2' < a_2$, người đi trước chỉ cần lấy đi $(a_2-a'_2)$ viên sỏi từ đống thứ hai là có thể làm cho thế cờ trở thành trạng thái tất bại.

### Trò chơi lật đồng xu

Trò chơi lật đồng xu (Coin Turning) cũng là một lớp các trò chơi tổ hợp công bằng thường gặp.

???+ abstract "Trò chơi lật đồng xu"
    Cho $(S,\preceq)$ là một [tập sắp thứ tự bộ phận có nền tốt](../order-theory.md), ánh xạ $f:S\rightarrow\mathcal P\mathcal PS$ thỏa mãn với mọi $s\in S$, tập $f(s)$ đều khác rỗng, với mọi $T\in f(s)$ đều có $s\in T$, và với mọi $t\in T$, đều có $t\preceq s$. Tại mỗi phần tử của tập $S$ đều có một đồng xu, có thể đang ngửa hoặc đang sấp. Người chơi luân phiên hành động, chọn một đồng xu đang ngửa $s$ và một tập $T\in f(s)$, sau đó lật tất cả các đồng xu trong tập $T$. Người chơi lật được tất cả các đồng xu về mặt sấp sẽ thắng.

Trò chơi lật đồng xu thực chất là một lớp trò chơi lớn. Tùy thuộc vào việc lựa chọn cụ thể tập thứ tự bộ phận $S$ và ánh xạ $f$, hình thức cụ thể của trò chơi lật đồng xu cũng có sự khác biệt. Trong mô tả trò chơi, điều kiện mà ánh xạ $f$ cần thỏa mãn có nghĩa là trong tập $T$ các đồng xu mà người chơi chọn để lật mỗi lần, chắc chắn tồn tại một đồng xu đang ngửa $s$ sao cho các phần tử còn lại trong tập $T$ đều đứng trước $s$. Điều này đảm bảo trò chơi có thể kết thúc sau một số hữu hạn bước.

???+ example "Ví dụ"
    1.  Cho $S=\{1,2,\cdots,n\}$ và $f(s)=\{\{t,s\}:t \le s\}$. Điều này tương đương với việc có một hàng $n$ đồng xu, mỗi lần lật một đồng xu đang ngửa, và có thể chọn thêm một đồng xu ở bên trái nó để lật cùng.
    2.  Cho $S=\{1,2,\cdots,n\}$ và $f(s)=\{[t,s]:t \le s\}$. Điều này tương đương với việc có một hàng $n$ đồng xu, mỗi lần lật một đoạn liên tiếp các đồng xu, nhưng phải đảm bảo đồng xu nằm ở ngoài cùng bên phải trong số các đồng xu đó đang ngửa trước khi lật.
    3.  Cho $S=\{1,2,\cdots,n\}^2$ và $f(s)=\{\{s\}\}$. Điều này tương đương với việc có $n$ hàng $n$ cột đồng xu, mỗi lần chỉ có thể lật một đồng xu đang ngửa.
    4.  Cho $S$ là tập hợp các đỉnh của một cây có gốc, và $f(s)$ là tập hợp tất cả các tập con chứa chính $s$ của tập hợp các đỉnh nằm trên đường đi từ đỉnh $s$ đến gốc cây. Điều này tương đương với việc có một cây có gốc, tại mỗi đỉnh đặt một đồng xu, mỗi lần lật một đồng xu đang ngửa, và có thể chọn lật thêm các đồng xu ở một số đỉnh tổ tiên của nó.

Mặc dù các loại trò chơi lật đồng xu rất đa dạng, nhưng hướng giải quyết của chúng là giống nhau. Đối với trò chơi lật đồng xu $(S,f)$, gọi $G_s$ là thế cờ chỉ có đồng xu tại vị trí phần tử $s$ đang ngửa. Những thế cờ này được gọi là thế cờ cơ bản. Khi đó, bất kỳ một thế cờ $G$ nào cũng có thể được coi là tổng của các trò chơi tương ứng với các thế cờ cơ bản này. Nói cách khác, kết luận sau đây là đúng:

???+ note "Định lý"
    Đối với trò chơi lật đồng xu $(S,f)$ và thế cờ $G$, gọi tập hợp các vị trí có đồng xu đang ngửa trong đó là $H(G)\subseteq S$. Khi đó, giá trị hàm SG của thế cờ $G$ chính là
    
    $$
    \operatorname{SG}(G) = \bigoplus_{s\in H(G)}\operatorname{SG}(G_s).
    $$

??? note "Chứng minh"
    Xét một trò chơi liên quan: trong một thế cờ $G'$, tại mỗi phần tử của tập $S$ đều đặt một số lượng viên sỏi; mỗi lần người chơi hành động, có thể lấy đi một viên sỏi tại $s$, chọn tập $T\in f(s)$, rồi đặt thêm một viên sỏi vào mỗi phần tử trong tập $T\setminus\{s\}$. Đối với loại trò chơi này, vẫn có thể định nghĩa thế cờ cơ bản $G'_s$, tức là thế cờ chỉ đặt một viên sỏi tại vị trí $s$. Trong loại trò chơi này, mỗi thế cờ đều là tổng các thế cờ cơ bản tương ứng với tất cả các viên sỏi của nó. Đó là vì chỉ cần khi đặt viên sỏi mới ta gắn nó tương ứng với viên sỏi đã lấy đi, thì có thể gắn mỗi viên sỏi xuất hiện trong quá trình chơi tương ứng với từng viên sỏi trong thế cờ ban đầu, từ đó tiến trình trò chơi con ứng với các viên sỏi khác nhau ở thế cờ ban đầu không can thiệp lẫn nhau, toàn bộ trò chơi có thể xem là tổng của các trò chơi con này. Vì giá trị SG của thế cờ cơ bản ứng với các viên sỏi ở cùng một vị trí là giống nhau, nên sử dụng tính chất của giá trị XOR ta biết được giá trị SG của thế cờ $G'$ chỉ quyết định bởi tính chẵn lẻ của số lượng sỏi ở mỗi đống, mà không phụ thuộc vào số lượng cụ thể. Do đó, đối với thế cờ trò chơi $G'$, nếu ký hiệu tập hợp các vị trí có số lượng sỏi là số lẻ là $H(G')$, thì phân tích trong đoạn này có thể tóm tắt thành công thức:
    
    $$
    \operatorname{SG}(G') = \bigoplus_{s\in H(G')} \operatorname{SG}(G'_s).
    $$
    
    Từ đó, phần dưới đây chỉ cần thiết lập tính tương đương giữa trò chơi $G'$ và trò chơi $G$ là có thể chứng minh công thức trong định lý.
    
    Điều cần giải thích là đối với thế cờ $G'$ của trò chơi mới và thế cờ $G$ của trò chơi lật đồng xu, hễ các vị trí có số sỏi lẻ trong $G'$ trùng với các vị trí có đồng xu ngửa trong $G$, thì $G'$ và $G$ tương đương. Theo Bổ đề 2 của mục [Hàm Sprague–Grundy](#hàm-spraguegrundy), điều này tương đương với việc chứng minh thế cờ $G+G'$ là trạng thái tất bại. Chiến lược chiến thắng của người đi sau rất đơn giản: nếu người đi trước chọn lấy đi một viên sỏi tại $s$ và tại đó có nhiều hơn một viên sỏi, thì người đi sau trực tiếp bắt chước hành động của người đi trước; ngược lại, người đi sau chọn cùng $s$ và $T\in f(s)$ như người đi trước, nhưng chọn trò chơi con khác với người đi trước, tức là người đi trước lấy sỏi thì người đi sau lật đồng xu, người đi trước lật đồng xu thì người đi sau lấy sỏi. Bất kể người đi trước thao tác thế nào, người đi sau đều có thể tiếp tục thao tác, và đảm bảo trong thế cờ còn lại, các vị trí có số sỏi lẻ trùng với các vị trí có đồng xu ngửa. Như vậy, trò chơi chắc chắn kết thúc khi người đi trước không còn thao tác hợp lệ, do đó, người đi trước tất bại. Định lý từ đó được chứng minh.

Sử dụng kết luận này, để phán đoán một thế cờ có tất thắng hay không, chỉ cần tính giá trị hàm SG của các thế cờ cơ bản tương ứng với tất cả các đồng xu đang ngửa trong đó, rồi tính Tổng Nim là được. Giá trị hàm SG của các thế cờ cơ bản này cũng không khó tính, vì các thế cờ kế tiếp của chúng đã được cho bởi ánh xạ $f$, và giá trị SG của các thế cờ kế tiếp có thể được tính bằng quy nạp:

$$
\operatorname{SG}(G_s) = \operatorname{mex}\limits_{T\in f(s)}\bigoplus_{t\in T\setminus\{s\}}\operatorname{SG}(G_t).
$$

Điều này tương đương với việc cung cấp một công thức truy hồi cho giá trị hàm SG của các thế cờ cơ bản.

### Trò chơi trên đồ thị hai phía

Kiến thức tiên quyết: [Cặp ghép cực đại trên đồ thị hai phía](../../graph/graph-matching/bigraph-match.md)

Cuối mục này, ta thảo luận về trò chơi trên đồ thị hai phía (Bipartite Graph Game). Mặc dù trò chơi này thường được gọi là trò chơi trên đồ thị hai phía, nhưng mô tả và chứng minh kết luận của nó đều không liên quan đến cấu trúc đồ thị hai phía, nên kết luận của nó thực tế đúng với mọi đồ thị vô hướng tổng quát. Tuy nhiên, cặp ghép cực đại trên đồ thị tổng quát tương đối phức tạp, nên kết luận này thường xuất hiện trong các bài toán về đồ thị hai phía.

???+ abstract "Trò chơi trên đồ thị hai phía"
    Hai người chơi luân phiên hành động. Thế cờ mà mỗi người chơi đối mặt được cấu thành bởi một đồ thị vô hướng $G=(V,E)$ và một đỉnh $v\in V$ của nó. Trong lượt của một người chơi, nếu thế cờ hiện tại là $(G,v)$, thì người chơi đó bắt buộc phải chọn một đỉnh $u$ kề với $v$. Sau đó, xóa đỉnh $v$ và tất cả các cạnh liên thuộc với nó khỏi đồ thị $G$, thu được đồ thị phần dư $G'$. Thế cờ mới là $(G',u)$, chuyển giao cho người chơi tiếp theo. Nếu khi bắt đầu lượt của một người chơi nào đó, đỉnh $v$ hiện tại không có đỉnh kề trong đồ thị (tức không tồn tại lựa chọn hợp lệ), thì người chơi đó không thể hành động, và do đó thua trò chơi.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Trò chơi tất thắng cho người đi trước khi và chỉ khi đỉnh $v$ là đỉnh thiết yếu trong cặp ghép cực đại của đồ thị $G$, nói cách khác, trong mọi cặp ghép cực đại của đồ thị $G$, đỉnh $v$ đều là đỉnh được ghép.

??? note "Chứng minh"
    Trước tiên, giả sử đỉnh $v$ là đỉnh thiết yếu trong cặp ghép cực đại của đồ thị $G$. Gọi một cặp ghép cực đại của $G$ là $M$. Lúc này, người đi trước có thể chuyển thế cờ đến đỉnh $u$ được ghép với đỉnh $v$ trong $M$. Do đỉnh $v$ xuất hiện trong mọi cặp ghép cực đại của đồ thị $G$, nên kích thước cặp ghép cực đại của đồ thị phần dư $G'$ tối đa là $|M|-1$; hơn nữa, bỏ cạnh $(u,v)$ khỏi $M$ sẽ thu được một cặp ghép $M'$ có kích thước $|M|-1$ của đồ thị $G'$: kết hợp hai điều này ta biết được $M'$ là một cặp ghép cực đại của đồ thị $G'$. Tuy nhiên, trong thế cờ mà người đi sau đối mặt, đỉnh $u$ không phải là một đỉnh được ghép của cặp ghép $M'$. Do đó, người đi sau tất yếu rơi vào một trạng thái tất bại.
    
    Ngược lại, giả sử tồn tại cặp ghép cực đại $M$ sao cho $v$ là đỉnh chưa được ghép. Do $M$ không chứa đỉnh $v$, nó cũng là một cặp ghép cực đại của đồ thị phần dư $G'$; do đó, bất kỳ cặp ghép cực đại $N$ nào của $G'$ đều là một cặp ghép cực đại không chứa đỉnh $v$ của $G$. Đỉnh $u$ kề với đỉnh $v$ chắc chắn là đỉnh được ghép của $N$; nếu không, ta có thể thêm cạnh $(u,v)$ vào $N$ để thu được một cặp ghép lớn hơn của $G$. Điều này chứng tỏ $u$ là đỉnh thiết yếu trong cặp ghép cực đại của $G'$. Vì vậy, bất kể người đi trước chọn thế nào, người đi sau đều ở trong trạng thái tất thắng.

Thuật toán tìm các đỉnh thiết yếu trong cặp ghép cực đại của đồ thị hai phía xem tại [trang Cặp ghép cực đại trên đồ thị hai phía](../../graph/graph-matching/bigraph-match.md#đỉnh-quan-trọng-trong-cặp-ghép-cực-đại).

Ngoài ra, trò chơi trên đồ thị hai phía còn có một biến thể:

???+ abstract "Biến thể của trò chơi trên đồ thị hai phía"
    Cho $G=(V,E)$ là một đồ thị vô hướng, và trên mỗi đỉnh của đồ thị đều đặt một viên sỏi. Hai người chơi luân phiên hành động lấy sỏi. Khi bắt đầu trò chơi, người đi trước có thể lấy đi một viên sỏi bất kỳ; trong các lượt tiếp theo, đỉnh mà mỗi người chơi lấy sỏi bắt buộc phải kề với đỉnh mà đối phương đã lấy sỏi ở lượt trước. Người chơi đầu tiên không thể lấy sỏi sẽ thua trò chơi.

Hiển nhiên, biến thể này tương đương với việc trong trò chơi trên đồ thị hai phía nêu trên, để người đi trước chọn thế cờ ban đầu, sau đó bắt đầu trò chơi trên đồ thị hai phía từ người đi sau. Do đó, trong biến thể này, người đi trước tất bại khi và chỉ khi mọi đỉnh đều là đỉnh thiết yếu trong cặp ghép cực đại, tức là đồ thị $G$ tồn tại [cặp ghép hoàn hảo](../../graph/graph-matching/graph-match.md#định-nghĩa).

## Trò chơi Nim ngược

Mục này thảo luận về cách giải trò chơi Nim ngược (Misère Nim).

???+ abstract "Trò chơi Nim ngược"
    Có $n$ đống sỏi, đống thứ $i$ có $a_i$ viên sỏi. Hai người chơi luân phiên lấy đi một số lượng viên sỏi tùy ý từ một đống bất kỳ, nhưng không được phép không lấy. Người lấy được viên sỏi cuối cùng sẽ thua.

Về trò chơi này, có kết luận sau:

???+ note "Định lý"
    Trong trò chơi Nim ngược, trạng thái $(a_1,a_2,\cdots,a_n)$ là trạng thái tất bại $\mathcal P$ khi và chỉ khi
    
    1.  Tồn tại $i$ sao cho $a_i>1$, và Tổng Nim $a_1\oplus a_2\oplus\cdots\oplus a_n=0$, hoặc
    2.  Với mọi $i$ đều có $a_i\le 1$, và số đống sỏi khác rỗng còn lại là số lẻ.

??? note "Chứng minh"
    Do không thể thao tác là trạng thái tất thắng cho người đi trước $\mathcal N$, nên có thể chứng minh quy nạp rằng nếu mỗi đống sỏi đều có tối đa một viên, thì số đống sỏi khác rỗng là số lẻ tương ứng với trạng thái tất bại $\mathcal P$, còn số đống sỏi khác rỗng là số chẵn tương ứng với trạng thái tất thắng $\mathcal N$.
    
    Tiếp theo, khảo sát trường hợp có một số đống sỏi có số lượng lớn hơn nghiêm ngặt $1$.
    
    Trường hợp A: Nếu chỉ có một đống sỏi có số lượng lớn hơn nghiêm ngặt $1$, khi đó Tổng Nim chắc chắn khác $0$. Hơn nữa, người đi trước có thể chọn chuyển sang thế cờ mà số lượng sỏi ở tất cả các đống đều không vượt quá $1$, và có thể khống chế tính chẵn lẻ của số đống sỏi khác rỗng còn lại. Do đó, lúc này là trạng thái tất thắng $\mathcal N$.
    
    Trường hợp B: Hiện tại, có nhiều hơn một đống sỏi có số lượng lớn hơn nghiêm ngặt $1$, khi đó, bất kể thao tác thế nào, trong thế cờ tiếp theo đều có ít nhất một đống sỏi có số lượng lớn hơn nghiêm ngặt $1$. Theo giả thiết quy nạp, trong thế cờ tiếp theo, tất bại tương ứng với Tổng Nim bằng không, tất thắng tương ứng với Tổng Nim khác không. Điều này hoàn toàn giống với giả thiết quy nạp của trò chơi Nim thông thường. Do đó, lặp lại lập luận của trò chơi Nim, ta biết được thế cờ hiện tại cũng tuân theo kết luận Tổng Nim bằng không tương ứng với trạng thái tất bại cho người đi trước.

## Trò chơi trên đồ thị có hướng

Các trò chơi tổ hợp công bằng được thảo luận trong bài viết này yêu cầu cùng một thế cờ không thể xuất hiện hai lần, và cũng không có khả năng hòa. Do đó, đồ thị trò chơi tương ứng luôn là đồ thị có hướng không chu trình. Mục này nới lỏng hạn chế đó, thảo luận cách phán đoán từng trạng thái trên một đồ thị có hướng tổng quát là tất thắng cho người đi trước, tất bại cho người đi trước hay hòa.

Quy tắc của trò chơi trên đồ thị có hướng về cơ bản giống với các trò chơi tổ hợp công bằng khác: xuất phát từ trạng thái ban đầu, luân phiên di chuyển một bước dọc theo cạnh của đồ thị có hướng, cho đến khi hết đường đi. Tùy theo trò chơi tuân theo quy tắc thông thường hay quy tắc ngược, người chơi không thể di chuyển lần lượt là người thua hoặc người thắng. Trong trò chơi như vậy, tình huống thắng thua của mỗi trạng thái có tổng cộng ba khả năng: tất thắng cho người đi trước, tất bại cho người đi trước, hòa. Trong thế hòa, trò chơi không bao giờ kết thúc. Mặc dù phức tạp hơn một chút, nhưng [Bổ đề](#đồ-thị-trò-chơi-và-trạng-thái) về trạng thái tất bại và trạng thái tất thắng vẫn đúng, và các trạng thái còn lại chính là trạng thái hòa:

-   Nếu một trạng thái có trạng thái kế tiếp, thì nó tất thắng cho người đi trước khi và chỉ khi một trong các trạng thái kế tiếp là trạng thái tất bại;
-   Nếu một trạng thái có trạng thái kế tiếp, thì nó tất bại cho người đi trước khi và chỉ khi tất cả các trạng thái kế tiếp đều là trạng thái tất thắng;
-   Nếu một trạng thái không thể phân loại thành trạng thái tất thắng hoặc trạng thái tất bại, thì nó chính là trạng thái hòa.

Để phân loại tất cả các trạng thái thành ba trạng thái này, chỉ cần áp dụng ý tưởng tương tự như [Sắp xếp Topo](../../graph/topo.md):

1.  Khi khởi tạo, ghi nhận bậc ra của tất cả các trạng thái, đẩy tất cả các trạng thái có bậc ra bằng không vào hàng đợi, và tùy theo trò chơi là quy tắc thông thường hay quy tắc ngược mà gán lần lượt là trạng thái tất bại hoặc trạng thái tất thắng.
2.  Lấy trạng thái ở đầu hàng đợi ra. Nếu là trạng thái tất bại, thì gán tất cả các trạng thái tiền nhiệm chưa được xác định của nó là trạng thái tất thắng; ngược lại, trạng thái hiện tại là trạng thái tất thắng, giảm bậc ra của tất cả các trạng thái tiền nhiệm của nó đi một, và gán các trạng thái tiền nhiệm có bậc ra bằng không là trạng thái tất bại. Đẩy các trạng thái tiền nhiệm đã có thể xác định là trạng thái tất thắng hoặc tất bại vào hàng đợi.
3.  Thuật toán kết thúc khi hàng đợi rỗng. Các trạng thái chưa được xác định là trạng thái tất thắng hoặc tất bại đều là trạng thái hòa.

Thuật toán này có thể phân loại tất cả các trạng thái trong thời gian $O(|V|+|E|)$.

## Bài tập ví dụ

Mục này thảo luận một số bài tập ví dụ điển hình.

???+ example "[Luogu P2148 \[SDOI2009\] E&D](https://www.luogu.com.cn/problem/P2148)"
    Có $2n$ đống sỏi. Với $k=1,2,\cdots,n$, đống sỏi $2k-1$ và $2k$ được chia thành một cặp. Hai người chơi luân phiên thao tác, mỗi lần chọn một cặp đống sỏi, bỏ đi một đống trong đó, và chia đống còn lại thành hai đống khác rỗng, đặt vào hai vị trí của cặp đống sỏi đó. Nếu tất cả các đống sỏi đều chỉ có một viên sỏi, người chơi hiện tại sẽ không có thao tác hợp lệ và thua trò chơi. Cho số lượng viên sỏi mỗi đống $\{a_i\}_{i=1}^{2n}$, hỏi trạng thái ban đầu có phải là tất thắng cho người đi trước hay không.

??? note "Lời giải"
    Hiển nhiên, trò chơi của các cặp đống sỏi khác nhau là độc lập với nhau, nên chỉ cần tính giá trị hàm SG của từng cặp trò chơi, là có thể tính được giá trị SG của toàn bộ trò chơi, từ đó phán đoán xem có phải là trạng thái tất thắng hay không. Mấu chốt nằm ở việc làm thế nào để tính giá trị hàm SG của mỗi cặp đống sỏi. Điều này không dễ. Hướng tiếp cận phổ biến để giải các bài toán lý thuyết trò chơi loại này là viết chương trình thử để lập bảng giá trị. Gọi giá trị SG khi số lượng sỏi trong một cặp đống sỏi lần lượt là $(i,j)$ là $f(i,j)$. Khi đó, viết một chương trình vét cạn để lập bảng, ta thu được kết quả như sau:
    
    ```text
    0 1 0 2 0 1 0 3 0 1 0 2 0 1 0 4 
    1 1 2 2 1 1 3 3 1 1 2 2 1 1 4 4
    0 2 0 2 0 3 0 3 0 2 0 2 0 4 0 4
    2 2 2 2 3 3 3 3 2 2 2 2 4 4 4 4
    0 1 0 3 0 1 0 3 0 1 0 4 0 1 0 4
    1 1 3 3 1 1 3 3 1 1 4 4 1 1 4 4
    0 3 0 3 0 3 0 3 0 4 0 4 0 4 0 4
    3 3 3 3 3 3 3 3 4 4 4 4 4 4 4 4
    0 1 0 2 0 1 0 4 0 1 0 2 0 1 0 4
    1 1 2 2 1 1 4 4 1 1 2 2 1 1 4 4
    0 2 0 2 0 4 0 4 0 2 0 2 0 4 0 4
    2 2 2 2 4 4 4 4 2 2 2 2 4 4 4 4
    0 1 0 4 0 1 0 4 0 1 0 4 0 1 0 4
    1 1 4 4 1 1 4 4 1 1 4 4 1 1 4 4
    0 4 0 4 0 4 0 4 0 4 0 4 0 4 0 4
    4 4 4 4 4 4 4 4 4 4 4 4 4 4 4 4
    ```
    
    Bảng này có tính quy luật rất cao. Có một quan sát đơn giản: bảng được chia thành nhiều ma trận $2\times 2$, và ở góc trên bên trái luôn là $0$, còn ba giá trị còn lại luôn giống nhau. Thế là, ta có thể nén bảng này lại, nén mỗi ma trận $2\times 2$ thành giá trị chung ngoài góc trên bên trái:
    
    ```text
    1 2 1 3 1 2 1 4 
    2 2 3 3 2 2 4 4 
    1 3 1 3 1 4 1 4 
    3 3 3 3 4 4 4 4 
    1 2 1 4 1 2 1 4 
    2 2 4 4 2 2 4 4 
    1 4 1 4 1 4 1 4 
    4 4 4 4 4 4 4 4 
    ```
    
    Có thể phát hiện rằng bảng đã nén này chính là giá trị ở cùng vị trí trong bảng đầy đủ phía trước cộng thêm một. Thực ra bài toán đã được giải quyết. Giả sử chỉ số bắt đầu từ $0$, khi đó giá trị tại $(i,j)$ trong bảng $g(i,j)$ có thể được cho bởi công thức truy hồi sau:
    
    $$
    g(i,j) =
    \begin{cases}
    0, & \text{if }2\mid i\text{ and }2\mid j,\\
    g(\lfloor i/2\rfloor,\lfloor j/2\rfloor)+1,& \text{otherwise}.
    \end{cases}
    $$
    
    Hàm SG cần tìm là $f(i,j)=g(i-1,j-1)$. Sử dụng công thức truy hồi này, thuật toán có thể tính được giá trị của $f(i,j)$ trong thời gian $O(\log\max\{i,j\})$.
    
    Tất nhiên, thông qua phép quy nạp đơn giản, ta có thể thấy $g(i,j)$ thực chất là số lần ít nhất để chia đồng thời $i$ và $j$ cho $2$ lặp đi lặp lại nhằm thu được hai số chẵn. Nói cách khác, nó chính là số lượng bit $1$ liên tiếp ở cuối trong phép OR theo bit của $i$ và $j$. Từ đó, cũng có thể dùng trực tiếp `__builtin_ctz(~(i | j))` để tính ra giá trị này.
    
    Trong các bài toán loại này, chỉ cần tìm được biểu thức hàm SG thông qua phương pháp lập bảng quan sát, thì nó đều rất dễ chứng minh bằng quy nạp, do đó mấu chốt để giải bài nằm ở việc thu được các kết luận này bằng một hình thức nào đó chứ không phải suy diễn. Ví dụ, sau khi đã biết kết luận, quan hệ truy hồi trong bài toán này có thể được chứng minh quy nạp như sau. Gọi $S_k$ là tập hợp các giá trị SG của các thế cờ có thể thu được khi chia $k$ viên sỏi thành hai đống khác rỗng, khi đó, $f(i,j) = \operatorname{mex}(S_i \cup S_j)$. Do vậy, $S_k$ có quan hệ truy hồi:
    
    $$
    S_k = \{\operatorname{mex}(S_i \cup S_j) : i + j = k,~i,j\in\mathbf N_+\}.
    $$
    
    Điều cần chứng minh là $d\in S_k$ khi và chỉ khi bit thứ $d$ (bit thấp nhất là bit thứ $0$) trong biểu diễn nhị phân của $(k-1)$ là $1$.
    
    Sử dụng quy nạp toán học. Cơ sở quy nạp $S_1=\varnothing$ hiển nhiên đúng. Giả sử mệnh đề đúng với các số nguyên dương nhỏ hơn $k$. Khi đó, $d\in S_k$ khi và chỉ khi tồn tại $i,j\in\mathbf N_+$ sao cho $i+j=k$, bit thứ $d$ của cả hai số $(i-1)$ và $(j-1)$ đều bằng $0$, và với mọi $d' < d$, bit thứ $d'$ của hai số đó có ít nhất một bit bằng $1$. Hiển nhiên, tồn tại một cách tách như vậy khi và chỉ khi chỉ xét phần các bit từ $0\sim d$, tức là theo modulo $2^{d+1}$, miền giá trị của $(k-1)=(i-1)+(j-1)+1$ là $[2^d,2^{d+1})$. Điều kiện này tương đương với việc bit thứ $d$ của $(k-1)$ là $1$. Từ đó, bước quy nạp đúng. Mệnh đề ban đầu được chứng minh.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/math/code/impartial-game/impartial-game-1.cpp"
    ```

???+ example "[Luogu P5675 \[GZOI2017\] Trò chơi lấy sỏi](https://www.luogu.com.cn/problem/P5675)"
    Có $n$ đống sỏi, đống thứ $i$ có $a_i$ viên. Hai người chơi trò chơi Nim. Hiện tại, có thể chỉ định tùy ý một số đống sỏi làm thế cờ ban đầu, và chỉ định một đống sỏi trong số đó yêu cầu người chơi đi trước ở lượt đầu tiên bắt buộc phải lấy sỏi từ đống này, nhưng không được chỉ định số lượng viên sỏi lấy đi. Hỏi có bao nhiêu cách chỉ định sao cho người đi trước không thể giành chiến thắng. Dữ liệu thỏa mãn $n,a_i\le 200$.

??? note "Lời giải"
    Các bài toán loại này cần kết hợp kết luận của các trò chơi thường gặp với các kiến thức khác để giải. Giả sử chỉ định người đi trước bắt buộc phải lấy ở đống sỏi thứ $i$, và Tổng Nim của số lượng tất cả các đống sỏi được chỉ định là $v$, khi đó, người đi trước không thể giành chiến thắng khi và chỉ khi $a_i \le a_i\oplus v$, nói cách khác, số lượng sỏi $a_i$ của đống thứ $i$ không vượt quá Tổng Nim $a_i\oplus v$ của số lượng các đống sỏi còn lại ngoại trừ đống thứ $i$. Do giới hạn dữ liệu rất nhỏ, ta trực tiếp duyệt qua đống sỏi được chỉ định để lấy ở lượt đầu tiên; khi duyệt đến đống thứ $i$, mỗi đống còn lại chọn hoặc không chọn, số cách để thu được các Tổng Nim khác nhau có thể được tính bằng Quy hoạch động (DP), cộng tổng số cách thu được trong phần lớn hơn hoặc bằng $a_i$ lại là được.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/math/code/impartial-game/impartial-game-2.cpp"
    ```

???+ example "[Luogu P2599 \[ZJOI2009\] Trò chơi lấy sỏi](https://www.luogu.com.cn/problem/P2599)"
    Có $n$ đống sỏi, đống thứ $i$ có $a_i$ viên. Hai người chơi luân phiên lấy sỏi, mỗi lần chỉ có thể chọn một trong hai đống ở ngoài cùng bên trái hoặc ngoài cùng bên phải để lấy đi một số lượng viên sỏi tùy ý, nhưng không được phép không lấy. Người lấy được viên sỏi cuối cùng sẽ thắng. Hỏi người đi trước có tất thắng hay không.

??? note "Lời giải"
    Do trong bài này không tồn tại các trò chơi con độc lập với nhau, nên về nguyên tắc bài này chỉ sử dụng [bổ đề phán đoán trạng thái tất bại và tất thắng](#đồ-thị-trò-chơi-và-trạng-thái). Bắt đầu phân tích từ những trường hợp đơn giản nhất. Khi $n\le 2$, đó chính là trò chơi Nim. Khi $n \ge 3$, bài toán trở nên phức tạp. Tuy nhiên, do các đống sỏi có thể thao tác chỉ có thể là hai đống ở hai đầu, không mất tính tổng quát đặt số lượng sỏi trong chúng lần lượt là $x$ và $y$. Sâu hơn nữa, đặt $f(x,y)$ là hàm chỉ thị trạng thái tất thắng cho người đi trước, tức là khi người đi trước tất thắng thì $f(x,y)=1$, ngược lại $f(x,y)=0$. Dễ dàng nhận thấy giá trị của $f(x,y)$ thỏa mãn quan hệ truy hồi: $f(x,y)=0$ khi và chỉ khi với mọi $s < x$ và $t < y$ đều có $f(x,t)=f(s,y)=1$. Điểm bắt đầu truy hồi là khi $x=0$ hoặc $y=0$, lúc này, trò chơi chỉ còn ít hơn $n$ đống sỏi, cần xét tiếp số lượng các đống sỏi ở giữa. Vì vậy, tạm thời giả sử $f(x,0)$ và $f(0,y)$ đã biết, xét xem làm thế nào để suy ra tất cả các giá trị $f(x,y)$ từ giá trị của chúng. Điều này không khó. Xét ma trận vô hạn có tập chỉ số là $\mathbf N\times\mathbf N$, việc tìm $f(x,y)$ tương đương với việc điền $0$ và $1$ vào trong đó, điều kiện cần thỏa mãn là mỗi hàng và mỗi cột có tối đa một số $0$, và nếu các vị trí trước đó trong cùng hàng và cùng cột đều chưa từng xuất hiện số $0$, thì vị trí đó chắc chắn là $0$. Vị trí của số $0$ trong mỗi hàng thực chất định nghĩa một hàm từ chỉ số hàng $x$ đến chỉ số cột $y$. Sau khi thử đơn giản vài ví dụ (tức lập bảng), có thể phát hiện ra rằng nếu đặt $x_0$ là $x$ duy nhất sao cho $f(x,0)=0$, và đặt $y_0$ là $y$ duy nhất sao cho $f(0,y)=0$, thì với bất kỳ số nguyên dương $x$ nào, giá trị $y$ sao cho $f(x,y)=0$ là
    
    $$
    y = \begin{cases}
    0, & x = x_0,\\
    x - 1, & x_0 < x \le y_0,\\
    x + 1, & y_0 \le x < x_0,\\
    x, & \text{otherwise}.
    \end{cases}
    $$
    
    Nói cách khác, chỉ cần biết $x_0$ và $y_0$, ta có thể tính được giá trị của $f(x,y)$ bất kỳ trong thời gian $O(1)$, phán đoán trạng thái hiện tại có phải là trạng thái tất thắng cho người đi trước hay không. Còn $x_0$ và $y_0$ có thể được tính đệ quy. Ví dụ, $x_0$ là nghiệm duy nhất làm cho $f(x,0)=0$, nhưng đồng thời, giá trị của $f(x,0)$ có thể được tính bằng cách bỏ đi đống sỏi ngoài cùng bên phải, chỉ xét $n-1$ đống sỏi còn lại; nói cách khác, chỉ xét $n-1$ đống sỏi đầu tiên, cũng có thể tính được một hàm $f_{1,n-1}(x,y)$, khi đó hiển nhiên có $f(x,0)=f_{1,n-1}(x,a_{n-1})$; tương tự, sau khi bỏ đi đống sỏi ngoài cùng bên trái và tính được $f_{2,n}(x,y)$, ta thu được $f(0,y)=f_{2,n}(a_2,y)$. Tất nhiên, việc tính toán các hàm lớp trong $f_{1,n-1}(x,y)$ và $f_{2,n}(x,y)$ phụ thuộc vào các hàm ở lớp trong hơn nữa. Đây là [Quy hoạch động khoảng](../../dp/interval.md) điển hình. Mỗi tầng chỉ cần duy trì $x_0$ và $y_0$ của hàm tương ứng là được.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/math/code/impartial-game/impartial-game-3.cpp"
    ```

## Bài tập luyện tập

Đầu tiên là một số bài tập mẫu. Chúng là các ứng dụng đơn giản của các kết luận trong trang này:

-   [Luogu P2197【Mẫu】Trò chơi Nim](https://www.luogu.com.cn/problem/P2197)
-   [Luogu P2252 \[SHOI2002\] Trò chơi lấy sỏi](https://www.luogu.com.cn/problem/P2252)
-   [Luogu P2594 \[ZJOI2009\] Trò chơi tô màu](https://www.luogu.com.cn/problem/P2594)
-   [Luogu P3185 \[HNOI2007\] Trò chơi phân tách](https://www.luogu.com.cn/problem/P3185)
-   [Luogu P3480 \[POI 2009\] KAM-Pebbles](https://www.luogu.com.cn/problem/P3480)
-   [Luogu P4101 \[HEOI2014\] Mọi người đều khen Giang Nam đẹp](https://www.luogu.com.cn/problem/P4101)
-   [Luogu P4279 \[SHOI2008\] Trò chơi của Tiểu John](https://www.luogu.com.cn/problem/P4279)
-   [Luogu P6487 \[COCI 2010/2011 #4\] HRPA](https://www.luogu.com.cn/problem/P6487)
-   [Luogu P6560 \[SBCOI2020\] Dòng chảy thời gian](https://www.luogu.com.cn/problem/P6560)
-   [Luogu P7589 Cờ vây đen trắng (2021 CoE-II B)](https://www.luogu.com.cn/problem/P7589)
-   [AtCoder Regular Contest 168 B - Arbitrary Nim](https://atcoder.jp/contests/arc168/tasks/arc168_b)

Tiếp theo là một số bài tập đòi hỏi tư duy cao hơn hoặc mang tính tổng hợp hơn:

-   [Luogu P2490 \[SDOI2011\] Cờ đen trắng](https://www.luogu.com.cn/problem/P2490)
-   [Luogu P3179 \[HAOI2015\] Trò chơi mảng](https://www.luogu.com.cn/problem/P3179)
-   [Luogu P5363 \[SDOI2019\] Di chuyển đồng xu vàng](https://www.luogu.com.cn/problem/P5363)
-   [Luogu P5970 \[POI 2016\] Nim z utrudnieniem](https://www.luogu.com.cn/problem/P5970)
-   [Luogu P6791 \[SNOI2020\] Lấy sỏi](https://www.luogu.com.cn/problem/P6791)
-   [Luogu P7864「EVOI-RD1」Hái lá](https://www.luogu.com.cn/problem/P7864)
-   [Luogu P8347「Wdoi-6」Mặt trăng phía bên kia](https://www.luogu.com.cn/problem/P8347)
-   [AtCoder Grand Contest 002 E - Candy Piles](https://atcoder.jp/contests/agc002/tasks/agc002_e)
-   [AtCoder Grand Contest 010 F - Tree Game](https://atcoder.jp/contests/agc010/tasks/agc010_f)
-   [AtCoder Grand Contest 017 D - Game on Tree](https://atcoder.jp/contests/agc017/tasks/agc017_d)
-   [AtCoder Beginner Contest 278 G - Generalized Subtraction Game](https://atcoder.jp/contests/abc278/tasks/abc278_g)
-   [SPOJ COT3 - Combat on a tree](https://www.spoj.com/problems/COT3/)
-   [Codeforces 494 E. Sharti](https://codeforces.com/problemset/problem/494/E)
-   [Codeforces 1149 E. Election Promises](https://www.luogu.com.cn/problem/CF1149E)
-   [Codeforces 1451 F. Nullify The Matrix](https://codeforces.com/problemset/problem/1451/F)
-   [Codeforces 1704 F. Colouring Game](https://codeforces.com/problemset/problem/1704/F)

Cuối cùng là một số bài tập về trò chơi trên đồ thị hai phía. Do cần sử dụng một số thuật toán cặp ghép trên đồ thị hai phía, nên chúng được liệt kê riêng:

-   [Luogu P4136 Ai có thể thắng?](https://www.luogu.com.cn/problem/P4136)
-   [Luogu P4617 \[COCI 2017/2018 #5\] Planinarenje](https://www.luogu.com.cn/problem/P4617)
-   [Luogu P4055 \[JSOI2009\] Trò chơi](https://www.luogu.com.cn/problem/P4055)
-   [Luogu P1971 \[NOI2011\] Trò chơi Thỏ và Trứng](https://www.luogu.com.cn/problem/P1971)
-   [Codeforces 1147 F. Zigzag Game](https://codeforces.com/problemset/problem/1147/F)

## Tài liệu tham khảo và chú thích

-   [(Chuyển đăng) Lý thuyết trò chơi Nim (Bản sưu tầm đầy đủ) by exponent - Cnblogs](http://www.cnblogs.com/exponent/articles/2141477.html)
-   [\[Trò chơi tổ hợp và Lý thuyết trò chơi\]【Ghi chép học tập】by Candy? - Cnblogs](https://www.cnblogs.com/candy99/p/6548836.html)
-   [Nim - Wikipedia](https://en.wikipedia.org/wiki/Nim)
-   [Sprague–Grundy theorem - Wikipedia](https://en.wikipedia.org/wiki/Sprague%E2%80%93Grundy_theorem)
-   [Nimber - Wikipedia](https://en.wikipedia.org/wiki/Nimber)
-   [Beatty Sequence - Wikipedia](https://en.wikipedia.org/wiki/Beatty_sequence)
-   [Games on arbitrary graphs - CP Algorithms](https://cp-algorithms.com/game_theory/games_on_graphs.html)
-   [Ghi chép học tập thuật toán (74): Trò chơi trên đồ thị hai phía by Pecco - Zhihu](https://zhuanlan.zhihu.com/p/359334008)
-   Conway, John H. On numbers and games. AK Peters/CRC Press, 2000.
-   Berlekamp, Elwyn R., John H. Conway, and Richard K. Guy. Winning ways for your mathematical plays, volume 1-4. AK Peters/CRC Press, 2001-2004.

[^n-vs-p]: Hai tên gọi “trạng thái $\mathcal N$” và “trạng thái $\mathcal P$” lần lượt biểu thị “người chơi tiếp theo thắng” (Next player wins) và “người chơi trước đó thắng” (Previous player wins).

[^more-sums]: Các phép “tổng” được thảo luận trong bài viết này đều là **tổng tách rời** (disjunctive sum) theo **quy tắc dài** (long rule). Đây cũng là cách tổ hợp trò chơi phổ biến nhất. Ngoài ra, còn có các cách tổ hợp trò chơi khác có thể có. Để biết thêm thảo luận chi tiết về chúng, có thể tham khảo Chương 14 của cuốn sách Conway, John H. On numbers and games. AK Peters/CRC Press, 2000.
