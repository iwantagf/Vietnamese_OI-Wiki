author: minghu6

Kiến thức tiên quyết: [Hàm tiền tố và thuật toán KMP](./kmp.md).

Thuật toán KMP tận dụng triệt để thông tin từ phép khớp tiền tố, trong khi thuật toán BM sử dụng phép khớp hậu tố để thu được nhiều thông tin hơn so với phép khớp tiền tố, từ đó tăng tốc độ nhảy ký tự.

## Giới thiệu

Ta đặt string mẫu $pat$ ở đầu string văn bản $string$, sao cho ký tự đầu tiên của chúng thẳng hàng với nhau.

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\texttt{EXAMPLE} \\
\textit{string}:\qquad\quad &\texttt{HERE IS A SIMPLE EXAMPLE} \dots \\
&\qquad\ \ \ \, \, \Uparrow
\end{aligned}
$$

Ta quy ước các định nghĩa sau đây và sẽ không nhắc lại ở phần sau:

Độ dài của $pat$ là $patlen$, đặc biệt đối với string đánh chỉ số từ 0, quy định $patlastpos=patlen-1$ là vị trí ký tự cuối cùng của string $pat$;

Độ dài của $string$ là $stringlen$, $stringlastpos = stringlen-1$.

Giả sử ta biết ký tự thứ $patlen$ của $string$ là $char$ (thẳng hàng với ký tự cuối cùng của $pat$), hãy xem ta có thể thu được thông tin gì:

### Nhận xét 1

Nếu ta biết ký tự $char$ này không nằm trong $pat$, thì ta không cần xét các trường hợp $pat$ xuất hiện bắt đầu từ ký tự thứ $1$, thứ $2$, ..., thứ $patlen$ của $string$, mà có thể trực tiếp trượt $pat$ sang phải $patlen$ ký tự.

### Nhận xét 2

Tổng quát hơn, **nếu vị trí của ký tự $char$ xuất hiện ở gần cuối nhất (tức là ngoài cùng bên phải) trong $pat$ cách đầu cuối $delta_1$ ký tự**,

thì ta không cần so khớp nữa mà có thể trượt trực tiếp $pat$ sang phải $delta_1$ ký tự: nếu khoảng cách trượt nhỏ hơn $delta_1$, thì ngay cả ký tự $char$ này cũng không thể khớp được, và đương nhiên string mẫu $pat$ cũng không thể khớp.

Do đó, trừ khi ký tự $char$ có thể khớp với ký tự cuối cùng của $pat$, nếu không $string$ phải nhảy qua $delta_1$ ký tự (tương đương với việc trượt $pat$ sang phải $delta_1$ ký tự). Đồng thời, ta có thể thu được một hàm $delta_1(char)$ để tính $delta_1$:

$$
\begin{array}{ll}
\textbf{int}\ delta1(\textbf{char}\ char) \\
\qquad \textbf{if}\ \text{char không có trong pat || char là ký tự cuối cùng của pat} \\
\qquad\qquad\textbf{return}\ patlen \\
\qquad \textbf{else} \\
\qquad\qquad\textbf{return}\ patlastpos-i\quad\textbf{//}\ \text{i là vị trí xuất hiện cuối cùng của char trong pat, tức pat[i]=char}
\end{array}
$$

Cần lưu ý rằng hiển nhiên bảng này chỉ cần tính đến vị trí $patlastpos-1$.

Bây giờ giả sử $char$ đã khớp với ký tự cuối cùng của $pat$, vậy ta sẽ xem ký tự trước $char$ và ký tự áp chót của $pat$ có khớp nhau không:

Nếu có, ta tiếp tục lùi lại cho đến khi toàn bộ string mẫu $pat$ khớp hoàn toàn (lúc này ta đã tìm thấy thành công một lần xuất hiện của $pat$ trên $string$);

Hoặc, cũng có thể sau khi khớp xong $m$ ký tự cuối cùng của $pat$, ta bị không khớp tại ký tự thứ $m+1$ tính từ cuối lên; lúc này ta muốn trượt $pat$ sang phải đến vị trí tiếp theo có khả năng khớp, tất nhiên là trượt càng xa càng tốt.

### Nhận xét 3(a)

Trong **Nhận xét 2** đã đề cập, khi đã khớp $m$ ký tự cuối của $pat$ và gặp không khớp tại ký tự thứ $m+1$ từ cuối lên, để làm cho ký tự không khớp trong $string$ thẳng hàng với ký tự tương ứng trên $pat$,

ta cần trượt $pat$ sang phải $k$ ký tự, tức là ta nên hướng sự chú ý tới $k+m$ ký tự tiếp theo (nghĩa là nhìn vào ký tự thẳng hàng với phần cuối của $pat$ sau khi trượt $pat$ đi $k$ vị trí).

Mà $k=delta_1-m$,

vì vậy sự chú ý của ta nên nhảy dọc theo $string$ về phía sau $delta_1-m+m = delta_1$ ký tự.

Tuy nhiên, ta vẫn có cơ hội nhảy qua nhiều ký tự hơn nữa, hãy cùng xem tiếp.

### Nhận xét 3(b)

Nếu ta biết $m$ ký tự tiếp theo của $string$ khớp với $m$ ký tự cuối của $pat$, giả sử substring này là $subpat$,

ta còn biết phía sau ký tự không khớp $char$ trong $string$ là substring khớp với $subpat$; và nếu phía trước ký tự tương ứng với vị trí không khớp trên $pat$ có tồn tại $subpat$, ta có thể trượt $pat$ sang phải một đoạn,

sao cho $subpat$ xuất hiện phía trước ký tự tương ứng trên $pat$ tại vị trí không khớp (gọi là lần xuất hiện lại hợp lý — plausible reoccurrence, viết tắt là pr) thẳng hàng với $subpat$ của $string$. Nếu trên $pat$ có nhiều $subpat$, theo thứ tự khớp hậu tố từ phải sang trái, ta lấy cái đầu tiên (rightmost plausible reoccurrence, viết tắt là rpr).

Giả sử lúc này $pat$ trượt sang phải $k$ ký tự (tức khoảng cách giữa $subpat$ ở cuối $pat$ và lần xuất hiện lại hợp lý ngoài cùng bên phải của nó), như vậy sự chú ý của ta nên trượt dọc theo $string$ về phía sau $k+m$ ký tự; khoảng cách này ta gọi là $delta_2(j)$:

Giả định $rpr(j)$ là vị trí xuất hiện lại hợp lý ngoài cùng bên phải của $subpat=pat[j+1\dots patlastpos]$ khi không khớp tại $pat[j]$, với $rpr(j) \leq j$ (ở đây chỉ đưa ra định nghĩa đơn giản, phần thiết kế thuật toán bên dưới sẽ thảo luận chính xác hơn), khi đó hiển nhiên $k=j+1-rpr(j),\ m=patlastpos-j$.

Do đó ta có:

$$
\begin{array}{ll}
\textbf{int}\ delta2(\textbf{int}\ j) \quad\textbf{//}\ \text{j là vị trí ký tự tương ứng trên pat tại điểm không khớp} \\
\qquad\qquad\textbf{return}\ patlen-rpr(j) \\
\end{array}
$$

Vì vậy khi không khớp, ta có thể cho sự chú ý trên $string$ nhảy về phía sau $\max(delta_1,delta_2)$ ký tự.

## Quá trình thực hiện

Mũi tên chỉ vào ký tự không khớp $char$:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \, \, \Uparrow
\end{aligned}
$$

$\texttt{F}$ không xuất hiện trong $pat$, theo **Nhận xét 1**, $pat$ trượt thẳng sang phải $patlen$ ký tự, tức 7 ký tự:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\qquad\quad\ \ \, \texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \, \, \qquad\quad\ \ \ \Uparrow
\end{aligned}
$$

Theo **Nhận xét 2**, ta cần trượt $pat$ sang phải 4 ký tự để ký tự dấu gạch ngang thẳng hàng:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\qquad\qquad\quad\ \ \, \texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \; \qquad\qquad\qquad \Uparrow
\end{aligned}
$$

Bây giờ *char*: $\texttt{T}$ đã khớp, dịch con trỏ trên $string$ sang trái một bước để tiếp tục so khớp:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\qquad\qquad\quad\ \ \, \texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \; \qquad\qquad\quad\ \, \Uparrow
\end{aligned}
$$

Theo **Nhận xét 3(a)**, $\texttt{L}$ không khớp; vì $\texttt{L}$ không nằm trong $pat$ nên $pat$ trượt sang phải $k=delta_1-m=7-1=6$ ký tự, còn con trỏ trên $string$ dịch sang phải $delta_1=7$ ký tự:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\qquad\qquad\qquad\qquad\ \ \,\, \texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \; \qquad\qquad\qquad\qquad\ \ \ \, \, \Uparrow
\end{aligned}
$$

Lúc này $char$ lại một lần nữa khớp với ký tự cuối cùng $\texttt{T}$ của $pat$, con trỏ trên $string$ khớp sang trái, khớp được $\texttt{A}$, tiếp tục khớp sang trái thì phát hiện không khớp tại ký tự $\texttt{-}$:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\qquad\qquad\qquad\qquad\ \ \,\, \texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \; \qquad\qquad\qquad\quad\ \ \ \,\, \Uparrow
\end{aligned}
$$

Hiển nhiên nhìn bằng trực giác, lúc này theo **Nhận xét 3(b)**, trượt $pat$ sang phải $k=5$ ký tự để hậu tố $\texttt{AT}$ thẳng hàng, phép trượt này giúp con trỏ $string$ trượt được khoảng cách lớn nhất; khi đó $delta_2=k+patlastpos-j=5+6-4=7$, tức con trỏ trên $string$ trượt sang phải 7 ký tự.

Còn xét theo logic hình thức, lúc này $delta_1=7-1-2=4,\ delta_2=7, \max(delta_1,delta_2)= 7$,
như vậy về mặt logic hình thức cũng ủng hộ bước nhảy theo **Nhận xét 3(b)**:

$$
\begin{aligned}
\textit{pat}:\qquad\qquad &\qquad\qquad\qquad\qquad\qquad\quad \;\, \texttt{AT-THAT} \\
\textit{string}:\ \ \ \dots\ &\texttt{WHICH-FINALLY-HALTS.--AT-THAT-POINT} \dots \\
&\qquad\ \ \ \; \qquad\qquad\qquad\qquad\qquad\quad \ \ \; \Uparrow
\end{aligned}
$$

Bây giờ ta thấy mọi ký tự trên $pat$ đều bằng ký tự tương ứng trên $string$, ta đã tìm thấy một lần khớp của $pat$ trên $string$. Trong khi đó ta chỉ tốn 14 lần truy cập vào $string$, trong đó 7 lần là số phép so sánh bắt buộc để hoàn thành một lần khớp thành công ($patlen=7$), còn 7 lần kia đã giúp ta nhảy qua 22 ký tự.

## Thiết kế thuật toán

### Thuật toán so khớp ban đầu

#### Giải thích

Bây giờ hãy xem một thuật toán sử dụng $delta_1$ và $delta_2$ để so khớp string như sau:

$$
\begin{array}{ll}
i \gets patlastpos. \\
j \gets patlastpos. \\
\textbf{loop}\\
\qquad \textbf{if}\ j < 0 \\
\qquad \qquad \textbf{return}\ i+1 \\
\\
\qquad \textbf{if}\ string[i]=pat[j] \\
\qquad \qquad j \gets j-1 \\
\qquad \qquad i \gets i-1 \\
\qquad \qquad \textbf{continue} \\
\\
\qquad i \gets i+max(delta_1(string[i]), delta_2(j)) \\
\\
\qquad \textbf{if}\ i > stringlastpos \\
\qquad \qquad \textbf{return}\ false \\
\qquad j \gets patlastpos \\
\end{array}
$$

Nếu thuật toán trên $\textbf{return}\ false$, chứng tỏ $pat$ không nằm trong $string$; nếu trả về một số, số đó biểu thị vị trí xuất hiện đầu tiên tính từ bên trái của $pat$ trong $string$.

Tiếp theo hãy mô tả chi tiết hơn hàm $rpr(j)$ — nền tảng để tính $delta_2$.

Theo định nghĩa trước đó, $rpr(j)$ biểu thị vị trí xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[j]$ của substring $subpat=pat[j+1\dots patlastpos]$ khi không khớp tại $pat[j]$.

Nói cách khác, cần tìm một giá trị $k$ tốt nhất sao cho $pat[k\dots k+patlastpos-j-1]=pat[j+1\dots patlastpos]$, ngoài ra cần xét thêm hai trường hợp đặc biệt:

1.  Khi $k<0$, tương đương với việc bổ sung thêm một đoạn tiền tố ảo ở phía trước $pat$, thực tế vẫn phù hợp với nguyên lý nhảy của $delta_2$.
2.  Khi $k>0$, nếu $pat[k-1]=pat[j]$, thì đoạn $pat[k\dots k+patlastpos-j-1]$ này không thể làm lần xuất hiện lại hợp lý của $subpat$.
    Nguyên nhân là bản thân $pat[j]$ là ký tự không khớp, nên sau khi trượt $pat$ sang phải $k$ ký tự, trong quá trình khớp hậu tố vẫn sẽ bị không khớp tại $pat[k-1]$.

Còn cần chú ý hai điều kiện ràng buộc:

1.  $k \leq j$. Vì khi $k=j+1$, $pat[k\dots k+patlastpos-j-1]$ chính là bản thân $subpat$, $pat$ không hề trượt.
2.  Xét đến $delta_2(patlastpos)= 0$, nên quy định $rpr(patlastpos) = patlen$.

#### Minh họa quá trình

Vì hiểu rõ $rpr(j)$ là cốt lõi để cài đặt thuật toán Boyer–Moore, nên ta dùng hai ví dụ sau để giải thích chi tiết:

$$
\begin{aligned}
\textit{j}:\qquad\qquad\quad\ \ &\texttt{0 1 2 3 4 5 6 7 8} \\
\textit{pat}:\qquad\qquad\ \  &\texttt{A B C X X X A B C} \\
\textit{rpr(j)}:\qquad\quad\  \  &\texttt{5 4 3 2 1 0 2 1 9} \\
\textit{sgn}:\qquad\qquad\ \   &\texttt{- - - - - - - - +}
\end{aligned}
$$

Đối với $rpr(0)$, $subpat$ là $\texttt{BCXXXABC}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[0]$ chỉ có thể là $\texttt{[(BCXXX)ABC]XXXABC}$, tức vị trí xuất hiện lại hợp lý ngoài cùng bên phải là -5, hay $rpr(j)=-5$;

Đối với $rpr(1)$, $subpat$ là $\texttt{CXXXABC}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[1]$ là $\texttt{[(CXXX)ABC]XXXABC}$, nên $rpr(j)=-4$;

Đối với $rpr(2)$, $subpat$ là $\texttt{XXXABC}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[2]$ là $\texttt{[(XXX)ABC]XXXABC}$, nên $rpr(j)=-3$;

Đối với $rpr(3)$, $subpat$ là $\texttt{XXABC}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[3]$ là $\texttt{[(XX)ABC]XXXABC}$, nên $rpr(j)=-2$;

Đối với $rpr(4)$, $subpat$ là $\texttt{XABC}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[4]$ là $\texttt{[(X)ABC]XXXABC}$, nên $rpr(j)=-1$;

Đối với $rpr(5)$, $subpat$ là $\texttt{ABC}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[5]$ là $\texttt{[ABC]XXXABC}$, nên $rpr(j)=0$;

Đối với $rpr(6)$, $subpat$ là $\texttt{BC}$, lại vì $pat[0]=pat[6]$, tức $pat[0]$ bằng ký tự không khớp $pat[6]$, nên $pat[0\dots 2]$ không phải là lần xuất hiện lại hợp lý thỏa mãn điều kiện của $subpat$, do đó lần xuất hiện lại hợp lý ngoài cùng bên phải là $\texttt{[(BC)]ABCXXXABC}$, nên $rpr(j)=-2$;

Đối với $rpr(7)$, $subpat$ là $\texttt{C}$, tương tự vì $pat[7]=pat[1]$, nên $pat[1\dots 2]$ không phải là lần xuất hiện lại hợp lý thỏa mãn điều kiện của $subpat$, lần xuất hiện lại hợp lý ngoài cùng bên phải là $\texttt{[(C)]ABCXXXABC}$, nên $rpr(j)=-1$;

Đối với $rpr(8)$, theo định nghĩa $delta_2$, $rpr(patlastpos)=patlen$, thu được $rpr(8)=9$.

Bây giờ hãy xem thêm một ví dụ khác:

$$
\begin{aligned}
\textit{j}:\qquad\qquad\quad\ \ &\texttt{0 1 2 3 4 5 6 7 8} \\
\textit{pat}:\qquad\qquad\ \ &\texttt{A B Y X C D E Y X} \\
\textit{rpr(j)}:\qquad\quad\  \  &\texttt{8 7 6 5 4 3 2 1 9} \\
\textit{sgn}:\qquad\qquad\ \   &\texttt{- - - - - - + - +}
\end{aligned}
$$

Đối với $rpr(0)$, $subpat$ là $\texttt{BYXCDEYX}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[0]$ chỉ có thể là $\texttt{[(BYXCDEYX)]ABYXCDEYX}$, tức vị trí xuất hiện lại hợp lý ngoài cùng bên phải là -8, hay $rpr(j)=-8$;

Đối với $rpr(1)$, $subpat$ là $\texttt{YXCDEYX}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[1]$ chỉ có thể là $\texttt{[(YXCDEYX)]ABYXCDEYX}$, $rpr(j)=-7$;

Đối với $rpr(2)$, $subpat$ là $\texttt{XCDEYX}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[2]$ chỉ có thể là $\texttt{[(XCDEYX)]ABYXCDEYX}$, $rpr(j)=-6$;

Đối với $rpr(3)$, $subpat$ là $\texttt{CDEYX}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[3]$ chỉ có thể là $\texttt{[(CDEYX)]ABYXCDEYX}$, $rpr(j)=-5$;

Đối với $rpr(4)$, $subpat$ là $\texttt{DEYX}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[4]$ chỉ có thể là $\texttt{[(DEYX)]ABYXCDEYX}$, $rpr(j)=-4$;

Đối với $rpr(5)$, $subpat$ là $\texttt{EYX}$, lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[5]$ chỉ có thể là $\texttt{[(EYX)]ABYXCDEYX}$, $rpr(j)=-3$;

Đối với $rpr(6)$, $subpat$ là $\texttt{YX}$, vì $pat[2\dots 3]=pat[7\dots 8]$ và có $pat[6]\neq pat[1]$, nên lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[6]$ là $\texttt{AB[YX]CDEYX}$, $rpr(j)=2$;

Đối với $rpr(7)$, $subpat$ là $\texttt{X}$, tuy $pat[3]=pat[8]$ nhưng vì $pat[2] = pat[7]$, nên lần xuất hiện lại hợp lý ngoài cùng bên phải trước $pat[7]$ là $\texttt{[X]ABYXCDEYX}$, $rpr(j)=-1$;

Đối với $rpr(8)$, theo định nghĩa $delta_2$, $rpr(patlastpos)=patlen$, thu được $rpr(8)=9$.

### Một cải tiến cho thuật toán so khớp

Trong thực tế, ước tính có khoảng 80% thời gian tìm kiếm được dùng cho bước nhảy ở **Nhận xét 1**, tức là $string[i]$ và $pat[patlastpos]$ không khớp, rồi nhảy cả một đoạn $patlen$ cho lần so khớp tiếp theo.

Do đó, ta có thể tối ưu hóa điểm này:

Ta định nghĩa một hàm $delta0$:

$$
\begin{array}{ll}
\textbf{int}\ delta0(\textbf{char}\ char) \\
\qquad \textbf{if}\ char=pat[patlastpos] \\
\qquad\qquad \textbf{return}\ large\ \ \text{// large là một số nguyên thỏa mãn large>stringlastpos+patlen} \\
\qquad \textbf{return}\ delta1(char)
\end{array}
$$

Thay $delta_1$ bằng $delta0$, ta thu được thuật toán so khớp sau cải tiến:

$$
\begin{array}{ll}
i \gets patlastpos \\
\textbf{loop} \\
\qquad\textbf{if} \ i > stringlastpos \\
\qquad\qquad\textbf{return}\ false\\
\\
\qquad\textbf{while}\ i < stringlen \\
\qquad\qquad i \gets i+delta0(string[i]) \ \ \text{// Trừ khi string[i] khớp với ký tự cuối của pat, nếu không trượt tối đa patlen }\\
\qquad\textbf{if}\ i \leqslant\ large \qquad\qquad\qquad\qquad \text{// Lúc này nghĩa là trên string không có ký tự nào khớp với ký tự cuối của pat}\ \\
\qquad\qquad\textbf{return}\ false\\
\\
\qquad i \gets i-large \\
\qquad j \gets patlastpos. \\
\qquad\textbf{while}\ j \geqslant\ 0 \ and \  string[i]=pat[j]\\
\qquad \qquad j \gets j-1 \\
\qquad \qquad i \gets i-1 \\
\\
\qquad \textbf{if}\ j < 0 \\
\qquad \qquad \textbf{return}\ i+1 \\
\qquad i \gets i+max(delta_1(string[i]), delta_2(j)) \\
\\
\end{array}
$$

Trong đó $large$ đóng nhiều vai trò: một là thực hiện bước nhảy ký tự xấu nhanh chóng tương tự thuật toán Horspool sẽ giới thiệu sau, hai là hỗ trợ kiểm tra xem việc tìm kiếm string đã kết thúc hay chưa.

Sau khi cải tiến, so với thuật toán gốc, khi nhảy theo **Nhận xét 1** không cần tính thêm $delta_2$ mỗi lần nữa, hiệu năng tìm kiếm string trên bảng chữ cái thông thường được nâng cao rõ rệt.

## Chi tiết xây dựng delta2

### Giới thiệu

Trong bài báo của Boyer và Moore[^bm] đăng trên tạp chí *Communications of the ACM* tháng 10 năm 1977 chỉ mô tả bảng tĩnh $delta_2$,

còn thảo luận về cách cài đặt cụ thể để xây dựng $delta_2$ xuất hiện trong bài báo chính thức về thuật toán KMP[^kmp] do Knuth, Morris và Pratt đồng công bố trên *SIAM Journal on Computing* vào tháng 6 năm 1977.

### Thuật toán naive { #thuật-toán-ngây-thơ }

Trước khi giới thiệu thuật toán xây dựng $delta_2$ của Knuth, dựa theo định nghĩa, ta có một thuật toán naive phù hợp cho các bài toán quy mô nhỏ:

1.  Với mỗi vị trí `i` trong đoạn `[0, patlen)`, dựa vào độ dài của `subpat` để xác định khoảng vị trí xuất hiện lại của nó, tức là `[-subpatlen, i]`;
2.  Duyệt các vị trí xuất hiện lại khả dĩ theo thứ tự từ phải sang trái để so sánh từng ký tự, tìm vị trí xuất hiện lại ngoài cùng bên phải của `subpat` thỏa mãn yêu cầu của $delta_2$;
3.  Cuối cùng đừng quên gán $delta_2(lastpos)= 0$.

???+ note "Cài đặt"
    ```Rust
    use std::cmp::PartialEq;
    
    pub fn build_delta_2_table_naive(p: &[impl PartialEq]) -> Vec<usize> {
        let patlen = p.len();
        let lastpos = patlen - 1;
        let mut delta_2 = vec![];
        
        for i in 0..patlen {
            let subpatlen = (lastpos - i) as isize;
            
            if subpatlen == 0 {
                delta_2.push(0);
                break;
            }
            
            for j in (-subpatlen..(i + 1) as isize).rev() {
                // Khớp subpat
                if (j..j + subpatlen)
                .zip(i + 1..patlen)
                .all(|(rpr_index, subpat_index)| {
                    if rpr_index < 0 {
                        return true;
                    }
                    
                    if p[rpr_index as usize] == p[subpat_index] {
                        return true;
                    }
                    
                    false
                })
                && (j <= 0 || p[(j - 1) as usize] != p[i])
                {
                    delta_2.push((patlen as isize - j) as usize);
                    break;
                }
            }
        }
        
        delta_2
    }
    ```

Ở đây giải thích các đặc trưng của ngôn ngữ Rust được sử dụng, phần sau sẽ không nhắc lại:

-   `usize` và `isize` là số nguyên không dấu và số nguyên có dấu có cùng số byte với con trỏ bộ nhớ, trên máy 32-bit tương đương `u32` và `i32`, trên máy 64-bit tương đương `u64` và `i64`.
-   Khi đánh chỉ số mảng, vector, slice thì dùng số kiểu `usize` (vì thực hiện truy cập ngẫu nhiên trên bộ nhớ và chỉ số không được âm), do đó nếu cần xử lý giá trị âm phải dùng `isize`, còn khi đánh chỉ số lại phải dùng `usize`, vì vậy dùng từ khóa `as` để ép kiểu tường minh giữa hai kiểu.
-   `impl PartialEq` chỉ dùng làm generic, có thể hỗ trợ đồng thời cả `char` mã hóa `Unicode` và `u8` nhị phân.

Hiển nhiên, độ phức tạp thời gian của thuật toán vét cạn này là $O(n^3)$.

### Thuật toán hiệu quả

Dưới đây ta sẽ giới thiệu thuật toán hiệu quả có độ phức tạp thời gian là $O(n)$, nhưng cần thêm độ phức tạp không gian phụ là $O(n)$.

Mặc dù năm 1977 Knuth đã đề xuất phương pháp xây dựng này, nhưng phiên bản xây dựng ban đầu của ông tồn tại một khiếm khuyết: thực tế đối với một số $pat$ nhất định, nó không tạo ra được $delta_2$ đúng theo định nghĩa.

Rytter trong bài báo đăng trên *SIAM Journal on Computing* năm 1980[^rytter] đã đưa ra bản sửa lỗi cho vấn đề này; dưới đây là thuật toán xây dựng $delta_2$:

Trước hết xét thấy định nghĩa của $delta_2$ khá phức tạp, ta phân loại theo vị trí xuất hiện lại của $subpat$ để xử lý riêng từng loại — đây chính là ý tưởng then chốt để cài đặt hiệu quả.

Theo thứ tự vị trí xuất hiện lại từ xa đến gần, tức là độ lệch từ lớn đến nhỏ, chia thành các loại sau:

1.  Toàn bộ vị trí xuất hiện lại của $subpat$ nằm hoàn toàn bên trái $pat$, ví dụ $\texttt{[(EYX)]ABYXCDEYX}$, khi đó $delta_2(j) = patlen + patlastpos - j$;

2.  Lần xuất hiện lại của $subpat$ có một phần nằm bên trái $pat$, một phần là phần đầu của $pat$, ví dụ $\texttt{[(XX)ABC]XXXABC}$, khi đó $patlen < delta_2(j) < patlen + patlastpos - j$;
    ta cũng xếp trường hợp biên khi $subpat$ nằm hoàn toàn ở phần đầu của $pat$ vào loại này (tất nhiên tùy cách cài đặt cũng có thể xếp vào loại dưới), ví dụ $\texttt{[ABC]XXXABC}$, khi đó $patlen = delta_2(j)$;

3.  Lần xuất hiện lại của $subpat$ nằm hoàn toàn trong $pat$, ví dụ $\texttt{AB[YX]CDEYX}$, khi đó $delta_2(j) \leq patlastpos$.

Bây giờ hãy thảo luận cách tính hiệu quả ba trường hợp này:

#### Trường hợp thứ nhất

Đây là trường hợp đơn giản nhất, chỉ cần một lần duyệt và có thể nhân tiện khởi tạo luôn $delta_2$.

#### Trường hợp thứ hai

Ta quan sát xem khi nào thì xuất hiện tình huống lần xuất hiện lại của $subpat$ có một phần ở bên trái $pat$, một phần là phần đầu của $pat$? Đó là khi một hậu tố nào đó của $subpat$ bằng với một tiền tố nào đó của $pat$,

ví dụ như trường hợp trước đó:

$$
\begin{aligned}
\textit{j}:\qquad\qquad\quad\ \ &\texttt{0 1 2 3 4 5 6 7 8} \\
\textit{pat}:\qquad\qquad\ \  &\texttt{A B C X X X A B C} \\
\end{aligned}
$$

Lần xuất hiện lại của $delta_2(3)$ là $\texttt{[(XX)ABC]XXXABC}$, trong các hậu tố của $subpat$ $\texttt{XXABC}$ và tiền tố của $pat$, có cặp bằng nhau là $\texttt{ABC}$.

Thực tế, việc tính toán cho cả trường hợp thứ hai và trường hợp thứ ba đều cần đến việc tính toán và ứng dụng hàm tiền tố.

Vậy chỉ cần chọn $j$ sao cho $subpat$ chứa hậu tố bằng nhau này, thì có thể thu được lần xuất hiện lại của $subpat$ ở trường hợp thứ hai; với ví dụ trên, ta chỉ cần $j \leqslant 5$,

còn khi $j = 5$, đó chính là trường hợp biên khi $subpat$ nằm hoàn toàn ở đầu của $pat$.

Ta có thể tính $delta_2(j)$ lúc này:

Đặt độ dài của cặp tiền tố và hậu tố bằng nhau lúc này là $\textit{prefixlen}$, biết $subpatlen = patlastpos - j$, vậy độ dài phần nằm bên trái $pat$ là $subpatlen-\textit{prefixlen}$,

mà $rpr(j) = -(subpatlen-\textit{prefixlen})$, nên thu được $delta_2(j) = patlen - rpr(j) = patlen + patlastpos - j - \textit{prefixlen}$.

Phía sau nó có thể có nhiều cặp tiền tố và hậu tố bằng nhau, ví dụ:

$$
\begin{aligned}
\textit{j}:\qquad\qquad\quad\ \ &\texttt{0 1 2 3 4 5 6 7 8 9} \\
\textit{pat}:\qquad\qquad\ \  &\texttt{A B A A B A A B A A} \\
\end{aligned}
$$

Tại $j\leq2$ có $\texttt{ABAABAA}$, tại $2< j \leq 5$ có $\texttt{ABAA}$, tại $5<j\leq8$ có $\texttt{A}$.

Khiếm khuyết của thuật toán Knuth là chỉ xét cặp dài nhất, nhưng thực tế ta phải xét tất cả các trường hợp hậu tố của $subpat$ bằng tiền tố của $pat$, tương đương với việc tính mọi cặp hậu tố thực sự và tiền tố thực sự bằng nhau của $pat$, và theo độ dài từ lớn đến nhỏ, chia $j$ theo từng khoảng để tính các $delta_2(j)$ khác nhau.

Sử dụng hàm tiền tố và áp dụng ngược phương trình chuyển trạng thái của hàm tiền tố: $j^{(n)} = \pi[j^{(n-1)}-1]$, để thu được độ dài của tất cả các cặp tiền tố thực sự và hậu tố thực sự bằng nhau của $pat$. Bắt đầu từ $\pi[patlastpos]$ làm độ dài cặp dài nhất, rồi chạy ngược phương trình chuyển trạng thái để thu được độ dài của cặp tiền tố thực sự và hậu tố thực sự bằng nhau dài tiếp theo.

Như vậy là hoàn thành việc tính $delta_2$ cho trường hợp thứ hai.

#### Trường hợp thứ ba

Lần xuất hiện lại của $subpat$ nằm trọn trong $pat$ (không bao gồm phần đầu của $pat$), tức là theo thứ tự từ phải sang trái, tìm $subpat$ trong $pat[0\dots patlastpos-1]$.

Nếu giải bằng thuật toán BM, ta sẽ thu được một cài đặt đệ quy của BM cho trường hợp thứ ba, với điều kiện dừng là $patlen \leqslant 2$.

Hơn nữa theo định nghĩa của $delta_2$, ký tự kế tiếp (tức ký tự ngay bên trái) của lần xuất hiện lại $subpat$ tìm được không được giống với ký tự kế tiếp của $subpat$ đóng vai trò hậu tố của $pat$.

Điều này gợi ý rất rõ ràng cho ta: có thể dùng một quá trình tương tự như tính hàm tiền tố để tính trường hợp thứ ba, chỉ khác là hàm tiền tố bị đảo ngược trái phải:

-   Hai con trỏ lần lượt trỏ vào đầu trái của substring và vị trí «tiền tố» của tiền tố-hậu tố chung dài nhất của substring, di chuyển từ phải sang trái; khi phát hiện hai ký tự đang trỏ bằng nhau thì tiếp tục di chuyển, lúc này tương đương với việc «tiền tố» dài ra;
-   Khi hai ký tự không bằng nhau, phần bằng nhau trước đó đã thỏa mãn yêu cầu về lần xuất hiện lại của $delta_2$, đồng thời lùi con trỏ trỏ vào vị trí «tiền tố» cho đến khi tạo thành cặp ký tự bằng nhau mới hoặc ra ngoài biên.

Giống như hàm tiền tố, cần một mảng phụ để phục vụ việc lùi lại; ta có thể tận dụng không gian của mảng tiền tố đã tạo khi tính trường hợp thứ hai trước đó.

### Cài đặt

??? note "Cài đặt thuật toán trên"
    ```rust
    use std::cmp::PartialEq;
    use std::cmp::min;
    
    pub fn build_delta_2_table_improved_minghu6(p: &[impl PartialEq]) -> Vec<usize> {
        let patlen = p.len();
        let lastpos = patlen - 1;
        let mut delta_2 = Vec::with_capacity(patlen);
        
        // Trường hợp thứ nhất
        // delta_2[j] = patlen + lastpos - j
        for i in 0..patlen {
            delta_2.push(patlen + lastpos - i);
        }
        
        // Trường hợp thứ hai
        // patlen <= delta_2[j] < patlen + lastpos - j
        let pi = compute_pi(p);  // Tính hàm tiền tố
        let mut i = lastpos;
        let mut last_i = lastpos; // Chỉ để khởi tạo
        while pi[i] > 0 {
            let start;
            let end;
            
            if i == lastpos {
                start = 0;
            } else {
                start = patlen - pi[last_i];
            }
            
            end = patlen - pi[i];
            
            for j in start..end {
                delta_2[j] = patlen + lastpos - j - pi[i];
            }
            
            last_i = i;
            i = pi[i] - 1;
        }
        
        // Trường hợp thứ ba
        // delta_2[j] <= lastpos
        let mut j = lastpos;
        let mut t = patlen;
        let mut f = pi;
        loop {
            f[j] = t;
            while t < patlen && p[j] != p[t] {
                // Dùng hàm min để đảm bảo các lần lùi sau không ghi đè dữ liệu trước đó
                delta_2[t] = min(delta_2[t], lastpos - j);
                t = f[t];
            }
            
            t -= 1;
            if j == 0 {
                break;
            }
            j -= 1;
        }
        
        // Không có ý nghĩa thực tế, chỉ để định nghĩa được trọn vẹn
        delta_2[lastpos] = 0;
        
        delta_2
    }
    ```

## Quy tắc Galil cải thiện trường hợp xấu nhất khi khớp nhiều lần

### Về bài toán khớp nhiều lần của thuật toán khớp hậu tố

Thuật toán tìm kiếm trước đây chỉ đề cập đến trường hợp tìm lần khớp đầu tiên của $pat$ trong $string$, còn đối với bài toán tìm tất cả các lần khớp của $pat$ trong $string$ có nhiều hướng tiếp cận thuật toán khác nhau; tâm điểm của vấn đề này là: làm thế nào tận dụng thông tin của các ký tự đã khớp thành công trước đó để giảm độ phức tạp thời gian trong trường hợp xấu nhất xuống tuyến tính.

Sau một lần khớp thành công ban đầu, nếu chỉ đơn giản trượt con trỏ của $string$ sang phải một khoảng $patlen$ rồi bắt đầu khớp hậu tố lại từ đầu, điều này sẽ khiến trường hợp xấu nhất quay về độ phức tạp thời gian $O(mn)$ (theo thông lệ, $m$ là $patlen$, $n$ là $stringlen$, dưới đây cũng vậy).

Ví dụ một trường hợp cực đoan: $pat$: $\texttt{AAA}$, $string$: $\texttt{AAAAA}\dots$.

Về vấn đề này, một phương pháp do Knuth đề xuất là dùng một tập hợp trạng thái «hữu hạn» để ghi nhớ các ký tự có độ dài $patlen$; thuật toán này đảm bảo mỗi ký tự trên $string$ chỉ bị so sánh tối đa một lần, nhưng cái giá phải trả là quy mô của tập trạng thái «hữu hạn» này có thể không nhỏ — đối với một $pat$ có các ký tự đôi một khác nhau, cần tới $\dfrac{1}{2}m^{2}+m$ trạng thái.

Dưới đây giới thiệu thuật toán Galil[^galil-rule] có ý tưởng đơn giản và không cần chi phí tiền xử lý bổ sung.

### Quy tắc Galil

Giả sử một string $pat$ là tiền tố của string $UUUU\dots$ được tạo thành bằng cách lặp lại $n$ lần một substring $U$ nào đó, khi đó ta gọi $U$ là một chu kỳ của $pat$.

Ví dụ, $pat: \texttt{ABCABCAB}$ là tiền tố của $\texttt{ABCABCABC}$ (lặp lại của $\texttt{ABC}$), nên độ dài $3$ của $\texttt{ABC}$ chính là độ dài chu kỳ của $pat$ này, tức là $pat$ thỏa mãn $pat[i] = pat[i+3]$.

$pat$ luôn có ít nhất một chu kỳ có độ dài bằng chính nó; ta quy định chu kỳ ngắn nhất là $k$, với $k\leq patlen$.

Trong quá trình tìm kiếm, nếu $pat$ của ta hoàn thành một lần khớp thành công, thì theo tính chất chu kỳ, thực tế chỉ cần trượt $string$ sang phải $k$ ký tự và so sánh xem $k$ ký tự này có bằng nhau tương ứng hay không là có thể phán đoán ngay có tồn tại thêm một lần khớp của $pat$ nữa hay không.

Để tính độ dài chu kỳ ngắn nhất này, giả sử ta đã biết một cặp tiền tố - hậu tố bằng nhau của $pat$ có độ dài là $\textit{prefixlen}$, khi đó ta có $pat[i] = pat[i+(patlen-\textit{prefixlen})]$. Từ đó thu được chu kỳ có độ dài $patlen-\textit{prefixlen}$.

Khi ta biết cặp tiền tố - hậu tố bằng nhau dài nhất của $pat$, ta sẽ thu được chu kỳ ngắn nhất của $pat$.

Mà độ dài cặp tiền tố - hậu tố bằng nhau dài nhất, tức $\pi[patlastpos]$, đã được tính sẵn khi xây dựng $delta_2$, nên thực tế không cần thêm thời gian hay không gian tiền xử lý nào vẫn có thể cải thiện độ phức tạp thời gian trường hợp xấu nhất của thuật toán khớp hậu tố thành tuyến tính.

??? note "Cài đặt hoàn chỉnh thuật toán tìm kiếm BM kết hợp các tối ưu trên"
    ```rust
    #[cfg(target_pointer_width = "64")]
    const LARGE: usize = 10_000_000_000_000_000_000;
    
    #[cfg(not(target_pointer_width = "64"))]
    const LARGE: usize = 2_000_000_000;
    
    pub struct BMPattern<'a> {
        pat_bytes: &'a [u8],
        delta_1: [usize; 256],
        delta_2: Vec<usize>,
        k: usize  // Độ dài chu kỳ ngắn nhất của pat
    }
    
    impl<'a> BMPattern<'a> {
        // ...
        
        pub fn find_all(&self, string: &str) -> Vec<usize> {
            let mut result = vec![];
            let string_bytes = string.as_bytes();
            let stringlen = string_bytes.len();
            let patlen = self.pat_bytes.len();
            let pat_last_pos = patlen - 1;
            let mut string_index = pat_last_pos;
            let mut pat_index;
            let l0 =  patlen - self.k;
            let mut l = 0;
            
            while string_index < stringlen {
                let old_string_index = string_index;
                
                while string_index < stringlen {
                    string_index += self.delta0(string_bytes[string_index]);
                }
                if string_index < LARGE {
                    break;
                }
                
                string_index -= LARGE;
                
                // Nếu string_index có dịch chuyển, nghĩa là kể từ lần khớp thành công trước đã xảy ra ít nhất một lần khớp thất bại.
                // Lúc này cần đặt lại độ lệch khớp lần hai của quy tắc Galil về 0.
                if old_string_index < string_index {
                    l = 0;
                }
                
                pat_index = pat_last_pos;
                
                while pat_index > l && string_bytes[string_index] == self.pat_bytes[pat_index] {
                    string_index -= 1;
                    pat_index -= 1;
                }
                
                if pat_index == l && string_bytes[string_index] == self.pat_bytes[pat_index] {
                    result.push(string_index - l);
                    
                    string_index += pat_last_pos - l + self.k;
                    l = l0;
                } else {
                    l = 0;
                    string_index += max(
                        self.delta_1[string_bytes[string_index] as usize],
                        self.delta_2[pat_index],
                    );
                }
            }
            
            result
        }
    }
    ```

### Ảnh hưởng của trường hợp xấu nhất đến hiệu năng trong thực tế

Xét trên góc độ thực tế, trường hợp xấu nhất về mặt lý thuyết không dễ ảnh hưởng đến hiệu năng; ngay cả trong các bài kiểm tra văn bản ngẫu nhiên với bảng chữ cái rất nhỏ chỉ gồm 4 ký tự, ảnh hưởng của trường hợp xấu nhất này cũng nhỏ đến mức khó quan sát.

Cũng vì thế nếu thiết kế không khéo, việc dùng quy tắc Galil có thể làm chậm đi một chút hiệu năng trung bình; nhưng đối với một số $pat$ và $string$ đặc biệt cực đoan như trong ví dụ: $pat$: $\texttt{AAA}$, $string$: $\texttt{AAAAA}\dots$, việc áp dụng quy tắc Galil thực sự sẽ làm hiệu năng tăng lên nhiều lần.

## Các thuật toán cải tiến

### Thuật toán Simplified Boyer–Moore

Điểm phức tạp nhất của thuật toán BM nằm ở việc xây dựng bảng $delta_2$ (tức bảng hậu tố tốt), trong khi thực tế cho thấy hiệu năng khớp trên bảng chữ cái thông thường chủ yếu dựa vào bảng $delta_1$ (tức bảng ký tự xấu); vì vậy đã xuất hiện phiên bản BM rút gọn chỉ sử dụng bảng $delta_1$, thường có hiệu năng chênh lệch rất ít so với bản gốc.

### Thuật toán Boyer–Moore–Horspool

Thuật toán Horspool cũng dựa trên quy tắc ký tự xấu, áp dụng $delta_1$ lên ký tự thẳng hàng với phần đuôi của $pat$. Hiệu quả tương tự như cải tiến đối với thuật toán so khớp gốc, thường có hiệu năng tốt hơn phiên bản gốc.

???+ note "Cài đặt"
    ```rust
    pub struct HorspoolPattern<'a> {
        pat_bytes: &'a [u8],
        bm_bc: [usize; 256],
    }
    
    impl<'a> HorspoolPattern<'a> {
        // ...
        pub fn find_all(&self, string: &str) -> Vec<usize> {
            let mut result = vec![];
            let string_bytes = string.as_bytes();
            let stringlen = string_bytes.len();
            let pat_last_pos = self.pat_bytes.len() - 1;
            let mut string_index = pat_last_pos;
            
            while string_index < stringlen {
                if &string_bytes[string_index-pat_last_pos..string_index+1] == self.pat_bytes {
                    result.push(string_index-pat_last_pos);
                }
                
                string_index += self.bm_bc[string_bytes[string_index] as usize];
            }
            
            result
        }
    }
    ```

### Thuật toán Boyer–Moore–Sunday

Thuật toán Sunday cũng tận dụng quy tắc ký tự xấu, nhưng so với Horspool nó tiến thêm một bước: chú ý trực tiếp vào ký tự ngay sau ký tự thẳng hàng với phần đuôi của $pat$.

Để cài đặt nó chỉ cần chỉnh sửa nhẹ bảng $delta_1$, tương đương với việc xây dựng trên $pat$ có độ dài $patlen+1$.

Thuật toán Sunday thường được dùng như một thuật toán thực dụng có cách cài đặt đơn giản nhất và hiệu năng trung bình thuộc hàng tốt nhất trong trường hợp thông thường, hiệu năng thường nhỉnh hơn Horspool và BM một chút.

???+ note "Cài đặt"
    ```rust
    pub struct SundayPattern<'a> {
        pat_bytes: &'a [u8],
        sunday_bc: [usize; 256],
    }
    
    impl<'a> SundayPattern<'a> {
        // ...
        fn build_sunday_bc(p: &'a [u8]) -> [usize; 256] {
            let mut sunday_bc_table = [p.len() + 1; 256];
            
            for i in 0..p.len() {
                sunday_bc_table[p[i] as usize] = p.len() - i;
            }
            
            sunday_bc_table
        }
        
        pub fn find_all(&self, string: &str) -> Vec<usize> {
            let mut result = vec![];
            let string_bytes = string.as_bytes();
            let pat_last_pos = self.pat_bytes.len() - 1;
            let stringlen = string_bytes.len();
            let mut string_index = pat_last_pos;
            
            while string_index < stringlen {
                if &string_bytes[string_index - pat_last_pos..string_index+1] == self.pat_bytes {
                    result.push(string_index - pat_last_pos);
                }
                
                if string_index + 1 == stringlen {
                    break;
                }
                
                string_index += self.sunday_bc[string_bytes[string_index + 1] as usize];
            }
            
            result
        }
    }
    ```

### Thuật toán BMHBNFS

Thuật toán này kết hợp Horspool và Sunday, là thuật toán `find` được dùng khi CPython cài đặt module `stringlib`[^b5s], sau đây gọi tắt là B5S.

Ý tưởng cơ bản của B5S là:

1.  Theo ý tưởng khớp hậu tố, trước tiên so sánh xem ký tự tương ứng ở vị trí $patlastpos$ có bằng nhau không; nếu bằng thì so sánh các ký tự ở vị trí tương ứng $0\dots patlastpos-1$ có bằng nhau không; nếu vẫn bằng thì phát hiện một lần khớp;

2.  Nếu ở bất kỳ giai đoạn nào xảy ra không khớp, chuyển sang giai đoạn nhảy;

3.  Ở giai đoạn nhảy, trước tiên quan sát xem ký tự kế tiếp ngay sau vị trí $patlastpos$ có nằm trong $pat$ hay không; nếu không, trượt thẳng sang phải $patlen+1$ — đây là cách tận dụng tối đa thuật toán Sunday;

    Nếu ký tự này có trong $pat$, thực hiện bước nhảy Horspool bằng $delta_1$ đối với ký tự tại vị trí $patlastpos$.

Tùy vào mục tiêu ưu tiên tiết kiệm thời gian hay tiết kiệm không gian, thuật toán sẽ có những cài đặt khác biệt rất lớn.

#### Phiên bản tiết kiệm thời gian

???+ note "Cài đặt"
    ```rust
    pub struct B5STimePattern<'a> {
        pat_bytes: &'a [u8],
        alphabet: [bool;256],
        bm_bc: [usize;256],
        k: usize
    }
    
    impl<'a> B5STimePattern<'a> {
        pub fn new(pat: &'a str) -> Self {
            assert_ne!(pat.len(), 0);
            
            let pat_bytes = pat.as_bytes();
            let (alphabet, bm_bc, k) = B5STimePattern::build(pat_bytes);
            
            B5STimePattern { pat_bytes, alphabet, bm_bc, k }
        }
        
        fn build(p: &'a [u8]) -> ([bool;256], [usize;256], usize)  {
            let mut alphabet = [false;256];
            let mut bm_bc = [p.len(); 256];
            let lastpos = p.len() - 1;
            
            for i in 0..lastpos {
                alphabet[p[i] as usize] = true;
                bm_bc[p[i] as usize] = lastpos - i;
            }
            
            alphabet[p[lastpos] as usize] = true;
            
            (alphabet, bm_bc, compute_k(p))
        }
        
        pub fn find_all(&self, string: &str) -> Vec<usize> {
            let mut result = vec![];
            let string_bytes = string.as_bytes();
            let pat_last_pos = self.pat_bytes.len() - 1;
            let patlen = self.pat_bytes.len();
            let stringlen = string_bytes.len();
            let mut string_index = pat_last_pos;
            let mut offset = pat_last_pos;
            let offset0 = self.k - 1;
            
            while string_index < stringlen {
                if string_bytes[string_index] == self.pat_bytes[pat_last_pos] {
                    if &string_bytes[string_index-offset..string_index] == &self.pat_bytes[pat_last_pos-offset..pat_last_pos] {
                        result.push(string_index-pat_last_pos);
                        
                        offset = offset0;
                        
                        // Galil rule
                        string_index += self.k;
                        continue;
                    }
                }
                
                if string_index + 1 == stringlen {
                    break;
                }
                
                offset = pat_last_pos;
                
                if !self.alphabet[string_bytes[string_index+1] as usize] {
                    string_index += patlen + 1;  // sunday
                } else {
                    string_index += self.bm_bc[string_bytes[string_index] as usize];  // horspool
                }
            }
            
            result
        }
    }
    ```

Phiên bản B5S này thể hiện hiệu năng rất lý tưởng, trong số các thuật toán thuộc họ khớp hậu tố được giới thiệu đến nay thì thông thường là nhanh nhất.

#### Phiên bản tiết kiệm không gian

Cũng được cài đặt trong `stringlib` của CPython, sử dụng hai số nguyên để thay thế xấp xỉ vai trò của bảng chữ cái và $delta_1$, giúp tiết kiệm không gian đáng kể:

1.  Dùng một bộ lọc Bloom đơn giản thay cho bảng chữ cái (alphabet)

    ???+ note "Cài đặt"
        ```rust
        pub struct BytesBloomFilter {
            mask: u64,
        }
        
        impl BytesBloomFilter {
            pub fn new() -> Self {
                Self {
                    mask: 0,
                }
            }
            
            fn insert(&mut self, byte: &u8) {
                (self.mask) |= 1u64 << (byte & 63);
            }
            
            fn contains(&self, byte: &u8) -> bool {
                (self.mask & (1u64 << (byte & 63))) != 0
            }
        }
        ```

    Bộ lọc Bloom là một cấu trúc dữ liệu kiểu `Set` hy sinh độ chính xác (thực tế còn cả thời gian chạy) để tiết kiệm đáng kể không gian lưu trữ; đặc điểm của nó là có thể nhận nhầm phần tử không tồn tại trong tập thành có tồn tại (False Positives, viết tắt là FP), nhưng không bao giờ nhận nhầm phần tử có tồn tại thành không tồn tại (False Negatives, viết tắt là FN). Do đó khi dùng nó, ta có thể chỉ không đạt được bước nhảy ký tự lớn nhất do FP, chứ không bao giờ bỏ sót ký tự lẽ ra phải khớp do FN.

    Phân tích lý thuyết cho thấy cài đặt «bộ lọc Bloom» nêu trên khi $pat$ dài 50 Bytes có xác suất FP vào khoảng 0.5, còn khi $pat$ dài 10 Bytes có xác suất FP vào khoảng 0.15.

    Mặc dù đây không phải một bộ lọc Bloom chuẩn — trước hết là vì nó thực tế không sử dụng một hàm băm thực sự, mà chỉ là một phép ánh xạ ký tự, ánh xạ byte 0-255 thành số tạo bởi 6 bit thấp của nó.

    Nhưng vì phải tìm kiếm ký tự trong bộ nhớ, sự đơn giản hóa này lại rất quan trọng: ngay cả khi dùng thuật toán băm phi mật mã nhanh nhất được biết đến hiện nay là [xxHash](https://cyan4973.github.io/xxHash/), thời gian tính toán vẫn cao hơn nó một bậc độ lớn.

    Ngoài ra khi $pat$ dưới 30 byte, để đạt được xác suất FP tối ưu cần nhiều hơn một hàm băm. Nhưng làm vậy không có nhiều ý nghĩa, vì chỉ cần dùng một mảng chứa hai số `u128` là đã có thể xây dựng toàn bộ tập ký tự của bảng chữ cái.

2.  Dùng $delta_1(pat[patlastpos])$ thay cho toàn bộ $delta_1$

    Quan sát $delta_1$, nơi được dùng nhiều nhất chính là trường hợp ngay ký tự đầu tiên khi khớp hậu tố đã không khớp, vì vậy đặt `skip = delta1(pat[patlastpos])`,

    khi không khớp ở giai đoạn một thì trượt thẳng sang phải `skip` ký tự; nhưng khi không khớp ở giai đoạn hai, vì thiếu thông tin của toàn bộ $delta_1$ nên chỉ có thể trượt sang phải một ký tự.

    ???+ note "Cài đặt"
        ```rust
        pub struct B5SSpacePattern<'a> {
            pat_bytes: &'a [u8],
            alphabet: BytesBloomFilter,
            skip: usize,
        }
        
        impl<'a> B5SSpacePattern<'a> {
            pub fn new(pat: &'a str) -> Self {
                assert_ne!(pat.len(), 0);
                
                let pat_bytes = pat.as_bytes();
                let (alphabet, skip) = B5SSpacePattern::build(pat_bytes);
                
                B5SSpacePattern { pat_bytes, alphabet, skip}
            }
            
            fn build(p: &'a [u8]) -> (BytesBloomFilter, usize)  {
                let mut alphabet = BytesBloomFilter::new();
                let lastpos = p.len() - 1;
                let mut skip = p.len();
                
                for i in 0..p.len()-1 {
                    alphabet.insert(&p[i]);
                    
                    if p[i] == p[lastpos] {
                        skip = lastpos - i;
                    }
                }
                
                alphabet.insert(&p[lastpos]);
                
                (alphabet, skip)
            }
            
            pub fn find_all(&self, string: &'a str) -> Vec<usize> {
                let mut result = vec![];
                let string_bytes = string.as_bytes();
                let pat_last_pos = self.pat_bytes.len() - 1;
                let patlen = self.pat_bytes.len();
                let stringlen = string_bytes.len();
                let mut string_index = pat_last_pos;
                
                while string_index < stringlen {
                    if string_bytes[string_index] == self.pat_bytes[pat_last_pos] {
                        if &string_bytes[string_index-pat_last_pos..string_index] == &self.pat_bytes[..patlen-1] {
                            result.push(string_index-pat_last_pos);
                        }
                        
                        if string_index + 1 == stringlen {
                            break;
                        }
                        
                        if !self.alphabet.contains(&string_bytes[string_index+1]) {
                            string_index += patlen + 1;  // sunday
                        } else {
                            string_index += self.skip;  // horspool
                        }
                    } else {
                        if string_index + 1 == stringlen {
                            break;
                        }
                        
                        if !self.alphabet.contains(&string_bytes[string_index+1]) {
                            string_index += patlen + 1;  // sunday
                        } else {
                            string_index += 1;
                        }
                    }
                
                }
                
                result
            }
        }
        ```

    Phiên bản thuật toán này tuy không nhanh bằng các thuật toán khớp hậu tố trước đó, nhưng chênh lệch không lớn và hiệu năng vẫn tốt hơn KMP, nhờ vào độ phức tạp không gian xuất sắc chỉ tối đa hai số nguyên `u64`.

## Phân tích lý thuyết

Dưới đây là hiệu năng của các thuật toán trên bảng chữ cái thông thường, trục tung tương tự như chi phí thực thi (cost chỉ chi phí khi không khớp sau khi khớp thành công $m$ ký tự, skip chỉ xác suất trượt sang phải $k$ ký tự khi xảy ra không khớp), giá trị càng nhỏ hiệu năng càng tốt. Trục hoành là độ dài của string mẫu $pat$:

![Biểu đồ so sánh hiệu năng các thuật toán tìm kiếm string](./images/BM/plot256.svg)

Hiệu năng trên bảng chữ cái nhỏ (chuỗi cặp bazơ DNA {A, C, T, G}):

![Biểu đồ so sánh hiệu năng các thuật toán tìm kiếm string trên bảng chữ cái nhỏ](./images/BM/plot4.svg)

Tóm lại, khi bảng chữ cái lớn (ví dụ tìm kiếm thông thường hằng ngày), hiệu năng vượt trội của dòng thuật toán Boyer–Moore chủ yếu dựa vào bảng $delta_1$ để thực hiện nhảy ký tự;

Mặt khác, trên các bảng chữ cái nhỏ hơn, vai trò của $delta_1$ giảm xuống, còn vai trò của $delta_2$ được thể hiện rõ rệt.

Nếu có dư dả một chút không gian, thuật toán Boyer–Moore hoàn chỉnh với độ phức tạp không gian $O(m)$ mang tính tổng quát hơn và có hiệu năng tổng hợp tối ưu nhất.

## Tài liệu tham khảo và chú thích

[^bm]: [Bài báo thuật toán Boyer–Moore năm 1977](https://dl.acm.org/doi/10.1145/359842.359859)

[^kmp]: [Bài báo thuật toán KMP năm 1977](https://epubs.siam.org/doi/abs/10.1137/0206024)

[^rytter]: [Bài báo Rytter sửa lỗi Knuth năm 1980](https://epubs.siam.org/doi/10.1137/0209037)

[^galil-rule]: [Bài báo giới thiệu thuật toán Galil năm 1979](https://doi.org/10.1145%2F359146.359148)

[^b5s]: [Giới thiệu thuật toán B5S](http://effbot.org/zone/stringlib.htm#BMHBNFS)
